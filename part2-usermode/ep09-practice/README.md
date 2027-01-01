# 2부 9·10편 — 유저 모드 종합 실습

2부에서 배운 방법을 모두 써서, 버그가 여러 개 섞인 프로그램 하나를 추적합니다. 9편(종합 실습 I)에서는 증상을 보고 어떤 방법으로 볼지 정한 뒤 앞의 세 증상을 추적하고, 10편(종합 실습 II)에서는 나머지 두 증상을 추적한 뒤 원인을 정리하고 고친 버전으로 확인합니다.

영상: [9편 링크] · [10편 링크]

## 예제: 주문 처리 프로그램 orderdemo

주문 200건을 처리해 금액을 합산하는 프로그램입니다. 인자로 주문 묶음(batch)을 고릅니다.

| 실행 | 동작 |
| --- | --- |
| `orderdemo.exe a` | 주문 200건 처리 후 합계 출력 |
| `orderdemo.exe b` | 주문 200건 처리 |
| `orderdemo.exe c` | 주문 200건 처리 후 보고서 저장 |

설정 파일 `C:\Lab\part2\ep09\orders.ini`에는 할인율 10%(`discount=10`)가 들어 있습니다. 올바른 합계(기대값, 출력의 `expected`)는 357300입니다.

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep09-practice
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep09\orderdemo.exe          버그가 있는 프로그램
C:\Lab\part2\ep09\orderdemo_fixed.exe    고친 프로그램 (10편 마지막에 사용)
C:\Lab\part2\ep09\orders.ini             설정 파일
```

`orderdemo_fixed.exe`는 같은 소스를 `/DORDERDEMO_FIXED`로 빌드한 것입니다. 소스에서 `#ifdef ORDERDEMO_FIXED` 부분이 고친 코드입니다. **풀기 전에는 소스의 `ORDERDEMO_FIXED` 부분을 보지 마세요.**

## 증상

| # | 증상 | 언제 |
| --- | --- | --- |
| 1 | `[config] not found, discount = 0%` — 설정 파일이 있는데 못 읽음 | 모든 묶음 |
| 2 | `total`이 `expected`(기대값 357300)와 다름 | 묶음 a |
| 3 | 프로그램이 죽음 | 묶음 b |
| 4 | 보고서를 저장하다 멈춤 | 묶음 c |
| 5 | 디버거로 실행하면 `free`에서 멈춤 (그냥 실행하면 멀쩡함) | 묶음 a |

## 9편: 종합 실습 I (증상 1~3)

어떤 증상에 어떤 방법을 쓸지 먼저 정합니다.

| 증상 | 먼저 볼 것 | 배운 편 |
| --- | --- | --- |
| 파일을 못 읽음 | API 입구 브레이크포인트, `!gle` | 2부 5편 |
| 1000건(이번엔 200건) 중 일부만 틀림 | 조건부 브레이크포인트 | 2부 4편 |
| 죽음 | `.lastevent`, `.exr -1`, `k` | 2부 3편 |
| 멈춤 | attach, `~*k`, `!locks` | 2부 6·7편 |
| 디버거에서만 `free`에서 멈춤 | 페이지 힙, `!ext.heap -p -a` | 2부 8편 |

## 10편: 종합 실습 II (증상 4~5, 원인 정리)

페이지 힙은 관리자 명령 프롬프트에서 켜고 끕니다(대상은 `orderdemo.exe`).

```
pageheap_on.bat     페이지 힙 켜기
pageheap_off.bat    페이지 힙 끄기 (끝나면 꼭 끕니다)
```

<details>
<summary>풀이 (10편을 본 뒤에 펼치세요)</summary>

| # | 원인 | 위치 | 고친 방법 |
| --- | --- | --- | --- |
| 1 | 파일 이름 오타 `order.ini` (실제는 `orders.ini`) | `load_config` | 경로 수정 |
| 2 | 주문 137의 수량이 -3, 검사 없이 합산 | `process_order` | 수량이 0 이하면 건너뜀 |
| 3 | 주문 151의 고객 9가 없음, `find_customer`가 NULL을 돌려주는데 검사 없이 사용 | `process_order` → `make_label` | NULL이면 건너뜀 |
| 4 | `save_thread`와 `log_thread`가 잠금 두 개를 반대 순서로 잡음 | `log_thread` | 같은 순서로 잡기 |
| 5 | 32바이트 라벨에 긴 고객 이름(주문 188, 고객 6)을 `sprintf` | `make_label` | 이름 길이에 맞게 할당 |

고친 버전 실행 결과: 묶음 a는 `total = 357300 (expected = 357300)`.

</details>
