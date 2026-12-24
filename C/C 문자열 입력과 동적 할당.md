# C 문자열 입력과 동적 할당

> 2026-12-24

## 한 줄 요약

공백이 있는 문장은 **`fgets`**로 읽고, 길이에 맞춰 저장하려면 **`malloc(strlen(temp) + 1)`** 후 `strcpy`한다.

## 입력 함수 비교

입력이 `hello world`일 때

| 함수 | 읽는 범위 | 줄바꿈(`\n`) |
|---|---|---|
| `scanf("%s", s)` | `hello` (공백 전까지) | 입력에 남김 |
| `gets(s)` | 한 줄 전체 | 읽고 버림 |
| `fgets(s, sizeof(s), stdin)` | 한 줄 전체 (크기 제한) | `s`에 같이 저장 |

`gets`는 배열 크기를 몰라서 위험하다. C11 표준에서 빠졌으므로 쓰지 않는다.

## N을 읽고 문자열을 읽을 때

`scanf`는 숫자만 읽고 뒤의 `\n`을 남긴다. 버리지 않으면 `fgets`가 빈 줄을 읽는다.

```c
scanf("%d", &n);
getchar();                          // 남은 \n 버리기
fgets(s, sizeof(s), stdin);
s[strcspn(s, "\n")] = '\0';         // 끝의 \n 제거
```

## strcpy

```c
strcpy(받는 곳, 원본);
```

- 배열에는 `=`로 문자열을 넣을 수 없다. (선언할 때만 가능)
- `'\0'`까지 복사하므로 받는 곳은 **글자 수 + 1칸** 이상이어야 한다.
- `char *arr[]`처럼 주소를 담은 배열은 `=`로 주소만 바꾸면 된다.

## 파일에서 읽어 길이만큼 할당하기

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return 1;

    int n;
    char temp[1000];
    fscanf(fp, "%d", &n);
    fgetc(fp);                                    // 남은 \n 버리기

    char **str = (char **)malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        fgets(temp, sizeof(temp), fp);
        temp[strcspn(temp, "\n")] = '\0';
        str[i] = (char *)malloc(strlen(temp) + 1);
        strcpy(str[i], temp);
    }
    fclose(fp);

    for (int i = 0; i < n; i++) printf("%s\n", str[i]);

    for (int i = 0; i < n; i++) free(str[i]);     // 안쪽부터 해제
    free(str);
    str = NULL;
    return 0;
}
```

## malloc 캐스팅

칸 하나에 넣을 타입에 `*`를 하나 붙인다.

| 할당하는 것 | 칸 하나 | 캐스팅 |
|---|---|---|
| `str` | `char *` | `(char **)` |
| `str[i]` | `char` | `(char *)` |

## 내가 틀린 부분

- `malloc(n, size)` → `malloc(n * sizeof(char *))`. 인자를 두 개 받는 것은 `calloc`이다.
- `strlen(temp+1)` → `strlen(temp) + 1`. 괄호 위치 때문에 2칸이 모자란다.
- `gets(temp)`로 파일을 읽으려고 했다 → `gets`는 키보드 입력만 읽는다. `fgets(temp, sizeof(temp), fp)`
