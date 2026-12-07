# 1부 1편 — 디버거는 무엇을 보고 있나

같은 `add` 함수를 WinDbg에서 **심볼 없이 한 번, 심볼을 넣고 한 번** 보면서 기계어·어셈블리·심볼의 관계를 확인합니다.

영상: [영상 링크]

## 파일

| 파일 | 내용 |
| --- | --- |
| `symdemo.c` | 예제 소스. `add(3, 4)`를 호출하고 결과를 출력 |
| `build.bat` | 빌드 후 exe와 PDB를 데모용 위치로 나눠 배치 |

## 빌드

처음이라면 [저장소 첫 화면의 시작하기](../../README.md#시작하기)에서 준비물 설치와 저장소 받기를 먼저 하세요. 영상 1부 2편에서도 같은 순서로 따라 합니다.

**x64 Native Tools Command Prompt for VS**에서:

```
cd part1-basics\ep01-debugger-view
build.bat
```

실행 후 파일 위치:

```
C:\Lab\part1\ep01\symdemo.exe       ← exe 옆에는 PDB가 없음
C:\Lab\part1\ep01\pdb\symdemo.pdb   ← 데모 중간에 .sympath+로 추가
```

빌드 옵션:

- `/Od` — 최적화를 꺼서 `add`가 인라인되지 않게 합니다.
- `/Zi`, `/DEBUG` — PDB를 만듭니다.
- `/INCREMENTAL:NO` — 증분 링크의 점프 테이블 때문에 `add`가 `jmp` 한 줄로만 보이는 것을 막습니다.

## 데모 명령

WinDbg에서 **File › Launch executable**로 `C:\Lab\part1\ep01\symdemo.exe`를 실행한 뒤:

심볼 없이

```
lm m symdemo
u symdemo+0x1000
```

`lm`에는 `(no symbols)`로, `u`의 이름 자리에는 `symdemo+0x1000:`처럼 모듈+오프셋만 보입니다.

심볼을 넣고

```
.sympath+ C:\Lab\part1\ep01\pdb
.reload
u symdemo+0x1000
lm m symdemo
uf symdemo!add
x symdemo!*
```

같은 `u` 명령인데 이번에는 `symdemo!add [c:\windbg\...\symdemo.c @ 7]:`처럼 함수 이름과 소스 위치가 붙어 나옵니다. `.reload` 직후의 `lm`은 `(deferred)`일 수 있으므로, `u`로 심볼을 한 번 쓴 다음 `lm`을 치면 private PDB 심볼로 바뀐 것을 볼 수 있습니다.

지역 변수 보기 (private 심볼)

```
bp symdemo!add
g
dv
```

`dv` 결과에 `a = 0n3`, `b = 0n4`처럼 매개변수 이름과 값이 보입니다.

## 주의

- `symdemo+0x1000`의 오프셋은 강의 녹화 환경에서 확인한 값입니다. 컴파일러 버전에 따라 다를 수 있으니, 심볼을 넣은 상태에서 `? symdemo!add - symdemo`로 확인하세요.
- 심볼을 쓸 때 `*** WARNING: Unable to verify checksum for symdemo.exe`가 나오는 것은 정상입니다. 예제 빌드에 체크섬을 넣지 않아서 나오는 경고입니다.
- 다시 빌드하면 PDB의 GUID가 바뀝니다. 예전 PDB와 섞이지 않도록 항상 `build.bat`으로 다시 배치하세요.
- `build\` 폴더나 exe 옆에 `symdemo.pdb`가 남아 있으면 WinDbg가 바로 찾아내서 "심볼 없는 화면"이 나오지 않습니다.

## 데모를 처음부터 다시 하려면

`.sympath+`로 넣은 PDB 폴더는 한 항목만 빼는 명령이 없습니다. 아래처럼 표준 경로로 덮어쓰고, WinDbg를 닫았다가 `symdemo.exe`를 새로 여세요. 이미 로드된 심볼은 같은 세션에 남아 있기 때문입니다.

```
.symfix C:\Symbols
.reload
.sympath
```

WinDbg를 다시 열어도 `C:\Lab\part1\ep01\pdb`가 남아 있다면 **File › Settings › Debugging settings**의 Symbol path와 환경 변수 `_NT_SYMBOL_PATH`를 확인하세요.
