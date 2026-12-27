/** Push every opening bracket; every closing bracket must match the one on top, which is popped. */
#include "brackets.h"

#include <string.h>

#include "stack.h"

static int pair(char open, char close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}

int balanced(const char *text) {
    Stack open;                     /* holds the address of each opening bracket in text */
    if (!create(&open, (int) strlen(text) + 1)) {
        return 0;
    }
    int ok = 1;
    for (const char *p = text; ok && *p != '\0'; p++) {
        if (*p == '(' || *p == '[' || *p == '{') {
            push(&open, p);
        } else if (*p == ')' || *p == ']' || *p == '}') {
            const void *opened;
            ok = pop(&open, &opened) == STATUS_OK && pair(*(const char *) opened, *p);
        }
    }
    ok = ok && is_empty(&open);     /* anything still open was never closed */
    destroy(&open);
    return ok;
}
