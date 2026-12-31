# 분할 컴파일과 링크

[Makefile](Makefile)은 main.c, film.c, director.c를 각각 목적 파일로 컴파일한 뒤 exefile2로 링크한다. 실행문은 main.c에만 있다. film.c와 director.c는 개별 컴파일 과정을 확인하기 위한 파일이다.

```bash
make
./exefile2
make clean
```

실행 결과는 `hello world!`이다.
