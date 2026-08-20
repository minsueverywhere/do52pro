# DO52 Pro RP2040 VIA/Vial 사용법

## 공통 플래시

이 키보드는 `MASTER_RIGHT` 구성으로, 좌우가 같은 펌웨어를 실행하고 오른쪽이 USB master가 된다. 파일명은 실수를 줄이기 위해 좌우로 나눴지만 같은 종류의 left/right UF2 내용은 동일하다.

1. 키보드 전원을 모두 끈 상태에서 좌우 케이블을 연결한다. 전원이 들어온 상태에서 TRRS 케이블을 꽂거나 빼지 않는다.
2. 왼쪽 RP2040을 BOOTSEL로 진입시켜 left UF2를 플래시한다.
3. USB를 완전히 분리한 뒤 오른쪽 RP2040을 BOOTSEL로 진입시켜 같은 종류의 right UF2를 플래시한다.
4. 평상시에는 오른쪽에 USB를 연결한다.

왼쪽 D-pad 좌표가 잘못된 구형 빌드에서 업데이트했다면 오른쪽 master의 기존 동적 키맵을 한 번 초기화해야 한다. 오른쪽의 숫자 `6` 키를 누른 채 오른쪽 USB를 연결하면 Bootmagic이 EEPROM을 초기화하고 부트로더로 들어간다. 그 뒤 USB를 뺐다가 평소처럼 다시 연결한다.

## VIA

- 펌웨어: `do52_pro_left_via.uf2`, `do52_pro_right_via.uf2`
- 정의: `do52pro_via_definition.json`

이 개인 포트는 VIA 공식 키보드 저장소에 등록되어 있지 않으므로 정의를 직접 불러와야 한다.

1. `https://usevia.app`을 연다.
2. Settings에서 Design 탭 표시를 켠다.
3. Design 탭에서 `do52pro_via_definition.json`을 불러온다.
4. Configure 탭에서 장치를 승인하고 키맵을 편집한다.

기본 동적 키맵은 4개 레이어다.

## Vial

- 펌웨어: `do52_pro_left_vial.uf2`, `do52_pro_right_vial.uf2`
- Vial UID: `21 3C 73 EB 9D 2F 6D 62`

Vial 정의는 펌웨어에 포함되어 있으므로 별도의 JSON sideload가 필요 없다. Vial 앱을 실행하고 오른쪽 USB master를 연결하면 자동으로 인식해야 한다.

보안 기능은 활성화되어 있다. 보안 설정이나 부트로더 진입처럼 보호된 기능을 변경할 때 Vial의 Security 메뉴에서 Unlock을 누르고 `Esc + Backspace`를 몇 초간 함께 누른다. `VIAL_INSECURE`는 사용하지 않았다.

Linux에서 장치가 보이지 않으면 Vial 공식 udev 규칙을 설치해야 할 수 있다.

## TrackPoint

두 빌드 모두 확인된 공장 배선 `GP23=DATA`, `GP22=CLOCK`, 100Hz remote poll, 직접 좌표 전달 및 90도 방향 설정을 유지한다. 필터, 데드존, 패킷 드롭 카운터와 진단 콘솔은 포함하지 않는다.

왼쪽 D-pad의 실제 GPIO 열 순서를 반영한 좌표는 `LEFT=[5,5]`, `UP=[5,1]`, `DOWN=[5,3]`, `RIGHT=[5,4]`, `CLICK=[5,2]`이다. 오른쪽 클릭은 `[11,4]`이며, 양쪽 클릭을 포함한 70키 레이아웃이다.
