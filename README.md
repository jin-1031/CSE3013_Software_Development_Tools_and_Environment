# CSE3013 소프트웨어개발도구및환경실습

Bash와 AWK를 이용한 파일 처리부터 C와 C++ 프로그램의 빌드, 디버깅, 그래픽 응용 프로그램 개발까지 실습하였다. 최종 프로젝트에서는 3차 프로젝트의 미로 생성기와 파일 형식을 활용하여 탐색 방식에 따른 실행 시간, 메모리 사용량, 경로 길이를 비교하였다.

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

## 최종 프로젝트 성능 평가

[Adaptive Maze](FinalProject_AdaptiveMaze/)에서 시작점과 도착점을 지정하고 같은 미로에서 탐색 방식별로 방문한 통로와 최종 경로를 비교하였다. 성능 측정에는 12가지 유형의 미로 240개를 사용하였다. 각 입력에서 탐색 방식별로 한 번 예열한 뒤 세 번씩 측정하였다.

| 비교 항목 | 맨해튼 거리 기준 탐색 | 비교 대상 | 감소율 |
| --- | ---: | ---: | ---: |
| 최단 경로 탐색의 평균 실행 시간 | BFS 1,946.84 µs | 양방향 BFS 1,374.68 µs | 29.4% |
| DFS의 호출당 최대 동적 메모리 사용량 평균 | DFS 2,727 KiB | 방 단위 DFS 633 KiB | 76.8% |

양방향 BFS는 출발점과 도착점에서 각각 탐색을 시작하며 최단 경로를 보장한다. 방 단위 DFS는 부모 방향을 한 바이트로 저장하고, 맨해튼 DFS와 같은 순서로 방을 방문하여 같은 경로를 찾았다. [탐색 방식별 결과](FinalProject_AdaptiveMaze/README.md#성능-평가)에 실행 시간 분포와 최단 거리 대비 경로 길이를 정리하였다.

## 실행 환경과 검증 결과

1주차 스크립트는 Bash에서 실행한다. C와 C++ 콘솔 프로그램은 각 폴더에서 `make`로 빌드한다. 그래픽 실습에는 openFrameworks를 사용하며 두 미로 프로그램의 메뉴는 Windows API를 사용한다.

Linux에서 Bash, GNU Make, GCC, G++, Python 3, ncurses 개발 패키지를 설치한 뒤 저장소 루트에서 다음 명령을 실행한다.

```bash
bash tests/run.sh
```

| 대상 | 검증 내용 |
| --- | --- |
| [주차별 실습](tests/check.py) | 연락처 검색, 파일명 변환, 문단 정렬, 페이지 번호 집계 504건 |
| [Waterfall과 자료구조](tests/logic.cpp) | 물의 이동 경로, 잘못된 입력 처리, 객체 복사와 자료구조별 삭제 순서 |
| [Tetris](tests/board.c) | 블록 배치, 순위 관리 및 추천 결과 |
| [Maze](Project3_Maze/) | 7가지 크기로 생성한 미로 70개에서 모든 방이 연결되었고 DFS와 BFS 경로가 일치하였다. |
| [Adaptive Maze](tests/adaptive_maze.cpp) | 경로의 유효성과 최단 거리를 검사하고 [탐색 모드 전환과 재생](tests/maze/playback.cpp)을 확인하였다. |

자동 검사는 그래픽 화면과 Windows 메뉴를 제외한 프로그램 동작을 대상으로 한다. 최종 프로젝트의 [Windows 실행 결과](FinalProject_AdaptiveMaze/README.md#실행-검증)는 별도로 기록하였다.
