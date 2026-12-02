# 2편 — WinDbg 설치와 심볼 설정

WinDbg를 설치하고, Microsoft 심볼 서버와 로컬 캐시를 설정한 뒤, 메모장에 붙어 심볼이 제대로 로드되는지 확인합니다. 이 회차는 빌드할 예제가 없고, 아래 명령만 사용합니다.

영상: [영상 링크]

## 설치

```
winget install Microsoft.WinDbg
```

## 심볼 경로 설정

WinDbg 안에서:

```
.symfix C:\Symbols
.sympath
.reload
```

내가 빌드한 프로그램의 PDB 폴더 추가:

```
.sympath+ <PDB 폴더>
```

영구 설정 (시스템 환경 변수):

```
_NT_SYMBOL_PATH = srv*C:\Symbols*https://msdl.microsoft.com/download/symbols
```

## 확인과 문제 해결

메모장을 실행하고 **File › Attach to process**로 붙은 뒤:

| 명령 | 용도 |
| --- | --- |
| `.sympath` | 현재 심볼 경로 보기 |
| `lm` | 로드된 모듈과 심볼 상태 |
| `!sym noisy` / `!sym quiet` | 심볼 검색 과정 출력 켜기/끄기 |
| `.reload /f ntdll.dll` | 지정한 모듈의 심볼 즉시 로드 |
| `~0 k` | 메인 스레드 스택 |
| `x ntdll!*CreateFile*` | 심볼 검색 |

## 자주 막히는 곳

| 증상 | 원인 | 대처 |
| --- | --- | --- |
| 스택에 주소와 오프셋만 나옴 | 심볼 경로가 비었거나 잘못됨 | `.sympath` 확인 → `.symfix` → `.reload` |
| 내 프로그램 함수 이름만 안 보임 | PDB가 경로에 없거나 다시 빌드해 짝이 안 맞음 | `!sym noisy` 후 `.reload`, `.sympath+`로 추가 |
| 메모장에 붙었는데 기대한 스택이 아님 | Attach 시 디버거가 만든 스레드에서 멈춤 | `k` 대신 `~0 k` |
