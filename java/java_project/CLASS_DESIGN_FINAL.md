# 최종 클래스 설계 (Class Design)

**확정 날짜**: 2026-11-02  
**팀명**: JAVA QUEST  
**버전**: 2.0 (클래스 상세 설계)

---

## 📋 목차
1. [클래스 다이어그램](#클래스-다이어그램)
2. [상세 클래스 정의](#상세-클래스-정의)
3. [메모리 관리 구조](#메모리-관리-구조)
4. [파일 I/O 구조](#파일-io-구조)

---

## 클래스 다이어그램

```
┌─────────────────────────────────────────────────────────────┐
│                         Main                               │
└─────────────────────────────────────────────────────────────┘
                            │
        ┌───────────────────┼───────────────────┐
        │                   │                   │
        ▼                   ▼                   ▼
   ┌─────────────┐    ┌──────────────┐   ┌──────────────┐
   │UserManager  │    │GameManager   │   │FileManager   │
   └─────────────┘    └──────────────┘   └──────────────┘
        │                   │                   │
        ├─► ArrayList<User> ├─► ArrayList<Game>│
        │                   ├─► ArrayList<Question>
        │                   ├─► ArrayList<Score>
        │
        ▼
    ┌────────┐
    │  User  │
    └────────┘


┌──────────────┐        ┌──────────────┐       ┌───────────┐
│    Game      │◄──────│  Question    │       │   Score   │
└──────────────┘        └──────────────┘       └───────────┘
```

---

## 상세 클래스 정의

### 1️⃣ **User 클래스**

```java
public class User {
    // 필드
    private String username;        // 사용자명 (PK)
    private String password;        // 비밀번호 (해싱 필수)
    private int totalScore;         // 누적 점수
    private int level;              // 현재 레벨
    private int streak;             // 연승 횟수
    private String lastPlayDate;    // 마지막 플레이 날짜 (ISO)
    
    // 생성자
    public User(String username, String password) {
        this.username = username;
        this.password = password;
        this.totalScore = 0;
        this.level = 1;
        this.streak = 0;
        this.lastPlayDate = "";
    }
    
    // 게터/세터
    public String getUsername() { ... }
    public String getPassword() { ... }
    public int getTotalScore() { ... }
    public void setTotalScore(int score) { ... }
    public int getLevel() { ... }
    public int getStreak() { ... }
    public void setStreak(int s) { ... }
    public String getLastPlayDate() { ... }
    public void setLastPlayDate(String date) { ... }
    
    // 메서드
    public void updateScore(int score) {
        this.totalScore += score;
        updateLevel();
    }
    
    private void updateLevel() {
        // 점수에 따라 레벨 계산
        // totalScore / 100 + 1
        this.level = (totalScore / 100) + 1;
    }
    
    public String toFileFormat() {
        // users.txt 저장 형식
        // username<TAB>password<TAB>totalScore<TAB>level<TAB>streak<TAB>lastPlayDate
        return username + "\t" + password + "\t" + totalScore + "\t" 
            + level + "\t" + streak + "\t" + lastPlayDate;
    }
}
```

---

### 2️⃣ **Question 클래스**

```java
public class Question {
    // 필드
    private int id;                 // 문제 ID
    private String content;         // 문제 내용
    private String difficulty;      // 난이도 (basic/intermediate/advanced)
    private String correctAnswer;   // 정답
    private String explanation;     // 해설
    
    // 생성자
    public Question(int id, String content, String difficulty, 
                   String correctAnswer, String explanation) {
        this.id = id;
        this.content = content;
        this.difficulty = difficulty;
        this.correctAnswer = correctAnswer;
        this.explanation = explanation;
    }
    
    // 게터
    public int getId() { ... }
    public String getContent() { ... }
    public String getDifficulty() { ... }
    public String getExplanation() { ... }
    
    // 메서드
    public boolean checkAnswer(String userAnswer) {
        // 사용자 답과 정답 비교
        if (userAnswer == null || userAnswer.isEmpty()) {
            return false;
        }
        return userAnswer.equalsIgnoreCase(correctAnswer.trim());
    }
    
    public String toFileFormat() {
        // questions.txt 저장 형식
        // id<TAB>content<TAB>difficulty<TAB>correctAnswer<TAB>explanation
        return id + "\t" + content + "\t" + difficulty + "\t" 
            + correctAnswer + "\t" + explanation;
    }
}
```

---

### 3️⃣ **Game 클래스**

```java
public class Game {
    // 필드
    private int gameId;                     // 게임 ID (PK)
    private int userId;                     // 플레이어 ID
    private int chapterId;                  // 챕터 ID
    private ArrayList<Question> questions;  // 이 게임의 문제 목록
    private int currentIndex;               // 현재 문제 인덱스
    private Question currentQuestion;       // 현재 문제
    private int currentScore;               // 현재 점수
    private int totalQuestions;             // 총 문제 개수
    private int correctCount;               // 정답 개수
    private String startTime;               // 게임 시작 시간 (ISO)
    
    // 생성자
    public Game(int gameId, int userId, int chapterId, 
               ArrayList<Question> questions) {
        this.gameId = gameId;
        this.userId = userId;
        this.chapterId = chapterId;
        this.questions = questions;
        this.currentIndex = 0;
        this.currentQuestion = questions.get(0);
        this.currentScore = 0;
        this.totalQuestions = questions.size();
        this.correctCount = 0;
        this.startTime = LocalDateTime.now().toString();
    }
    
    // 게터
    public int getGameId() { ... }
    public int getUserId() { ... }
    public int getChapterId() { ... }
    public int getCurrentScore() { ... }
    public int getTotalQuestions() { ... }
    public int getCorrectCount() { ... }
    public Question getCurrentQuestion() { ... }
    
    // 메서드
    public void submitAnswer(boolean isCorrect) {
        if (isCorrect) {
            currentScore += 10;
            correctCount++;
        } else {
            currentScore = Math.max(0, currentScore - 5);
        }
    }
    
    public void loadNextQuestion() {
        currentIndex++;
        if (currentIndex < questions.size()) {
            currentQuestion = questions.get(currentIndex);
        } else {
            currentQuestion = null;
        }
    }
    
    public boolean isGameEnd() {
        return currentIndex >= questions.size();
    }
}
```

---

### 4️⃣ **Score 클래스**

```java
public class Score {
    // 필드
    private int userId;              // 사용자 ID
    private int gameId;              // 게임 ID
    private int chapterId;           // 챕터 ID
    private int finalScore;          // 최종 점수
    private int correctCount;        // 정답 개수
    private int totalQuestions;      // 총 문제 개수
    private int starsEarned;         // 획득한 별 (0~3개)
    private String playDate;         // 플레이 날짜 (ISO)
    
    // 생성자
    public Score(int userId, int gameId, int chapterId, 
                int finalScore, int correctCount, int totalQuestions) {
        this.userId = userId;
        this.gameId = gameId;
        this.chapterId = chapterId;
        this.finalScore = finalScore;
        this.correctCount = correctCount;
        this.totalQuestions = totalQuestions;
        this.starsEarned = calculateStars(finalScore);
        this.playDate = LocalDateTime.now().toString();
    }
    
    // 게터
    public int getUserId() { ... }
    public int getGameId() { ... }
    public int getFinalScore() { ... }
    public int getCorrectCount() { ... }
    public int getStarsEarned() { ... }
    
    // 메서드
    private int calculateStars(int score) {
        // 별 계산: 80점↑(3개), 50점↑(2개), 30점↑(1개), 미만(0개)
        if (score >= 80) {
            return 3;
        } else if (score >= 50) {
            return 2;
        } else if (score >= 30) {
            return 1;
        } else {
            return 0;
        }
    }
    
    public String toFileFormat() {
        // records.txt 저장 형식
        // playDate<TAB>userId<TAB>gameId<TAB>chapterId<TAB>finalScore
        // <TAB>correctCount<TAB>totalQuestions<TAB>starsEarned
        return playDate + "\t" + userId + "\t" + gameId + "\t" + chapterId 
            + "\t" + finalScore + "\t" + correctCount + "\t" 
            + totalQuestions + "\t" + starsEarned;
    }
}
```

---

### 5️⃣ **UserManager 클래스**

```java
public class UserManager {
    // 필드
    private ArrayList<User> userList;
    private User currentUser;
    
    // 생성자
    public UserManager() {
        this.userList = new ArrayList<>();
        this.currentUser = null;
    }
    
    // 메서드
    public boolean signup(String username, String password) {
        // 입력값 검증
        if (username == null || username.isEmpty() || 
            password == null || password.isEmpty()) {
            return false;
        }
        
        // 중복 확인
        for (User user : userList) {
            if (user.getUsername().equals(username)) {
                return false;  // 중복
            }
        }
        
        // 새 사용자 생성 및 추가
        User newUser = new User(username, password);
        userList.add(newUser);
        return true;
    }
    
    public User login(String username, String password) {
        // 입력값 검증
        if (username == null || username.isEmpty() || 
            password == null || password.isEmpty()) {
            return null;
        }
        
        // 사용자 찾기
        for (User user : userList) {
            if (user.getUsername().equals(username) && 
                user.getPassword().equals(password)) {
                this.currentUser = user;
                return user;
            }
        }
        return null;  // 사용자 없거나 비밀번호 틀림
    }
    
    public User getCurrentUser() {
        return currentUser;
    }
    
    public void loadAllUsers(String filename) {
        // users.txt 읽기
        // username<TAB>password<TAB>totalScore<TAB>level<TAB>streak<TAB>lastPlayDate
        try (Scanner scanner = new Scanner(new File(filename))) {
            while (scanner.hasNextLine()) {
                String line = scanner.nextLine();
                if (line.startsWith("#") || line.isEmpty()) continue;
                
                String[] parts = line.split("\t");
                User user = new User(parts[0], parts[1]);
                user.setTotalScore(Integer.parseInt(parts[2]));
                user.setStreak(Integer.parseInt(parts[4]));
                user.setLastPlayDate(parts[5]);
                
                userList.add(user);
            }
        } catch (IOException e) {
            System.out.println("파일 읽기 오류: " + e.getMessage());
        }
    }
    
    public void saveAllUsers(String filename) {
        // users.txt 저장
        try (PrintWriter writer = new PrintWriter(
                new FileWriter(filename))) {
            writer.println("# users.txt - 사용자 정보");
            for (User user : userList) {
                writer.println(user.toFileFormat());
            }
        } catch (IOException e) {
            System.out.println("파일 저장 오류: " + e.getMessage());
        }
    }
}
```

---

### 6️⃣ **GameManager 클래스**

```java
public class GameManager {
    // 필드
    private ArrayList<Game> gameList;
    private ArrayList<Question> questionList;
    private ArrayList<Score> scoreList;
    private int gameIdCounter;
    private UserManager userManager;
    
    // 생성자
    public GameManager(UserManager userManager) {
        this.gameList = new ArrayList<>();
        this.questionList = new ArrayList<>();
        this.scoreList = new ArrayList<>();
        this.gameIdCounter = 1000;
        this.userManager = userManager;
    }
    
    // 메서드
    public Game startGame(int userId, int chapterId) {
        // 챕터 유효성 검증 (1~6)
        if (chapterId < 1 || chapterId > 6) {
            return null;
        }
        
        // 이 챕터의 문제 목록 가져오기
        ArrayList<Question> chapterQuestions = 
            getQuestionsByChapter(chapterId);
        
        if (chapterQuestions == null || chapterQuestions.isEmpty()) {
            return null;
        }
        
        // Game 객체 생성
        int newGameId = gameIdCounter++;
        Game game = new Game(newGameId, userId, chapterId, 
                           chapterQuestions);
        
        // gameList에 추가
        gameList.add(game);
        
        return game;
    }
    
    public Game getGameQuestion(int gameId) {
        // gameId로 게임 찾기
        Game game = findGameById(gameId);
        if (game == null) {
            return null;
        }
        return game;  // Game 객체 반환 (currentQuestion 포함)
    }
    
    public Question getNextQuestion(int gameId) {
        // gameId로 게임 찾기
        Game game = findGameById(gameId);
        if (game == null) {
            return null;
        }
        
        // 다음 문제 로드
        game.loadNextQuestion();
        
        // 게임 끝 확인
        if (game.isGameEnd()) {
            return null;
        }
        
        return game.getCurrentQuestion();
    }
    
    public boolean submitAnswer(int gameId, String userAnswer) {
        // gameId로 게임 찾기
        Game game = findGameById(gameId);
        if (game == null || userAnswer == null || 
            userAnswer.isEmpty()) {
            return false;
        }
        
        // 현재 문제 확인
        Question currentQuestion = game.getCurrentQuestion();
        if (currentQuestion == null) {
            return false;
        }
        
        // 정답 판정
        boolean isCorrect = currentQuestion.checkAnswer(userAnswer);
        
        // 점수 계산
        game.submitAnswer(isCorrect);
        
        return isCorrect;
    }
    
    public Score endGame(int gameId) {
        // gameId로 게임 찾기
        Game game = findGameById(gameId);
        if (game == null) {
            return null;
        }
        
        // Score 객체 생성
        Score score = new Score(game.getUserId(), game.getGameId(), 
                               game.getChapterId(), 
                               game.getCurrentScore(),
                               game.getCorrectCount(), 
                               game.getTotalQuestions());
        
        // scoreList에 추가
        scoreList.add(score);
        
        // 사용자 점수 업데이트
        User user = userManager.getCurrentUser();
        if (user != null) {
            user.updateScore(game.getCurrentScore());
        }
        
        // 자동 저장
        saveScores("data/records.txt");
        
        // gameList에서 제거
        gameList.remove(game);
        
        return score;
    }
    
    // 헬퍼 메서드
    private Game findGameById(int gameId) {
        for (Game game : gameList) {
            if (game.getGameId() == gameId) {
                return game;
            }
        }
        return null;
    }
    
    private ArrayList<Question> getQuestionsByChapter(int chapterId) {
        // chapterId에 해당하는 문제들만 반환
        ArrayList<Question> result = new ArrayList<>();
        for (Question q : questionList) {
            // 문제의 id가 chapterId로 시작하는지 확인
            // 예: chapterId=1 → id=1001~1010
            if ((q.getId() / 100) == chapterId) {
                result.add(q);
            }
        }
        return result;
    }
    
    public void loadAllQuestions(String filename) {
        // questions.txt 읽기
        try (Scanner scanner = new Scanner(new File(filename))) {
            while (scanner.hasNextLine()) {
                String line = scanner.nextLine();
                if (line.startsWith("#") || line.isEmpty()) continue;
                
                String[] parts = line.split("\t");
                Question question = new Question(
                    Integer.parseInt(parts[0]),  // id
                    parts[1],                     // content
                    parts[2],                     // difficulty
                    parts[3],                     // correctAnswer
                    parts[4]                      // explanation
                );
                questionList.add(question);
            }
        } catch (IOException e) {
            System.out.println("파일 읽기 오류: " + e.getMessage());
        }
    }
    
    public void saveScores(String filename) {
        // records.txt 저장 (자동)
        try (PrintWriter writer = new PrintWriter(
                new FileWriter(filename))) {
            writer.println("# records.txt - 게임 결과");
            for (Score score : scoreList) {
                writer.println(score.toFileFormat());
            }
        } catch (IOException e) {
            System.out.println("파일 저장 오류: " + e.getMessage());
        }
    }
}
```

---

## 메모리 관리 구조

```
【프로그램 시작】
1. UserManager 생성
2. GameManager 생성 (UserManager 주입)
3. questions.txt → GameManager.questionList에 로드
4. users.txt → UserManager.userList에 로드

【게임 중】
GameManager.gameList에 진행 중인 Game 객체 저장

【게임 종료】
GameManager.scoreList에 Score 객체 저장
scoreList → records.txt 자동 저장

【프로그램 종료】
UserManager.saveAllUsers() 호출 → users.txt 저장
GameManager.saveScores() 호출 (이미 저장됨)
```

---

## 파일 I/O 구조

### **users.txt** (Tab-separated)
```
# users.txt - 사용자 정보
username<TAB>password<TAB>totalScore<TAB>level<TAB>streak<TAB>lastPlayDate
kim<TAB>pass1234<TAB>500<TAB>6<TAB>3<TAB>2026-11-02
lee<TAB>pass5678<TAB>300<TAB>4<TAB>1<TAB>2026-11-01
```

### **questions.txt** (Tab-separated)
```
# questions.txt - 문제 데이터
id<TAB>content<TAB>difficulty<TAB>correctAnswer<TAB>explanation
101<TAB>변수란?<TAB>basic<TAB>int x = 10;<TAB>int 키워드로 정수형 변수 선언
102<TAB>for문?<TAB>basic<TAB>for(int i=0;i<5;i++)<TAB>0부터 4까지 반복
201<TAB>배열?<TAB>intermediate<TAB>int[] arr = new int[5];<TAB>배열 선언
```

### **records.txt** (Tab-separated, 자동 생성)
```
# records.txt - 게임 결과
playDate<TAB>userId<TAB>gameId<TAB>chapterId<TAB>finalScore<TAB>correctCount<TAB>totalQuestions<TAB>starsEarned
2026-11-02T10:30:00<TAB>1<TAB>1001<TAB>1<TAB>80<TAB>8<TAB>10<TAB>3
2026-11-02T11:15:00<TAB>2<TAB>1002<TAB>2<TAB>45<TAB>4<TAB>10<TAB>1
```

---

## 요약

| 항목 | 설명 |
|------|------|
| **클래스 수** | 6개 |
| **User 필드** | username, password, totalScore, level, streak, lastPlayDate |
| **Game 필드** | gameId, userId, chapterId, currentQuestion, currentScore, ... |
| **Score 필드** | userId, gameId, finalScore, starsEarned, ... |
| **별 계산** | 80점↑(3개), 50점↑(2개), 30점↑(1개) |
| **자동 저장** | endGame()에서 records.txt 자동 저장 |

---

**이제 코딩을 시작할 준비가 완료되었습니다!** ✅
