# 텍스트 문단 정렬

[main.c](main.c)는 파일을 한 줄씩 읽고 빈 줄이나 들여쓰기에서 문단을 구분한다. [String_Manipulation.c](String_Manipulation.c)는 줄 끝의 공백을 제거하고 단어의 길이를 계산한다. [Output.c](Output.c)는 다음 단어가 72바이트를 넘기면 줄을 바꾼다. 단어 자체가 제한보다 길면 한 줄에 그대로 출력한다.

```bash
make
printf 'one  \ntwo\n\nthree\n' > input.txt
./main input.txt
```

첫 두 줄은 `one two`로 합쳐지고 빈 줄 다음에 `three`가 출력된다. 한글 등 여러 바이트를 쓰는 문자는 화면 폭과 계산한 길이가 다를 수 있다.
