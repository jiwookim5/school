# 시스템소프트웨어 학기프로젝트 최종보고서
## 인공지능 바이브코딩을 이용한 C프로그래밍언어와 리눅스 기반 SIC-머신 어셈블러 설계 및 개발

- 학부/학년: AI컴퓨터공학부 2학년 2학기
- 이름 / 학번: **김지우 / 202413087**
- 제출일: 2026-11-30

---

## 1. 프로젝트 개요

- 목표: SIC-머신 어셈블러의 설계결과인 데이터흐름다이어그램(DFD)상의 **PASS-1 / PASS-2 기능모듈**을 C언어로 구현하고 검증한다.
- 범위: **표준 SIC** 머신 (Format 3, 24비트 명령어, 인덱스 주소지정 `,X`).
- 방식: 2-pass(2패스) 어셈블러 — Pass 1에서 주소·심볼을 결정하고, Pass 2에서 기계어와 목적 프로그램을 생성한다.
- 입력: SIC 어셈블리 소스(`*.asm`) → 출력: 목적 프로그램(`*.obj`) + 어셈블리 리스트(`*.lst`).

## 2. 사용한 인공지능 바이브코딩 서비스 소개

- 서비스: **Claude Code** (Anthropic), 모델 **Claude Sonnet 5**.
- 사용 방식: 터미널 기반 AI 코딩 에이전트에게 강의자료(Chapter 8, SIC Assembler 명세)와 프로젝트 안내서를 PDF로 제공하고, DFD(Figure 8.11)의 기능모듈 구조를 그대로 C 소스 파일로 구현하도록 바이브코딩으로 지시하였다.
- AI가 (1) 명세 분석 → (2) 모듈별 파일 설계 → (3) C 구현 → (4) 컴파일·3개 샘플 실행 검증까지 수행하였고, 교재 COPY 예제의 목적코드와 1:1 일치함을 확인하였다.

## 3. 개발 및 실행 환경

- OS: Linux / macOS (POSIX 쉘)
- 컴파일러: `gcc` (C11), 경고 옵션 `-Wall`
- 빌드: `make` (Makefile 제공)
- 실행이력 기록: Linux `script` 명령어로 터미널 세션 전체를 로그 파일로 저장
  - 참고: https://www.geeksforgeeks.org/script-command-in-linux-with-examples/

## 4. 설계: DFD 모듈 ↔ 소스 파일/함수 매핑

Figure 8.11(a) Calling structure와 Figure 8.11(b) Parameters/Calling sequence 표에 나온
**함수 이름과 호출 관계를 그대로** C 함수로 구현하였다 (교재 표와 1:1 대응).

| DFD 모듈 (Figure 8.11) | 구현 함수 | 파일 | Called by → Calls |
|---|---|---|---|
| Assembler | `assembler_run()` | `assembler.c` | User → Pass_1(1회), Pass_2(1회) |
| **Pass_1** | `Pass_1()` | `pass1.c` | Assembler → P1_read_source, P1_assign_sym, P1_assign_loc, Access_int_file |
| └ P1_read_source | `P1_read_source()` | `pass1.c` | 소스 파일에서 한 줄 읽고 파싱(for each source line) |
| └ P1_assign_sym | `P1_assign_sym()` | `pass1.c` | 라벨 등록 → Access_symtab 호출(for each label) |
| └ P1_assign_loc | `P1_assign_loc()` | `pass1.c` | 다음 location counter 계산(for each noncomment line) |
| **Pass_2** | `Pass_2()` | `pass2.c` | Assembler → Access_int_file, P2_assemble_inst, P2_write_obj, P2_write_list |
| └ P2_assemble_inst | `P2_assemble_inst()` | `pass2.c` | object code 생성 → P2_search_optab, Access_symtab 호출 |
| └ P2_write_obj | `P2_write_obj()` | `pass2.c` | T 레코드 누적(for each noncomment line) |
| └ P2_write_list | `P2_write_list()` | `pass2.c` | 리스트 한 줄 출력(for each source line) |
| P2_search_optab | `p2_search_optab()` | `optab.c` | mnemonic → 기계어 opcode 검색 |
| Access_symtab | `access_symtab()` | `symtab.c` | request code(INSERT/SEARCH)로 심볼테이블 접근 |
| Access_int_file | `access_int_file()` | `intfile.c` | request code(OPEN/READ/WRITE/CLOSE)로 중간파일 접근 |

보조 모듈(그림의 Box는 아니지만 공통으로 쓰이는 데이터 처리):
- `statement.c/.h` — 소스 한 줄을 `label/opcode/operand`로 파싱하는 `Statement` 구조체와 관련 함수(`parse_statement`, `is_valid_label`, `directive_or_inst_size`).

## 5. 모듈별 구현 설명

#### 5.1 Access_int_file — 중간파일 접근 (`intfile.c`)
- Beck 교재의 설계 의도대로, Pass_1/Pass_2가 중간파일의 실제 포맷을 몰라도 되게 **request code**(OPEN_WRITE, OPEN_READ, WRITE, READ, CLOSE)로 추상화했다.
- 한 레코드 = `location counter \t 에러메시지(없으면 ".") \t 원본 소스라인`.

#### 5.2 Access_symtab — 심볼테이블 (`symtab.c`)
- 역시 request code(SYM_INSERT, SYM_SEARCH)로 단일 함수에서 두 동작을 수행.
- `SYM_INSERT`는 중복 라벨(`SYM_DUPLICATE`)과 500개 초과(`SYM_FULL`, 명세 6)를 검출.

#### 5.3 P2_search_optab — 연산자 표 (`optab.c`)
- 표준 SIC 25개 명령어(ADD, LDA, STL, JSUB ...)의 mnemonic → opcode 테이블. 찾으면 0, 없으면 -1 반환(교재 표의 Return code와 동일).

#### 5.4 Pass_1 (`pass1.c`)
- 첫 비주석 문장이 `START`인지 검사하고 시작 주소 설정.
- 매 줄마다 `P1_read_source` → (라벨 있으면) `P1_assign_sym` → `P1_assign_loc` → `Access_int_file(WRITE)` 순서로 호출 — 교재 Figure 8.11(b)의 Calls 열과 동일한 순서.
- 명세 8: 주소가 `FFFF`를 넘으면 에러.

#### 5.5 Pass_2 (`pass2.c`)
- 매 줄마다 `Access_int_file(READ)` → `P2_assemble_inst` → `P2_write_obj` → `P2_write_list` 순서로 호출.
- `P2_assemble_inst` 내부에서 명령어면 `P2_search_optab`으로 opcode를, 피연산자가 심볼이면 `Access_symtab(SEARCH)`로 주소를 얻어 `(opcode<<16)|(x<<15)|addr(15bit)` 형태의 object code를 만든다.
- `BYTE`의 `C'...'`(문자)·`X'...'`(16진) 상수 변환(명세 5).
- 목적 프로그램을 H(헤더)/T(텍스트)/E(엔드) 레코드로 생성(명세 7).
- 명세 9: 에러가 하나라도 있으면 목적 프로그램을 생성하지 않음.

## 6. 입출력 파일

| 확장자 | 내용 |
|---|---|
| `*.asm` | 입력: SIC 어셈블리 소스 |
| `*.int` | 중간파일(Access_int_file): LOCCTR+에러+원본 |
| `*.lst` | 출력: 어셈블리 리스트(주소/목적코드/원본/에러) |
| `*.obj` | 출력: 목적 프로그램(H/T/E 레코드) |

## 7. 실행 검증 (샘플 3개)

### 7.1 SAMPLE 1 — copy.asm (표준 SIC COPY, 정상)

- 결과: `program=COPY  start=1000  length=107A`
- 생성된 목적 프로그램(`copy.obj`)은 교재(Beck, System Software) COPY 예제의 정답 목적코드와 **완전히 일치**한다.

```
HCOPY  00100000107A
T0010001E1410334820390010362810303010154820613C100300102A0C103900102D
T00101E150C10364820610810334C0000454F46000003000000
T0020391E041030001030E0205D30203FD8205D2810303020575490392C205E38203F
T0020571C1010364C0000F1001000041030E02079302064509039DC20792C1036
T002073073820644C000005
E001000
```

### 7.2 SAMPLE 2 — sum.asm (산술 연산, 정상)

- 결과: `program=SUM  start=2000  length=0027`

```
HSUM   002000000027
T0020001E00201818201B0C201E0020181C201B0C20210820244C0000000005000003
E002000
```

### 7.3 SAMPLE 3 — errors.asm (명세 위반 시연)

- "Garbage In — Meaningful Error Message Out" 원칙(강의자료 8.2.3)에 따라 각 위반을 의미 있는 메시지로 보고하고, 명세 9에 따라 목적 프로그램을 생성하지 않는다.
- 검출된 에러(7건):

| 소스 | 에러 메시지 | 위반 명세 |
|---|---|---|
| `BADOPC XXX ALPHA` | illegal operation code 'XXX' | 명세 3 |
| `TOOLONGLABEL LDA ALPHA` | illegal label (1-6 chars, start alpha) | 명세 2 |
| `LDA UNDEF` | undefined symbol 'UNDEF' | 미정의 심볼 |
| `ALPHA BYTE X'A3B'` | illegal operand (홀수 hex 자리) | 명세 5 |
| `BETA BYTE X'01G9'` | illegal operand (잘못된 hex 문자) | 명세 5 |
| `LDA FFFF` | undefined symbol (선행 0 없는 hex) | 명세 4 |
| `FIRST STA ALPHA` | duplicate label 'FIRST' | 중복 라벨 |

## 8. 명세 준수 체크리스트 (강의자료 8.2.2)

| # | 명세 | 구현 |
|---|---|---|
| 1 | 라벨은 column 1 시작 | parse.c ✓ |
| 2 | 라벨 1~6자, 첫 글자 알파벳 | valid_label() ✓ |
| 3 | 연산필드 = SIC opcode 또는 지시어 | optab + is_directive ✓ |
| 4 | 피연산자 = 심볼 또는 선행 0 hex(0~0FFFF) | resolve() ✓ |
| 5 | BYTE X'hh..' 짝수·최대 32자리 | common.c byte_size() ✓ |
| 6 | 최대 500개 라벨 | MAX_SYM=500 ✓ |
| 7 | 리스트에 주소·목적코드·에러 표시 | pass2 리스트 ✓ |
| 8 | 주소 FFFF 초과 금지 | pass1 검사 ✓ |
| 9 | 에러 시 목적프로그램 미생성 | pass2 ✓ |

## 9. 빌드 및 실행 방법

```sh
make                       # 컴파일 -> 실행파일 sicasm 생성
./sicasm samples/copy.asm  # 단일 어셈블
make run                   # 샘플 3개 일괄 실행
make clean                 # 산출물 정리
```

실행이력 로그는 `script` 명령으로 기록한다(제출물에 포함).
