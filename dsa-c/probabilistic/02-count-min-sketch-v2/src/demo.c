/** Follows a social network that wants to know which hashtags are trending right now. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "costs.h"
#include "count_min_sketch.h"

/** A hashtag in one country: a type of our own, with a hash that uses all its members. */
typedef struct {
    const char *name;
    const char *country;
} Tag;

static unsigned hash_tag(const void *element) {
    const Tag *tag = element;
    return 31 * hash_string(tag->name) + hash_string(tag->country);
}

static void open_table(CountMinSketch *table, int rows, int columns) {
    if (create(table, rows, columns, hash_string) != STATUS_OK) {
        printf("no memory\n");
        exit(1);
    }
}

static void print_table(const CountMinSketch *posts) {
    for (int row = 0; row < posts->rows; row++) {
        printf("    row %d: ", row);
        for (int column = 0; column < posts->columns; column++) {
            printf(" %ld", counter(posts, row, column));
        }
        printf("\n");
    }
}

static void add_times(CountMinSketch *posts, const char *tag, int times) {
    for (int i = 0; i < times; i++) {
        add(posts, tag);
    }
}

static void print_counters(const CountMinSketch *posts, const char *tag) {
    printf("%ld, %ld and %ld", counter(posts, 0, column_of(posts, tag, 0)), counter(posts, 1, column_of(posts, tag, 1)),
           counter(posts, 2, column_of(posts, tag, 2)));
}

/** The tag of each post of one minute: five are popular, and each of the others comes only once. Valid until the next call. */
static const char *tag_of(int post) {
    static char text[20];
    int n = post % 100;
    if (n >= 23) {
        snprintf(text, sizeof text, "#tag%d", post);
        return text;
    }
    return n < 8 ? "#final" : n < 14 ? "#rain" : n < 18 ? "#cats" : n < 21 ? "#cup" : "#moon";
}

int main(void) {
    CountMinSketch posts, abroad, minute;
    printf("Which hashtags are trending?\n");
    printf("  many posts come in every second, each with a hashtag, and we want to know which ones come most often\n");
    printf("  one counter for each tag would need the names of all tags, and most of them come only once\n");

    printf("\nA small table of counters\n");
    open_table(&posts, 3, 8);
    printf("  so take a table that never grows, here with 3 rows and 8 columns\n");
    add(&posts, "#rain");
    printf("  a post with #rain: its hash picks one counter in each row, columns %d, %d and %d, and each goes up by one\n",
           column_of(&posts, "#rain", 0), column_of(&posts, "#rain", 1), column_of(&posts, "#rain", 2));
    print_table(&posts);

    printf("\nTags share a counter\n");
    add_times(&posts, "#rain", 4);
    add_times(&posts, "#cats", 4);
    add_times(&posts, "#cup", 3);
    add_times(&posts, "#moon", 2);
    printf("  now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon\n");
    print_table(&posts);
    printf("  in row 1, column 2, there are 12: rain, cats and cup share this counter\n");

    printf("\nThe smallest one is the best\n");
    printf("  how often was #rain there? its counters are ");
    print_counters(&posts, "#rain");
    printf("\n  the others can only make a counter larger, so take the smallest: %ld\n", count(&posts, "#rain"));
    printf("  and #news? its counters are ");
    print_counters(&posts, "#news");
    printf(", so the answer is %ld\n", count(&posts, "#news"));
    printf("  but it was never there! the answer can be too large, but never too small\n");

    printf("\nTwo countries\n");
    open_table(&abroad, 3, 8);
    add_times(&abroad, "#rain", 2);
    merge(&posts, &abroad);
    printf("  another country has counted in a table of its own, 2 posts with #rain\n");
    printf("  just add up the counters, one by one, and #rain has %ld\n", count(&posts, "#rain"));
    destroy(&posts);
    destroy(&abroad);

    printf("\nWhat is trending now?\n");
    open_table(&minute, 4, 2000);
    printf("  100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns\n");
    printf("  each post gives the new count of its tag, and with 1,000 it goes on the list of trends:\n");
    static const int REAL[] = {8000, 6000, 4000, 3000, 2000};
    char trends[10][20];
    int n = 0;
    for (int i = 0; i < 100000; i++) {
        const char *tag = tag_of(i);
        if (add(&minute, tag) >= 1000) {
            int k = 0;
            while (k < n && strcmp(trends[k], tag) != 0) {
                k++;
            }
            if (k == n && n < 10) {
                snprintf(trends[n++], sizeof trends[0], "%s", tag);
            }
        }
    }
    for (int k = 0; k < n && k < 5; k++) {
        printf("    %s %ld, really %d\n", trends[k], count(&minute, trends[k]), REAL[k]);
    }

    printf("\nAny element with a hash\n");
    CountMinSketch tags;
    if (create(&tags, 3, 50, hash_tag) != STATUS_OK) {
        return 1;
    }
    add(&tags, &(Tag) {"#rain", "Spain"});
    add(&tags, &(Tag) {"#rain", "Spain"});
    add(&tags, &(Tag) {"#rain", "France"});
    printf("  a table for tags in a country: #rain in Spain %ld, in France %ld\n", count(&tags, &(Tag) {"#rain", "Spain"}),
           count(&tags, &(Tag) {"#rain", "France"}));
    destroy(&tags);

    printf("\nGood days and bad days\n");
    static long costs[1000];
    for (int i = 0; i < 1000; i++) {
        costs[i] = count(&minute, tag_of(100 * i + 50)) - 1;
    }
    print_costs("1,000 tags that came once, and the answer is too large by", costs, 1000, "");
    printf("  that does not matter for a tag with thousands, so only the large counts can be trusted\n");
    for (int i = 0; i < 1000; i++) {
        costs[i] = minute.rows;                 /* one counter in each row, whatever the tag is */
    }
    print_costs("asking for 1,000 tags", costs, 1000, "looks at a counter");
    destroy(&minute);
    printf("  add and count: always O(d) for d rows; merge: always O(w d) for w columns\n");
    printf("  space: O(w d), 8,000 counters here, and it never grows\n");
    printf("  already in C: nothing\n");
    return 0;
}
