# 2부 1편 — 브레이크포인트와 스택

원하는 곳에서 프로그램을 멈추고(브레이크포인트), 한 줄씩 실행하고(스텝), 지금 어디까지 어떻게 왔는지(호출 스택) 읽는 기본 명령을 익힙니다.

영상: [영상 링크]

## 예제 구조

`stackdemo.c`는 주문 세 건의 금액을 계산합니다. 수량이 10개 이상이면 10% 할인합니다.

```
main
 └─ compute_total(&orders[i])        ← 세 번 호출
     └─ apply_discount(total, 10)    ← 수량 10개 이상인 2번 주문에서만 호출
worker 스레드                          ← 끝날 때까지 이벤트를 기다리며 멈춰 있음
```

실행 결과:

```
order 1: total = 1000
order 2: total = 3240
order 3: total = 5000
```

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd part2-usermode\ep01-breakpoints-stack
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep01\stackdemo.exe
C:\Lab\part2\ep01\stackdemo.pdb
```

이번에는 PDB를 exe 옆에 둡니다. WinDbg가 exe 폴더를 자동으로 찾아보므로 `.sympath+` 없이 심볼이 잡힙니다.

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part2\ep01\stackdemo.exe`를 엽니다.

### 1. 브레이크포인트

```
bp stackdemo!compute_total
bl
g
```

함수 입구에서는 아직 인자가 스택에 저장되기 전이라 `dv` 값이 틀릴 수 있습니다. `p`를 한 번 실행해 함수 머리(프롤로그)를 지난 뒤 봅니다. 소스와 PDB가 있으면 `p`는 소스 한 줄 단위로 움직이므로 한 번에 프롤로그를 지납니다.

```
p
p
dv
dx order
g
```

`g`를 칠 때마다 다음 주문에서 다시 멈춥니다.

### 2. 한 줄씩 실행

| 명령 | 뜻 |
| --- | --- |
| `p` | 한 단계 실행. 함수 호출은 건너뜀 (step over) |
| `t` | 한 단계 실행. 함수 안으로 들어감 (step into) |
| `gu` | 지금 함수가 끝날 때까지 실행하고 호출한 곳으로 돌아감 (step out) |
| `l-t` / `l+t` | 어셈블리 한 명령 / 소스 한 줄 단위로 스텝 (소스가 있으면 기본은 소스 단위) |

### 3. 스택 읽기

```
bc *
bp stackdemo!apply_discount
g
r rcx, rdx
kn
.frame 1
dv
.frame 2
dv
.frame 0
gu
r rax
```

- 함수 입구에서 첫 번째 인자는 `rcx`, 두 번째 인자는 `rdx`에 들어 있습니다(x64 호출 규약). 2번 주문이라면 `rcx = 0xe10`(3600), `rdx = 0xa`(10)입니다.
- `gu`로 함수를 끝내면 반환값이 `rax`에 들어 있습니다. `rax = 0xca8`(3240).

### 4. 스레드

```
~
~*k
~1s
k
~0s
```

`~`에는 보통 main과 worker 두 스레드가 보입니다. 환경에 따라 Windows가 만든 작업 스레드(`ntdll!TppWorkerThread`)가 더 보일 수도 있습니다.

### 5. 브레이크포인트 정리

```
bl
bd 0
be 0
bc *
```

## 주의

- 주소와 스레드 번호는 실행할 때마다 달라질 수 있습니다.
- x64에서는 `kb`가 보여주는 "Args to Child" 값이 실제 인자가 아닐 수 있습니다. 인자는 함수 입구의 `rcx`, `rdx`, `r8`, `r9`로 확인하세요.
