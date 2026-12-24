# C void 포인터와 비교 함수

> 2026-12-24

## 한 줄 요약

`qsort`의 비교 함수는 **원소 타입에 `*`를 하나 붙여 캐스팅하고, 맨 앞의 `*`로 꺼낸다.**

## 값과 주소

| 식 | 뜻 |
|---|---|
| `(int *)p` | 주소 (타입만 알려 줌) |
| `*(int *)p` | 그 주소에 있는 값 |
| `((int *)p)[1]` | 한 칸 옆의 값 |
| `*(int *)p + 1` | 값을 꺼낸 뒤 1을 더함 |
| `*((int *)p + 1)` | 주소를 한 칸 옮긴 뒤 값을 꺼냄 |

- 왼쪽과 오른쪽의 짝을 맞춘다: `int x = *(int *)a;`, `int *x = (int *)a;`
- `[]`는 캐스팅보다 먼저 계산되므로 괄호가 필요하다.

## 비교 함수 정리

| 배열 | `x` 선언 | 비교 |
|---|---|---|
| `int arr[]` | `int x = *(int *)a;` | `(x > y) - (x < y)` |
| `double arr[]` | `double x = *(double *)a;` | `(x > y) - (x < y)` |
| `char arr[]` | `char x = *(char *)a;` | `x - y` |
| `char *arr[]` | `char *x = *(char **)a;` | `strcmp(x, y)` |
| `char arr[][10]` | `char *x = (char *)a;` | `strcmp(x, y)` |
| `int arr[][4]` | `int *x = (int *)a;` | `x[COL]`끼리 비교 |

위 식은 오름차순이다. 내림차순은 `x`와 `y`의 자리를 바꾼다.

## `char *arr[]`과 `char arr[][10]`의 차이

둘 다 `strcmp`에 첫 글자의 주소를 넘기지만, 꺼내는 방법이 다르다.

- `char arr[][10]`: `a`번지에 **글자가 바로** 있다 → `(char *)a`
- `char *arr[]`: `a`번지에 **글자의 주소**가 있다 → `*(char **)a`

`void *`로 들어오기 때문에 틀려도 컴파일러가 알려 주지 않는다. 배열 선언을 보고 직접 맞춰야 한다.

## 2차원 배열을 특정 열 기준으로 내림차순 정렬

```c
#define COL 2

int compCol(const void *a, const void *b) {
    const int *x = (const int *)a;
    const int *y = (const int *)b;
    return (x[COL] < y[COL]) - (x[COL] > y[COL]);
}

qsort(arr, n, sizeof(arr[0]), compCol);   // 원소 크기 = 한 행
```

행 전체가 같이 움직이는 것은 `sizeof(arr[0])`이 한 행의 크기이기 때문이다.

## strcmp

- `strcmp(a, b)`는 문자열 **두 개**를 받아 음수 / 0 / 양수를 돌려준다.
- 같은지 확인할 때는 `strcmp(a, b) == 0`
- 문자 하나는 `strcmp`가 아니라 `c == 'a'`로 비교한다.

## 내가 틀린 부분

- `*(int*)arr[1]` → 함수 안에서는 `arr`이 안 보이고 괄호도 필요하다. `((int *)p)[1]`
- `*(int *)p + 1`을 주소 이동으로 봤다 → `*`가 먼저라서 **값에** 1을 더한다.
- `int *a = int* x;` → 매개변수가 오른쪽이고, 값을 받으므로 `int x = *(int *)a;`
- 내림차순에 `x - y`를 썼다 → `x - y`는 오름차순이다.
- `double` 비교에 `*`가 필요 없다고 생각했다 → 자리를 바꾸는 것은 `qsort`이고, `comp`는 값을 비교하므로 필요하다.
- `compDouble`에서 `x`, `y`를 만들고도 `a > b`로 **주소**를 비교했다.
- `strcmp(x) - strcmp(y)` → `strcmp(x, y)` 한 번이면 된다. 빼는 모양은 `strlen`이다.

## 주의

- `double`에서 `return x - y;`는 안 된다. 반환 타입이 `int`라서 0.5가 0이 된다.
- `int`에서 `x - y`는 값이 크면 범위를 넘을 수 있다.
