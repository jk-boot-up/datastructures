/**
 * A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set.
 *
 * The bits are packed into numbers of 64 bits. So one step of the computer can work on 64 of them at once.
 */
#ifndef BIT_SET_HPP
#define BIT_SET_HPP

#include <cstdint>
#include <vector>

class BitSet {
public:
    explicit BitSet(int size);

    int size() const {
        return count_of_numbers;
    }

    bool contains(int number) const;
    void add(int number);
    void remove(int number);
    int count() const;
    int next_free(int from) const;              /* or -1 */
    int first_free_pair() const;                /* or -1 */
    void add_all(const BitSet &other);
    void keep_common(const BitSet &other);

private:
    std::uint64_t free_bits(size_t w) const;
    void check(int number) const;
    void check_size(const BitSet &other) const;

    int count_of_numbers;
    std::vector<std::uint64_t> words;
};

#endif
