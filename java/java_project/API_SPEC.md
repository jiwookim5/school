# Java 게임 학습 앱 - API 스펙

## 개요
Java 개념을 게임을 통해 학습하는 애플리케이션의 API 명세서입니다.

---

## 1. 사용자 인증

### 로그인
```
POST /auth/login
입력:  { username: String, password: String }
출력:  { userId: int, username: String, level: int, status: "success" }
```

### 회원가입
```
POST /auth/signup
입력:  { username: String, email: String, password: String }
출력:  { userId: int, status: "success" }
```

---

## 2. 게임 관리

### 게임 시작
```
POST /game/start
입력:  { userId: int, level: int }
출력:  { gameId: int, questions: Question[], difficulty: String }
설명:  새로운 게임을 시작하고 문제 목록을 받습니다
```

### 게임 답안 제출
```
POST /game/answer
입력:  { gameId: int, questionId: int, answer: String }
출력:  { correct: boolean, score: int, message: String }
설명:  게임 중에 문제의 답을 제출합니다
```

### 게임 종료 및 점수 저장
```
POST /game/end
입력:  { gameId: int, finalScore: int }
출력:  { status: "success", totalScore: int }
설명:  게임을 종료하고 점수를 저장합니다
```

---

## 3. 점수 및 사용자 정보

### 사용자 점수 조회
```
GET /user/score
입력:  { userId: int }
출력:  { totalScore: int, level: int, streak: int, lastPlayDate: String }
설명:  사용자의 누적 점수, 레벨, 연승 기록을 조회합니다
```

### 사용자 정보 조회
```
GET /user/profile
입력:  { userId: int }
출력:  { userId: int, username: String, email: String, level: int, totalScore: int }
설명:  사용자의 프로필 정보를 조회합니다
```

### 사용자 정보 수정
```
PUT /user/profile
입력:  { userId: int, email: String }
출력:  { status: "success" }
설명:  사용자의 정보를 수정합니다
```

---

## 4. 랭킹

### 전체 랭킹 조회
```
GET /ranking
입력:  { limit: int (기본값: 10) }
출력:  { ranking: [ { rank: int, username: String, score: int, level: int }, ... ] }
설명:  상위 점수의 사용자들을 조회합니다
```

---

## 5. 문제 관리

### 난이도별 문제 조회
```
GET /questions
입력:  { difficulty: String (basic/intermediate/advanced) }
출력:  { questions: Question[] }
설명:  난이도별 문제 목록을 조회합니다
```

---

## Question 클래스 구조
```json
{
  "id": 1,
  "content": "다음 코드의 출력값은?",
  "difficulty": "basic",
  "answer": "5",
  "options": ["3", "5", "7", "10"],
  "explanation": "x=5이므로 출력값은 5입니다"
}
```

---

## User 클래스 구조
```json
{
  "userId": 1,
  "username": "kim",
  "email": "kim@email.com",
  "totalScore": 500,
  "level": 3,
  "streak": 5,
  "lastPlayDate": "2026-10-27"
}
```

---

## 에러 응답 형식
```json
{
  "status": "error",
  "message": "사용자를 찾을 수 없습니다",
  "errorCode": 404
}
```

---

## 참고사항
- 모든 API는 userId 인증 필수
- 점수는 정답 여부와 답변 시간으로 계산
- 레벨은 누적 점수로 자동 계산
- 연승(streak)은 5게임 이상 연속 정답 시 증가
