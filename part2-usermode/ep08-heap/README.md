# 2부 8편 — 힙 손상 찾기

힙 버퍼를 넘어 쓰는 버그는 쓰는 순간에는 아무 일도 없다가, 한참 뒤 전혀 다른 곳(`free`)에서 프로그램을 죽입니다. 이번 편에서는 크래시 위치와 버그 위치가 다르다는 것을 먼저 보고, **페이지 힙(page heap)**을 켜서 잘못 쓰는 바로 그 줄에서 멈추게 합니다. `!heap -p -a`로 그 메모리를 누가 할당했는지도 찾습니다.

영상: [영상 링크]

## 예제 구조

`copy_message`는 32바이트를 할당하고 문자열을 그대로 복사합니다(20행). 두 번째 메시지는 65글자라서 버퍼를 34바이트 넘어 씁니다.

| 줄 | 하는 일 |
| --- | --- |
| 19–20행 | `malloc(32)` 뒤 `strcpy` (버그) |
| 42–44행 | `a`, `b`(긴 메시지), `c` 만들기 |
| 48–50행 | `free(a)`, `free(b)`, `free(c)` |

| 실행 방법 | 동작 |
| --- | --- |
| `heapdemo.exe` | 넘어 쓴 뒤 나중에 힙 함수 안에서 죽음 |
| `heapdemo.exe uaf` | 숙제용. 해제한 버퍼에 다시 씀 |

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)부터 보세요.

**x64 Native Tools Command Prompt for VS**에서:

```
cd /d C:\windbg\part2-usermode\ep08-heap
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part2\ep08\heapdemo.exe
C:\Lab\part2\ep08\heapdemo.pdb
```

## 페이지 힙 켜고 끄기

**관리자 권한** 명령 프롬프트에서 실행합니다.

```
pageheap_on.bat     페이지 힙 켜기
pageheap_off.bat    페이지 힙 끄기 (실습이 끝나면 꼭 끕니다)
```

두 스크립트는 레지스트리의 `Image File Execution Options\heapdemo.exe`에 값(`GlobalFlag`, `PageHeapFlags`)을 쓰고 지웁니다.

설정은 프로그램이 **시작할 때** 읽힙니다. 켜고 끈 뒤에는 프로그램을 새로 실행해야 합니다.

## 데모 명령

### 1. 페이지 힙 없이: 엉뚱한 곳에서 죽는다

`pageheap_off.bat`을 실행한 상태에서, WinDbg로 `C:\Lab\part2\ep08\heapdemo.exe`를 Launch합니다.

```
g
.lastevent
k
```

디버거로 시작하면 Windows가 디버그 힙 검사(`!gflag`의 `htc`, `hfc`, `hpc`)를 자동으로 켭니다. 그래서 `free(b)`가 블록 꼬리를 검사하다 `HEAP[heapdemo.exe]: Heap block at … modified at … past requested size of 20` 메시지를 내고 `ntdll!RtlpBreakPointHeap`의 int 3에서 멈춥니다. 버그가 있는 `copy_message`는 스택에 없습니다. 디버거 없이 명령 프롬프트에서 그냥 실행하면 이 검사가 꺼져 있어서, 망가진 채로 `done`까지 정상 출력되고 끝납니다.

### 2. 페이지 힙 켜기

관리자 명령 프롬프트에서 `pageheap_on.bat`을 실행하고, WinDbg에서 heapdemo를 다시 시작합니다(Ctrl+Shift+F5).

```
!gflag
```

`hpa - Place heap allocations at ends of pages`가 보이면 켜진 것입니다. `!gflag`는 켜진 플래그를 세 글자 약어로 보여 주는데, `hpa`(heap page allocations)가 페이지 힙입니다. 1단계에서 본 `htc`는 꼬리 검사(heap tail checking)입니다.

### 3. 잘못 쓰는 순간에 멈춘다

```
g
.lastevent
.exr -1
k
```

이번에는 `strcpy` 안(`heapdemo!__entry_from_strcat_in_strcpy`)에서 접근 위반(`c0000005`)으로 멈추고, 스택에 `copy_message`가 보입니다(소스 줄은 반환 주소의 줄이라 21행으로 표시). 페이지 힙은 할당한 블록 바로 뒤에 접근할 수 없는 페이지를 두기 때문에, 32바이트를 넘는 순간 멈춥니다.

### 4. 누가 할당했나

`.exr -1`의 `Attempt to write to address` 뒤에 나온 주소(쓰려던 주소)를 넣습니다.

```
!ext.heap -p -a 000001c354abc000
```

위 주소는 예시입니다. 실행할 때마다 다르니, 자신의 `.exr -1` 출력에서 주소 숫자만 복사해 붙이세요.

이 주소가 어느 힙 블록의 끝 바로 뒤인지(`!heap -p -a`로 치면 "exts.dll의 명령이 ext.dll로 옮겨졌다"는 안내만 나오므로 `!ext.`을 붙입니다), 그 블록을 할당한 스택(`copy_message` ← `main`)이 나옵니다.

### 5. 끄기

실습이 끝나면 관리자 명령 프롬프트에서 `pageheap_off.bat`을 실행합니다. 페이지 힙은 메모리를 많이 쓰고 느려서 평소에는 꺼 둡니다.

## 이번 편 명령

| 명령 | 뜻 |
| --- | --- |
| `pageheap_on.bat` / `pageheap_off.bat` | 페이지 힙 켜기 / 끄기 |
| `!gflag` | 지금 프로세스에 켜진 전역 플래그 보기 (약어: `hpa` = 페이지 힙, `htc` = 꼬리 검사) |
| `.lastevent` / `k` | 무엇 때문에 어디서 멈췄나 |
| `!ext.heap -p -a 주소` | 그 주소가 속한 힙 블록과 할당한 스택 (`!heap -p -a`는 "ext.dll로 옮겨졌다"는 안내만 나옴) |

## 숙제

페이지 힙을 켠 상태로 `heapdemo.exe uaf`를 실행하세요. 어디서 멈추는지 `k`로 확인하고, `!ext.heap -p -a`로 그 메모리가 **누가 할당했고 누가 해제했는지** 찾아보세요. 끝나면 `pageheap_off.bat`으로 끕니다.

## 리허설에서 확인한 것

Windows 11 x64, 2026-12-27 리허설 기준입니다. 주소는 실행마다 다릅니다.

- 페이지 힙 없이 디버거로 실행: `!gflag`는 `0x70`(htc, hfc, hpc). `free(b)`에서 `HEAP[heapdemo.exe]: Heap block at … modified at … past requested size of 20`, `ntdll!RtlpBreakPointHeap`에서 int 3. 스택은 `RtlpCheckBusyBlockTail` ← `RtlDebugFreeHeap` ← `RtlFreeHeap` ← `_free_base` ← `main`(50행 표시, 실제 호출은 49행).
- 페이지 힙: `!gflag`는 `0x02000000`(hpa). `heapdemo!__entry_from_strcat_in_strcpy+0x1f`에서 `c0000005`, 쓰려던 주소는 페이지 경계(`…6000`). 스택에 `copy_message+0x27`(21행 표시, 실제 호출은 20행), `main+0x7a`(43행).
- `!heap -p -a`는 "exts.dll의 명령이 ext.dll로 옮겨졌다"는 안내만 나와서 `!ext.heap -p -a`로 바꿨습니다.
- `!ext.heap -p -a 쓰려던주소`: `busy allocation`, UserAddr `…bfe0` + UserSize `0x20` = 쓰려던 주소 `…c000`(블록 끝 바로 다음). 할당 스택에 `copy_message`(19행 malloc) ← `main`(43행).
- 숙제 답(`uaf`): `run_uaf+0x3e`(29행) `mov byte ptr [rcx+rax],58h`에서 `c0000005`. `!ext.heap -p -a`는 `free-ed allocation`(해제된 블록)이라고 알려 주고 해제한 스택(`_free_base` ← `run_uaf` ← `main`)을 보여 줍니다.
- 디버거 없이 명령 프롬프트에서 실행: 아무 오류 없이 `done`까지 출력하고 끝남. 힙이 망가진 채로 지나감.
- `uaf`를 페이지 힙 없이 실행하면 해제한 메모리에 쓰고도 문제없이 종료됩니다.
