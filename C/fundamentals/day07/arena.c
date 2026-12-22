#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

typedef struct {
    uint8_t *base;
    size_t   capacity;
    size_t   offset;
} Arena;

int arena_init(Arena *a, size_t capacity) {
    a->base = malloc(capacity);
    if (a->base == NULL) return -1;
    a->capacity = capacity;
    a->offset = 0;
    return 0;
    // TODO: base를 malloc으로 할당. 실패하면 -1, 성공하면 0을 반환
    //       capacity와 offset도 초기화
}

void *arena_alloc(Arena *a, size_t size, size_t align) {
    if (align == 0 || (align & (align - 1)) != 0) return NULL;
    uintptr_t cur = (uintptr_t)(a->base + a->offset);
    uintptr_t aligned = (cur + (align - 1)) & ~(align - 1);
    size_t new_offset = aligned - (uintptr_t)a->base;
    if (new_offset + size > a->capacity) return NULL;
    a->offset = new_offset + size;
    return a->base + new_offset;
    // TODO 1: align이 2의 거듭제곱이 아니면 NULL (힌트: 5일차, x & (x-1))
    // TODO 2: 현재 실제 주소 = (uintptr_t)(a->base + a->offset)
    // TODO 3: 그 주소를 align의 배수로 올림 (Q1의 방법 2)
    // TODO 4: 올린 주소를 다시 offset으로 바꿈 (올린 주소 - base)
    // TODO 5: 새 offset + size가 capacity를 넘으면 NULL
    // TODO 6: offset을 갱신하고, base + 새 offset 위치를 반환
}

void arena_reset(Arena *a) {
    a->offset = 0;
    // TODO
}

void arena_free(Arena *a) {
    free(a->base);
    a->base = NULL;
    // TODO: base를 free하고, 포인터를 NULL로 (6일차 습관)
}

int main(void) {
    Arena a;
    assert(arena_init(&a, 64) == 0);

    // [테스트 1] 정렬
    char   *p1 = arena_alloc(&a, 10, 1);
    double *p2 = arena_alloc(&a, sizeof(double), 8);
    int    *p3 = arena_alloc(&a, sizeof(int), 4);
    assert(p1 && p2 && p3);
    assert(((uintptr_t)p2 % 8) == 0);
    assert(((uintptr_t)p3 % 4) == 0);
    printf("p1 offset=%td, p2 offset=%td, p3 offset=%td\n",
           (uint8_t*)p1 - a.base, (uint8_t*)p2 - a.base, (uint8_t*)p3 - a.base);

    // [테스트 2] 겹치지 않는지
    *p2 = 3.14; *p3 = 42;
    assert(*p2 == 3.14 && *p3 == 42);

    // [테스트 3] 공간 부족
    assert(arena_alloc(&a, 1000, 8) == NULL);

    // [테스트 4] 잘못된 align
    assert(arena_alloc(&a, 4, 3) == NULL);

    // [테스트 5] reset 후 처음부터 다시
    arena_reset(&a);
    void *q = arena_alloc(&a, 4, 4);
    assert(q == a.base);

    arena_reset(&a);
    void *c1 = arena_alloc(&a, 1, 1);
    void *c2 = arena_alloc(&a, 64, 64);   // 캐시 라인(64바이트) 정렬
    printf("c1 offset=%td, c2 offset=%td\n", (uint8_t*)c1 - a.base, c2 ? (uint8_t*)c2 - a.base : -1);
    arena_free(&a);
    assert(a.base == NULL);
    printf("모든 테스트 통과\n");
    return 0;
}