/** Every behaviour the doubly linked list must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "doubly_linked_list.h"

static int equal_text(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h"};

/* The list spells this word, one letter in each node, read forwards and read backwards. */
static int spells(const DoublyLinkedList *list, const char *word) {
    int n = (int) strlen(word);
    int i = 0;
    for (const struct node *node = list->head; node != NULL; node = node->next) {
        if (i == n || *(const char *) node->data != word[i]) {
            return 0;
        }
        i++;
    }
    if (i != n) {
        return 0;
    }
    for (const struct node *node = list->tail; node != NULL; node = node->prev) {
        i--;
        if (i < 0 || *(const char *) node->data != word[i]) {
            return 0;
        }
    }
    return i == 0 && count(list) == n;
}

static void elements_join_anywhere(void) {
    DoublyLinkedList list;
    create(&list);
    CHECK(spells(&list, ""));
    insert_at_end(&list, "b");
    insert_at_beginning(&list, "a");
    CHECK_INT(insert_at_position(&list, 2, "d"), STATUS_OK);
    CHECK_INT(insert_at_position(&list, 2, "c"), STATUS_OK);
    CHECK(spells(&list, "abcd"));
    CHECK_INT(insert_at_position(&list, 5, "x"), STATUS_OUT_OF_RANGE);
    CHECK_INT(insert_at_position(&list, -1, "x"), STATUS_OUT_OF_RANGE);
    destroy(&list);
    CHECK(list.head == NULL && list.tail == NULL);
}

static void elements_leave_from_both_ends(void) {
    DoublyLinkedList list;
    const void *v;
    create(&list);
    insert_at_end(&list, "a");
    insert_at_end(&list, "b");
    insert_at_end(&list, "c");
    delete_at_end(&list, &v);
    CHECK_STR(v, "c");
    delete_at_beginning(&list, &v);
    CHECK_STR(v, "a");
    CHECK(spells(&list, "b"));
    delete_at_end(&list, &v);
    CHECK_STR(v, "b");
    CHECK_INT(delete_at_end(&list, &v), STATUS_UNDERFLOW);
    CHECK_INT(delete_at_beginning(&list, &v), STATUS_UNDERFLOW);
}

static void both_directions_agree_on_random_work(void) {
    static char expected[3002];         /* the word the list should spell */
    int n = 0;
    DoublyLinkedList list;
    create(&list);
    srand(17);
    for (int i = 0; i < 2000; i++) {
        int v = rand() % 8;
        char *found = strchr(expected, *LETTERS[v]);
        switch (rand() % 5) {
            case 0:
            case 1: {
                int pos = rand() % (n + 1);
                insert_at_position(&list, pos, LETTERS[v]);
                memmove(&expected[pos + 1], &expected[pos], (size_t) (n - pos + 1));
                expected[pos] = *LETTERS[v];
                n++;
                break;
            }
            case 2:
                CHECK_INT(search(&list, LETTERS[v], equal_text), found == NULL ? -1 : found - expected);
                break;
            case 3:
                reverse(&list);
                for (int a = 0, b = n - 1; a < b; a++, b--) {
                    char t = expected[a];
                    expected[a] = expected[b];
                    expected[b] = t;
                }
                break;
            default:
                CHECK_INT(delete_by_key(&list, LETTERS[v], equal_text), found == NULL ? STATUS_NOT_FOUND : STATUS_OK);
                if (found != NULL) {
                    memmove(found, found + 1, strlen(found));
                    n--;
                }
        }
        CHECK(spells(&list, expected));
    }
    destroy(&list);
}

void run_tests(void) {
    RUN(elements_join_anywhere);
    RUN(elements_leave_from_both_ends);
    RUN(both_directions_agree_on_random_work);
}
