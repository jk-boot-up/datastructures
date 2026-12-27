/** Follows someone looking through holiday photos: next, previous, and deleting the bad ones. */
#include <stdio.h>
#include <string.h>

#include "child.h"
#include "costs.h"
#include "doubly_linked_list.h"

/** One photo: a type of our own, to show that the list holds any type. */
typedef struct {
    const char *name;
    int megabytes;
} Photo;

static const Photo BEACH = {"beach", 4}, HARBOUR = {"harbour", 5}, BLURRY = {"blurry", 3}, SUNSET = {"sunset", 6},
    AIRPORT = {"airport", 2}, LUNCH = {"lunch", 1};

static void print_photo(const void *element) {
    const Photo *p = element;
    printf("%s (%dMB)", p->name, p->megabytes);
}

static int equal_photo(const void *a, const void *b) {
    const Photo *x = a, *y = b;
    return strcmp(x->name, y->name) == 0 && x->megabytes == y->megabytes;
}

static void print_int(const void *element) {
    printf("%d", *(const int *) element);
}

static int equal_int(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static void show(const char *label, const DoublyLinkedList *list) {
    printf("  %s", label);
    display(list, print_photo);
    printf("\n");
}

static void count_a_million(void) {
    DoublyLinkedList big;
    create(&big);
    for (int i = 0; i < 1000000; i++) {
        insert_at_end(&big, "x");
    }
    printf("  counted %d\n", count(&big));
    destroy(&big);
}

int main(void) {
    printf("A viewer that can only go forwards\n");
    printf("  beach, harbour, blurry, sunset: next is one step\n");
    printf("  with next pointers only, previous means walking again from the first photo\n");

    printf("\nA pointer each way\n");
    DoublyLinkedList album;
    create(&album);
    insert_at_end(&album, &BEACH);
    insert_at_end(&album, &HARBOUR);
    insert_at_end(&album, &BLURRY);
    insert_at_end(&album, &SUNSET);
    show("", &album);
    const struct node *shown = album.head;
    printf("  showing ");
    print_photo(shown->data);
    shown = shown->next;
    printf("; next is ");
    print_photo(shown->data);
    shown = shown->prev;
    printf("; previous is ");
    print_photo(shown->data);
    printf(" again: 1 step each\n  from the last photo back: ");
    display_backward(&album, print_photo);
    printf("\n");

    printf("\nThe bad photo goes\n");
    const void *gone;
    delete_by_key(&album, &BLURRY, equal_photo);
    show("harbour and sunset now point at each other: ", &album);
    delete_at_end(&album, &gone);
    printf("  delete_at_end gives ");
    print_photo(gone);
    printf(": 1 step, because tail knows the node before it\n");

    printf("\nPhotos added anywhere\n");
    insert_at_beginning(&album, &AIRPORT);
    insert_at_position(&album, 2, &LUNCH);
    show("airport first, lunch at position 2: ", &album);
    printf("  search finds lunch at %d, and blurry at %d\n", search(&album, &LUNCH, equal_photo),
           search(&album, &BLURRY, equal_photo));
    reverse(&album);
    show("newest first, with every pair of pointers swapped: ", &album);

    printf("\nThe last photo\n");
    while (album.head != album.tail) {
        delete_at_beginning(&album, &gone);
    }
    show("one photo is both head and tail: ", &album);
    delete_at_end(&album, &gone);
    printf("  delete_at_end on an empty album: %s\n",
           delete_at_end(&album, &gone) == STATUS_UNDERFLOW ? "underflow" : "ok");

    printf("\nHow deep the calls go\n");
    printf("  a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none\n");
    printf("  counting a list of 1,000,000: %s\n", run_in_child(count_a_million));

    printf("\nOne list, any type\n");
    static const int sizes[] = {4, 5, 6};
    DoublyLinkedList numbers;
    create(&numbers);
    for (int i = 0; i < 3; i++) {
        insert_at_end(&numbers, &sizes[i]);
    }
    printf("  the same list holding addresses of ints: ");
    display(&numbers, print_int);
    printf("\n");
    destroy(&numbers);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int keys[N];
    static long looks[N];
    DoublyLinkedList big;
    create(&big);
    for (int i = 0; i < N; i++) {
        keys[i] = i;
        insert_at_end(&big, &keys[i]);
    }
    for (int i = 0; i < N; i++) {
        looks[i] = search(&big, &keys[i], equal_int) + 1;
    }
    destroy(&big);
    printf("  insert or delete at either end: 1 step in the best, average and worst case\n");
    print_costs("search, and delete by key, among 1,000", looks, N, "nodes");
    printf("  space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk\n");
    printf("  already in C: nothing; the standard library has no linked list\n");
    return 0;
}
