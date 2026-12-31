# 2주차 실습. C 프로그램 빌드와 디버깅

## 빌드 방법

`make -C`로 각 실습의 Makefile이 있는 디렉터리를 지정한다.

```bash
make -C Build
make -C Debug
make -C Format
```

## 실행 파일

| 실습 | 실행 파일 | 확인 사항 |
| --- | --- | --- |
| [분할 컴파일](Build/) | `Build/exefile2` | 목적 파일 세 개를 하나의 실행 파일로 링크 |
| [나눗셈](Debug/) | `Debug/gdb1`, `Debug/gdb2` | 형 변환 시점에 따른 계산 결과 |
| [문단 정렬](Format/) | `Format/main` | 입력 파일의 문단 구분과 줄 길이 |
