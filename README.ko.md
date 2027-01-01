# BEKANT Smart Controller

[English](README.md) | **한국어**

IKEA BEKANT 전동 책상용 스마트 컨트롤러를 목표로 하는 ESP32 프로젝트입니다. 버튼과 웹 페이지로 높이를 조절하고, 자주 쓰는 높이 두 개를 저장할 수 있습니다.

> **현재는 시뮬레이터입니다.** 가상의 높이 값만 바뀌며, 실제 책상과 통신하거나 모터를 움직이는 기능은 아직 없습니다.

## 기능

- 버튼으로 높이 조절 (65~125cm)
- 높이 두 개(M1, M2) 저장 및 불러오기. 전원을 꺼도 유지됩니다.
- OLED에 현재 높이, 저장된 높이, 상태, IP 주소 표시
- 같은 네트워크의 브라우저에서 `http://bekant.local`로 접속해 제어
- JSON API

현재 높이는 저장되지 않으며, 다시 켜면 72cm에서 시작합니다.

## 하드웨어

ESP32 DevKit, SSD1306 OLED(128×64, I2C 주소 `0x3C`), 푸시 버튼 4개가 필요합니다.

| 부품 | ESP32 핀 |
|---|---|
| UP 버튼 | GPIO 32 |
| DOWN 버튼 | GPIO 33 |
| M1 버튼 | GPIO 25 |
| M2 버튼 | GPIO 26 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC | 3V3 |

버튼의 반대쪽과 OLED의 GND는 ESP32의 GND에 연결합니다. 내부 풀업을 사용하므로 버튼에 외부 저항은 필요 없습니다. 전체 배선은 [diagram.json](diagram.json)에 있습니다.

## 시작하기

[PlatformIO](https://platformio.org/)가 필요합니다.

1. 리포지토리를 받습니다.

   ```sh
   git clone https://github.com/Young9789/bekant-smart-controller.git
   cd bekant-smart-controller
   ```

2. Wi-Fi 설정 파일을 만들고, `include/secrets.h`에 Wi-Fi 이름과 비밀번호를 입력합니다. 이 파일은 Git에서 제외됩니다.

   ```sh
   cp include/secrets.example.h include/secrets.h
   ```

3. 빌드해서 보드에 업로드하고 시리얼 모니터를 엽니다.

   ```sh
   pio run -t upload
   pio device monitor
   ```

4. 같은 Wi-Fi에 연결된 기기의 브라우저에서 <http://bekant.local>을 엽니다. 열리지 않으면 OLED나 시리얼 모니터에 나오는 IP 주소로 접속하세요. 네트워크나 기기에 따라 `.local` 주소(mDNS)를 지원하지 않을 수 있습니다.

### Wokwi에서 실행하기

보드가 없으면 VS Code의 Wokwi 확장으로 실행할 수 있습니다. `pio run`으로 빌드한 뒤 시뮬레이터를 시작하세요. 키보드 `1`~`4`가 각각 UP, DOWN, M1, M2 버튼입니다.

가상 Wi-Fi에 연결하려면 `secrets.h`의 이름을 `Wokwi-GUEST`로, 비밀번호를 빈 문자열로 설정합니다. 컴퓨터의 브라우저에서 웹 페이지를 여는 데 필요한 포트 포워딩은 이 프로젝트에 설정되어 있지 않습니다.

## 버튼 사용법

| 동작 | 결과 |
|---|---|
| UP / DOWN 누르고 있기 | 누르는 동안 이동, 떼면 정지 |
| M1 / M2 짧게 누르기 | 저장된 높이로 이동 |
| M1 / M2 3초 이상 눌렀다 떼기 | 현재 높이 저장 |
| 이동 중 아무 버튼 누르기 | 이동 취소 |

## API

| 메서드 | 경로 | 설명 |
|---|---|---|
| GET | `/api/status` | 현재 상태 |
| GET | `/api/presets` | 저장된 높이 |
| POST | `/api/up` | 5mm 올리기 |
| POST | `/api/down` | 5mm 내리기 |
| POST | `/api/stop` | 정지 |
| POST | `/api/memory/1`, `/api/memory/2` | 저장된 높이로 이동 |

높이 단위는 모두 mm입니다. POST 요청은 `X-Desk: sim` 헤더가 필요하고, `bekant.local` 또는 기기의 IP 주소로 보내야 합니다.

```sh
curl http://bekant.local/api/status
curl -X POST -H "X-Desk: sim" http://bekant.local/api/up
```

- `403`: 헤더가 없거나, 주소가 `bekant.local` 또는 기기의 IP가 아닙니다.
- `409`: 기기의 버튼이 눌려 있습니다. 정지 요청은 이때도 동작합니다.

높이 저장은 기기의 버튼으로만 할 수 있습니다.

## 보안

웹 페이지와 API에는 로그인 기능이 없습니다. 같은 네트워크에 있으면 누구나 제어할 수 있으므로, 신뢰하는 네트워크에서만 사용하고 인터넷에 노출하지 마세요.

## 코드 구성

| 파일 | 내용 |
|---|---|
| [src/main.cpp](src/main.cpp) | 버튼, 높이 이동, 저장, OLED 표시 |
| [src/DeskWifi.h](src/DeskWifi.h) | Wi-Fi 연결, mDNS, 웹 서버, API |
| [src/page.h](src/page.h) | 웹 페이지 |
| [include/secrets.example.h](include/secrets.example.h) | Wi-Fi 설정 예시 |

## 라이선스

이 프로젝트는 [MIT 라이선스](LICENSE)를 따릅니다.
