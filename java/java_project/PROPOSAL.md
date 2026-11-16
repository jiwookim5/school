# Java 게임 학습 앱 - 팀 프로젝트 제안서

**제출일**: 2026년 10월 27일  
**팀장**: 김지우  
**이메일**: kimjiwoo8684@gmail.com

---

## 1. 팀 정보

### 팀 구성 (6명)

| # | 이름 | 역할 | 담당 업무 | 연락처 |
|---|------|------|---------|--------|
| 1 | 김지우 | 백엔드 팀장 | 백엔드 설계, 데이터 관리, 통합 관리 | kimjiwoo8684@gmail.com |
| 2 | 이민재 | 백엔드 개발자 | 게임 로직, API 구현 | minzae@email.com |
| 3 | 박진석 | 프론트엔드 개발자 1 | 게임 UI 화면 구현 | jinseok@email.com |
| 4 | 이가영 | 프론트엔드 개발자 2 | 로그인/마이페이지 UI | gayoung@email.com |
| 5 | 최재훈 | 기획/데이터 담당 | 문제 데이터 수집, QA | jaehun@email.com |
| 6 | 정다영 | 보조 (백엔드/프론트) | 전체 지원 | dayoung@email.com |

### 팀 운영 체계

```
김지우 (팀장)
    │
    ├─ 이민재 (백엔드)
    │   └─ 게임 로직, API
    │
    ├─ 박진석 (프론트 1)
    │   └─ 게임 화면
    │
    ├─ 이가영 (프론트 2)
    │   └─ 사용자 페이지
    │
    ├─ 최재훈 (기획/QA)
    │   └─ 데이터, 테스트
    │
    └─ 정다영 (보조)
        └─ 전체 지원
```

---

## 2. 주제

### 프로젝트명
**Java 게임 학습 앱**  
*"게임을 통해 쉽고 재미있게 Java를 배운다"*

### 프로젝트 목표

#### 기본 목표
Java 개념을 게임을 통해 입문자들이 자연스럽게 학습할 수 있는 애플리케이션 개발

#### 구체적 목표
- ✅ 3가지 게임 타입 구현 (미로찾기, 떨어지는 것, 블록블라스트)
- ✅ 사용자 인증 및 점수 관리 시스템 구축
- ✅ 난이도별 Java 문제 제공 (기초/중급/고급)
- ✅ 게임 기록 저장 및 랭킹 시스템 구현

### 프로젝트 개요

#### 주요 특징
- **Duolingo 스타일**: 게임 중심의 학습 방식 (챕터/스테이지 구조)
- **단계별 진행**: 기본적인 개념부터 고급까지 체계적으로 학습
- **게임별 전문성**: 각 팀원이 개별 게임을 깊이 있게 개발
- **클리어 시스템**: 각 게임을 모두 클리어하면 다음 주제로 진행
- **기록 관리**: 사용자의 진행도, 점수, 별 개수 추적

#### 타겟 사용자
- **주 대상**: 고등학생, 대학생 (Java 입문자)
- **학습 목적**: Java 기본 문법 및 개념 이해
- **사용 방식**: 재미있는 게임으로 자연스러운 학습 (Duolingo처럼)

### 게임 구조 및 설명

#### 전체 구조: 챕터별 스테이지 시스템

```
┌─────────────────────────────────┐
│  Java 학습 게임 (Duolingo 스타일) │
├─────────────────────────────────┤
│                                 │
│  【Chapter 1】변수와 자료형        │
│  ├─ Stage 1: Game Type 1        │
│  ├─ Stage 2: Game Type 1        │
│  ├─ Stage 3: Game Type 1        │
│  └─ Stage 4: Game Type 1        │
│  ✅ 모두 클리어 → Chapter 2로    │
│                                 │
│  【Chapter 2】연산자와 조건문      │
│  ├─ Stage 1: Game Type 2        │
│  ├─ Stage 2: Game Type 2        │
│  ├─ Stage 3: Game Type 2        │
│  └─ Stage 4: Game Type 2        │
│  ✅ 모두 클리어 → Chapter 3로    │
│                                 │
│  【Chapter 3】배열과 반복문       │
│  ├─ Stage 1: Game Type 3        │
│  ├─ Stage 2: Game Type 3        │
│  ├─ Stage 3: Game Type 3        │
│  └─ Stage 4: Game Type 3        │
│  ✅ 모두 클리어 → 완료!          │
│                                 │
└─────────────────────────────────┘
```

#### Game Type 1: 미로찾기 게임
```
담당자: 이민재
난이도: 기초 (Basic)
학습 개념: 변수, 자료형, 기본 연산
게임 방식: 미로를 통과하면서 Java 문제를 해결
진행 방식:
  1. Chapter 1 Stage 1~4에서 순차적으로 진행
  2. 각 Stage는 독립적인 미로 게임
  3. 4개 Stage 모두 클리어하면 다음 Chapter로
  4. 클리어 시 별 획득 (최대 3개)
```

#### Game Type 2: 떨어지는 것 받기 게임
```
담당자: 박진석
난이도: 중급 (Intermediate)
학습 개념: 연산자, 조건문, 반복문
게임 방식: 화면에서 떨어지는 정답/오답을 받아서 점수 획득
진행 방식:
  1. Chapter 2 Stage 1~4에서 순차적으로 진행
  2. 각 Stage는 난이도가 점진적으로 증가
  3. 4개 Stage 모두 클리어하면 다음 Chapter로
  4. 클리어 시 별 획득 (최대 3개)
```

#### Game Type 3: 블록블라스트 게임
```
담당자: 이가영
난이도: 고급 (Advanced)
학습 개념: 배열, 클래스, 메서드
게임 방식: 블록을 맞춰서 Java 개념을 학습하고 문제 해결
진행 방식:
  1. Chapter 3 Stage 1~4에서 순차적으로 진행
  2. 각 Stage는 블록 난이도가 점진적으로 증가
  3. 4개 Stage 모두 클리어하면 완료!
  4. 클리어 시 별 획득 (최대 3개)
```

#### 공통 진행 규칙
```
✅ 게임 클리어 조건:
   - 정해진 점수 이상 획득
   - 또는 정해진 문제 수 정답

✅ 다음 Stage 진행 조건:
   - 현재 Chapter의 모든 Stage 클리어
   - Stage별로 완전히 클리어해야 다음 Stage 진행

✅ 보상 시스템:
   - 각 Stage 클리어 시 별(⭐) 1~3개 획득
   - 점수 누적
   - 사용자 레벨 상승
```

---

## 3. 데이터 구성

### 3.1 데이터 모델

#### User (사용자 정보)
```
필드:
- userId: int (고유 ID)
- username: String (사용자명)
- email: String (이메일)
- password: String (비밀번호)
- totalScore: int (누적 점수)
- level: int (현재 레벨)
- streak: int (연승 횟수)
- joinDate: String (가입일)
- lastPlayDate: String (마지막 플레이 날짜)
```

#### Question (문제 데이터)
```
필드:
- id: int (문제 ID)
- content: String (문제 내용)
- difficulty: String (난이도: basic/intermediate/advanced)
- correctAnswer: String (정답)
- options: String[] (선택지, 게임 타입별로 다름)
- explanation: String (풀이 설명)
- gameType: int (게임 타입: 1/2/3)
- category: String (Java 개념 분류)
```

#### Game (게임 진행 데이터)
```
필드:
- gameId: int (게임 ID, 자동 생성)
- userId: int (플레이어 ID)
- gameType: int (게임 타입: 1/2/3)
- chapterId: int (챕터 번호: 1/2/3)
- stageId: int (스테이지 번호: 1/2/3/4)
- questions: Question[] (이번 스테이지의 문제들)
- currentScore: int (현재 점수)
- starsEarned: int (획득한 별 개수: 0~3)
- startTime: String (게임 시작 시간)
- status: String (게임 상태: playing/finished)
```

#### Score (게임 결과 기록)
```
필드:
- scoreId: int (기록 ID)
- userId: int (사용자 ID)
- gameId: int (게임 ID)
- gameType: int (게임 타입: 1/2/3)
- chapterId: int (챕터 번호)
- stageId: int (스테이지 번호)
- finalScore: int (최종 점수)
- starsEarned: int (획득한 별 개수: 0~3)
- correctCount: int (정답 개수)
- totalQuestions: int (총 문제 개수)
- playDate: String (플레이 날짜)
- timeSpent: int (소요 시간, 초 단위)
- cleared: boolean (클리어 여부)
```

### 3.2 데이터 저장 형식

#### users.txt (사용자 정보)
```
username,email,password,totalScore,level,streak,joinDate,lastPlayDate
kim,kim@email.com,pass123,500,3,5,2026-10-01,2026-10-27
lee,lee@email.com,pass456,300,2,3,2026-10-05,2026-10-26
park,park@email.com,pass789,100,1,0,2026-10-20,2026-10-25
```

#### questions.txt (문제 데이터)
```
id,content,difficulty,answer,options,explanation,gameType,category
1,변수를 선언하는 Java 코드는?,basic,int x = 10;,"int x = 10;|String x = 10;|x = 10;|int 10;",int 키워드로 정수형 변수를 선언합니다,1,variable
2,for문의 올바른 형식은?,basic,for(int i=0;i<5;i++),"for(int i=0;i<5;i++)|for(int i=0 i<5 i++)|for int i 0 5|for(i=0;i<5)",반복문을 사용하여 여러 번 실행합니다,2,loop
3,배열을 선언하는 방법은?,intermediate,int[] arr = new int[5];,"int[] arr = new int[5];|int arr[] new int[5];|int[] arr;|array int[5]",대괄호[]로 배열을 표시합니다,2,array
```

#### game_history.txt (게임 기록)
```
scoreId,userId,gameId,gameType,chapterId,stageId,finalScore,starsEarned,correctCount,totalQuestions,playDate,timeSpent,cleared
1,1,1001,1,1,1,80,3,8,10,2026-10-27,300,true
2,1,1002,1,1,2,75,2,7,10,2026-10-27,350,true
3,1,1003,2,2,1,65,1,6,10,2026-10-27,450,true
4,2,1004,1,1,1,70,2,7,10,2026-10-26,320,true
```

### 3.3 데이터 흐름도 (Duolingo 스타일 Chapter/Stage 구조)

```
【사용자 로그인】
Main → UserManager.login() → users.txt 읽기 → User 객체

【Chapter/Stage 선택】
User → Chapter 목록 표시 (1/2/3)
     → 각 Chapter의 Stage 표시 (1/2/3/4)
     → Stage 클리어 여부 표시 (⭐ 개수)

【게임 시작】(예: Chapter 1, Stage 1)
GameManager.startGame(userId, chapterId=1, stageId=1)
           → questions.txt에서 Chapter 1용 문제 로드
           → Game Type 1의 문제 선택
           → Game 객체 생성 (chapterId, stageId 포함)

【게임 진행】
Game → 현재 Stage의 문제 출력
    → 사용자 답변 입력
    → Question.checkAnswer() → 정답 판정
    → 점수 누적, 별 계산
    → 여러 문제 반복

【Stage 클리어 판정】
Game 종료 시:
- 설정된 점수 이상? → 클리어 ✅
- 획득한 별 계산 (1~3개)
- 다음 Stage 자동 해제

【다음 Stage로】
현재 Chapter의 모든 Stage 클리어?
- 아니오: 현재 Chapter 내 다음 Stage로
- 예: 다음 Chapter 해제 + Chapter 2로 진행

【게임 결과 저장】
Score 객체 생성:
- gameType: 1/2/3
- chapterId: 1/2/3
- stageId: 1/2/3/4
- starsEarned: 1~3
- cleared: true/false

game_history.txt에 저장
User.totalScore 업데이트
users.txt에 저장
```

### 3.4 데이터 용량 계획

| 항목 | 개수 | 크기 |
|------|------|------|
| 사용자 | 최대 100명 | ~50KB |
| 문제 (Chapter별) | 120개 (40+40+40) | ~120KB |
| - Chapter 1 | 40개 (Game Type 1) | ~40KB |
| - Chapter 2 | 40개 (Game Type 2) | ~40KB |
| - Chapter 3 | 40개 (Game Type 3) | ~40KB |
| 게임 기록 | 최대 1200건 (120명×10회) | ~150KB |
| **총합** | - | **~320KB** |

### 3.5 문제 배분 계획

| Chapter | 주제 | Game Type | Stage 1 | Stage 2 | Stage 3 | Stage 4 | 총 개수 |
|---------|------|-----------|---------|---------|---------|---------|---------|
| 1 | 변수와 자료형 | Type 1 | 10문제 | 10문제 | 10문제 | 10문제 | 40개 |
| 2 | 연산자와 조건문 | Type 2 | 10문제 | 10문제 | 10문제 | 10문제 | 40개 |
| 3 | 배열과 반복문 | Type 3 | 10문제 | 10문제 | 10문제 | 10문제 | 40개 |
| **합계** | - | - | 30 | 30 | 30 | 30 | **120개** |

---

## 4. 팀 운영 방식

### 4.1 개발 일정

#### 주차별 목표

##### 1주차: 설계 및 기초 구현 (2026.10.28 ~ 11.03)
```
월: 팀 회의 (설계 검토 및 최종 확정)
    - Chapter/Stage 구조 최종 확정
    - 각 게임의 구체적 진행 방식 정의
    
화~수: 백엔드 기초 인프라 구축 (이민재)
       - User, Question(추상), Game, Score 클래스
       - GameManager, UserManager 기초 구현
       - Chapter/Stage 데이터 구조
       - 파일 I/O 기본 구현
       
목~금: 각 게임별 기초 작업
       【이민재 - Game Type 1 (미로)】
       - GameQuestion1 클래스 설계
       - Chapter 1 Stage 1 기초 로직
       
       【박진석 - Game Type 2 (떨어지는것)】
       - GameQuestion2 클래스 설계
       - UI 기초 레이아웃
       
       【이가영 - Game Type 3 (블록)】
       - GameQuestion3 클래스 설계
       - 로그인/마이페이지 UI 설계
```

##### 2주차: 게임 로직 및 Chapter 1/2 구현 (2026.11.04 ~ 11.10)
```
월~수: 백엔드 핵심 로직 구현 (이민재 중심)
       - GameManager 완성 (Chapter/Stage 관리)
       - 점수/별 계산 알고리즘
       - 파일 I/O 완성
       
목~금: 각 게임별 본격 구현
       【이민재 - Chapter 1 (4개 Stage)】
       - Game Type 1 로직 완성
       - 미로 게임 메커니즘
       - Stage 1~4 구현
       
       【박진석 - Chapter 2 (4개 Stage)】
       - Game Type 2 로직 완성
       - 떨어지는것 게임 메커니즘
       - Stage 1~4 UI 구현
       
       【이가영 - Chapter 3 설계 + UI】
       - Game Type 3 기초 구현
       - 로그인/마이페이지 UI 완성
       - Chapter/Stage 선택 화면 구현
```

##### 3주차: Chapter 3 완성 및 통합 테스트 (2026.11.11 ~ 11.17)
```
월~수: Chapter 3 완성 + 프론트-백엔드 연결
       【이가영 - Chapter 3 (4개 Stage)】
       - Game Type 3 로직 완성
       - 블록 게임 메커니즘
       - Stage 1~4 UI 구현
       
       【전체】프론트-백엔드 통합
       - Chapter/Stage 진행 데이터 송수신
       - 점수 저장/로드 테스트
       - Postman으로 API 검증
       
목~금: 버그 수정 및 최적화
       - 게임별 버그 수정
       - 성능 최적화
       - Chapter/Stage 전환 안정화
       - UI/UX 개선
```

##### 4주차: 최종 검수 및 발표 (2026.11.18 ~ 11.24)
```
월~화: 최종 테스트 (최재훈 중심)
       - Chapter 1/2/3 전체 흐름 테스트
       - Chapter 진행 시스템 검증
       - 점수/별 계산 정확성 확인
       - 모든 Stage 클리어 가능성 확인
       
수: 최종 버그 수정
       - 발견된 문제 즉시 수정
       - 안정성 검증
       
목: 문서 정리 및 발표 자료 준비
       - 설계서 최종 정리
       - 개발 과정 문서화
       - 발표 자료 준비
       
금: 최종 발표
       - 프로젝트 완성도 시연
       - Chapter 별 진행 흐름 설명
       - 게임 플레이 데모
```

### 4.2 역할 분담 및 책임

#### 김지우 (백엔드 팀장) - 40%
```
책임:
- 전체 백엔드 아키텍처 설계
- User, GameManager 클래스 구현
- API 스펙 정의 및 검증
- 팀 일정 관리
- 최종 품질 검수

주요 산출물:
- 설계 문서 (API_SPEC, CLASS_DIAGRAM)
- UserManager, GameManager 코드
- 데이터 파일 형식 정의
```

#### 이민재 (백엔드 + Game Type 1 담당) - 35%
```
책임:
- 전체 백엔드 기초 인프라 구축 (User, GameManager, Score)
- Question 추상 클래스 및 인터페이스 설계
- Game Type 1 (미로찾기) 게임 로직 전담 구현
- 점수/별 계산 알고리즘 구현
- 파일 I/O 및 데이터 관리

주요 산출물:
- User, Game, Score, GameManager 클래스
- GameQuestion1 클래스 (미로찾기 게임)
- Chapter 1: 변수와 자료형 (4개 Stage 구현)
- 게임 로직 및 점수 계산 로직
```

#### 박진석 (프론트엔드 + Game Type 2 담당) - 30%
```
책임:
- Game Type 2 (떨어지는 것 받기) 게임 로직 구현
- Chapter 2: 연산자와 조건문 (4개 Stage 구현)
- Game Type 2 UI 화면 설계 및 구현
- 게임 진행 상호작용 구현
- 점수 표시 및 피드백 UI

주요 산출물:
- GameQuestion2 클래스 (떨어지는 것 받기 게임)
- Chapter 2 게임 로직
- Game Type 2 UI 화면 (4개 Stage)
- 게임 상호작용 로직
```

#### 이가영 (프론트엔드 + Game Type 3 담당) - 30%
```
책임:
- Game Type 3 (블록블라스트) 게임 로직 구현
- Chapter 3: 배열과 반복문 (4개 Stage 구현)
- Game Type 3 UI 화면 설계 및 구현
- 로그인/회원가입/마이페이지 UI
- 전체 네비게이션 및 Chapter/Stage 관리 UI

주요 산출물:
- GameQuestion3 클래스 (블록블라스트 게임)
- Chapter 3 게임 로직
- Game Type 3 UI 화면 (4개 Stage)
- 로그인/마이페이지 UI
- Chapter/Stage 선택 화면
```

#### 최재훈 (기획/데이터 담당) - 15%
```
책임:
- Java 문제 데이터 수집 및 검증
- Chapter별 문제 설계 및 배분:
  * Chapter 1 (변수/자료형): Game Type 1용 40개 문제
  * Chapter 2 (연산자/조건문): Game Type 2용 40개 문제
  * Chapter 3 (배열/반복문): Game Type 3용 40개 문제
- 난이도별 문제 검증 (Stage 1~4로 난이도 조정)
- QA 및 버그 리포팅
- 사용성 테스트

주요 산출물:
- questions.txt 파일 (총 120개 문제)
- Chapter별 문제 목록
- 테스트 케이스
- 버그 리포트
```

#### 정다영 (보조) - 10%
```
책임:
- 전체 팀 지원
- Chapter/Stage 진행 상황 추적
- 문서 정리 및 통합
- 버그 수정 보조
- 통합 테스트 지원
- 최종 발표 자료 정리

주요 산출물:
- 프로젝트 문서 (설계서, 회의록)
- 개발 진행 상황 추적
- 테스트 기록
- 최종 발표 자료
```

### 4.3 의사결정 방식

#### 회의 일정
```
월요일 10:00 ~ 11:00    팀 회의 (주요 결정)
수요일 14:00 ~ 14:30    진행도 체크인
금요일 16:00 ~ 17:00    주간 검토 및 계획
```

#### 의사결정 원칙
```
1. 팀장 중심 결정
2. 각 파트별 리더 의견 수렴
3. 빠른 의사결정 (회의 1시간 이내)
4. 결정사항은 문서로 기록
```

#### 문제 해결 절차
```
발생 → 당사자 협의 (24시간)
    → 팀장에 보고 (48시간 이내)
    → 팀 회의에서 논의
    → 결정 및 해결
```

### 4.4 개발 규칙

#### 코드 작성 규칙
```
1. 패키지 구조
   src/
   ├── model/ (User, Question, Game, Score)
   ├── manager/ (UserManager, GameManager)
   ├── ui/ (프론트엔드)
   └── Main.java

2. 네이밍 컨벤션
   - 클래스명: PascalCase (User, GameManager)
   - 메서드명: camelCase (getUserName(), updateScore())
   - 상수: UPPER_SNAKE_CASE (MAX_LEVEL, INITIAL_SCORE)

3. 파일 위치
   - 데이터 파일: data/ 폴더
   - users.txt, questions.txt, game_history.txt
```

#### 협업 규칙
```
1. 커밋 메시지
   [기능] 설명
   예: [backend] User 클래스 구현 완료

2. 브랜치 전략
   main (최종 배포)
   ├── develop (개발)
   │   ├── feature/user-management
   │   ├── feature/game-logic
   │   └── feature/frontend-ui

3. PR (Pull Request)
   - 최소 1명 이상 검토 후 merge
   - 테스트 필수
```

#### 테스트 방식
```
1. 단위 테스트
   - 각 클래스의 메서드 개별 테스트
   - Main.java의 테스트 코드 작성

2. 통합 테스트
   - 전체 게임 흐름 테스트
   - 파일 I/O 검증
   - API 호출 테스트 (Postman)

3. 사용자 테스트
   - 실제 사용 시나리오 테스트
   - 사용성 피드백
```

### 4.5 커뮤니케이션

#### 소통 채널
```
1. 실시간: 카톡/Discord
   - 긴급 상황
   - 일일 체크인

2. 회의: 오프라인/온라인
   - 월요일: 주요 회의
   - 수요일: 진행도 체크
   - 금요일: 주간 검토

3. 문서: GitHub Wiki/Notion
   - 설계 문서
   - 회의록
   - 진행도 공유
```

#### 보고 체계
```
이민재, 박진석, 이가영 → 김지우 (팀장)
최재훈, 정다영 → 김지우

김지우 → 교수님
```

### 4.6 리스크 관리

#### 예상 위험 요소

| 위험 | 심각도 | 대응 방안 |
|------|--------|---------|
| 게임 방식 변경 | 높음 | 월요일 회의에서 최종 확정 |
| 문제 데이터 부족 | 중간 | 최재훈이 미리 준비, 온라인 리소스 활용 |
| 프론트-백엔드 지연 | 높음 | 병렬 개발, 회의에서 우선순위 결정 |
| 팀원 부재 | 중간 | 정다영이 보조, 문서화로 대비 |
| 버그 발생 | 중간 | 3주차 충분한 테스트 기간 확보 |

---

## 5. 기대 효과

### 팀 관점
- Java 개념의 이해도 향상
- 팀 협업 경험 축적
- 포트폴리오 프로젝트 확보

### 사용자 관점
- 재미있는 Java 학습
- 체계적인 난이도 학습
- 성취감 느낌 (점수, 랭킹)

### 교육 관점
- 혁신적인 학습 방식 제시
- 게임화 교육의 가능성 검증

---

## 6. 첨부 자료

1. **API_SPEC.md** - 상세한 API 명세서
2. **CLASS_DIAGRAM.md** - 클래스 설계 상세 설명
3. **README.md** - 프로젝트 전체 개요

---

**작성자**: 김지우 (백엔드 팀장)  
**작성일**: 2026년 10월 27일  
**상태**: 검토 대기 → 월요일 팀 회의에서 확정
