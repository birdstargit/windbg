# 2부 7편 — 멀티스레드 문제: 데드락

두 스레드가 서로가 가진 잠금을 기다리며 영원히 멈추는 데드락(deadlock)을 디버거로 찾습니다. 2부 6편에서 배운 attach와 `~*k`로 멈춘 곳을 보고, `!locks`와 `!cs`로 어떤 잠금을 누가 가지고 있는지 확인해 순환을 찾아냅니다.

영상: [영상 링크]

## 예제 구조

`deadlockdemo.c`에는 잠금(크리티컬 섹션)이 두 개 있습니다.

| 스레드 | 먼저 잡는 잠금 | 0.2초 뒤 잡으려는 잠금 |
| --- | --- | --- |
| `transfer` | `g_account_lock` (21행) | `g_log_lock` (24행) |
| `audit` | `g_log_lock` (36행) | `g_account_lock` (39행) |

두 스레드가 반대 순서로 잠금을 잡기 때문에, 각자 첫 번째 잠금을 잡은 뒤 상대가 가진 잠금을 기다리며 멈춥니다.

```
deadlockdemo pid 6120
[transfer] got account lock
[audit] got log lock
```

이 뒤로 아무것도 나오지 않습니다.

| 실행 방법 | 동작 |
| --- | --- |
| `deadlockdemo.exe` | 데드락으로 멈춤 |
| `deadlockdemo.exe fixed` | 두 스레드가 같은 순서로 잠금을 잡아 끝까지 실행 (`all done`) |
| `deadlockdemo.exe wait` | 숙제용. 잠금 없이 멈추는 경우 |

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep07-deadlock
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep07\deadlockdemo.exe
C:\Lab\part2\ep07\deadlockdemo.pdb
```

## 데모 명령

### 1. 실행하고 붙기

명령 프롬프트에서 실행합니다. 두 줄이 나오고 멈추면 준비된 것입니다.

```
C:\Lab\part2\ep07\deadlockdemo.exe
```

WinDbg에서 **File › Attach to process**로 `deadlockdemo.exe`에 붙습니다(2부 6편).

### 2. 모든 스레드가 어디 있나

```
~*k
```

`transfer`와 `audit` 두 스레드가 모두 `ntdll!RtlEnterCriticalSection` 안에서 기다리고 있습니다. 메인 스레드는 `WaitForMultipleObjects`로 두 스레드가 끝나기를 기다립니다.

### 3. 잠금을 누가 가지고 있나

```
!locks
!cs -l
```

`!locks`와 `!cs -l`은 잡혀 있는 크리티컬 섹션과 그 주인(`OwningThread`)을 보여 줍니다. 주인은 스레드 ID(`Id:`의 점 뒤 숫자)로 나옵니다.

```
dx deadlockdemo!g_account_lock
dx deadlockdemo!g_log_lock
```

### 4. 주인 스레드로 가기

```
~
~~[스레드ID]s
k
```

`~~[ID]s`는 디버거의 스레드 번호 대신 Windows 스레드 ID로 스레드를 바꿉니다. 주인 스레드가 다시 무엇을 기다리는지 보면 순환이 드러납니다.

```
transfer: account 잠금을 가짐 → log 잠금을 기다림
audit   : log 잠금을 가짐     → account 잠금을 기다림
```

### 5. 고친 버전

`qd`로 떼어 낸 뒤(프로그램은 멈춘 채로 남으니 Ctrl+C로 끝냄), 같은 순서로 잠금을 잡는 버전을 실행합니다.

```
C:\Lab\part2\ep07\deadlockdemo.exe fixed
```

`all done: balance=900 log=1`이 나오면 끝까지 실행된 것입니다.

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `~*k` | 모든 스레드의 콜스택 |
| `!locks` | 잡혀 있는 크리티컬 섹션과 주인 |
| `!cs -l` | 잡혀 있는 크리티컬 섹션 목록 |
| `!cs 주소` | 크리티컬 섹션 하나의 상태 |
| `dx 변수` | 크리티컬 섹션 구조체 보기 (`OwningThread`, `LockCount`) |
| `~~[스레드ID]s` | Windows 스레드 ID로 스레드 바꾸기 |

## 숙제

`deadlockdemo.exe wait`로 실행하면 이번에도 멈춥니다. 붙어서 `!locks`가 아무것도 보여 주지 않는 것을 확인하고, `~*k`로 두 스레드가 각각 무엇을 기다리는지 찾아 왜 멈췄는지 설명해 보세요.
