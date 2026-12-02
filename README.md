# WinDbg 강의

WinDbg로 Windows 프로그램과 드라이버를 디버깅하는 방법을 처음부터 다루는 동영상 강의의 예제 저장소입니다. 회차마다 폴더가 하나씩 있고, 각 폴더의 README에 그 회차의 예제와 명령이 정리되어 있습니다.

## 회차

| 회차 | 주제 | 폴더 | 영상 |
| --- | --- | --- | --- |
| 1편 | 디버거는 무엇을 보고 있나 — 기계어, 어셈블리, 심볼 | [ep01-debugger-view](ep01-debugger-view/) | [영상 링크] |
| 2편 | WinDbg 설치와 심볼 설정 | [ep02-install-symbols](ep02-install-symbols/) | [영상 링크] |
| 3편 | 기본 명령: 브레이크포인트와 스택 | 준비 중 | |

## 준비물

- Windows 10/11 PC 또는 VM (실습은 VM을 권장합니다)
- WinDbg — `winget install Microsoft.WinDbg`
- 예제 빌드용 Visual Studio (C++ 데스크톱 개발 워크로드)

## 폴더 규칙

- 회차 폴더 이름은 `epNN-주제` 형식입니다.
- 빌드는 각 폴더의 `build.bat`을 **x64 Native Tools Command Prompt for VS**에서 실행합니다.
- 빌드 결과물(exe, pdb, obj)은 저장소에 올리지 않습니다. 실습 파일은 `C:\Lab\epNN\`에 놓입니다.

## 문의

(주)하제소프트 이봉석 · birdstar@hajesoft.co.kr
