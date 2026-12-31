# 정수 나눗셈과 실수 나눗셈

두 프로그램은 0부터 4까지 반복하며 `i / 2 + i`를 계산한다. [gdb1.c](gdb1.c)에서는 정수끼리 나눈 뒤 결과를 double에 저장한다. [gdb2.c](gdb2.c)에서는 나누기 전에 i를 double로 변환한다. i가 1일 때 두 프로그램의 출력은 각각 1.0과 1.5이다.

```bash
make
./gdb1
./gdb2
gdb ./gdb1
```

GDB에서 `break main`, `run`을 실행하고 `next`로 대입문을 통과한 뒤 `print i`와 `print num`으로 두 값을 비교한다.
