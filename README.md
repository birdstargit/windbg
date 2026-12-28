# WinDbg 강의

WinDbg로 Windows 프로그램과 드라이버를 디버깅하는 방법을 처음부터 다루는 동영상 강의의 예제 저장소입니다. 회차마다 폴더가 하나씩 있고, 각 폴더의 README에 그 회차의 예제와 명령이 정리되어 있습니다.

## 회차

| 부 | 편 | 주제 | 폴더 | 영상 |
| --- | --- | --- | --- | --- |
| 1부 기초 | 1편 | 디버거는 무엇을 보고 있나 — 기계어, 어셈블리, 심볼 | [part1-basics/ep01-debugger-view](part1-basics/ep01-debugger-view/) | [영상 링크] |
| 1부 기초 | 2편 | 실습 환경 만들기 — WinDbg 설치, 예제 빌드, 심볼 설정 | [part1-basics/ep02-lab-setup](part1-basics/ep02-lab-setup/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 1편 | 브레이크포인트와 스택 | [part2-usermode/ep01-breakpoints-stack](part2-usermode/ep01-breakpoints-stack/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 2편 | 메모리와 데이터 보기 | [part2-usermode/ep02-memory-data](part2-usermode/ep02-memory-data/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 3편 | 프로그램이 죽을 때: 예외와 크래시 | [part2-usermode/ep03-exceptions](part2-usermode/ep03-exceptions/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 4편 | 조건부 브레이크포인트와 자동화 | [part2-usermode/ep04-conditional-bp](part2-usermode/ep04-conditional-bp/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 5편 | 소스 없이 Windows API 따라가기 | [part2-usermode/ep05-windows-api](part2-usermode/ep05-windows-api/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 6편 | 실행 중인 프로세스에 붙기 | [part2-usermode/ep06-attach](part2-usermode/ep06-attach/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 7편 | 멀티스레드 문제: 데드락 | [part2-usermode/ep07-deadlock](part2-usermode/ep07-deadlock/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 8편 | 힙 손상 찾기 | [part2-usermode/ep08-heap](part2-usermode/ep08-heap/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 9편 | 유저 모드 종합 실습 I | [part2-usermode/ep09-practice](part2-usermode/ep09-practice/) | [영상 링크] |
| 2부 유저 모드 디버깅 | 10편 | 유저 모드 종합 실습 II | [part2-usermode/ep09-practice](part2-usermode/ep09-practice/) | [영상 링크] |

강의는 다섯 개의 큰 단계(기초 → 유저 모드 디버깅 → 커널 디버깅과 드라이버 → 크래시 덤프 분석 → 고급)를 단계마다 여러 편에 걸쳐 진행하며, 회차 폴더는 계속 추가됩니다.

## 시작하기

영상 1부 2편과 같은 순서입니다. 한 번만 해 두면 이후 회차도 같은 방법으로 빌드합니다.

### 1. 준비물 설치

- **Windows 10/11 PC 또는 VM** — 실습은 VM을 권장합니다.
- **WinDbg**

  ```
  winget install Microsoft.WinDbg
  ```

- **Visual Studio Community** (무료) — 설치 화면에서 **C++를 사용한 데스크톱 개발** 워크로드를 꼭 체크하세요. 빠지면 `cl.exe`가 없어 빌드되지 않습니다.
- **Git** (선택) — 없으면 아래의 ZIP 다운로드를 쓰면 됩니다.

  ```
  winget install --id Git.Git -e --source winget
  ```

  설치 후에는 열려 있던 명령 프롬프트를 모두 닫고 새로 여세요.

### 2. 빌드용 명령 프롬프트 열기

시작 메뉴에서 **x64 Native Tools Command Prompt for VS**를 검색해 실행합니다. 일반 `cmd`나 PowerShell에서는 `cl.exe`를 찾지 못합니다. 이름에 **x64**가 들어간 것을 고르세요.

### 3. 저장소 받기

Git으로 받기:

```
cd /d C:\
git clone https://github.com/birdstargit/windbg.git C:\windbg
cd C:\windbg
```

x64 Native Tools 프롬프트는 `C:\Program Files\...`에서 시작하므로, `cd /d C:\` 없이 clone하면 `Permission denied`가 납니다. 위처럼 받을 위치(`C:\windbg`)를 직접 적어 주면 어디서 실행해도 같은 곳에 받아집니다.

또는 ZIP으로 받기: 이 페이지의 **Code › Download ZIP**을 누르고 압축을 풉니다. 폴더 이름이 `windbg-main`이 됩니다.

```
cd C:\windbg-main
```

### 4. 회차 예제 빌드

```
cd part1-basics\ep01-debugger-view
build.bat
```

마지막에 `Done.`과 함께 exe와 pdb 위치가 나오면 성공입니다. 실습 파일은 `C:\Lab\part1\ep01\`에 놓입니다. 이후 실습 순서는 각 회차 폴더의 README를 보세요.

### 막힐 때

| 증상 | 원인과 대처 |
| --- | --- |
| `'cl' is not recognized` / `[ERROR] cl.exe not found` | 일반 cmd에서 실행했거나 C++ 워크로드가 없습니다. x64 Native Tools Command Prompt for VS에서 다시 실행하세요. |
| `'git' is not recognized` | Git 설치 후 프롬프트를 새로 열지 않았습니다. 창을 모두 닫고 다시 여세요. |
| `[WARN]`이 출력됨 | 빌드 폴더나 exe 옆에 PDB가 남아 있습니다. 해당 파일을 지우고 `build.bat`을 다시 실행하세요. |

## 폴더 규칙

- 부 폴더 `partN-주제` 아래에 회차 폴더 `epNN-주제`를 둡니다. 편 번호는 부마다 1편부터 다시 시작합니다(1부 1편, 1부 2편, 2부 1편 …). 2부 1편의 예제는 `part2-…\ep01-…`에 둡니다.
- 빌드는 각 폴더의 `build.bat`을 **x64 Native Tools Command Prompt for VS**에서 실행합니다.
- 빌드 결과물(exe, pdb, obj)은 저장소에 올리지 않습니다. 실습 파일은 `C:\Lab\partN\epNN\`에 놓입니다.

## 문의

(주)하제소프트 이봉석 · birdstar@hajesoft.co.kr
