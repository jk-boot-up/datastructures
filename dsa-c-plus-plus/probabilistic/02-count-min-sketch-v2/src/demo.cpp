/** Follows a social network that wants to know which hashtags are trending right now. */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "costs.hpp"
#include "count_min_sketch.hpp"

using Sketch = CountMinSketch<std::string>;

/** A hashtag in one country: a type of our own, with a hash that uses all its members. */
struct Tag {
    std::string name;
    std::string country;
};

static unsigned hash_of(const Tag &tag) {
    return 31 * hash_of(tag.name) + hash_of(tag.country);
}

static void print_table(const Sketch &posts) {
    for (int row = 0; row < posts.rows(); row++) {
        std::cout << "    row " << row << ": ";
        for (int column = 0; column < posts.columns(); column++) {
            std::cout << ' ' << posts.counter(row, column);
        }
        std::cout << '\n';
    }
}

static void add(Sketch &posts, const char *tag, int times) {
    for (int i = 0; i < times; i++) {
        posts.add(tag);
    }
}

static void print_counters(const Sketch &posts, const char *tag) {
    std::cout << posts.counter(0, posts.column(tag, 0)) << ", " << posts.counter(1, posts.column(tag, 1)) << " and "
              << posts.counter(2, posts.column(tag, 2));
}

/** The tag of each post of one minute: five are popular, and each of the others comes only once. */
static std::string tag_of(int post) {
    int n = post % 100;
    return n < 8 ? "#final" : n < 14 ? "#rain" : n < 18 ? "#cats" : n < 21 ? "#cup" : n < 23 ? "#moon" : "#tag" + std::to_string(post);
}

int main() {
    std::cout << "Which hashtags are trending?\n";
    std::cout << "  many posts come in every second, each with a hashtag, and we want to know which ones come most often\n";
    std::cout << "  one counter for each tag would need the names of all tags, and most of them come only once\n";

    std::cout << "\nA small table of counters\n";
    Sketch posts(3, 8);
    std::cout << "  so take a table that never grows, here with 3 rows and 8 columns\n";
    posts.add("#rain");
    std::cout << "  a post with #rain: its hash picks one counter in each row, columns " << posts.column("#rain", 0) << ", "
              << posts.column("#rain", 1) << " and " << posts.column("#rain", 2) << ", and each goes up by one\n";
    print_table(posts);

    std::cout << "\nTags share a counter\n";
    add(posts, "#rain", 4);
    add(posts, "#cats", 4);
    add(posts, "#cup", 3);
    add(posts, "#moon", 2);
    std::cout << "  now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon\n";
    print_table(posts);
    std::cout << "  in row 1, column 2, there are 12: rain, cats and cup share this counter\n";

    std::cout << "\nThe smallest one is the best\n";
    std::cout << "  how often was #rain there? its counters are ";
    print_counters(posts, "#rain");
    std::cout << "\n  the others can only make a counter larger, so take the smallest: " << posts.count("#rain") << '\n';
    std::cout << "  and #news? its counters are ";
    print_counters(posts, "#news");
    std::cout << ", so the answer is " << posts.count("#news") << '\n';
    std::cout << "  but it was never there! the answer can be too large, but never too small\n";

    std::cout << "\nTwo countries\n";
    Sketch abroad(3, 8);
    add(abroad, "#rain", 2);
    posts.merge(abroad);
    std::cout << "  another country has counted in a table of its own, 2 posts with #rain\n";
    std::cout << "  just add up the counters, one by one, and #rain has " << posts.count("#rain") << '\n';

    std::cout << "\nWhat is trending now?\n";
    Sketch minute(4, 2000);
    std::cout << "  100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns\n";
    std::cout << "  each post gives the new count of its tag, and with 1,000 it goes on the list of trends:\n";
    std::vector<std::string> trends;
    for (int i = 0; i < 100000; i++) {
        std::string tag = tag_of(i);
        if (minute.add(tag) >= 1000 && std::find(trends.begin(), trends.end(), tag) == trends.end()) {
            trends.push_back(tag);
        }
    }
    const int real[] = {8000, 6000, 4000, 3000, 2000};
    for (size_t k = 0; k < trends.size(); k++) {
        std::cout << "    " << trends[k] << ' ' << minute.count(trends[k]) << ", really " << real[k] << '\n';
    }

    std::cout << "\nAny element with a hash\n";
    CountMinSketch<Tag> tags(3, 50);
    tags.add({"#rain", "Spain"});
    tags.add({"#rain", "Spain"});
    tags.add({"#rain", "France"});
    std::cout << "  CountMinSketch<Tag>: #rain in Spain " << tags.count({"#rain", "Spain"}) << ", in France " << tags.count({"#rain", "France"}) << '\n';

    std::cout << "\nGood days and bad days\n";
    static long costs[1000];
    for (int i = 0; i < 1000; i++) {
        costs[i] = minute.count("#tag" + std::to_string(100 * i + 50)) - 1;
    }
    print_costs("1,000 tags that came once, and the answer is too large by", costs, 1000, "");
    std::cout << "  that does not matter for a tag with thousands, so only the large counts can be trusted\n";
    for (long &cost : costs) {
        cost = minute.rows();                   /* one counter in each row, whatever the tag is */
    }
    print_costs("asking for 1,000 tags", costs, 1000, "looks at a counter");
    std::cout << "  add and count: always O(d) for d rows; merge: always O(w d) for w columns\n";
    std::cout << "  space: O(w d), 8,000 counters here, and it never grows\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
