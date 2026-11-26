. SAMPLE 2 : SUM - 간단한 산술 연산 (덧셈/뺄셈)
SUM    START  2000
FIRST  LDA    ALPHA
       ADD    BETA
       STA    GAMMA
       LDA    ALPHA
       SUB    BETA
       STA    DELTA
       LDL    RETADR
       RSUB
ALPHA  WORD   5
BETA   WORD   3
GAMMA  RESW   1
DELTA  RESW   1
RETADR RESW   1
       END    FIRST
