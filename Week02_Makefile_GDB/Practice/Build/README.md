# 2주차 실습. 분할 컴파일과 링크

[Makefile](Makefile)은 `main.o`, `film.o`, `director.o`를 링크하여 `exefile2`를 생성한다. 출력 코드는 [main.c](main.c)에만 작성하였다. 나머지 두 파일은 각각 독립적으로 컴파일하는 과정을 확인하기 위해 두었다.

## 실행 예시

```bash
make
./exefile2
make clean
```

프로그램은 `hello world!`를 출력한다. `make clean`은 실행 파일과 목적 파일, 헤더 의존성 파일을 삭제한다.
