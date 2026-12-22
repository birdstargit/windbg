# 2부 4편 — 조건부 브레이크포인트와 자동화

같은 함수가 1000번 불릴 때, 원하는 한 번에서만 멈추는 방법을 익힙니다. 조건부 브레이크포인트, 히트 카운트, 멈추지 않고 기록만 하는 브레이크포인트, 명령 스크립트 파일을 다룹니다.

영상: [영상 링크]

## 예제 구조

`conddemo.c`는 항목 1000개를 `process_item`으로 하나씩 처리해 합계를 냅니다. 그런데 두 항목의 가격이 음수로 망가져 있어 합계가 틀립니다.

```
ITEM (0xc 바이트)
  +0x0 id      int
  +0x4 qty     int
  +0x8 price   int
```

| 항목 | id | qty | price |
| --- | --- | --- | --- |
| `g_items[637]` | 638 | 3 | -5000 |
| `g_items[901]` | 902 | 2 | -120 |

실행 결과:

```
processed 1000 items, total = 1629379
```

망가진 항목이 없었다면 합계는 1645700입니다. `process_item`에 그냥 `bp`를 걸면 1000번 멈추므로, 문제의 항목만 골라 멈추는 방법이 필요합니다.

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep04-conditional-bp
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep04\conddemo.exe
C:\Lab\part2\ep04\conddemo.pdb
```

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part2\ep04\conddemo.exe`를 실행합니다. 처음부터 다시 할 때는 **Restart** 버튼(Ctrl+Shift+F5)을 씁니다.

### 1. 조건부 브레이크포인트

```
bp /w "((conddemo!ITEM *)@rcx)->price < 0" conddemo!process_item
g
dx ((conddemo!ITEM *)@rcx)[0]
g
dx ((conddemo!ITEM *)@rcx)[0]
```

`/w` 뒤의 조건식이 참일 때만 멈춥니다. id 638, 902에서 한 번씩 멈춥니다.

함수 입구에서는 매개변수 `it`가 아직 스택에 저장되기 전이므로, 조건에 `it->price`를 쓰면 엉뚱한 주소를 읽습니다(2부 1편의 함정). 이때 WinDbg는 `Error evaluating breakpoint condition …: Unable to read memory at Address 0x8`를 찍고 **그냥 멈춥니다**. 조건이 잘못되면 안 멈추는 게 아니라 아무 데서나 멈춥니다. 그래서 첫 번째 인자가 든 `rcx`를 씁니다.

### 2. 소스 줄에 걸기

```
bc *
bp /w "it->price < 0" `conddemo!conddemo.c:35`
g
dv
```

함수 안의 35행에 걸면 이미 `it`가 저장된 뒤라 조건에 매개변수 이름을 그대로 쓸 수 있습니다. 소스 줄은 백틱(`` ` ``)으로 감쌉니다.

### 3. 히트 카운트

```
bc *
bp conddemo!process_item 0n638
bl
g
dx ((conddemo!ITEM *)@rcx)->id
```

`bp 위치 횟수`는 그 위치를 지정한 횟수째 지날 때 멈춥니다. 앞의 637번은 그냥 지나갑니다. 638번째 호출이 id 638입니다. `bl`의 숫자 칸에서 남은 횟수를 볼 수 있습니다. 횟수는 `bp`를 건 시점부터 세므로, 프로그램 중간에 걸면 원하는 항목에서 멈추지 않습니다. 다시 시작한 직후에 거세요.

### 4. 멈추지 않고 기록하기

```
bc *
bp conddemo!process_item ".if (dwo(@rcx+8) & 0x80000000) { .printf \"BAD id=%d qty=%d price=%d\\n\", dwo(@rcx), dwo(@rcx+4), @@c++(((conddemo!ITEM *)@rcx)->price) }; gc"
g
```

가격의 부호 비트가 켜진(음수인) 항목만 한 줄씩 출력하고, 멈추지 않고 계속 갑니다. 프로그램이 끝날 때까지 두 줄이 찍힙니다.

```
BAD id=638 qty=3 price=-5000
BAD id=902 qty=2 price=-120
```

### 5. 명령 스크립트 파일

위의 4번을 `find_bad.txt`에 넣어 두었습니다. 다시 시작한 뒤:

```
$<C:\windbg\part2-usermode\ep04-conditional-bp\find_bad.txt
```

`$<`는 파일의 명령을 한 줄씩 실행합니다. 자주 쓰는 명령 묶음을 파일로 만들어 두면 매번 같은 준비를 반복하지 않아도 됩니다.

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `bp /w "조건" 위치` | 조건식(dx 문법)이 참일 때만 멈춤 |
| `` bp `모듈!파일.c:줄` `` | 소스 줄에 브레이크포인트 |
| `bp 위치 횟수` | 그 횟수째에 멈춤 (히트 카운트) |
| `bp 위치 "명령"` | 멈출 때마다 명령 실행 |
| `.if (식) { … } .else { … }` | 조건에 따라 다른 명령 실행 |
| `.printf "형식", 값…` | 형식을 지정해 출력 |
| `gc` | 조건부 브레이크포인트에서 멈추지 않고 계속 |
| `dwo(주소)` | 주소의 4바이트 값 (`poi`의 4바이트 판) |
| `$<파일` | 명령 스크립트 파일 실행 |

## 숙제

id 500인 항목을 처리하는 순간에 멈추세요. 히트 카운트와 조건식, 두 가지 방법으로 해 보세요.

### 숙제 답 확인 (2부 5편 리허설)

- 다시 시작한 직후 `bp conddemo!process_item 0n500` → id 500에서 멈춥니다.
- `bp /w` 조건과 명령을 함께 쓸 수 있습니다. `bp /w "((conddemo!ITEM *)@rcx)->price < 0" conddemo!process_item ".printf \"BAD id=%d\\n\", dwo(@rcx); gc"`는 멈추지 않고 `BAD id=638`, `BAD id=902`를 찍습니다.
