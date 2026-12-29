/**
 * A small table of counters that tells about how often each element has come, without storing the elements.
 *
 * Each row has one counter for every element, but many elements share it. So a counter may be too large, because of
 * the others, but it is never too small. The smallest of an element's counters is the best guess.
 *
 * The element type needs a function hash_of(element).
 */
#ifndef COUNT_MIN_SKETCH_HPP
#define COUNT_MIN_SKETCH_HPP

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "hash.hpp"

template <typename V>
class CountMinSketch {
public:
    CountMinSketch(int rows, int columns) : row_count(rows), column_count(columns) {
        if (rows < 1 || columns < 1) {
            throw std::invalid_argument("a table needs rows and columns");
        }
        counters.resize(static_cast<size_t>(rows) * static_cast<size_t>(columns));
    }

    int rows() const {
        return row_count;
    }

    int columns() const {
        return column_count;
    }

    long counter(int row, int column) const {
        return counters[place(row, column)];
    }

    /** Counts an element once more. O(d) for d rows. Returns how often it has come now, or a little more. */
    long add(const V &element) {
        for (int row = 0; row < row_count; row++) {
            counters[place(row, column(element, row))]++;
        }
        return count(element);
    }

    /** How often an element has come, or a little more, but never less. O(d) for d rows. */
    long count(const V &element) const {
        long least = counter(0, column(element, 0));
        for (int row = 1; row < row_count; row++) {
            least = std::min(least, counter(row, column(element, row)));
        }
        return least;
    }

    /** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
    void merge(const CountMinSketch &other) {
        if (other.row_count != row_count || other.column_count != column_count) {
            throw std::invalid_argument("the tables need the same size");
        }
        for (size_t i = 0; i < counters.size(); i++) {
            counters[i] += other.counters[i];
        }
    }

    /** The column of an element in a row. The hash is mixed well, and in another way for each row, so it looks like chance. */
    int column(const V &element, int row) const {
        std::uint32_t h = hash_of(element) + static_cast<std::uint32_t>(row) * 0x9e3779b9u;
        h = (h ^ h >> 16) * 0x7feb352du;
        h = (h ^ h >> 15) * 0x846ca68bu;
        return static_cast<int>((h ^ h >> 16) % static_cast<std::uint32_t>(column_count));
    }

private:
    size_t place(int row, int column) const {
        return static_cast<size_t>(row) * static_cast<size_t>(column_count) + static_cast<size_t>(column);
    }

    int row_count;
    int column_count;
    std::vector<long> counters;                 /* one row after another */
};

#endif
