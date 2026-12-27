/** The stack's operations. Only display and search look below the top. */
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int create(Stack *s, int capacity) {
    s->arr = malloc((size_t) capacity * sizeof *s->arr);
    s->capacity = capacity;
    s->top = -1;
    return s->arr != NULL;
}

void destroy(Stack *s) {
    free(s->arr);
    s->arr = NULL;
    s->capacity = 0;
    s->top = -1;
}

int is_empty(const Stack *s) {
    return s->top == -1;
}

int is_full(const Stack *s) {
    return s->top == s->capacity - 1;
}

/** Push: moves top up one place and stores the element there. O(1) in every case. */
Status push(Stack *s, const char *value) {
    if (is_full(s)) {
        return STATUS_OVERFLOW;
    }
    s->top++;
    s->arr[s->top] = value;
    return STATUS_OK;
}

/** Pop: takes the top element and moves top down one place. O(1) in every case. */
Status pop(Stack *s, const char **value) {
    if (is_empty(s)) {
        return STATUS_UNDERFLOW;
    }
    *value = s->arr[s->top];
    s->top--;
    return STATUS_OK;
}

/** Peek: the top element, left where it is. O(1) in every case. */
Status peek(const Stack *s, const char **value) {
    if (is_empty(s)) {
        return STATUS_UNDERFLOW;
    }
    *value = s->arr[s->top];
    return STATUS_OK;
}

/** Search from the top down. Best case O(1), at the top; average and worst case O(n). */
int search(const Stack *s, const char *key) {
    for (int i = s->top; i >= 0; i--) {
        if (strcmp(s->arr[i], key) == 0) {
            return s->top - i;
        }
    }
    return -1;
}

/** Display: every element from the bottom to the top. O(n). */
void display(const Stack *s) {
    printf("[");
    for (int i = 0; i <= s->top; i++) {
        printf("%s", i > 0 ? ", " : "");
        printf("%s", s->arr[i]);
    }
    printf(is_empty(s) ? "]" : " <- top]");
}
