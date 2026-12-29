/** Every behaviour the set must have, including its edge cases. */
#include <stdlib.h>

#include "bit_set.h"
#include "check.h"

static void bits_go_on_and_off(void) {
    static const int NUMBERS[] = {0, 63, 64, 127, 128, 129};
    BitSet set;
    CHECK_INT(create(&set, 130), STATUS_OK);
    for (int i = 0; i < 6; i++) {
        CHECK(!contains(&set, NUMBERS[i]));
        CHECK_INT(add(&set, NUMBERS[i]), STATUS_OK);
        CHECK_INT(add(&set, NUMBERS[i]), STATUS_OK);
        CHECK(contains(&set, NUMBERS[i]));
    }
    CHECK_INT(count(&set), 6);
    CHECK_INT(take_out(&set, 64), STATUS_OK);
    CHECK_INT(take_out(&set, 64), STATUS_OK);
    CHECK(!contains(&set, 64));
    CHECK(contains(&set, 63));
    CHECK_INT(count(&set), 5);
    destroy(&set);
}

static void numbers_outside_are_refused(void) {
    BitSet set, other;
    CHECK_INT(create(&set, 10), STATUS_OK);
    CHECK_INT(create(&other, 11), STATUS_OK);
    CHECK_INT(add(&set, 10), STATUS_NO_SUCH_NUMBER);
    CHECK_INT(take_out(&set, -1), STATUS_NO_SUCH_NUMBER);
    CHECK(!contains(&set, -1));
    CHECK_INT(add_all(&set, &other), STATUS_BAD_SIZE);
    destroy(&set);
    destroy(&other);
    CHECK_INT(create(&set, -1), STATUS_BAD_SIZE);
}

static void a_full_set_has_no_free_number(void) {
    static const int SIZES[] = {0, 1, 63, 64, 65, 128};
    for (int s = 0; s < 6; s++) {
        BitSet set;
        CHECK_INT(create(&set, SIZES[s]), STATUS_OK);
        CHECK_INT(next_free(&set, 0), SIZES[s] == 0 ? -1 : 0);
        CHECK_INT(first_free_pair(&set), SIZES[s] < 2 ? -1 : 0);
        for (int i = 0; i < SIZES[s]; i++) {
            add(&set, i);
        }
        CHECK_INT(next_free(&set, 0), -1);
        CHECK_INT(first_free_pair(&set), -1);
        CHECK_INT(count(&set), SIZES[s]);
        destroy(&set);
    }
}

static void a_pair_is_found_across_two_words(void) {
    BitSet set;
    CHECK_INT(create(&set, 128), STATUS_OK);
    for (int i = 0; i < 128; i++) {
        if (i != 10 && i != 63 && i != 64) {
            add(&set, i);
        }
    }
    CHECK_INT(next_free(&set, 0), 10);
    CHECK_INT(next_free(&set, 11), 63);
    CHECK_INT(first_free_pair(&set), 63);
    destroy(&set);
}

static void it_agrees_with_a_plain_array_on_random_work(void) {
    srand(91);
    for (int round = 0; round < 100; round++) {
        int size = 1 + rand() % 300, on = 0;
        BitSet sets[2];
        int expected[2][300] = {{0}};
        CHECK_INT(create(&sets[0], size), STATUS_OK);
        CHECK_INT(create(&sets[1], size), STATUS_OK);
        for (int i = 0; i < 2 * size; i++) {
            int which = rand() % 2, number = rand() % size;
            int is_new = rand() % 4 > 0;
            CHECK_INT(is_new ? add(&sets[which], number) : take_out(&sets[which], number), STATUS_OK);
            expected[which][number] = is_new;
        }
        CHECK_INT(round % 2 == 0 ? add_all(&sets[0], &sets[1]) : keep_common(&sets[0], &sets[1]), STATUS_OK);
        int free = -1, pair = -1;
        for (int i = size - 1; i >= 0; i--) {
            int is_in = round % 2 == 0 ? expected[0][i] || expected[1][i] : expected[0][i] && expected[1][i];
            CHECK_INT(contains(&sets[0], i), is_in);
            on += is_in;
            if (!is_in) {
                pair = free == i + 1 ? i : pair;
                free = i;
            }
            CHECK_INT(next_free(&sets[0], i), free);
        }
        CHECK_INT(count(&sets[0]), on);
        CHECK_INT(first_free_pair(&sets[0]), pair);
        destroy(&sets[0]);
        destroy(&sets[1]);
    }
}

void run_tests(void) {
    RUN(bits_go_on_and_off);
    RUN(numbers_outside_are_refused);
    RUN(a_full_set_has_no_free_number);
    RUN(a_pair_is_found_across_two_words);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}
