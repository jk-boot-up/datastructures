/** Every behaviour the matrix must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "sparse_matrix.h"

static void places_without_an_entry_are_zero(void) {
    static const struct entry ENTRIES[] = {{1, 2, 7}, {0, 0, -4}};
    SparseMatrix matrix;
    CHECK_INT(create(&matrix, 2, 3, ENTRIES, 2), STATUS_OK);
    CHECK_INT(get(&matrix, 0, 0), -4);
    CHECK_INT(get(&matrix, 0, 2), 0);
    CHECK_INT(get(&matrix, 1, 0), 0);
    CHECK_INT(get(&matrix, 1, 2), 7);
    CHECK_INT(get(&matrix, 2, 0), 0);
    CHECK_INT(get(&matrix, 0, -1), 0);
    destroy(&matrix);
}

static void an_empty_matrix_has_only_zeros(void) {
    SparseMatrix matrix, turned;
    long sums[3] = {9, 9, 9};
    CHECK_INT(create(&matrix, 3, 2, NULL, 0), STATUS_OK);
    CHECK_INT(get(&matrix, 2, 1), 0);
    times(&matrix, (int[]) {5, 6}, sums);
    CHECK(sums[0] == 0 && sums[1] == 0 && sums[2] == 0);
    CHECK_INT(turn(&matrix, &turned), STATUS_OK);
    CHECK_INT(turned.rows, 2);
    destroy(&matrix);
    destroy(&turned);
}

static void wrong_entries_are_refused(void) {
    static const struct entry OUTSIDE[] = {{0, 2, 1}}, TWICE[] = {{0, 1, 1}, {1, 0, 2}, {0, 1, 3}};
    SparseMatrix matrix;
    CHECK_INT(create(&matrix, 2, 2, OUTSIDE, 1), STATUS_NO_SUCH_PLACE);
    CHECK_INT(create(&matrix, 2, 2, TWICE, 3), STATUS_TWICE);
}

static void it_agrees_with_a_full_table_on_random_matrices(void) {
    srand(92);
    for (int round = 0; round < 200; round++) {
        int rows = 1 + rand() % 20, columns = 1 + rand() % 20, count = 0, table[20][20] = {{0}}, numbers[20];
        struct entry entries[400] = {{0, 0, 0}};
        for (int c = 0; c < columns; c++) {
            numbers[c] = rand() % 100 - 50;
            for (int r = 0; r < rows; r++) {
                if (rand() % 5 == 0) {
                    int other = rand() % (count + 1);           /* a shuffle: a random one goes to the end */
                    table[r][c] = 1 + rand() % 9;
                    entries[count] = entries[other];
                    entries[other] = (struct entry) {r, c, table[r][c]};
                    count++;
                }
            }
        }
        SparseMatrix matrix, turned;
        long sums[20];
        CHECK_INT(create(&matrix, rows, columns, entries, count), STATUS_OK);
        CHECK_INT(turn(&matrix, &turned), STATUS_OK);
        times(&matrix, numbers, sums);
        for (int r = 0; r < rows; r++) {
            long sum = 0;
            for (int c = 0; c < columns; c++) {
                CHECK_INT(get(&matrix, r, c), table[r][c]);
                CHECK_INT(get(&turned, c, r), table[r][c]);
                sum += (long) table[r][c] * numbers[c];
            }
            CHECK_INT(sums[r], sum);
        }
        destroy(&matrix);
        destroy(&turned);
    }
}

void run_tests(void) {
    RUN(places_without_an_entry_are_zero);
    RUN(an_empty_matrix_has_only_zeros);
    RUN(wrong_entries_are_refused);
    RUN(it_agrees_with_a_full_table_on_random_matrices);
}
