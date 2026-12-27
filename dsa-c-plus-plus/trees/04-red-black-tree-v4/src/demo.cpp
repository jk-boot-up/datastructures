/** Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "mixed.hpp"
#include "red_black_tree.hpp"

using Dictionary = RedBlackTree<std::string>;

/** A word and what it means: a type of our own, ordered by the word. */
struct Entry {
    std::string word;
    std::string meaning;
};

static bool operator<(const Entry &a, const Entry &b) {
    return a.word < b.word;
}

static void print(const Entry &entry, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << entry.word << " = " << entry.meaning;
    before = ", ";
}

/** Writes each part of the tree in brackets, (left key right), with a star after a red key. */
static void shape(const Dictionary::Node *node) {
    if (node == nullptr) {
        std::cout << '-';
        return;
    }
    const char *star = node->red ? "*" : "";
    if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->key << star;
    } else {
        std::cout << '(';
        shape(node->left);
        std::cout << ' ' << node->key << star << ' ';
        shape(node->right);
        std::cout << ')';
    }
}

static void show(const char *label, const Dictionary &tree) {
    std::cout << "  " << label;
    shape(tree.root());
    std::cout << '\n';
}

static int rows(const Dictionary::Node *node) {
    if (node == nullptr) {
        return 0;
    }
    int left = rows(node->left), right = rows(node->right);
    return 1 + (left > right ? left : right);
}

/** The black words on the way from the top to the first empty place; the rule says all ways have as many. */
static int blacks(const Dictionary &tree) {
    int n = 0;
    for (const Dictionary::Node *node = tree.root(); node != nullptr; node = node->left) {
        n += node->red ? 0 : 1;
    }
    return n;
}

/** The words a search looks at: those on the way to the key, or to the empty place where it would be. */
static int looks(const Dictionary &tree, const std::string &key) {
    int n = 0;
    for (const Dictionary::Node *node = tree.root(); node != nullptr; node = key < node->key ? node->left : node->right) {
        n++;
        if (node->key == key) {
            break;
        }
    }
    return n;
}

/** One of 1,000 made-up words, w000 to w999, which are in order. */
static std::string word(int i) {
    return "w" + std::to_string(i / 100) + std::to_string(i / 10 % 10) + std::to_string(i % 10);
}

static void costs(const char *what, const Dictionary &tree, int n) {
    static long looked[1000];
    for (int i = 0; i < n; i++) {
        looked[i] = looks(tree, word(i));
    }
    print_costs(what, looked, n, "words looked at");
}

int main() {
    std::cout << "A dictionary typed in from A to Z\n";
    std::cout << "  in a plain search tree, every new word would hang to the right of the last\n";
    std::cout << "  the tree would be one long line, and the last word would take a look at every other\n";

    std::cout << "\nTwo colours, two rules\n";
    std::cout << "  every word is red or black\n";
    std::cout << "  a red word never has a red word directly below it\n";
    std::cout << "  every way down from the top passes the same number of black words\n";
    std::cout << "  so one way can be at most twice as long as another: black, red, black, red beside black, black\n";

    std::cout << "\nNew words come in red\n";
    Dictionary tree;
    tree.insert("ant");
    tree.insert("bee");
    std::cout << "  a red word does not change the number of black ones, so only the first rule can break\n";
    show("ant and bee, as (left, word, right), with a star for red: ", tree);

    std::cout << "\nTwo reds in a row: turn\n";
    tree.insert("cat");
    std::cout << "  cat comes below bee, and both are red, so bee comes up and turns black\n";
    show("", tree);

    std::cout << "\nReds on both sides: change colours\n";
    tree.insert("dog");
    std::cout << "  dog comes below cat, and both are red, but ant is red as well\n";
    show("ant and cat turn black, and nothing has to move: ", tree);

    std::cout << "\nThe next words\n";
    tree.insert("eel");
    show("eel: ", tree);
    tree.insert("fox");
    show("fox: ", tree);
    tree.insert("gnu");
    show("gnu: ", tree);
    tree.insert("hen");
    show("hen: ", tree);
    std::cout << "  " << tree.size() << " words in " << rows(tree.root()) << " rows, with " << blacks(tree) << " black words on every way down\n";
    std::cout << "  hen, the last word typed in, is found after looking at " << looks(tree, "hen") << " words\n";

    std::cout << "\nWords taken out\n";
    tree.remove("hen");
    show("hen is red, so it just goes: ", tree);
    tree.remove("ant");
    std::cout << "  ant is black, so the ways through it are now one black short, and colours change to make up for it\n";
    show("", tree);

    std::cout << "\nAny key with an order\n";
    RedBlackTree<Entry> entries;
    entries.insert({"oak", "a tree"});
    entries.insert({"elm", "another tree"});
    entries.insert({"ivy", "a climber"});
    const char *comma = "";
    std::cout << "  RedBlackTree<Entry>, ordered by the word: ";
    entries.in_order(print, &comma);
    std::cout << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Dictionary mixed, sorted;
    for (int i = 0; i < n; i++) {
        mixed.insert(word(order[i]));
        sorted.insert(word(i));
    }
    costs("1,000 words that arrived in a mixed order", mixed, n);
    costs("1,000 words that arrived from A to Z", sorted, n);
    std::cout << "  a plain search tree looks at 1,000 words to find the last of those\n";
    std::cout << "  the price: at most two turns for each new word and three for each one taken out, each O(1)\n";
    std::cout << "  contains, insert and remove: O(log n) on average and at worst; best O(1), when the first word is the one sought\n";
    std::cout << "  call stack: " << looks(sorted, "zebra") + 1 << " calls deep to look for a word beyond the last one\n";
    std::cout << "  it cannot overflow: a million words never make more than 39 rows\n";
    std::cout << "  space: O(n), two pointers and one colour for each word\n";
    std::cout << "  already in C++: std::map and std::set, which are usually red-black trees\n";
    return 0;
}
