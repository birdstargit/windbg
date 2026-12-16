# 2부 2편 — 메모리와 데이터 보기

메모리를 바이트, 정수, 문자열, 포인터, 구조체로 읽는 명령을 익히고, 데이터 브레이크포인트(`ba`)로 "이 값을 누가 바꿨나"를 찾아냅니다.

영상: [영상 링크]

## 예제 구조

`memdemo.c`는 계좌 세 개를 연결 리스트로 이어 두고 출력합니다. 그다음 2번 계좌의 이름을 바꾸는데, 이름을 바꿨을 뿐인데 잔액이 이상해집니다.

```
ACCOUNT (0x28 바이트)
  +0x00 id        int
  +0x04 name      char[8]
  +0x0c balance   unsigned int
  +0x10 nick      wchar_t[6]
  +0x20 next      ACCOUNT *     → 다음 계좌 (마지막은 NULL)

g_head → g_accounts[0] → g_accounts[1] → g_accounts[2] → NULL
```

실행 결과:

```
account 1: kim      balance = 1000
account 2: lee      balance = 2000
account 3: park     balance = 3000
-- rename account 2 --
account 1: kim      balance = 1000
account 2: leejaehy balance = 28277
account 3: park     balance = 3000
```

2번 계좌의 잔액이 2000에서 28277로 바뀌었습니다. 왜 그런지가 이번 편의 미스터리입니다.

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep02-memory-data
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep02\memdemo.exe
C:\Lab\part2\ep02\memdemo.pdb
```

2부 1편과 마찬가지로 PDB를 exe 옆에 두므로 `.sympath+`가 필요 없습니다.

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part2\ep02\memdemo.exe`를 실행합니다.

### 1. 원하는 시점에 멈추기

```
bp memdemo!print_all
g
```

`init_accounts`가 끝나고 첫 번째 `print_all`에 들어온 시점입니다. 계좌 세 개가 모두 채워져 있습니다.

### 2. 바이트와 정수로 보기

```
db memdemo!g_accounts L30
dd memdemo!g_accounts L4
dq memdemo!g_accounts+0x20 L1
```

`db`의 `e8 03 00 00`과 `dd`의 `000003e8`은 같은 메모리입니다. x64는 리틀 엔디언이라 낮은 바이트가 앞에 놓입니다.

### 3. 구조체로 보기

```
dt memdemo!_ACCOUNT
dx memdemo!g_accounts
dx memdemo!g_accounts[0]
dx memdemo!g_head->next
```

`dt`는 레이아웃(오프셋과 타입)을, `dx`는 실제 값을 보여 줍니다. `dt memdemo!_ACCOUNT memdemo!g_accounts`처럼 심볼 이름을 두 번째 인자로 주면 필드 이름으로 읽혀 `Cannot find specified field members.`가 나옵니다. `typedef` 이름(`memdemo!ACCOUNT`)으로도 `dt`가 됩니다.

### 4. 문자열과 포인터

```
da memdemo!g_accounts+0x4
du memdemo!g_accounts+0x10
dps memdemo!g_head L1
? poi(memdemo!g_head)
dx memdemo!g_head->next->next->name
```

`da`는 1바이트 문자(char), `du`는 2바이트 문자(wchar_t)로 읽습니다. `poi(주소)`는 그 주소에 들어 있는 포인터 값입니다.

### 5. 계산과 메모리 고치기

```
? 0x3e8
.formats 0x6e75
ed memdemo!g_accounts+0xc 0n5000
dd memdemo!g_accounts L4
```

`ed`로 1번 계좌 잔액을 5000으로 바꾼 뒤 `g`를 치면 출력에도 5000이 나옵니다.

### 6. 누가 잔액을 바꿨나 (데이터 브레이크포인트)

```
bc *
(Ctrl+Shift+F5 = Restart 버튼으로 다시 시작)
bp memdemo!main
g
ba w4 memdemo!g_accounts+0x34
g
k
g
k
db memdemo!g_accounts+0x28 L20
bc 1
gu
db memdemo!g_accounts+0x28 L20
```

`.restart` 명령이 동작하지 않는 WinDbg가 있습니다. 처음부터 다시 실행할 때는 리본의 **Restart** 버튼(Ctrl+Shift+F5)이나 **File › Launch executable**을 쓰세요.

`g_accounts[1].balance`의 주소는 `g_accounts + 0x28(두 번째 계좌) + 0xc(balance)` = `+0x34`입니다.

- 첫 번째로 멈추는 곳: `memdemo!init_accounts+0x93`. 32행에서 잔액 2000을 넣는 정상적인 쓰기입니다. `ba`는 쓰기 직후에 멈추므로 `k`에는 33행으로 보입니다.
- 두 번째로 멈추는 곳: `memdemo!__entry_from_strcat_in_strcpy+0x55`. CRT의 `strcpy` 안입니다. `k`를 보면 `rename_account`가 불렀습니다(`k`는 돌아갈 줄을 보여주므로 41행이 아니라 42행으로 표시).

두 번째 멈춤 직후의 `db`는 `75 07 00 00`입니다. `strcpy`가 한 바이트씩 쓰는 중이라 아직 `u`만 덮였습니다. `bc 1`로 `ba`를 지우고 `gu`로 빠져나오면(지우지 않으면 다음 바이트를 쓸 때 또 멈춤) `leejaehyun`의 `un`과 끝의 `00`이 `balance` 자리를 덮은 것이 보입니다. `.formats 0x6e75`의 `Chars`에서 `nu`가 보이는 것도 같은 이유입니다(리틀 엔디언이라 `u`가 낮은 바이트).

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `db` / `dw` / `dd` / `dq` | 1 / 2 / 4 / 8바이트 단위로 메모리 보기 |
| `da` / `du` | ASCII / 유니코드(UTF-16) 문자열 |
| `dps` | 포인터 크기로 읽고 심볼 이름을 붙임 |
| `L개수` | 몇 개를 볼지 (`L30`, `L4`) |
| `dt 타입` | 구조체 레이아웃 (오프셋과 타입) |
| `dx 식` | C 식으로 값 보기 (`g_head->next`) |
| `? 식` / `.formats 값` | 계산 / 여러 형식으로 보기 |
| `poi(주소)` | 그 주소에 든 포인터 값 |
| `eb` / `ed` / `ea` | 바이트 / 4바이트 / 문자열 쓰기 |
| `ba w4 주소` | 그 주소의 4바이트에 쓰기가 일어나면 멈춤 (`r`=읽기·쓰기, `e`=실행) |

## 숙제

`ba r4`로 3번 계좌의 잔액을 **읽는** 곳을 찾아보세요. 어느 함수, 몇 행에서 멈추나요?
