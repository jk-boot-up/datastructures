/** Every behaviour the circular linked list must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "circular_linked_list.h"

static int equal_text(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h"};

/* One lap spells this word, and the lap really closes. */
static int spells(const struct node *tail, const char *word) {
    int n = (int) strlen(word);
    if (tail == NULL || n == 0) {
        return tail == NULL && n == 0;
    }
    const struct node *node = tail->next;
    for (int i = 0; i < n; i++) {
        if (*(const char *) node->data != word[i] || (node == tail) != (i == n - 1)) {
            return 0;
        }
        node = node->next;
    }
    return node == tail->next && count(tail) == n;
}

static void the_last_node_leads_back_to_the_first(void) {
    struct node *list = NULL;
    CHECK(spells(list, ""));
    CHECK_INT(search(list, "a", equal_text), -1);
    CHECK_INT(delete_by_key(&list, "a", equal_text), STATUS_NOT_FOUND);
    insert_at_end(&list, "b");
    CHECK(list->next == list);
    insert_at_end(&list, "c");
    insert_at_beginning(&list, "a");
    CHECK(spells(list, "abc"));
    rotate(&list);
    CHECK(spells(list, "bca"));
    destroy(&list);
    CHECK(list == NULL);
    rotate(&list);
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

static void it_behaves_like_an_array_on_random_work(void) {
    static char expected[3002];
    size_t n = 0;
    struct node *list = NULL;
    srand(19);
    for (int i = 0; i < 3000; i++) {
        int v = rand() % 8;
        char *found = strchr(expected, *LETTERS[v]);
        switch (rand() % 5) {
            case 0:
                insert_at_beginning(&list, LETTERS[v]);
                memmove(&expected[1], expected, n + 1);
                expected[0] = *LETTERS[v];
                n++;
                break;
            case 1:
                insert_at_end(&list, LETTERS[v]);
                expected[n++] = *LETTERS[v];
                expected[n] = '\0';
                break;
            case 2:
                rotate(&list);
                if (n > 0) {
                    char first = expected[0];
                    memmove(expected, &expected[1], n - 1);
                    expected[n - 1] = first;
                }
                break;
            case 3:
                CHECK_INT(search(list, LETTERS[v], equal_text), found == NULL ? -1 : found - expected);
                break;
            default:
                CHECK_INT(delete_by_key(&list, LETTERS[v], equal_text), found == NULL ? STATUS_NOT_FOUND : STATUS_OK);
                if (found != NULL) {
                    memmove(found, found + 1, strlen(found));
                    n--;
                }
        }
        CHECK(spells(list, expected));
    }
    destroy(&list);
}

void run_tests(void) {
    RUN(the_last_node_leads_back_to_the_first);
    RUN(elements_leave_from_both_ends);
    RUN(it_behaves_like_an_array_on_random_work);
}
