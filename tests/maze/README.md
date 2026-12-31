# 미로 비교 실험

저장소 루트에서 Linux, Bash, GCC C++17, Python 3를 사용한다. 출력 접두사의 상위 폴더를 저장소 밖에 준비한다.

```bash
bash tests/run.sh
bash tests/maze/run.sh quick ../pilot
bash tests/maze/run.sh standard ../train
bash tests/maze/run.sh full ../evaluation
```

각 호출은 정확성 검사 후 CSV와 집계표를 생성한다. quick은 유형별 2개 입력을 2회 측정한다. standard는 시드 101~120을 10, 50, 100 크기에 순환 배정한다. full은 10001~10020 중 마지막 네 입력을 200, 200, 500, 1000으로 배정한다. 두 모드 모두 한 입력에서 각 정책을 한 번 예열하고 순서를 섞어 3회 측정한다. 시드별 좌표는 양쪽 모서리, 중앙 근처, 무작위 쌍, 우회가 필요한 위치를 순환한다. 규칙적인 격자와 장애물은 시드에 따라 구조가 달라지지 않는다.

- n, edges, dead, cross, corridor, degree, cycles는 방 수, 간선 수, 차수 1 및 3 이상 비율, 통로당 간선 수, 평균 차수, 독립 순환 수다.
- D와 B는 원본 맨해튼 DFS와 BFS다. 숫자는 위·오른쪽·아래·왼쪽을 0~3으로 둔 고정 순열이다. best와 worst는 각 측정에서 가장 빠르고 느린 고정 순서이며 single은 전체 평균 기준 단일 순서다.
- total은 호출부터 반환까지의 μs다. 입력 생성, 독립 BFS, 검증과 출력을 제외한다. bytes는 동적 할당 요청 크기의 동시 최대치로 입력과 스택은 제외한다. alloc은 할당 횟수다. 단일 스레드의 C++ 할당 계측 비용이 포함된다.
- rooms는 발견한 방 수, expanded는 처리한 정점, checks는 조사한 방향 슬롯, back은 DFS 후퇴 횟수, peak는 최대 대기 원소 수다. work는 확장과 선행 조사 횟수의 합이며 CPU 명령 수와 다르다. 원본은 방문 간선으로 대기열을 복원한다.
- ratio는 최단 거리가 양수인 입력의 경로 길이 배율이다. stretch는 이 중 순환이 있는 입력에 한정한다. reach는 경로 존재 비율이며 잘못된 판정이나 경로가 나오면 측정을 중단한다. wins, gain, saving은 base 대비 동일 입력 승률, 평균 시간 감소율, 평균 공간 절감률이다.
