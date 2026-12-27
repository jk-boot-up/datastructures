/**
 * Follows one document in a text editor: typing, undoing, redoing, and checking its brackets.
 */
#include <stdio.h>

#include "brackets.h"
#include "costs.h"
#include "stack.h"

/** One change made in the editor: a type of our own, to show that the stack holds any type. */
typedef struct {
    const char *action;
    int position;
} Edit;

static const Edit EDITS[] = {{"type (", 0}, {"type a", 1}, {"bold", 1}, {"type ]", 2}};

static void print_edit(const void *element) {
    const Edit *e = element;
    printf("%s at %d", e->action, e->position);
}

static int equal_int(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

#define EDIT(i) (&EDITS[i])

static void show(const char *label, const Stack *s) {
    printf("  %s", label);
    display(s, print_edit);
    printf("\n");
}

int main(void) {
    printf("An editor that undoes the wrong thing\n");
    printf("  edits so far:");
    for (int i = 0; i < 4; i++) {
        printf(i > 0 ? ", " : " ");
        print_edit(EDIT(i));
    }
    printf("\n  taking the oldest edit first would undo \"");
    print_edit(EDIT(0));
    printf("\"\n  undo has to take back the newest edit first: \"");
    print_edit(EDIT(3));
    printf("\"\n");

    printf("\nKeeping the edits on a stack\n");
    Stack undo, redo;
    if (!create(&undo, 5) || !create(&redo, 5)) {
        return 1;
    }
    printf("  an empty stack: top = %d, capacity %d\n", undo.top, undo.capacity);
    for (int i = 0; i < 4; i++) {
        push(&undo, EDIT(i));
    }
    show("after 4 pushes: ", &undo);
    printf("  top = %d: the index of the newest edit\n", undo.top);

    printf("\nUndo, and undo again\n");
    const void *edit;
    pop(&undo, &edit);
    push(&redo, edit);
    printf("  pop gives ");
    print_edit(edit);
    printf(": top is now %d\n", undo.top);
    pop(&undo, &edit);
    push(&redo, edit);
    peek(&undo, &edit);
    printf("  peek gives ");
    print_edit(edit);
    printf(": nothing is removed\n");
    show("undo stack: ", &undo);

    printf("\nChanging your mind: redo\n");
    show("each undone edit was pushed on a second stack: ", &redo);
    pop(&redo, &edit);
    push(&undo, edit);
    show("redo pops it there and pushes it back here: ", &undo);

    printf("\nNothing left to undo, and no room for more\n");
    while (!is_empty(&undo)) {
        pop(&undo, &edit);
    }
    printf("  pop on an empty stack: %s\n", pop(&undo, &edit) == STATUS_UNDERFLOW ? "underflow" : "ok");
    while (!is_full(&undo)) {
        push(&undo, EDIT(1));
    }
    printf("  push on a full stack: %s\n", push(&undo, EDIT(1)) == STATUS_OVERFLOW ? "overflow" : "ok");
    destroy(&undo);
    destroy(&redo);

    printf("\nAre the brackets in the document right?\n");
    const char *texts[] = {"(a[1] + b)", "(a]", "((a)", "a)"};
    for (int i = 0; i < 4; i++) {
        printf("  %s balanced: %s\n", texts[i], balanced(texts[i]) ? "true" : "false");
    }
    printf("  the last bracket opened must be the first one closed: a stack again\n");

    printf("\nOne stack, any type\n");
    printf("  the editor pushed addresses of Edit structs; the bracket checker pushed addresses of chars\n");
    printf("  the stack never knows which: reading an address back as the wrong type compiles, and goes wrong\n");
    printf("  the elements must outlive the stack: it keeps %zu-byte addresses, not copies\n", sizeof(void *));

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int numbers[N];
    static long looks[N];
    Stack big;
    if (!create(&big, N)) {
        return 1;
    }
    for (int i = 0; i < N; i++) {
        numbers[i] = i;
        push(&big, &numbers[i]);
    }
    for (int i = 0; i < N; i++) {
        looks[i] = search(&big, &numbers[i], equal_int) + 1;    /* 0 below the top took 1 look */
    }
    destroy(&big);
    printf("  push, pop and peek: 1 step in the best, average and worst case\n");
    print_costs("search among 1,000", looks, N, "looks; a stack is not made for searching");
    printf("  space: one array of the capacity, O(n), whether the stack is full or empty\n");
    printf("  already in C: nothing; the standard library has no stack, so C programs write this one\n");
    return 0;
}
