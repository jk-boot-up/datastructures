/** Every behaviour the singly linked list must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "singly_linked_list.h"

static int equal_text(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h"};

/* The list spells this word, one letter in each node. */
static int spells(const struct node *head, const char *word) {
    for (; head != NULL && *word != '\0'; head = head->next, word++) {
        if (*(const char *) head->data != *word) {
            return 0;
        }
    }
    return head == NULL && *word == '\0';
}

static void elements_join_at_both_ends_and_between(void) {
    struct node *list = NULL;
    CHECK_INT(count(list), 0);
    insert_at_end(&list, "b");
    insert_at_beginning(&list, "a");
    insert_at_end(&list, "d");
    CHECK_INT(insert_at_position(&list, 2, "c"), STATUS_OK);
    CHECK_INT(insert_at_position(&list, 4, "e"), STATUS_OK);
    CHECK_INT(insert_at_position(&list, 0, "z"), STATUS_OK);
    CHECK(spells(list, "zabcde"));
    CHECK_INT(count(list), 6);
    CHECK_INT(insert_at_position(&list, 7, "x"), STATUS_OUT_OF_RANGE);
    CHECK_INT(insert_at_position(&list, -1, "x"), STATUS_OUT_OF_RANGE);
    destroy(&list);
    CHECK(list == NULL);
}

static void elements_leave_from_both_ends(void) {
    struct node *list = NULL;
    const void *v;
    insert_at_end(&list, "a");
    insert_at_end(&list, "b");
    insert_at_end(&list, "c");
    delete_at_end(&list, &v);
    CHECK_STR(v, "c");
    delete_at_beginning(&list, &v);
    CHECK_STR(v, "a");
    delete_at_end(&list, &v);
    CHECK_STR(v, "b");
    CHECK_INT(delete_at_end(&list, &v), STATUS_UNDERFLOW);
    CHECK_INT(delete_at_beginning(&list, &v), STATUS_UNDERFLOW);
}

static void reversing_works_for_every_small_length(void) {
    const char *expected[] = {"", "a", "ba", "cba", "dcba"};
    for (int n = 0; n < 5; n++) {
        struct node *list = NULL;
        for (int i = 0; i < n; i++) {
            insert_at_end(&list, LETTERS[i]);
        }
        reverse(&list);
        CHECK(spells(list, expected[n]));
        destroy(&list);
    }
}

static void it_behaves_like_an_array_on_random_work(void) {
    static int expected[3001];
    int n = 0;
    struct node *list = NULL;
    srand(13);
    for (int i = 0; i < 3000; i++) {
        int v = rand() % 8, at = 0;
        while (at < n && expected[at] != v) {
            at++;
        }
        switch (rand() % 4) {
            case 0:
            case 1: {
                int pos = rand() % (n + 1);
                CHECK_INT(insert_at_position(&list, pos, LETTERS[v]), STATUS_OK);
                memmove(&expected[pos + 1], &expected[pos], (size_t) (n - pos) * sizeof(int));
                expected[pos] = v;
                n++;
                break;
            }
            case 2:
                CHECK_INT(search(list, LETTERS[v], equal_text), at == n ? -1 : at);
                break;
            default:
                CHECK_INT(delete_by_key(&list, LETTERS[v], equal_text), at == n ? STATUS_NOT_FOUND : STATUS_OK);
                if (at < n) {
                    n--;
                    memmove(&expected[at], &expected[at + 1], (size_t) (n - at) * sizeof(int));
                }
        }
        CHECK_INT(count(list), n);
    }
    int i = 0;
    for (const struct node *node = list; node != NULL; node = node->next) {
        CHECK_STR(node->data, LETTERS[expected[i]]);
        i++;
    }
    destroy(&list);
}

void run_tests(void) {
    RUN(elements_join_at_both_ends_and_between);
    RUN(elements_leave_from_both_ends);
    RUN(reversing_works_for_every_small_length);
    RUN(it_behaves_like_an_array_on_random_work);
}
