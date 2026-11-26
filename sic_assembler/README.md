# SIC Machine Assembler (C / Linux)

표준 SIC 머신용 2-pass 어셈블러. 시스템소프트웨어 학기프로젝트.

## 빌드 & 실행
```sh
make                        # sicasm 생성
./sicasm samples/copy.asm   # 어셈블 -> copy.int / copy.lst / copy.obj
make run                    # 샘플 3개 일괄 실행
make clean                  # 산출물 정리
```

## 파일 구조
- `src/` : C 소스 (Figure 8.11 의 함수 이름·호출구조를 그대로 구현)
  - `main.c` 진입점 → `assembler.c` Assembler
  - `pass1.c` Pass_1 (P1_read_source/P1_assign_sym/P1_assign_loc)
  - `pass2.c` Pass_2 (P2_assemble_inst/P2_write_obj/P2_write_list)
  - `optab.c` P2_search_optab, `symtab.c` Access_symtab, `intfile.c` Access_int_file
  - `statement.c` 소스 라인 파싱(label/opcode/operand)
  - `common.*`, `parse.*` : 이전 버전의 파일, 현재 Makefile 에 미포함(사용 안 함)
- `samples/` : 샘플 SIC 프로그램 3개 (copy, sum, errors)
- `REPORT.md` : 최종보고서

## 제출 전 체크 (학생이 직접)
1. `REPORT.md` 상단에 이름/학번 기입.
2. 아래처럼 `script`로 실행이력 로그 생성 (학번이 20240001이면):
   ```sh
   script 20240001.txt
   make clean && make run
   exit
   ```
   -> `20240001.txt` 로그 파일 생성됨.
3. 폴더 전체를 zip으로 압축하여 LMS에 제출.
