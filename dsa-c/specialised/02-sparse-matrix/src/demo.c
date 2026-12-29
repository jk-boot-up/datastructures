/** Follows a social network that stores who follows whom. */
#include <stdio.h>

#include "costs.h"
#include "sparse_matrix.h"

static const char *const USERS[] = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay"};

/** Prints the names in a row, or nobody. */
static void print_names(const SparseMatrix *matrix, int row) {
    int first = matrix->starts[row], end = matrix->starts[row + 1];
    for (int i = first; i < end; i++) {
        printf("%s%s", i > first ? ", " : "", USERS[matrix->column_of[i]]);
    }
    printf("%s\n", first == end ? "nobody" : "");
}

/** The looks of a search by halves in one row. */
static int looks(const SparseMatrix *matrix, int row, int column) {
    int low = matrix->starts[row], high = matrix->starts[row + 1] - 1, n = 0;
    while (low <= high) {
        int middle = (low + high) / 2, found = matrix->column_of[middle];
        n++;
        if (found == column) {
            break;
        }
        low = found < column ? middle + 1 : low;
        high = found < column ? high : middle - 1;
    }
    return n;
}

int main(void) {
    static const struct entry FOLLOWS[] = {{4, 0, 2}, {0, 1, 1}, {5, 4, 1}, {0, 4, 2}, {2, 0, 1}, {1, 2, 1}, {5, 1, 1}, {2, 4, 1}};
    static const int POSTS[] = {3, 1, 4, 9, 2, 5};
    enum { N = 1000 };
    static struct entry many[64 * N];
    static long costs[N];
    SparseMatrix follows, followers, large;
    if (create(&follows, 6, 6, FOLLOWS, 8) != STATUS_OK) {
        return 1;
    }
    printf("Who follows whom\n");
    printf("  a row for each user, and a column for each one they may follow\n");
    printf("  1 is for following, and 2 for following with the bell on, so each post also comes as a message\n");
    printf("        Ann Ben Cat Dan Eve Fay\n");
    for (int r = 0; r < 6; r++) {
        printf("    %s", USERS[r]);
        for (int c = 0; c < 6; c++) {
            int value = get(&follows, r, c);
            printf("  %c%s", value == 0 ? '.' : '0' + value, c < 5 ? " " : "\n");
        }
    }
    printf("  36 places, and only %d of them are not zero\n", follows.entries);
    printf("  with a million users, there would be a million times a million places, and nearly all of them zero\n");

    printf("\nStore only what is there\n");
    printf("  so write down only the entries, one row after another: ");
    for (int i = 0; i < follows.entries; i++) {
        printf("%s%s %d", i > 0 ? ", " : "", USERS[follows.column_of[i]], follows.values[i]);
    }
    printf("\n  and where each row begins:");
    for (int r = 0; r <= 6; r++) {
        printf(" %d", follows.starts[r]);
    }
    printf("\n  Dan begins at %d, and the next row does too, so Dan follows ", follows.starts[3]);
    print_names(&follows, 3);

    printf("\nWhom does Fay follow?\n");
    printf("  the entries from %d up to %d: ", follows.starts[5], follows.starts[6]);
    print_names(&follows, 5);
    printf("  does Fay follow Cat? search in this short row: %s\n", get(&follows, 5, 2) == 0 ? "no" : "yes");

    printf("\nWho follows Eve?\n");
    if (turn(&follows, &followers) != STATUS_OK) {
        return 1;
    }
    printf("  the entries of a column are all over the list, so change over the rows and the columns, once\n");
    printf("  then Eve has a row of her own: ");
    print_names(&followers, 4);

    printf("\nHow much is there to read?\n");
    printf("  posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5\n");
    printf("  for each user, add up the posts of all they follow, each times 1 or 2:\n  ");
    long reading[6];
    times(&follows, POSTS, reading);
    for (int r = 0; r < 6; r++) {
        printf("%s%s %ld", r > 0 ? ", " : "", USERS[r], reading[r]);
    }
    printf("\n  Ann: 1 from Ben, and two times 2 from Eve; that took %d steps, one for each entry, not 36\n", follows.entries);
    destroy(&follows);
    destroy(&followers);

    printf("\nGood days and bad days\n");
    int count = 0;
    for (int r = N - 1; r >= 0; r--) {
        for (int k = 0; k < r % 64; k++) {
            many[count++] = (struct entry) {r, (7 * r + 13 * k) % N, 1};
        }
    }
    if (create(&large, N, N, many, count) != STATUS_OK) {
        return 1;
    }
    printf("  1,000 users who follow up to 63 others: %d entries, and a full table would have a million places\n", large.entries);
    for (int r = 0; r < N; r++) {
        costs[r] = looks(&large, r, (7 * r + 13 * (r % 50)) % N);
    }
    destroy(&large);
    print_costs("1,000 times, does this one follow that one", costs, N, "looks");
    printf("  get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)\n");
    printf("  all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)\n");
    printf("  create and turn: always O(r + c + e)\n");
    printf("  space: O(r + e), and nothing for the zeros\n");
    printf("  the price: for one more entry, all behind it would have to move, so it is made anew from time to time\n");
    printf("  already in C: nothing\n");
    return 0;
}
