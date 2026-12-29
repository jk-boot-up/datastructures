/** Every behaviour the list must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "persistent_list.h"

static const char *const LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h", "x"};

/** Checks the values of a list, which are one letter each. */
static void check_list(const PersistentList *list, const char *expected) {
    int n = 0;
    for (const struct node *node = list->head; node != NULL && expected[n] != '\0'; node = node->next) {
        CHECK_INT(*(const char *) node->value, expected[n]);
        n++;
    }
    CHECK_INT(n, (int) strlen(expected));
    CHECK_INT(list->size, n);
}

static void check_and_release(Status status, PersistentList *list, const char *expected) {
    CHECK_INT(status, STATUS_OK);
    check_list(list, expected);
    release(list);
}

/** Makes the list a, b, c, d. */
static void make_abcd(PersistentList *list) {
    create(list);
    for (int i = 3; i >= 0; i--) {
        PersistentList longer;
        CHECK_INT(with_first(list, LETTERS[i], &longer), STATUS_OK);
        release(list);
        *list = longer;
    }
}

static void every_change_leaves_the_old_list_as_it_was(void) {
    PersistentList list, other;
    make_abcd(&list);
    check_and_release(with_first(&list, "x", &other), &other, "xabcd");
    check_and_release(without_first(&list, &other), &other, "bcd");
    check_and_release(with_value(&list, 2, "x", &other), &other, "abxd");
    check_and_release(with_inserted(&list, 2, "x", &other), &other, "abxcd");
    check_and_release(with_inserted(&list, 4, "x", &other), &other, "abcdx");
    check_and_release(without(&list, 2, &other), &other, "abd");
    check_and_release(without(&list, 3, &other), &other, "abc");
    check_list(&list, "abcd");
    CHECK_STR((const char *) get(&list, 2), "c");
    release(&list);
}

static void all_nodes_behind_the_change_are_shared(void) {
    PersistentList list, longer, changed;
    make_abcd(&list);
    CHECK_INT(with_first(&list, "x", &longer), STATUS_OK);
    CHECK_INT(with_value(&list, 1, "x", &changed), STATUS_OK);
    CHECK(longer.head->next == list.head);
    CHECK(changed.head->next->next == list.head->next->next);
    CHECK(changed.head != list.head);
    CHECK_INT(list.head->users, 2);
    release(&list);                         /* the shared nodes stay as long as somebody needs them */
    check_list(&longer, "xabcd");
    release(&longer);
    check_list(&changed, "axcd");
    CHECK_INT(changed.head->next->next->users, 1);
    release(&changed);
}

static void an_empty_list_can_grow(void) {
    PersistentList empty, one, other;
    create(&empty);
    CHECK_INT(without_first(&empty, &other), STATUS_NO_SUCH_PLACE);
    CHECK_INT(without(&empty, 0, &other), STATUS_NO_SUCH_PLACE);
    CHECK(get(&empty, 0) == NULL);
    CHECK_INT(with_inserted(&empty, 0, "a", &one), STATUS_OK);
    check_list(&one, "a");
    check_and_release(without(&one, 0, &other), &other, "");
    release(&one);
}

static void places_outside_are_refused(void) {
    PersistentList list, other;
    make_abcd(&list);
    CHECK(get(&list, 4) == NULL);
    CHECK_INT(with_value(&list, -1, "x", &other), STATUS_NO_SUCH_PLACE);
    CHECK_INT(with_value(&list, 4, "x", &other), STATUS_NO_SUCH_PLACE);
    CHECK_INT(with_inserted(&list, 5, "x", &other), STATUS_NO_SUCH_PLACE);
    release(&list);
}

static void every_earlier_list_stays_right_in_random_work(void) {
    enum { LISTS = 1000 };
    static PersistentList lists[LISTS + 1];
    static char expected[LISTS + 1][LISTS + 2];
    srand(94);
    create(&lists[0]);
    for (int i = 1; i <= LISTS; i++) {
        int from = rand() % i, letter = rand() % 9, size = lists[from].size, place = rand() % (size + 1);
        const PersistentList *old = &lists[from];
        char *text = expected[i];
        memcpy(text, expected[from], sizeof expected[from]);
        if (place == size || rand() % 3 == 0) {
            CHECK_INT(with_inserted(old, place, LETTERS[letter], &lists[i]), STATUS_OK);
            memmove(text + place + 1, text + place, (size_t) (size - place));
            text[place] = LETTERS[letter][0];
        } else if (rand() % 2 == 0) {
            CHECK_INT(with_value(old, place, LETTERS[letter], &lists[i]), STATUS_OK);
            text[place] = LETTERS[letter][0];
        } else {
            CHECK_INT(without(old, place, &lists[i]), STATUS_OK);
            memmove(text + place, text + place + 1, (size_t) (size - place));
        }
    }
    for (int i = 0; i <= LISTS; i++) {      /* each is still right when those before it have gone */
        check_list(&lists[i], expected[i]);
        release(&lists[i]);
    }
}

void run_tests(void) {
    RUN(every_change_leaves_the_old_list_as_it_was);
    RUN(all_nodes_behind_the_change_are_shared);
    RUN(an_empty_list_can_grow);
    RUN(places_outside_are_refused);
    RUN(every_earlier_list_stays_right_in_random_work);
}
