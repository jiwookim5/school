# Java 게임 학습 앱 - 클래스 설계

## 전체 구조

```
┌─────────────────────────────────────────────────────────────┐
│                     Application (main)                      │
└─────────────────────────────────────────────────────────────┘
                            │
        ┌───────────────────┼───────────────────┐
        │                   │                   │
        ▼                   ▼                   ▼
   ┌─────────┐         ┌─────────┐        ┌──────────┐
   │UserMgr  │         │GameMgr  │        │Questions │
   └─────────┘         └─────────┘        │Container │
        │                   │              └──────────┘
        ├─►User[]          ├─►Game[]
        └─►FileIO          └─►Score[]
```

---

## 1. User 클래스

### 목적
사용자 정보를 저장하고 관리합니다.

### 필드
```java
class User {
    String username;        // 사용자명
    String email;          // 이메일
    int totalScore;        // 누적 점수
    int level;             // 현재 레벨 (점수로 계산)
    int streak;            // 연승 횟수
    String lastPlayDate;   // 마지막 플레이 날짜
}
```

### 메서드
```java
void read(Scanner scan);           // 파일에서 사용자 정보 읽기
void print();                      // 사용자 정보 출력
void updateScore(int score);       // 점수 업데이트
void updateLevel();                // 점수에 따라 레벨 계산
String toFileFormat();             // 파일 저장 형식으로 변환
```

---

## 2. Question 추상 클래스

### 목적
모든 문제의 기본 틀을 정의합니다.

### 필드
```java
abstract class Question {
    int id;                    // 문제 ID
    String content;            // 문제 내용
    String difficulty;         // 난이도 (basic/intermediate/advanced)
    String correctAnswer;      // 정답
    String explanation;        // 풀이 설명
}
```

### 메서드
```java
abstract void read(Scanner scan);           // 파일에서 문제 읽기
abstract void print();                      // 문제 출력
abstract boolean checkAnswer(String answer); // 정답 확인
abstract void generateQuestion();           // 문제 생성 (게임별)
```

---

## 3. 구체적인 Question 구현체들

### GameQuestion1 (미로찾기 유형)
```java
class GameQuestion1 extends Question {
    // 미로찾기 게임의 문제
    String imageUrl;           // 문제 이미지 경로
    String[] options;          // 선택지
    
    void read(Scanner scan);                    // 파일 읽기
    void print();                              // 화면 출력
    boolean checkAnswer(String answer);        // 답변 확인
    void generateQuestion();                   // 문제 생성
}
```

### GameQuestion2 (떨어지는 것 받기 유형)
```java
class GameQuestion2 extends Question {
    // 떨어지는 것 받기 게임의 문제
    String[] fallingItems;     // 떨어지는 선택지들
    
    void read(Scanner scan);                    // 파일 읽기
    void print();                              // 화면 출력
    boolean checkAnswer(String answer);        // 답변 확인
    void generateQuestion();                   // 문제 생성
}
```

### GameQuestion3 (블록블라스트 유형)
```java
class GameQuestion3 extends Question {
    // 블록블라스트 게임의 문제
    int[][] grid;              // 게임 그리드
    
    void read(Scanner scan);                    // 파일 읽기
    void print();                              // 화면 출력
    boolean checkAnswer(String answer);        // 답변 확인
    void generateQuestion();                   // 문제 생성
}
```

---

## 4. Game 클래스

### 목적
진행 중인 게임을 관리합니다.

### 필드
```java
class Game {
    int gameId;                     // 게임 ID (자동 생성)
    User player;                    // 게임 플레이어
    ArrayList<Question> questions;  // 문제 목록
    int currentScore;               // 현재 점수
    int questionsAnswered;          // 답변한 문제 수
    int correctAnswers;             // 정답 개수
    String gameType;                // 게임 종류 (type1/type2/type3)
}
```

### 메서드
```java
void startGame(User user, int level);          // 게임 시작
boolean submitAnswer(int questionId, String answer); // 답 제출
int calculateScore();                          // 점수 계산
void endGame();                                // 게임 종료
void print();                                  // 게임 상태 출력
```

---

## 5. Score 클래스

### 목적
게임 결과를 기록합니다.

### 필드
```java
class Score {
    int userId;           // 사용자 ID
    int gameId;          // 게임 ID
    int score;           // 점수
    int correctCount;    // 정답 개수
    int totalQuestions;  // 총 문제 개수
    String playDate;     // 플레이 날짜
    String gameType;     // 게임 종류
}
```

### 메서드
```java
void read(Scanner scan);           // 파일에서 읽기
void print();                      // 결과 출력
void save();                       // 파일에 저장
String toFileFormat();             // 파일 형식 변환
```

---

## 6. UserManager 클래스

### 목적
사용자 데이터를 통합 관리합니다.

### 필드
```java
class UserManager {
    ArrayList<User> userList;      // 모든 사용자
    User currentUser;              // 현재 로그인 사용자
    Scanner fileScanner;           // 파일 입출력
}
```

### 메서드
```java
void readAllUsers(String filename);           // 파일에서 모든 사용자 읽기
void printAllUsers();                         // 모든 사용자 출력
User findUser(String username);               // 사용자명으로 찾기
User login(String username, String password); // 로그인
void signup(String username, String email);   // 회원가입
void updateUserScore(int userId, int score);  // 점수 업데이트
void saveAllUsers(String filename);           // 파일에 저장
```

---

## 7. GameManager 클래스

### 목적
게임 진행을 관리합니다.

### 필드
```java
class GameManager {
    ArrayList<Game> gameList;           // 진행 중인 게임들
    ArrayList<Question> questionBank;   // 문제 은행
    ArrayList<Score> scoreHistory;      // 점수 기록
    UserManager userManager;            // 사용자 관리
    int gameIdCounter = 1000;          // 게임 ID 자동 생성
}
```

### 메서드
```java
void readAllQuestions(String filename);       // 파일에서 문제 읽기
Game startNewGame(User user, int level);      // 새 게임 시작
boolean submitAnswer(int gameId, int questionId, String answer); // 답 제출
void endGame(int gameId);                     // 게임 종료
ArrayList<Question> getQuestionsByLevel(String difficulty); // 난이도별 문제
ArrayList<Question> getRandomQuestions(int count, String difficulty); // 랜덤 선택
void saveScore(Score score);                  // 점수 저장
void printGameHistory(int userId);            // 게임 이력 조회
```

---

## 8. 파일 I/O 구조

### users.txt 형식
```
username,email,totalScore,level,streak,lastPlayDate
kim,kim@email.com,500,3,5,2026-10-27
lee,lee@email.com,300,2,3,2026-10-26
```

### questions.txt 형식
```
id,content,difficulty,answer,explanation,gameType
1,변수 선언 코드는?,basic,int x = 10;,int 키워드로 정수형 변수 선언,type1
2,for문 문법은?,basic,for(int i=0;i<5;i++),i를 0부터 4까지 반복,type2
```

### game_history.txt 형식
```
userId,gameId,score,correctCount,totalQuestions,playDate,gameType
1,1001,80,8,10,2026-10-27,type1
1,1002,65,6,10,2026-10-27,type2
```

---

## 9. 클래스 상속 관계

```
                    Question (추상)
                         ▲
                         │
            ┌────────────┼────────────┐
            │            │            │
        GameQuestion1 GameQuestion2 GameQuestion3
        (미로찾기)    (떨어지는것)   (블록블라스트)
```

---

## 10. 데이터 흐름

```
【로그인】
Main → UserManager.login()
      → User 객체 반환
      → currentUser에 저장

【게임 시작】
Main → GameManager.startNewGame(user, level)
     → Game 객체 생성
     → Question[] 로드
     → Game 추가

【답 제출】
Main → GameManager.submitAnswer(gameId, questionId, answer)
     → Question.checkAnswer()
     → 정답/오답 판정
     → 점수 계산
     → 결과 반환

【게임 종료】
Main → GameManager.endGame(gameId)
     → Score 객체 생성
     → UserManager.updateUserScore()
     → 파일 저장
```

---

## 11. 설계 원칙

### 상속 (Inheritance)
- Question을 추상 클래스로 정의
- 게임 종류별로 구현체 작성 (GameQuestion1, 2, 3)

### 다형성 (Polymorphism)
- checkAnswer() 각 게임마다 다르게 구현
- generateQuestion() 각 게임마다 다르게 구현

### 캡슐화 (Encapsulation)
- 각 클래스가 자신의 데이터 관리
- Manager 클래스를 통해 접근

### 단일 책임 원칙
- User: 사용자 정보 관리
- Game: 게임 진행 관리
- GameManager: 게임 전체 관리
- UserManager: 사용자 전체 관리
