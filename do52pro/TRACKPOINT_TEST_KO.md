# DO52 Pro RP2040 TrackPoint 진단

이 펌웨어는 양쪽에 같은 UF2를 사용하지만, TrackPoint가 연결된 오른쪽 USB master에서만 PS/2를 초기화한다. 왼쪽 컨트롤러는 PS/2 응답을 기다리지 않으므로 키 스캔과 split 통신을 지연시키지 않는다.

## 배선과 펌웨어 조건

- USB master: 오른쪽
- 공장 출고 배선에서 확인된 PS/2 DATA: GP23
- 공장 출고 배선에서 확인된 PS/2 CLOCK: GP22
- 드라이버: GPIO bit-bang
- 동작 모드: remote

공장 출고 배선을 유지한 상태에서 C 펌웨어가 reset ACK `FA`를 수신했으므로 위 핀 역할이 실제 배선과 일치한다. 리셋 후 BAT는 수백 ms가 걸릴 수 있어 최종 bit-bang 펌웨어는 BAT 응답을 최대 1초 기다린다.

## 플래시

1. 전원을 모두 뺀 상태에서 양쪽 사이 케이블을 연결한다. 전원이 들어온 채로 TRRS 케이블을 꽂거나 빼지 않는다.
2. 각 RP2040을 한쪽씩 BOOTSEL 모드로 진입시킨다.
3. 나타나는 `RPI-RP2` 드라이브에 QMK 루트의 `do52pro_factory_filtered.uf2`를 복사한다.
4. 양쪽 모두 같은 UF2를 플래시한 뒤 오른쪽에 USB를 연결한다.
5. QMK Toolbox의 Console 또는 `qmk console`을 열고 전원을 다시 넣는다.

## PIO/핀 방향 A-B-C 비교

정상 동작이 확인된 TrackPoint도 기본 PIO 판에서 `error=10`을 보이면 물리 배선을 바꾸지 말고 다음 순서로 비교한다.

1. `do52pro_default.uf2`: PIO, DATA GP22 / CLOCK GP23
2. `do52pro_diagnostic_same.uf2`: GPIO bit-bang, DATA GP22 / CLOCK GP23
3. `do52pro_diagnostic_swapped.uf2`: GPIO bit-bang, DATA GP23 / CLOCK GP22

판정:

- 1번은 실패하고 2번은 통과: RP2040 PIO 드라이버/타이밍 경로 문제다.
- 2번은 실패하고 3번은 통과: DATA와 CLOCK 역할이 반대다.
- 정상 TrackPoint로 2번과 3번이 모두 실패: 펌웨어의 PIO/핀 가정을 모두 배제했으므로 PCB의 TrackPoint 전원, 4.7k 풀업, 커넥터 접점, 단선 경로를 하드웨어 원인으로 판정한다.

실측 결과 B는 reset 단계 `error=0A`로 실패했고, 공장 출고 배선의 C는 reset ACK `FA`까지 수신했다. 따라서 DATA/CLOCK 역할은 C가 맞고 물리 통신 경로도 살아 있다. C의 이후 BAT 단계 `error=01`은 기존 busywait 함수의 약 25ms 응답 제한 때문이므로 BAT 대기를 최대 1초로 확장했다.

## 판정 로그

정상적인 초기화는 다음과 같다.

```text
DO52PRO boot: master=YES side=right trackpoint_side=right data=GP23 clock=GP22 driver=bitbang mode=remote
TRACKPOINT init=PASS stage=ready reset=FA bat=AA id=00 stream=FA report=FA error=00 packets=0 motion=0 dropped=0 cmd_errors=0 last_packet_error=00
```

스틱을 움직인 뒤 다음 로그가 나오면 TrackPoint에서 실제 이동 패킷까지 수신한 것이다.

```text
TRACKPOINT motion=PASS packets=1
```

판정 기준:

- `init=PASS`와 `motion=PASS`: TrackPoint, 배선, 접점, PS/2 통신 및 QMK 입력 경로가 모두 정상이다.
- `init=PASS`지만 `motion=PASS`가 없음: 양방향 PS/2 배선은 살아 있다. TrackPoint 센서/캡의 기계적 문제 또는 이동 패킷 생성 쪽을 점검한다.
- `x10`과 함께 `dropped`가 증가함: 이동 패킷에서 패리티 오류가 검출됐으며 해당 패킷은 커서에 반영하지 않고 폐기했다. `dropped`가 빠르게 계속 증가하면 DATA 풀업과 접점의 신호 품질을 점검한다.
- `init=FAIL`, 모든 응답이 `00`, `error=20`: TrackPoint가 PS/2 clock/data에 전혀 응답하지 않았다. 오른쪽 master와 핀 설정이 로그대로인 것을 확인한 뒤에도 같으면 전원, 접점, 단선 또는 TrackPoint 모듈 문제다.
- `error=10` 또는 응답 바이트가 불규칙함: 선은 일부 살아 있으나 패리티/신호 오류가 있다. 접촉 불량, DATA/CLOCK 오배선, 풀업 또는 전원 품질을 우선 점검한다.
- `stage=reset`: RP2040이 보낸 reset 명령에 대한 정상 ACK를 받지 못했다. DATA/CLOCK 방향과 접점을 가장 먼저 의심한다.
- `stage=bat reset=FA bat=00 error=01`: reset 명령과 ACK까지는 정상이며, BAT 응답 대기 시간이 부족했던 구형 진단 펌웨어다. `do52pro_factory_filtered.uf2`로 다시 시험한다.
- `DO52PRO boot` 로그 자체가 다름/없음: 새 UF2 또는 QMK Console 연결부터 확인해야 하므로 아직 하드웨어 판정을 내리면 안 된다.

초기화 결과는 5초 간격으로 계속 출력된다. 접점을 수정한 뒤에는 USB 전원을 완전히 뺐다가 다시 연결해 초기화를 재시도한다.
