# CSE3013 소프트웨어개발도구및환경실습

## 주차별 실습

| 주차 | 주제 | 실습 및 과제 |
| --- | --- | --- |
| 1 | [Bash와 AWK](Week01_AWK/) | 연락처 AND·OR 검색과 파일명 대소문자 변환 |
| 2 | [Makefile과 GDB](Week02_Makefile_GDB/) | 분할 컴파일, 정수 나눗셈 분석, 문단 정렬, 페이지 번호의 숫자별 출현 횟수 계산 |
| 3 | [C++ 클래스](Week03_CPP_Class/) | 배열의 인덱스 범위 지정, 문자열 복사와 비교, 연산자 오버로딩 |
| 4 | [클래스 템플릿](Week04_Template/) | 연결 리스트와 스택의 삽입 및 삭제 순서 비교 |
| 5 | [Git](Week05_Git/) | 로컬·원격 저장소 관리와 브랜치 병합 |
| 6 | [openFrameworks 기초](Week06_OpenFrameworks/) | 도형, 마우스 브러시, 프레임별 좌표 갱신 등 7개 실습 |

## 프로젝트

| 주차 | 프로젝트 | 구현 내용 |
| --- | --- | --- |
| 6~7 | [Waterfall](Project1_Waterfall/) | 선택한 점에서 떨어지는 물이 경사진 선분을 따라 흐르는 경로 계산 |
| 8~10 | [Tetris](Project2_Tetris/) | 블록 이동과 회전, 순위 관리, 두 추천 방식 비교와 자동 플레이 효율 측정 |
| 11~13 | [Maze](Project3_Maze/) | 미로 생성, DFS와 BFS 탐색 및 경로 시각화 |
| 최종 | [Adaptive Maze](FinalProject_AdaptiveMaze/) | 사용자 지정 좌표에서 DFS·BFS, 양방향 BFS, A* 등 9개 모드 비교와 탐색 재생 |

## 실행 및 검증

1주차 스크립트는 Bash에서 실행한다. C와 C++ 콘솔 프로그램은 각 디렉터리에서 `make`로 빌드한다. 그래픽 실습은 openFrameworks를 사용하며 두 미로 프로그램의 메뉴에는 Windows API가 필요하다.

자동 테스트는 Linux에서 Bash, GNU Make, GCC, G++, Python 3와 ncurses 개발 파일을 사용한다. 실행 위치는 저장소 최상위 디렉터리이다.

```bash
bash tests/run.sh
```

[실습 테스트](tests/check.py)에서 페이지 번호 집계 결과를 504개 입력에 대해 직접 센 값과 대조하였다. 미로는 7가지 크기로 총 70개를 생성하였으며, 모든 미로에서 DFS와 BFS가 같은 경로를 찾았다.

[경로 계산과 자료구조](tests/logic.cpp), [블록 배치와 순위 관리](tests/board.c)는 별도로 검사하였다. [최종 미로 테스트](tests/adaptive_maze.cpp)는 각 이동이 통로를 따르는지 검사하고 BFS 경로 길이를 독립적으로 계산한 거리와 대조한다. 자동 테스트에는 openFrameworks 화면과 Windows 메뉴가 포함되지 않는다.

## 미로 탐색 성능 비교

[최종 프로젝트](FinalProject_AdaptiveMaze/)에서 같은 두 방을 대상으로 탐색 방식을 바꾸고 방문한 통로와 최종 경로를 확인할 수 있다. [벤치마크](tests/maze/)는 12가지 미로 구조에서 경로의 유효성과 도달 가능성을 검사한다. 최단 경로를 보장하는 방식은 독립적인 거리표와 대조한다. 성능 측정은 그래픽과 분리되어 있다.
