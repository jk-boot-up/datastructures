/** Follows a social network that stores who follows whom. */
#include <iostream>
#include <string>
#include <vector>

#include "costs.hpp"
#include "sparse_matrix.hpp"

static const char *const USERS[] = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay"};

/** The names in a row, or nobody. */
static std::string names(const SparseMatrix &matrix, int row) {
    std::string out;
    for (int i = matrix.start(row); i < matrix.start(row + 1); i++) {
        out += (out.empty() ? "" : ", ") + std::string(USERS[matrix.column(i)]);
    }
    return out.empty() ? "nobody" : out;
}

/** The looks of a search by halves in one row. */
static int looks(const SparseMatrix &matrix, int row, int column) {
    int low = matrix.start(row), high = matrix.start(row + 1) - 1, n = 0;
    while (low <= high) {
        int middle = (low + high) / 2, found = matrix.column(middle);
        n++;
        if (found == column) {
            break;
        }
        low = found < column ? middle + 1 : low;
        high = found < column ? high : middle - 1;
    }
    return n;
}

int main() {
    std::cout << "Who follows whom\n";
    SparseMatrix follows(6, 6, {{4, 0, 2}, {0, 1, 1}, {5, 4, 1}, {0, 4, 2}, {2, 0, 1}, {1, 2, 1}, {5, 1, 1}, {2, 4, 1}});
    std::cout << "  a row for each user, and a column for each one they may follow\n";
    std::cout << "  1 is for following, and 2 for following with the bell on, so each post also comes as a message\n";
    std::cout << "        Ann Ben Cat Dan Eve Fay\n";
    for (int r = 0; r < 6; r++) {
        std::cout << "    " << USERS[r];
        for (int c = 0; c < 6; c++) {
            int value = follows.get(r, c);
            std::cout << "  " << (value == 0 ? "." : std::to_string(value)) << (c < 5 ? " " : "\n");
        }
    }
    std::cout << "  36 places, and only " << follows.entries() << " of them are not zero\n";
    std::cout << "  with a million users, there would be a million times a million places, and nearly all of them zero\n";

    std::cout << "\nStore only what is there\n";
    std::cout << "  so write down only the entries, one row after another: ";
    for (int i = 0; i < follows.entries(); i++) {
        std::cout << (i > 0 ? ", " : "") << USERS[follows.column(i)] << ' ' << follows.value(i);
    }
    std::cout << "\n  and where each row begins:";
    for (int r = 0; r <= 6; r++) {
        std::cout << ' ' << follows.start(r);
    }
    std::cout << "\n  Dan begins at " << follows.start(3) << ", and the next row does too, so Dan follows " << names(follows, 3) << '\n';

    std::cout << "\nWhom does Fay follow?\n";
    std::cout << "  the entries from " << follows.start(5) << " up to " << follows.start(6) << ": " << names(follows, 5) << '\n';
    std::cout << "  does Fay follow Cat? search in this short row: " << (follows.get(5, 2) == 0 ? "no" : "yes") << '\n';

    std::cout << "\nWho follows Eve?\n";
    SparseMatrix followers = follows.turned();
    std::cout << "  the entries of a column are all over the list, so change over the rows and the columns, once\n";
    std::cout << "  then Eve has a row of her own: " << names(followers, 4) << '\n';

    std::cout << "\nHow much is there to read?\n";
    std::cout << "  posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5\n";
    std::cout << "  for each user, add up the posts of all they follow, each times 1 or 2:\n  ";
    std::vector<long> reading = follows.times({3, 1, 4, 9, 2, 5});
    for (size_t r = 0; r < 6; r++) {
        std::cout << (r > 0 ? ", " : "") << USERS[r] << ' ' << reading[r];
    }
    std::cout << "\n  Ann: 1 from Ben, and two times 2 from Eve; that took " << follows.entries() << " steps, one for each entry, not 36\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    std::vector<Entry> many;
    for (int r = n - 1; r >= 0; r--) {
        for (int k = 0; k < r % 64; k++) {
            many.push_back({r, (7 * r + 13 * k) % n, 1});
        }
    }
    SparseMatrix large(n, n, many);
    std::cout << "  1,000 users who follow up to 63 others: " << large.entries() << " entries, and a full table would have a million places\n";
    static long costs[n];
    for (int r = 0; r < n; r++) {
        costs[r] = looks(large, r, (7 * r + 13 * (r % 50)) % n);
    }
    print_costs("1,000 times, does this one follow that one", costs, n, "looks");
    std::cout << "  get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)\n";
    std::cout << "  all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)\n";
    std::cout << "  to make a matrix, and turned: always O(r + c + e)\n";
    std::cout << "  space: O(r + e), and nothing for the zeros\n";
    std::cout << "  the price: for one more entry, all behind it would have to move, so it is made anew from time to time\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
