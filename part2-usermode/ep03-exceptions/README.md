# 2부 3편 — 프로그램이 죽을 때: 예외와 크래시

예외가 생기면 디버거가 언제 먼저 멈추는지(first chance), 프로그램이 처리하지 못하면 어떻게 되는지(second chance)를 보고, 크래시 위치와 원인을 찾는 명령을 익힙니다.

영상: [영상 링크]

## 예제 구조

`excdemo.c`에는 예외가 두 번 일어납니다.

| 위치 | 예외 | 코드 | 누가 처리하나 |
| --- | --- | --- | --- |
| `average` 22행 | 0으로 나누기 | `c0000094` | `safe_average`의 `__try`/`__except`가 처리 |
| `add_score` 48행 | NULL 포인터 읽기 | `c0000005` | 아무도 처리하지 않음 → 크래시 |

```
USER (0x18 바이트)
  +0x00 id      int
  +0x04 name    char[16]
  +0x14 score   int
```

`add_score("choi", 5)`에서 `find_user`가 NULL을 돌려주는데, `add_score`는 확인하지 않고 `u->score`를 읽습니다. NULL(0) + `score`의 오프셋(0x14) = 주소 `0x14`를 읽으려다 죽습니다.

디버거 없이 실행한 결과:

```
average(240, 3) = 80
  (divide by zero handled)
average(0, 0)   = -1
lee: score = 95
```

`done`은 찍히지 않습니다. `choi`에서 프로그램이 죽기 때문입니다.

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep03-exceptions
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep03\excdemo.exe
C:\Lab\part2\ep03\excdemo.pdb
```

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part2\ep03\excdemo.exe`를 실행합니다.

### 1. 처리되는 예외: first chance

```
g
```

`Integer divide-by-zero - code c0000094 (first chance)`에서 멈춥니다. 프로그램에 `__except`가 있어도 디버거가 **먼저** 알림을 받습니다.

```
k
g
```

`g`를 치면 예외를 프로그램에 넘깁니다. `__except`가 실행되어 `(divide by zero handled)`가 찍히고 계속 진행합니다.

### 2. 처리되지 않는 예외: 크래시

```
g
```

`Access violation - code c0000005 (first chance)`에서 멈춥니다.

```
r rax
.lastevent
.exr -1
k
dv
dx u
```

- `.exr -1`의 마지막 줄 `Attempt to read from address 0000000000000014`: 0x14는 `USER`의 `score` 오프셋입니다. NULL 포인터로 구조체 필드를 읽었다는 신호입니다.
- `k`로 `add_score` 48행 ← `main` 58행(돌아갈 줄은 59행)을 확인합니다.
- `dv`에서 `name = "choi"`, `u = 0x00000000`00000000`.

```
g
!analyze -v
```

다시 `g`를 치면 처리할 곳이 없어 `(!!! second chance !!!)`로 멈춥니다. `!analyze -v`가 예외 코드, 읽으려던 주소, 문제의 소스 줄(`FAULTING_SOURCE_CODE`), 분류(`INVALID_POINTER_READ`)를 정리해 줍니다.

second chance에서 `g`를 한 번 더 치면 프로그램이 끝나지 않고 같은 명령이 다시 실행되어 first chance부터 반복됩니다. 처음부터 다시 하려면 **Restart** 버튼(Ctrl+Shift+F5)을 쓰세요. `.restart` 명령은 열어 둔 로그 파일을 닫습니다.

### 3. 예외 설정 바꾸기

**Restart** 버튼(Ctrl+Shift+F5)으로 다시 시작한 뒤:

```
sx
sxd dz
g
```

`sxd dz`로 바꾸면 0으로 나누기는 명령 창에 `(first chance)` 한 줄만 찍히고 멈추지 않습니다. 접근 위반(`av`)은 기본 설정 그대로라 여전히 멈춥니다.

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `sx` | 예외별 설정 보기 |
| `sxe 코드` | first chance에서 멈춤 (`sxe dz`) |
| `sxd 코드` | first chance는 알리기만, second chance에서 멈춤 |
| `sxn 코드` / `sxi 코드` | 알리기만 / 무시 |
| `g` / `gn` | 예외를 프로그램에 넘기고 계속 (처리 안 함) |
| `gh` | 디버거가 처리한 것으로 하고 같은 자리에서 계속 (같은 예외가 다시 날 수 있음) |
| `.lastevent` | 방금 멈춘 이유 |
| `.exr -1` | 마지막 예외 레코드 (코드, 주소, 파라미터) |
| `!analyze -v` | 크래시 자동 분석 |

## 숙제

`choi`로 죽기 직전, 디버거에서 `find_user`의 반환값을 바꿔 프로그램이 `done`까지 실행되게 해 보세요.
(힌트: `bp excdemo!find_user`의 두 번째 멈춤이 `choi`입니다. 거기서 `gu`로 돌아온 뒤 반환값이 든 `rax`를 바꿔 보세요.)
