# CSE3013 소프트웨어개발도구및환경실습

## 주차별 실습

| 주차 | 주제 | 실습 및 과제 |
| --- | --- | --- |
| 1 | [Bash와 AWK](Week01_AWK/) | 검색어에 맞는 연락처를 이름, 주소, 전화번호로 구분하여 출력 |
| 2 | [Makefile과 GDB](Week02_Makefile_GDB/) | 분할 컴파일, 정수 나눗셈 분석, 문단 정렬, 페이지 번호의 숫자별 출현 횟수 계산 |
| 3 | [C++ 클래스](Week03_CPP_Class/) | 배열의 인덱스 범위 지정, 문자열 복사와 비교, 연산자 오버로딩 |
| 4 | [클래스 템플릿](Week04_Template/) | 연결 리스트와 스택의 삽입 및 삭제 순서 비교 |
| 5 | [Git](Week05_Git/) | 로컬 저장소와 원격 저장소 간 변경 사항 관리 |

## 프로젝트

| 주차 | 프로젝트 | 구현 내용 |
| --- | --- | --- |
| 6~7 | [Waterfall](Project1_Waterfall/) | 선택한 점에서 떨어지는 물이 경사진 선분을 따라 흐르는 경로 계산 |
| 8~10 | [Tetris](Project2_Tetris/) | 블록 이동과 회전, 순위 관리, 배치 추천 및 자동 플레이 |
| 11~13 | [Maze](Project3_Maze/) | 미로 생성, DFS와 BFS 탐색 및 경로 시각화 |

## 실행 및 검증

콘솔 프로그램은 각 디렉터리에서 `make`로 빌드한다. Waterfall과 Maze의 시각화 프로그램은 openFrameworks를 사용한다. Maze의 메뉴는 Windows API로 구현하였다.

자동 테스트는 Linux에서 Bash, GNU Make, GCC, G++, Python 3와 ncurses 개발 파일을 사용한다. 실행 위치는 저장소 최상위 디렉터리이다.

```bash
bash tests/run.sh
```

[실습 테스트](tests/check.py)에서 페이지 번호 집계 결과를 504개 입력에 대해 직접 센 값과 대조하였다. 미로는 7가지 크기로 총 70개를 생성하였으며, 모든 미로에서 DFS와 BFS가 같은 경로를 찾았다.

[경로 계산과 자료구조](tests/logic.cpp), [블록 배치와 순위 관리](tests/board.c)는 별도로 검사하였다. 그래픽 프로젝트의 검증 범위는 파일 처리와 경로 계산이며, openFrameworks 화면과 Windows 메뉴는 포함하지 않았다.
