# 시스템소프트웨어 학기프로젝트 최종보고서
## 인공지능 바이브코딩을 이용한 C프로그래밍언어와 리눅스 기반 SIC-머신 어셈블러 설계 및 개발

- 학부/학년: AI컴퓨터공학부 2학년 2학기
- 이름 / 학번: 김지우 / 202413087
- 제출일: 2026-11-30

---

## 1. 프로젝트 개요

이번 프로젝트는 SIC(Simplified Instructional Computer)라는 교육용 가상 컴퓨터를 위한 어셈블러를 C언어로 직접 구현하는 과제다. 강의자료(Chapter 8)에서 설계한 데이터흐름다이어그램(DFD)의 PASS-1/PASS-2 기능모듈을 그대로 코드로 옮기고, 실제로 동작하는지 검증하는 것이 목표다.

범위는 표준 SIC(Format 3, 24비트 명령어)로 한정했다. SIC/XE까지 다루면 PC-relative/Base-relative 주소지정, Format 4 등을 추가로 구현해야 해서 과제 기간 안에 안정적으로 끝내기 어렵다고 판단했다.

구조는 교재에서 배운 대로 2-pass 방식이다. 어셈블리 코드에서 라벨은 나중에 정의돼도 먼저 참조될 수 있기 때문에(forward reference), 한 번에 끝내지 못하고 두 번 훑어야 한다. Pass 1에서는 소스를 한 줄씩 읽으면서 각 문장의 주소(location counter)를 정하고 라벨의 주소를 심볼테이블에 기록한다. Pass 2에서는 그 심볼테이블을 참고해 실제 기계어로 번역하고, 목적 프로그램과 리스트를 출력한다.

## 2. 사용한 AI 바이브코딩 서비스

이번 과제는 Claude Code(Anthropic사의 터미널 기반 AI 코딩 에이전트)를 이용해서 바이브코딩 방식으로 진행했다. 모델은 Claude Sonnet 5를 사용했다.

## 3. 개발 및 실행 환경

- 컴파일러: `gcc` (C11 표준, `-Wall` 경고 옵션)
- 빌드 도구: `make` (Makefile 제공)
- 환경: Linux / macOS POSIX 쉘
- 실행 이력은 Linux `script` 명령으로 터미널 세션 전체를 로그 파일로 남겼다 (참고: https://www.geeksforgeeks.org/script-command-in-linux-with-examples/)

![make 컴파일 성공 화면](screenshots/01_build.png)

## 4. 설계 — DFD 모듈을 소스 파일에 매핑

교재 Figure 8.11(a)의 calling structure와 Figure 8.11(b)의 parameter/calling sequence 표에 나온 함수 이름과 호출 순서를 가능한 한 그대로 C 함수명으로 옮겼다. 표에 적힌 이름과 실제 구현이 1:1로 대응하도록 한 것이 이번 설계에서 가장 신경 쓴 부분이다.

| DFD 모듈 | 구현 함수 | 파일 | 역할 |
|---|---|---|---|
| Assembler | `assembler_run()` | `assembler.c` | Pass_1을 한 번, Pass_2를 한 번 호출하는 최상위 진입점 |
| Pass_1 | `Pass_1()` | `pass1.c` | 소스를 한 줄씩 읽어 주소를 배정하고 심볼테이블을 만든다 |
| └ P1_read_source | `P1_read_source()` | `pass1.c` | 소스 파일에서 한 줄 읽어 파싱 |
| └ P1_assign_sym | `P1_assign_sym()` | `pass1.c` | 라벨을 심볼테이블에 등록 (Access_symtab 호출) |
| └ P1_assign_loc | `P1_assign_loc()` | `pass1.c` | 다음 location counter 계산 |
| Pass_2 | `Pass_2()` | `pass2.c` | 중간파일을 읽어 기계어로 변환하고 목적 프로그램/리스트를 출력 |
| └ P2_assemble_inst | `P2_assemble_inst()` | `pass2.c` | 한 문장을 object code로 변환 (P2_search_optab, Access_symtab 호출) |
| └ P2_write_obj | `P2_write_obj()` | `pass2.c` | T 레코드 누적 |
| └ P2_write_list | `P2_write_list()` | `pass2.c` | 어셈블리 리스트 한 줄 출력 |
| P2_search_optab | `p2_search_optab()` | `optab.c` | mnemonic으로 기계어 opcode 검색 |
| Access_symtab | `access_symtab()` | `symtab.c` | request code(INSERT/SEARCH)로 심볼테이블 접근 |
| Access_int_file | `access_int_file()` | `intfile.c` | request code(OPEN/READ/WRITE/CLOSE)로 중간파일 접근 |

그림에는 없지만 공통으로 필요한 보조 파일도 하나 있다. `statement.c/.h`는 소스 한 줄을 label/opcode/operand로 쪼개는 `Statement` 구조체와 파싱 함수를 담고 있다. Pass_1과 Pass_2가 둘 다 이 구조체를 주고받으며 작업한다.

## 5. 모듈별 구현 설명

**Access_int_file (`intfile.c`)** — Pass_1과 Pass_2가 중간파일의 실제 저장 형식을 몰라도 되게 request code(OPEN_WRITE, OPEN_READ, WRITE, READ, CLOSE)로 감쌌다. 한 레코드는 `location counter / 에러메시지(없으면 ".") / 원본 소스줄` 세 필드를 탭으로 구분해 저장한다.

**Access_symtab (`symtab.c`)** — 마찬가지로 request code(SYM_INSERT, SYM_SEARCH) 하나로 삽입과 조회를 모두 처리한다. 중복된 라벨을 등록하려 하면 `SYM_DUPLICATE`, 500개(명세 6)를 넘으면 `SYM_FULL`을 돌려준다.

**P2_search_optab (`optab.c`)** — 표준 SIC 명령어 25개(ADD, LDA, STL, JSUB 등)를 mnemonic과 기계어 opcode 쌍으로 저장해두고 선형 탐색한다. 찾으면 0, 못 찾으면 -1을 반환한다.

**Pass_1 (`pass1.c`)** — 맨 처음 비주석 문장이 `START`인지부터 확인하고 시작 주소를 잡는다. 그다음부터는 한 줄마다 `P1_read_source`로 읽고, 라벨이 있으면 `P1_assign_sym`으로 등록하고, `P1_assign_loc`으로 다음 주소를 계산한 뒤 `Access_int_file`로 중간파일에 기록하는 순서를 반복한다. 주소가 FFFF를 넘어가면 에러로 처리한다(명세 8).

**Pass_2 (`pass2.c`)** — 중간파일을 한 줄씩 읽어서(`Access_int_file` READ) `P2_assemble_inst`로 object code를 만들고, `P2_write_obj`로 T 레코드에 누적하고, `P2_write_list`로 리스트에 출력한다. `P2_assemble_inst` 안에서는 명령어면 `P2_search_optab`으로 opcode를 찾고, 피연산자가 심볼이면 `Access_symtab`으로 주소를 찾아 `(opcode << 16) | (인덱스비트 << 15) | 주소(15비트)` 형태로 조립한다. `BYTE`의 `C'...'`(문자 상수)와 `X'...'`(16진수 상수)도 각각 변환한다(명세 5). 에러가 하나라도 있으면 목적 프로그램은 만들지 않는다(명세 9).

## 6. 입출력 파일

| 확장자 | 내용 |
|---|---|
| `*.asm` | 입력 — SIC 어셈블리 소스 |
| `*.int` | 중간파일 — location counter, 에러 플래그, 원본 라인 |
| `*.lst` | 출력 — 어셈블리 리스트(주소/목적코드/원본/에러 메시지) |
| `*.obj` | 출력 — 목적 프로그램(H/T/E 레코드) |

## 7. 실행 검증

세 샘플을 각각 실행한 결과는 다음과 같다. 세 개를 한 번에 실행하면 터미널에 이렇게 뜬다.

![copy/sum/errors 세 샘플 개별 실행 결과](screenshots/02_run_all.png)

### 7.1 copy.asm — 표준 SIC COPY 프로그램 (정상)

`program=COPY  start=1000  length=107A` 로 어셈블됐다. 이 예제는 Beck의 System Software 교재에 나오는 COPY 예제와 같은 소스라서, 생성된 목적 프로그램을 교재 정답과 바이트 단위까지 비교해봤는데 완전히 일치했다.

![copy.lst 리스트 전체](screenshots/03_copy_lst.png)

![copy.obj 목적 프로그램](screenshots/04_copy_obj.png)

```
HCOPY  00100000107A
T0010001E1410334820390010362810303010154820613C100300102A0C103900102D
T00101E150C10364820610810334C0000454F46000003000000
T0020391E041030001030E0205D30203FD8205D2810303020575490392C205E38203F
T0020571C1010364C0000F1001000041030E02079302064509039DC20792C1036
T002073073820644C000005
E001000
```

### 7.2 sum.asm — 간단한 산술 연산 (정상)

`program=SUM  start=2000  length=0027` 로 정상 어셈블됐다.

```
HSUM   002000000027
T0020001E00201818201B0C201E0020181C201B0C20210820244C0000000005000003
E002000
```

### 7.3 errors.asm — 명세 위반 시연

강의자료 8.2.3에서 언급한 "Garbage In — Meaningful Error Message Out" 원칙을 보여주려고 일부러 틀린 소스를 하나 더 만들었다. 7개의 에러가 각각 의미 있는 메시지로 보고되고, 에러가 있으니 명세 9에 따라 목적 프로그램은 생성되지 않는다.

| 틀린 줄 | 나오는 에러 메시지 | 어떤 명세를 위반했는지 |
|---|---|---|
| `BADOPC XXX ALPHA` | illegal operation code 'XXX' | 명세 3 (존재하지 않는 명령어) |
| `TOOLONGLABEL LDA ALPHA` | illegal label (1-6 chars, start alpha) | 명세 2 (라벨 길이 초과) |
| `LDA UNDEF` | undefined symbol 'UNDEF' | 정의되지 않은 심볼 참조 |
| `ALPHA BYTE X'A3B'` | illegal operand (hex 자리수 홀수) | 명세 5 |
| `BETA BYTE X'01G9'` | illegal operand (hex가 아닌 문자 포함) | 명세 5 |
| `LDA FFFF` | undefined symbol (선행 0 없는 16진수) | 명세 4 |
| `FIRST STA ALPHA` | duplicate label 'FIRST' | 라벨 중복 정의 |

## 8. 명세 준수 여부

강의자료 8.2.2에 나온 명세들을 하나씩 어떻게 처리했는지 정리하면 다음과 같다.

| # | 명세 | 구현 위치 |
|---|---|---|
| 1 | 라벨은 column 1에서 시작 | `statement.c`의 `parse_statement()` |
| 2 | 라벨 1~6자, 첫 글자는 알파벳 | `statement.c`의 `is_valid_label()` |
| 3 | 연산필드는 SIC opcode 또는 지시어 | `optab.c` + `statement.c`의 `is_directive()` |
| 4 | 피연산자는 심볼 또는 선행 0 hex (0~0FFFF) | `pass2.c`의 `resolve_operand()` |
| 5 | BYTE의 X'hh..'는 짝수 자리, 최대 32자리 | `statement.c`의 `directive_or_inst_size()` |
| 6 | 라벨은 최대 500개 | `symtab.c` (`MAX_SYM = 500`) |
| 7 | 리스트에 주소/목적코드/에러를 표시 | `pass2.c`의 `P2_write_list()` |
| 8 | 주소가 FFFF를 넘으면 안 됨 | `pass1.c`의 Pass_1 검사 |
| 9 | 에러가 있으면 목적 프로그램 미생성 | `pass2.c`의 Pass_2 마지막 검사 |

## 9. 빌드 및 실행 방법

```sh
make                       # 컴파일 -> 실행파일 sicasm 생성
./sicasm samples/copy.asm  # 단일 어셈블
make run                   # 샘플 3개 일괄 실행
make clean                 # 산출물 정리
```

실행 이력은 `script` 명령으로 기록한 로그 파일을 제출물에 포함했다.

![make run 으로 샘플 3개 일괄 실행](screenshots/05_make_run.png)
