/** Every behaviour the matrix must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <vector>

#include "check.hpp"
#include "sparse_matrix.hpp"

static void places_without_an_entry_are_zero() {
    SparseMatrix matrix(2, 3, {{1, 2, 7}, {0, 0, -4}});
    CHECK_EQ(matrix.get(0, 0), -4);
    CHECK_EQ(matrix.get(0, 2), 0);
    CHECK_EQ(matrix.get(1, 0), 0);
    CHECK_EQ(matrix.get(1, 2), 7);
    CHECK_EQ(matrix.entries(), 2);
}

static void an_empty_matrix_has_only_zeros() {
    SparseMatrix matrix(3, 2, {});
    CHECK_EQ(matrix.get(2, 1), 0);
    CHECK(matrix.times({5, 6}) == std::vector<long>(3));
    CHECK_EQ(matrix.turned().rows(), 2);
    CHECK_EQ(SparseMatrix(0, 0, {}).entries(), 0);
}

static void wrong_places_are_refused() {
    SparseMatrix matrix(2, 2, {{0, 1, 1}});
    CHECK_THROWS(matrix.get(2, 0), std::out_of_range);
    CHECK_THROWS(matrix.get(0, -1), std::out_of_range);
    CHECK_THROWS(SparseMatrix(2, 2, {{0, 2, 1}}), std::out_of_range);
    CHECK_THROWS(SparseMatrix(2, 2, {{0, 1, 1}, {0, 1, 3}}), std::invalid_argument);
    CHECK_THROWS(matrix.times({1}), std::invalid_argument);
}

static void it_agrees_with_a_full_table_on_random_matrices() {
    std::mt19937 random(92);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    for (int round = 0; round < 200; round++) {
        int rows = 1 + below(20), columns = 1 + below(20);
        int table[20][20] = {};
        std::vector<Entry> entries;
        std::vector<int> numbers;
        for (int c = 0; c < columns; c++) {
            numbers.push_back(below(100) - 50);
            for (int r = 0; r < rows; r++) {
                if (below(5) == 0) {
                    table[r][c] = 1 + below(9);
                    entries.push_back({r, c, table[r][c]});
                }
            }
        }
        std::shuffle(entries.begin(), entries.end(), random);
        SparseMatrix matrix(rows, columns, entries), turned = matrix.turned();
        std::vector<long> sums = matrix.times(numbers);
        for (int r = 0; r < rows; r++) {
            long sum = 0;
            for (int c = 0; c < columns; c++) {
                CHECK_EQ(matrix.get(r, c), table[r][c]);
                CHECK_EQ(turned.get(c, r), table[r][c]);
                sum += static_cast<long>(table[r][c]) * numbers[static_cast<size_t>(c)];
            }
            CHECK_EQ(sums[static_cast<size_t>(r)], sum);
        }
    }
}

void run_tests() {
    RUN(places_without_an_entry_are_zero);
    RUN(an_empty_matrix_has_only_zeros);
    RUN(wrong_places_are_refused);
    RUN(it_agrees_with_a_full_table_on_random_matrices);
}
