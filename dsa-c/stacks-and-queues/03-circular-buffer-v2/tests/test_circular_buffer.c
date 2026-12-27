/** Every behaviour the circular buffer must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "circular_buffer.h"

/* The tests store these letters; in the generic version each element is a char * in the byte block. */
static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"};

static int make(CircularBuffer *b, int capacity) {
    return create(b, capacity, sizeof(char *));
}

static Status put(CircularBuffer *b, int letter) {
    return write_element(b, &LETTERS[letter]);
}

static void a_new_buffer_is_empty(void) {
    CircularBuffer b;
    const char *v;
    CHECK(make(&b, 3));
    CHECK(is_empty(&b));
    CHECK_INT(read_element(&b, &v), STATUS_UNDERFLOW);
    CHECK_INT(get(&b, 0, &v), STATUS_OUT_OF_RANGE);
    destroy(&b);
}

static void a_full_buffer_replaces_its_oldest_element(void) {
    CircularBuffer b;
    const char *v;
    make(&b, 3);
    CHECK_INT(put(&b, 0), STATUS_OK);
    put(&b, 1);
    put(&b, 2);
    CHECK(is_full(&b));
    CHECK_INT(put(&b, 3), STATUS_REPLACED);
    CHECK_INT(b.head, 1);
    get(&b, 2, &v);
    CHECK_STR(v, "d");
    read_element(&b, &v);
    CHECK_STR(v, "b");
    CHECK_INT(b.size, 2);
    CHECK_INT(get(&b, 2, &v), STATUS_OUT_OF_RANGE);
    destroy(&b);
}

static void a_buffer_of_one_place_keeps_the_newest(void) {
    CircularBuffer b;
    const char *v;
    make(&b, 1);
    put(&b, 0);
    put(&b, 1);
    read_element(&b, &v);
    CHECK_STR(v, "b");
    CHECK(is_empty(&b));
    destroy(&b);
}

static void it_always_holds_the_newest_elements_on_random_work(void) {
    CircularBuffer b;
    int written = 0, gone = 0;              /* the buffer holds writes gone..written-1 */
    make(&b, 7);
    srand(3);
    for (int i = 0; i < 5000; i++) {
        const char *v;
        if (rand() % 3 > 0) {
            Status expected = written - gone == 7 ? STATUS_REPLACED : STATUS_OK;
            CHECK_INT(put(&b, written % 10), expected);
            written++;
            gone += expected == STATUS_REPLACED;
        } else if (gone < written) {
            CHECK_INT(read_element(&b, &v), STATUS_OK);
            CHECK_STR(v, LETTERS[gone % 10]);
            gone++;
        }
        CHECK_INT(b.size, written - gone);
        for (int k = 0; k < b.size; k++) {
            get(&b, k, &v);
            CHECK_STR(v, LETTERS[(gone + k) % 10]);
        }
    }
    destroy(&b);
}

void run_tests(void) {
    RUN(a_new_buffer_is_empty);
    RUN(a_full_buffer_replaces_its_oldest_element);
    RUN(a_buffer_of_one_place_keeps_the_newest);
    RUN(it_always_holds_the_newest_elements_on_random_work);
}
