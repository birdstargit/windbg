# 2부 5편 — 소스 없이 Windows API 따라가기

내 프로그램이 Windows API를 어떻게 부르고 무엇을 돌려받는지, 소스도 private 심볼도 없는 Windows 쪽 함수에서 멈춰 확인하는 방법을 익힙니다. 인자는 레지스터와 스택에서, 결과는 `rax`와 마지막 오류 코드에서 읽습니다.

영상: [영상 링크]

## 예제 구조

`apidemo.c`는 로그 파일을 쓰고 설정 파일을 읽습니다. 두 번 모두 `CreateFileW`로 파일을 엽니다.

| 함수 | 여는 파일 | 방식 |
| --- | --- | --- |
| `write_log` | `C:\Lab\part2\ep05\apidemo.log` | 쓰기, 항상 새로 만듦 (`CREATE_ALWAYS`) |
| `load_config` | `C:\Lab\part2\ep05\config\app.ini` | 읽기, 있는 파일만 (`OPEN_EXISTING`) |

`build.bat`은 `app.ini`(`level=3`)를 실행 파일 옆에 만들어 둡니다. 그런데 실행하면 이렇게 나옵니다.

```
config not found, using default level 1
```

파일은 분명히 있는데 왜 못 읽을까요? 프로그램은 이유를 알려 주지 않습니다. 소스를 보지 않고, Windows API 쪽에서 원인을 찾아봅니다.

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep05-windows-api
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep05\apidemo.exe
C:\Lab\part2\ep05\apidemo.pdb
C:\Lab\part2\ep05\app.ini
```

`build.bat`은 실행할 때마다 데모를 처음 상태로 돌려놓습니다(고칠 때 만든 `config` 폴더를 지움).

Windows 모듈의 심볼은 Microsoft 심볼 서버에서 받으므로 심볼 경로가 설정되어 있어야 합니다(1부 2편). `.sympath`에 `srv*`가 들어 있으면 됩니다.

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part2\ep05\apidemo.exe`를 실행합니다.

### 1. API 함수 찾기

```
x kernelbase!CreateFile*
x kernel32!CreateFileW
```

`x`는 심볼을 와일드카드로 찾습니다. `CreateFileW`는 `kernel32`와 `KERNELBASE` 두 곳에 있는데, 실제 일은 `KERNELBASE` 쪽이 합니다. 그래서 `KERNELBASE`에 겁니다.

### 2. API 입구에서 인자 읽기

```
bp kernelbase!CreateFileW
g
k
du @rcx
r rdx, r8
dd @rsp+28 L1
dv
```

- `k`: `apidemo!write_log`가 불렀습니다. 첫 번째 호출은 로그 파일입니다.
- `du @rcx`: 첫 번째 인자 `lpFileName`. 유니코드 문자열이라 `du`로 읽습니다.
- `r rdx, r8`: 두 번째 `dwDesiredAccess`, 세 번째 `dwShareMode`.
- `dd @rsp+28 L1`: 다섯 번째 인자 `dwCreationDisposition`. 인자가 넷을 넘으면 다섯 번째부터는 스택으로 넘어갑니다. `DWORD`(4바이트) 인자라 `dd`로 읽습니다.
- `dv`: Windows 모듈은 public 심볼뿐이라 지역 변수와 매개변수 이름이 없습니다.

### 3. 실패한 호출 찾기

```
g
du @rcx
gu
r rax
!gle
```

- 두 번째 멈춤이 `load_config`의 호출입니다. 파일 이름에 `config\`가 들어 있습니다.
- `gu`로 돌아온 뒤 `rax`가 `ffffffffffffffff`(`INVALID_HANDLE_VALUE`)이면 실패입니다.
- `!gle`(Get Last Error)는 그 스레드의 마지막 오류 코드를 보여 줍니다. 오류 3은 "지정된 경로를 찾을 수 없음"입니다. `config` 폴더가 없다는 뜻입니다.

### 4. 멈추지 않고 열리는 파일 모두 보기

```
bc *
bp kernelbase!CreateFileW "du @rcx; gc"
g
```

2부 4편의 기록 브레이크포인트입니다. 프로그램이 여는 파일 이름이 모두 찍힙니다.

### 5. 고치고 확인하기

```
mkdir C:\Lab\part2\ep05\config
move C:\Lab\part2\ep05\app.ini C:\Lab\part2\ep05\config\
C:\Lab\part2\ep05\apidemo.exe
level = 3
```

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `x 모듈!이름*` | 심볼 찾기 (와일드카드) |
| `bp kernelbase!API` | Windows API 입구에 브레이크포인트 |
| `du @rcx` / `da @rcx` | 첫 번째 인자를 유니코드 / ASCII 문자열로 |
| `r rcx, rdx, r8, r9` | 첫 번째~네 번째 인자 |
| `dd @rsp+28 L1` | 입구에서 다섯 번째 인자 |
| `gu` → `r rax` | 반환값 |
| `!gle` | 마지막 오류 코드 (GetLastError) |
| `u kernel32!API` | kernel32가 KERNELBASE로 넘기는 jmp 확인 |

## 숙제

`WriteFile`에 브레이크포인트를 걸어, 로그 파일에 무엇을 몇 바이트 쓰는지 확인하세요. (힌트: `WriteFile`의 두 번째 인자는 버퍼, 세 번째 인자는 바이트 수입니다.)

## 리허설에서 확인한 것

Windows 11 x64, 2026-12-22 리허설 기준입니다. 주소는 실행마다 다릅니다.

- `x kernelbase!CreateFile*`는 15개가 나옵니다. public 심볼이라 괄호 안에 매개변수 대신 `(CreateFileW)`나 `(void)`가 보입니다.
- `u kernel32!CreateFileW`는 `jmp qword ptr [KERNEL32!_imp_CreateFileW]` 한 줄뿐입니다. 실제 일은 KERNELBASE가 합니다.
- 첫 번째 멈춤: `apidemo!write_log+0x3a`(19행), `du @rcx` → `C:\Lab\part2\ep05\apidemo.log`, `rdx=40000000`(GENERIC_WRITE), `r8=0`, `dd @rsp+28 L1` → `2`(CREATE_ALWAYS).
- `dv`는 `Unable to enumerate locals, Win32 error 0n87` / `Private symbols (symbols.pri) are required for locals.`로 실패합니다.
- 두 번째 멈춤: `apidemo!load_config+0x68`(32행), `C:\Lab\part2\ep05\config\app.ini`, `rdx=80000000`(GENERIC_READ), `[rsp+28]` → `3`(OPEN_EXISTING).
- `gu` 뒤 `rax=ffffffffffffffff`(INVALID_HANDLE_VALUE), `!gle` → `0x3 The system cannot find the path specified.`, NTSTATUS `0xc000003a`.
- `bp kernelbase!CreateFileW "du @rcx; gc"`는 이 두 파일만 찍습니다. `du`가 끝에 빈 문자열 `""` 한 줄을 더 찍을 수 있습니다.
- 숙제 답: `WriteFile`은 `write_log+0x7c`(25행)에서 불립니다. `da @rdx` → `"apidemo started.."`(끝의 `..`는 `\r\n`), `r r8` → `0x11`(17바이트).
