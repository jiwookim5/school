# 공동 인터페이스 (Common Interface)

**확정 날짜**: 2026-11-02  
**팀명**: JAVA QUEST  
**버전**: 1.0

---

## 📋 목차
1. [개요](#개요)
2. [핵심 원칙](#핵심-원칙)
3. [메서드 정의](#메서드-정의)
4. [규칙 상세](#규칙-상세)
5. [게임 진행 흐름](#게임-진행-흐름)
6. [데이터 구조](#데이터-구조)
7. [예외 처리](#예외-처리)

---

## 개요

백엔드와 프론트엔드가 함께 사용할 메서드의 약속입니다.  
이 인터페이스를 정의함으로써 동시 개발이 가능합니다.

**필수 메서드**: 8개  
**선택 메서드**: 추가 기능

---

## 핵심 원칙

```
1. 예외는 던지지 않음
   → null 또는 boolean으로 처리

2. null 검증은 백엔드가 담당
   → 프론트는 단순히 null 체크만 함

3. 자동 저장
   → endGame()에서 자동으로 records.txt 저장
   → 프론트는 saveRecord() 호출 불필요

4. 단순한 반환 타입
   → 복잡한 객체 아님
   → 필요한 정보만 포함

5. 메모리 기반 처리
   → 프로그램 시작 시 txt 파일을 List로 로드
   → 게임 중에는 메모리의 List에서 사용
   → 종료 시 다시 txt에 저장
```

---

## 메서드 정의

### UserManager (사용자 관리)

#### 1. signup()
```java
public boolean signup(String username, String password)
```

**설명**: 새로운 사용자를 등록합니다.

**매개변수**:
- `username`: 사용자명 (필수, 빈 문자열 불가, 중복 불가)
- `password`: 비밀번호 (필수, 빈 문자열 불가)

**반환값**:
- `true`: 회원가입 성공 (users.txt에 저장됨)
- `false`: 회원가입 실패 (중복된 username 또는 입력값 오류)

**규칙**:
- null 입력 시: false 반환
- 빈 문자열 입력 시: false 반환
- 중복된 username: false 반환
- 성공 시: users.txt에 자동 저장

**프론트엔드 처리**:
```java
boolean success = userManager.signup("kim", "password");
if (success) {
    System.out.println("회원가입 성공!");
    // 로그인 화면으로
} else {
    System.out.println("회원가입 실패: 입력값 확인");
}
```

---

#### 2. login()
```java
public User login(String username, String password)
```

**설명**: 사용자가 로그인합니다.

**매개변수**:
- `username`: 사용자명
- `password`: 비밀번호

**반환값**:
- `User 객체`: 로그인 성공 (비밀번호 제외)
- `null`: 로그인 실패

**규칙**:
- null 입력 시: null 반환
- 빈 문자열 입력 시: null 반환
- 사용자 없음: null 반환
- 비밀번호 틀림: null 반환
- 성공: User 객체 반환 (userList에서 찾은 객체)

**프론트엔드 처리**:
```java
User user = userManager.login("kim", "password");
if (user != null) {
    System.out.println("로그인 성공! " + user.username);
    // 게임 선택 화면으로
} else {
    System.out.println("로그인 실패: 사용자명 또는 비밀번호 확인");
}
```

---

#### 3. getCurrentUser()
```java
public User getCurrentUser()
```

**설명**: 현재 로그인한 사용자 정보를 반환합니다.

**반환값**:
- `User 객체`: 현재 로그인한 사용자
- `null`: 로그인되지 않음

**규칙**:
- login() 호출 후 설정됨
- 게임 중 사용자 정보 확인 시 사용 (점수, 레벨 등)

**프론트엔드 처리**:
```java
User currentUser = userManager.getCurrentUser();
if (currentUser != null) {
    System.out.println("사용자: " + currentUser.username);
    System.out.println("점수: " + currentUser.totalScore);
}
```

---

### GameManager (게임 관리)

#### 4. startGame()
```java
public Game startGame(int userId, int chapterId)
```

**설명**: 새로운 게임을 시작합니다.

**매개변수**:
- `userId`: 게임을 시작할 사용자 ID
- `chapterId`: 시작할 챕터 ID (1~6)

**반환값**:
- `Game 객체`: 게임 시작 성공
- `null`: chapterId 유효하지 않음

**규칙**:
- gameId는 자동 생성 (1000부터 시작)
- 첫 번째 문제는 Game 객체에 포함됨
- 게임 상태: 진행 중 (playing)

**Game 객체 포함 정보**:
```java
class Game {
    int gameId;           // 게임 ID (자동 생성)
    int userId;           // 게임을 시작한 사용자
    int chapterId;        // 챕터 ID
    Question currentQuestion;  // 현재 문제
    int totalQuestions;   // 총 문제 개수
    int currentScore;     // 현재 점수 (0)
    int currentIndex;     // 현재 문제의 인덱스 (0)
}
```

**프론트엔드 처리**:
```java
Game game = gameManager.startGame(user.userId, 1);
if (game != null) {
    System.out.println("게임 ID: " + game.gameId);
    System.out.println("문제: " + game.currentQuestion.getContent());
    System.out.println("진행: 1/" + game.totalQuestions);
} else {
    System.out.println("게임 시작 실패");
}
```

---

#### 5. getQuestion()
```java
public Question getQuestion(int gameId)
```

**설명**: 현재 게임의 현재 문제를 반환합니다.

**매개변수**:
- `gameId`: 게임 ID

**반환값**:
- `Question 객체`: 현재 문제
- `null`: 게임을 찾을 수 없음

**규칙**:
- Question은 정답(correctAnswer)을 포함하지 않음 (보안)
- 문제의 선택지(options)는 필요시만 포함
- 매번 호출 시 같은 문제 반환 (인덱스 변경 없음)

**프론트엔드 처리**:
```java
Question q = gameManager.getQuestion(game.gameId);
if (q != null) {
    System.out.println(q.getContent());
    for (String option : q.getOptions()) {
        System.out.println("- " + option);
    }
} else {
    System.out.println("문제를 찾을 수 없습니다");
}
```

---

#### 6. getNextQuestion()
```java
public Question getNextQuestion(int gameId)
```

**설명**: 다음 문제를 가져옵니다.

**매개변수**:
- `gameId`: 게임 ID

**반환값**:
- `Question 객체`: 다음 문제
- `null`: 다음 문제 없음 (모든 문제 풀림, 게임 끝)

**규칙**:
- currentIndex를 증가시킴
- totalQuestions보다 크거나 같으면 null 반환
- 게임 끝 신호: null 반환 시 endGame() 호출

**프론트엔드 처리**:
```java
Question nextQuestion = gameManager.getNextQuestion(game.gameId);
if (nextQuestion != null) {
    System.out.println(nextQuestion.getContent());
    // 다음 문제 표시
} else {
    System.out.println("모든 문제를 풀었습니다!");
    // endGame() 호출
    Score score = gameManager.endGame(game.gameId);
}
```

---

#### 7. submitAnswer()
```java
public boolean submitAnswer(int gameId, String answer)
```

**설명**: 사용자의 답을 제출하고 정답 판정합니다.

**매개변수**:
- `gameId`: 게임 ID
- `answer`: 사용자가 입력한 답

**반환값**:
- `true`: 정답 (점수 증가)
- `false`: 오답 (점수 유지 또는 감소)

**규칙**:
- null 입력: false 반환
- 빈 문자열: false 반환
- 게임을 찾을 수 없음: false 반환
- 정답 판정: Question.checkAnswer() 사용
- 점수 계산:
  - 정답: +10점
  - 오답: -5점 (최소 0점)

**프론트엔드 처리**:
```java
boolean correct = gameManager.submitAnswer(game.gameId, userAnswer);
if (correct) {
    System.out.println("정답!");
    System.out.println("점수 +10");
} else {
    System.out.println("오답!");
    System.out.println("점수 -5");
}
```

---

#### 8. endGame()
```java
public Score endGame(int gameId)
```

**설명**: 게임을 종료하고 결과를 반환합니다.

**매개변수**:
- `gameId`: 게임 ID

**반환값**:
- `Score 객체`: 게임 결과

**규칙**:
- **자동 저장**: records.txt에 자동으로 저장됨
- 프론트엔드는 따로 저장할 필요 없음
- 점수 기반 별 계산:
  - 80점 이상: 3개 별 ⭐⭐⭐
  - 50점 이상: 2개 별 ⭐⭐
  - 30점 이상: 1개 별 ⭐
  - 30점 미만: 별 없음

**Score 객체 포함 정보**:
```java
class Score {
    int userId;           // 사용자 ID
    int gameId;           // 게임 ID
    int chapterId;        // 챕터 ID
    int finalScore;       // 최종 점수
    int correctCount;     // 정답한 문제 수
    int totalQuestions;   // 총 문제 수
    int starsEarned;      // 획득한 별 (1~3)
    String playDate;      // 플레이 날짜 (ISO 형식)
}
```

**프론트엔드 처리**:
```java
Score score = gameManager.endGame(game.gameId);
System.out.println("=== 게임 결과 ===");
System.out.println("점수: " + score.finalScore);
System.out.println("정답: " + score.correctCount + "/" + score.totalQuestions);
System.out.println("별: " + "⭐".repeat(score.starsEarned));
System.out.println("(자동 저장됨)");
```

---

## 규칙 상세

### null 처리

```
입력값이 null일 때:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
메서드                처리 방식
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
login()              null 반환
signup()             false 반환
startGame()          null 반환
getQuestion()        null 반환
getNextQuestion()    null 반환
submitAnswer()        false 반환
endGame()            null 반환
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
```

### 백엔드 검증

```
백엔드가 다음을 검증합니다:

1. null 입력 확인
2. 빈 문자열 확인
3. 범위 검증 (chapterId 1~6)
4. 중복 확인 (username)
5. 데이터 존재 확인 (사용자, 게임 등)

→ 프론트엔드는 신경 쓰지 않아도 됨
```

### 자동 저장

```
endGame() 호출 시:
1. Score 객체 생성
2. records.txt에 자동 저장
3. 별 계산 포함
4. 저장 실패 시 콘솔에 메시지 출력
5. 프론트는 따로 saveRecord() 호출 불필요
```

---

## 게임 진행 흐름

```
【회원가입/로그인】
┌─────────────────┐
│  프로그램 시작    │
└────────┬────────┘
         │
    ┌────▼────┐
    │ signup()  │
    │ login()   │
    └────┬────┘
         │
┌────────▼──────────┐
│ getCurrentUser()   │ ← 현재 사용자 설정
└────────┬──────────┘
         │
【게임 시작】
┌────────▼──────────────┐
│  startGame()           │ ← gameId 생성, 첫 문제 로드
└────────┬──────────────┘
         │
┌────────▼──────────────────┐
│  getQuestion()             │ ← 현재 문제 표시
└────────┬──────────────────┘
         │
【게임 진행】
    ┌────┴────┐
    │ 문제 표시  │
    └────┬────┘
         │
┌────────▼─────────────────┐
│  submitAnswer()            │ ← 정답 판정, 점수 계산
└────────┬─────────────────┘
         │
    ┌────▼──────┐
    │ getNext... │ ← 다음 문제
    └────┬──────┘
         │
         └─────────┐
                   │
           (반복 계속)
                   │
              다음 문제 없음
                   │
┌──────────────────▼──────────────┐
│  endGame()                        │ ← 자동 저장
└──────────────────┬──────────────┘
         │
    ┌────▼──────┐
    │ 결과 표시   │
    └────┬──────┘
         │
    ┌────▼──────┐
    │ 홈으로 돌아  │
    └───────────┘
```

---

## 데이터 구조

### 프로그램 시작 시 메모리 로드

```
txt 파일 → List (메모리)

┌──────────────────────────┐
│ questions.txt            │
│ ├─ Question 1            │
│ ├─ Question 2            │
│ └─ ...                   │
└────────┬─────────────────┘
         │ 읽기 (한 번만)
         │
         ▼
┌──────────────────────────┐
│ List<Question>           │
│ (메모리에 저장)           │
│ ├─ Question 1            │
│ ├─ Question 2            │
│ └─ ...                   │
└──────────────────────────┘


┌──────────────────────────┐
│ users.txt                │
│ ├─ User 1                │
│ ├─ User 2                │
│ └─ ...                   │
└────────┬─────────────────┘
         │ 읽기 (한 번만)
         │
         ▼
┌──────────────────────────┐
│ List<User>               │
│ (메모리에 저장)           │
│ ├─ User 1                │
│ ├─ User 2                │
│ └─ ...                   │
└──────────────────────────┘
```

### 프로그램 종료 시 저장

```
List (메모리) → txt 파일

┌──────────────────────────┐
│ List<Score>              │
│ (게임 결과 기록)          │
│ ├─ Score 1               │
│ ├─ Score 2               │
│ └─ ...                   │
└────────┬─────────────────┘
         │ 저장
         │
         ▼
┌──────────────────────────┐
│ records.txt              │
│ (자동 저장됨)            │
│ ├─ Record 1              │
│ ├─ Record 2              │
│ └─ ...                   │
└──────────────────────────┘
```

---

## 예외 처리

### 예외를 던지지 않음

```
다음 상황에서도 예외를 던지지 않습니다:

1. null 입력
2. 빈 문자열 입력
3. 중복된 username
4. 게임을 찾을 수 없음
5. 사용자를 찾을 수 없음
6. chapterId 유효하지 않음

모두 null 또는 false로 처리합니다.
```

### 프론트엔드의 역할

```
백엔드에서 null을 받으면:

if (user == null) {
    System.out.println("로그인 실패");
    // 로그인 화면으로 돌아가기
}

if (game == null) {
    System.out.println("게임 시작 실패");
    // 게임 선택 화면으로 돌아가기
}

→ 단순한 null 체크만 하면 됨
→ 복잡한 예외 처리 불필요
```

---

## 요약

| 항목 | 설명 |
|------|------|
| **메서드 수** | 8개 (필수) |
| **예외 처리** | 없음 (null/boolean 사용) |
| **자동 저장** | endGame()에서 자동 |
| **메모리 구조** | 시작 시 List 로드, 종료 시 저장 |
| **검증 위치** | 백엔드에서 모두 처리 |
| **프론트엔드 역할** | 메서드 호출 + null 체크 |

---

**이 인터페이스로 1주차 기본 게임 기능을 완성할 수 있습니다!** ✅
