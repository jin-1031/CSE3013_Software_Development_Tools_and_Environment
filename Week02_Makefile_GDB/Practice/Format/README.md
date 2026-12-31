# 2주차 실습. 텍스트 문단 정렬

[main.c](main.c)는 파일을 한 줄씩 읽고 빈 줄이나 들여쓰기에서 문단을 구분한다. [String_Manipulation.c](String_Manipulation.c)는 줄 끝의 공백을 제거하고 단어의 길이를 계산한다. [Output.c](Output.c)는 다음 단어와 공백을 더했을 때 한 줄의 길이가 72바이트를 넘으면 줄을 바꾼다. 72바이트보다 긴 단어는 중간에서 자르지 않는다.

## 실행 예시

```bash
make
printf 'one  \ntwo\n\nthree\n' > input.txt
./main input.txt
```

첫 두 줄은 `one two`로 합쳐지고 빈 줄 다음에 `three`가 출력된다. 한글 등 여러 바이트를 쓰는 문자는 화면 폭과 계산한 길이가 다를 수 있다.
