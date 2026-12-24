# 2부 6편 — 실행 중인 프로세스에 붙기

이미 실행 중인 프로그램에 디버거를 붙이는(attach) 방법을 익힙니다. 프로그램을 디버거로 다시 시작하지 않고, 멈춘 그 자리에서 스레드와 스택을 보고, 고친 뒤 프로그램을 살려 둔 채로 떼어 냅니다(detach). 프로세스를 멈추지 않고 들여다보는 비침습 attach와, 자식 프로세스까지 디버깅하는 `.childdbg`도 다룹니다.

영상: [영상 링크]

## 예제 구조

`attachdemo.exe`는 작업 스레드에서 작업 8개를 1초에 하나씩 처리합니다. 그런데 4번까지 처리한 뒤 멈춰서 더 나아가지 않습니다.

```
attachdemo pid 8124
press Enter to quit
job 1 done
job 2 done
job 3 done
job 4 done
```

| 함수 | 하는 일 |
| --- | --- |
| `main` | PID를 찍고 작업 스레드를 만든 뒤 Enter를 기다림(`getchar`) |
| `worker` | 작업 1~8을 차례로 `process_job`에 넘김 |
| `process_job` | 5번 작업에서 `wait_for_config`를 부름 |
| `wait_for_config` | `g_config_loaded`가 1이 될 때까지 0.1초씩 기다림. 아무도 1로 바꾸지 않음 |

`attachdemo.exe spawn`으로 실행하면 자기 자신을 `child` 인자로 한 번 더 실행합니다(`.childdbg` 실습용).

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep06-attach
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep06\attachdemo.exe
C:\Lab\part2\ep06\attachdemo.pdb
```

## 데모 명령

### 1. 프로그램을 먼저 실행한다

명령 프롬프트에서 디버거 없이 실행합니다. `job 4 done` 뒤로 더 나오지 않으면 준비가 된 것입니다. 창은 닫지 마세요.

```
C:\Lab\part2\ep06\attachdemo.exe
```

### 2. 붙기

WinDbg에서 **File › Attach to process**를 열고 `attachdemo.exe`를 고릅니다. 명령줄로는 이렇게 붙습니다.

```
WinDbgX -pn attachdemo.exe
WinDbgX -p 8124
```

붙으면 디버거가 프로세스 안에 스레드를 하나 만들어 `ntdll!DbgBreakPoint`에서 멈춥니다. 이 스레드는 디버거가 넣은 것이라 프로그램의 스레드가 아닙니다.

### 3. 스레드와 스택 보기

```
~
~*k
```

`~`는 스레드 목록, `~*k`는 모든 스레드의 스택입니다. 작업 스레드는 `wait_for_config`에서 `Sleep`을 반복하고 있습니다.

```
~1s
k
dx attachdemo!g_config_loaded
```

### 4. 살아 있는 프로그램을 고친다

```
ed attachdemo!g_config_loaded 1
g
```

명령 프롬프트에 `job 5 done`부터 `all jobs done`까지 이어서 나옵니다.

### 5. 떼어 내기

멈춤 버튼(Break)으로 다시 멈춘 뒤:

```
qd
```

`qd`(quit and detach)는 디버거만 나가고 프로그램은 그대로 둡니다. 명령 프롬프트에서 Enter를 누르면 `jobs done: 8`이 나옵니다. **`q`로 나오면 붙어 있던 프로그램도 함께 종료됩니다.**

### 6. 비침습 attach

`build.bat`을 다시 실행할 필요는 없습니다. `attachdemo.exe`를 새로 실행해 4번에서 멈추게 한 뒤:

```
WinDbgX -pv -pn attachdemo.exe
```

(또는 Attach to process 화면에서 Non-invasive를 선택)

```
~*k
dx attachdemo!g_config_loaded
g
qd
```

비침습 attach는 프로세스의 스레드를 잠시 세워 두고 메모리와 스택을 읽기만 합니다. 브레이크포인트와 `g`는 쓸 수 없습니다. 이미 다른 디버거가 붙어 있는 프로세스도 이렇게 볼 수 있습니다.

### 7. 자식 프로세스까지

**File › Launch executable (advanced)**에서 `C:\Lab\part2\ep06\attachdemo.exe`, 인자 `spawn`으로 실행합니다.

```
.childdbg 1
g
|
bp attachdemo!run_child
g
```

`.childdbg 1`을 켜면 자식 프로세스가 만들어질 때 디버거가 함께 붙습니다. `|`는 프로세스 목록이고, `|0s`, `|1s`로 오갑니다.

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| File › Attach to process | 실행 중인 프로세스에 붙기 |
| `WinDbgX -p PID` / `-pn 이름` | 명령줄로 붙기 |
| `WinDbgX -pv …` | 비침습 attach (읽기만) |
| `~` / `~*k` | 스레드 목록 / 모든 스레드의 스택 |
| `~Ns` | N번 스레드로 바꾸기 |
| `ed 주소 값` | 메모리에 DWORD 쓰기 |
| `qd` / `.detach` | 프로그램을 살려 두고 떼어 내기 |
| `q` | 디버거를 끝내면서 프로그램도 종료 |
| `.childdbg 1` | 자식 프로세스도 디버깅 |
| `|` / `|Ns` | 프로세스 목록 / N번 프로세스로 바꾸기 |

## 숙제

명령 프롬프트에서 `ping -t 127.0.0.1`을 실행해 두고 WinDbg로 `PING.EXE`에 붙어서, 메인 스레드가 무엇을 하고 있는지 `~0k`로 확인하세요. 붙어 있는 동안 ping 출력이 멈추는지, `qd`로 나온 뒤 다시 찍히는지도 확인하세요. 확인이 끝나면 Ctrl+C로 ping을 멈춥니다.

## 리허설에서 확인한 것

Windows 11 x64, WinDbg 1.2612, 2026-12-24 리허설 기준입니다. 주소와 Id는 실행마다 다릅니다.

- Store판 WinDbg는 명령줄 이름이 `windbg`가 아니라 `WinDbgX`입니다.
- 붙으면 `ntdll!DbgBreakPoint`에서 멈추고 프롬프트는 `0:004>`입니다. 스레드는 다섯 개입니다: 0 메인(`getchar` → `ReadFile`), 1 작업(`wait_for_config` 18행), 2·3 Windows 스레드 풀(`TppWorkerThread`), 4 디버거가 넣은 스레드(`DbgUiRemoteBreakin`).
- 고친 뒤 다시 멈추면 작업 스레드는 끝나서 사라지고, 새 디버거 스레드가 1번 자리를 받습니다. 스레드 번호는 바뀔 수 있으니 Id로 구분합니다.
- 비침습 attach는 `Wake debugger - code 80000007`로 시작하고 디버거 스레드가 생기지 않습니다. `bp`는 받아들이지만 `g`는 `No runnable debuggees error in 'g'`로 거절됩니다.
- `.childdbg 1`을 켜면 자식이 `ntdll!LdrpDoDebuggerBreak`에서 멈추고 프롬프트가 `1:002>`가 됩니다. `|`에 부모는 `create`, 자식은 `child`로 보입니다.
- `q`로 끝내면 attachdemo도 바로 종료되고, `qd`로 떼어 내면 계속 실행됩니다(Enter로 `jobs done: 8`). 비침습 attach 뒤 `qd`하면 플래그는 그대로라 Enter에 `jobs done: 4`가 나옵니다.
- Windows 11 메모장은 붙었다가 `qd`로 떼어 낸 뒤 멈춰 버렸습니다. 그래서 숙제 대상을 `ping`으로 바꿨습니다. 붙고 떼는 것만으로도 프로그램에 영향이 있을 수 있으니, 운영 중인 프로세스에는 신중하게 붙습니다.
- 숙제 답: `PING.EXE`의 `~0k`는 `NtDelayExecution` ← `KERNELBASE!SleepEx` ← `PING!wmain+0x114f`입니다. 다음 ping까지 `Sleep`으로 기다리는 중입니다. 붙어 있는 동안 출력이 멈추고, `qd` 뒤 다시 찍힙니다.
