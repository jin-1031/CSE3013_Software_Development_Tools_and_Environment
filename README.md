# CSE3013 소프트웨어개발도구및환경실습

Bash와 AWK로 텍스트를 처리하고 Makefile과 GDB로 분할 컴파일과 디버깅을 실습하였다. C와 C++로 물의 흐름을 시각화하는 프로그램과 테트리스, 미로 생성 및 탐색 프로그램을 구현하였다.

## 주차별 실습

| 주차 | 주제 | 실습 및 과제 |
| --- | --- | --- |
| 1 | [Bash와 AWK](Week01_AWK/) | 여러 조건을 조합한 연락처 검색과 파일명 대소문자 변환 |
| 2 | [Makefile과 GDB](Week02_Makefile_GDB/) | 분할 컴파일, 정수 나눗셈 분석, 문단 정렬, 페이지 번호의 숫자별 출현 횟수 계산 |
| 3 | [C++ 클래스](Week03_CPP_Class/) | 배열의 인덱스 범위 지정, 문자열 복사와 비교, 연산자 오버로딩 |
| 4 | [클래스 템플릿](Week04_Template/) | 연결 리스트와 스택의 삽입 및 삭제 순서 비교 |
| 5 | [Git](Week05_Git/) | 로컬 및 원격 저장소 관리와 브랜치 병합 |
| 6 | [openFrameworks 기초](Week06_OpenFrameworks/) | 도형 그리기, 마우스 입력에 따른 브러시 이동, 프레임별 좌표 갱신 |

## 프로젝트

| 주차 | 프로젝트 | 구현 내용 |
| --- | --- | --- |
| 6~7 | [Waterfall](Project1_Waterfall/) | 선택한 점에서 떨어지는 물이 경사진 선분을 따라 흐르는 경로 계산 |
| 8~10 | [Tetris](Project2_Tetris/) | 블록 이동과 회전, 순위 관리, 두 추천 방식 비교와 자동 플레이 효율 측정 |
| 11~13 | [Maze](Project3_Maze/) | 미로 생성, DFS와 BFS 탐색 및 경로 시각화 |
| 최종 | [Adaptive Maze](FinalProject_AdaptiveMaze/) | 시작점과 도착점 지정, 9가지 탐색 방식 비교, 방문 순서 재생 |

## 최종 프로젝트 성능 평가

[Adaptive Maze](FinalProject_AdaptiveMaze/README.md#성능-평가)에서는 같은 미로에서 탐색 방식에 따라 실행 시간과 메모리 사용량이 얼마나 달라지는지 비교하였다. 12가지 유형의 미로 240개에서 시작점과 도착점을 고정하고 각 조건을 세 번씩 측정하였다.

| 측정 항목 | 비교 기준 | 측정 결과 | 감소율 |
| --- | --- | --- | ---: |
| DFS 평균 실행 시간 | 고정 순서 24가지 평균 3,531.55 µs | 맨해튼 DFS 2,012.72 µs | 43.0% |
| BFS 평균 실행 시간 | 맨해튼 BFS 4,021.22 µs | 양방향 BFS 2,764.22 µs | 31.3% |
| DFS 최대 메모리 사용량 평균 | 맨해튼 DFS 2,727 KiB | 방 단위 DFS 633 KiB | 76.8% |

맨해튼 DFS와 방 단위 DFS는 같은 순서로 방을 방문해 같은 경로를 찾았다.

양방향 BFS는 240개 중 125개에서 맨해튼 BFS보다 빨랐다. 전체 평균에는 1,000×1,000 미로 12개의 영향이 컸다. 나머지 228개에서는 양방향 BFS의 평균 실행 시간이 5.3% 더 길었다.

## 실행 환경과 검증

1주차 스크립트는 Bash에서 실행한다. C와 C++ 콘솔 프로그램은 각 폴더에서 `make`로 빌드한다. 그래픽 실습에는 openFrameworks를 사용하며 Maze와 Adaptive Maze의 메뉴는 Windows API로 구현하였다.

Linux 자동 검사에는 Bash, GNU Make, GCC, G++, Python 3와 ncurses 개발 패키지가 필요하다. 저장소 최상위 폴더에서 다음 명령을 실행한다.

```bash
bash tests/run.sh
```

| 대상 | 검사 항목 |
| --- | --- |
| [주차별 실습](tests/check.py) | 연락처 검색, 파일명 변환, 문단 정렬, 페이지 번호 집계 504건과 32비트 부호 있는 정수 최댓값 1건 |
| [자료구조와 Waterfall](tests/logic.cpp) | 객체 복사, 자료구조별 삭제 순서, 물의 이동 경로와 입력 오류 처리 |
| [Tetris](tests/board.c) | 블록 배치, 순위 등록과 삭제, [추천 결과 비교](tests/check.py) |
| [Maze](Project3_Maze/) | 7가지 크기로 생성한 미로 70개의 연결성 및 DFS와 BFS의 경로 일치 여부 |
| [Adaptive Maze](tests/adaptive_maze.cpp) | 경로 유효성, 최단 거리, [모드 전환과 재생](tests/maze/playback.cpp), [성능 측정값 집계](tests/maze/test_measurements.py) |

Linux에서 위 검사를 모두 통과하였다. [Adaptive Maze의 화면 표시와 메뉴 동작](FinalProject_AdaptiveMaze/README.md#windows-화면과-메뉴)은 Windows에서 확인하였다.
