# 1부 2편 — 실습 환경 만들기

WinDbg와 Visual Studio를 설치하고, 이 저장소를 받아 1편 예제를 빌드한 뒤, 심볼 경로를 설정합니다. 마지막에는 1편에서 보기만 했던 데모를 직접 재현합니다. 이 회차에는 새 예제가 없고, 1편 예제(`part1-basics/ep01-debugger-view`)를 그대로 씁니다.

영상: [영상 링크]

## 1. 설치

```
winget install Microsoft.WinDbg
```

Visual Studio Community는 **C++를 사용한 데스크톱 개발** 워크로드를 체크해서 설치합니다. Git은 선택입니다. 자세한 순서는 [저장소 첫 화면의 시작하기](../../README.md#시작하기)를 보세요.

## 2. 예제 받기와 빌드

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\
git clone https://github.com/birdstargit/windbg.git C:\windbg
cd C:\windbg\part1-basics\ep01-debugger-view
build.bat
```

ZIP으로 받았다면 `C:\windbg-main\part1-basics\ep01-debugger-view`로 이동해 `build.bat`을 실행합니다.

## 3. 심볼 경로 설정

WinDbg 안에서:

```
.symfix C:\Symbols
.sympath
.reload
```

내가 빌드한 프로그램의 PDB 폴더 추가:

```
.sympath+ <PDB 폴더>
```

영구 설정 (시스템 환경 변수):

```
_NT_SYMBOL_PATH = srv*C:\Symbols*https://msdl.microsoft.com/download/symbols
```

## 4. 확인과 문제 해결

메모장을 실행하고 **File › Attach to process**로 붙은 뒤:

| 명령 | 용도 |
| --- | --- |
| `.sympath` | 현재 심볼 경로 보기 |
| `lm` | 로드된 모듈과 심볼 상태 |
| `!sym noisy` / `!sym quiet` | 심볼 검색 과정 출력 켜기/끄기 |
| `.reload /f ntdll.dll` | 지정한 모듈의 심볼 즉시 로드 |
| `~0 k` | 메인 스레드 스택 |
| `x ntdll!*CreateFile*` | 심볼 검색 |

## 5. 1편 데모 직접 해 보기

WinDbg에서 **File › Launch executable**로 `C:\Lab\part1\ep01\symdemo.exe`를 엽니다.

```
lm m symdemo
u symdemo+0x1000
.sympath+ C:\Lab\part1\ep01\pdb
.reload
u symdemo+0x1000
lm m symdemo
uf symdemo!add
bp symdemo!add
g
dv
```

`symdemo+0x1000`의 실제 오프셋은 심볼을 넣은 뒤 `? symdemo!add - symdemo`로 확인할 수 있습니다.

## 자주 막히는 곳

| 증상 | 원인 | 대처 |
| --- | --- | --- |
| 스택에 주소와 오프셋만 나옴 | 심볼 경로가 비었거나 잘못됨 | `.sympath` 확인 → `.symfix` → `.reload` |
| 내 프로그램 함수 이름만 안 보임 | PDB가 경로에 없거나 다시 빌드해 짝이 안 맞음 | `!sym noisy` 후 `.reload`, `.sympath+`로 추가 |
| 메모장에 붙었는데 기대한 스택이 아님 | Attach 시 디버거가 만든 스레드에서 멈춤 | `k` 대신 `~0 k` |
| `build.bat`에서 `cl.exe not found` | 일반 cmd에서 실행 | x64 Native Tools Command Prompt for VS에서 실행 |
| 심볼 경로에서 PDB 폴더를 빼고 싶음 | `.sympath+`로 추가한 항목만 지우는 명령은 없음 | `.symfix C:\Symbols`로 표준 경로로 덮어쓰고 WinDbg를 다시 열기 |
