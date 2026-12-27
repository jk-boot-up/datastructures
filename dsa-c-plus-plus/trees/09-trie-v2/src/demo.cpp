/** Follows a phone keyboard that suggests the rest of a word while it is typed. */
#include <iostream>
#include <string>

#include "trie.hpp"

/** Writes the trie with a star after each word: c(a(r*(d* e*) t*)). */
static std::string shape(const Trie::Node *node) {
    std::string out = node->word ? "*" : "", gap = "(";
    for (int i = 0; i < Trie::LETTERS; i++) {
        if (node->below[i] != nullptr) {
            out += gap + static_cast<char>('a' + i) + shape(node->below[i]);
            gap = " ";
        }
    }
    return out + (gap == " " ? ")" : "");
}

static int nodes(const Trie::Node *node) {
    int n = 1;
    for (const Trie::Node *below : node->below) {
        n += below == nullptr ? 0 : nodes(below);
    }
    return n;
}

/** The letters a search looks at: up to the first that no word goes on with. */
static int letters(const Trie &trie, const std::string &word) {
    int n = 0;
    const Trie::Node *node = trie.root();
    for (size_t i = 0; i < word.size() && node != nullptr; i++, n++) {
        node = node->below[word[i] - 'a'];
    }
    return n;
}

/** One of 1,000 made-up words that end in "ing", from aaaing to jjjing. */
static std::string made_up(int i) {
    std::string word = "aaaing";
    word[0] = static_cast<char>('a' + i / 100);
    word[1] = static_cast<char>('a' + i / 10 % 10);
    word[2] = static_cast<char>('a' + i % 10);
    return word;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "The rest of a word\n";
    std::cout << "  you type c, a, r, and the phone already offers card, care and cart\n";
    std::cout << "  it must find every word that starts with those letters, again after each letter typed\n";

    std::cout << "\nA tree of letters\n";
    Trie words;
    words.insert("car");
    std::cout << "  car is three steps down, with a star where a word ends: " << shape(words.root()) << '\n';
    words.insert("card");
    words.insert("care");
    words.insert("cat");
    std::cout << "  card, care and cat share its beginning: " << shape(words.root()) << '\n';
    words.insert("cart");
    words.insert("do");
    words.insert("dog");
    std::cout << "  cart, do and dog: " << shape(words.root()) << '\n';
    std::cout << "  " << words.size() << " words with 23 letters fit in " << nodes(words.root()) << " nodes, counting the empty one at the top\n";

    std::cout << "\nIs it a word?\n";
    std::cout << "  contains(care) = " << words.contains("care") << " after " << letters(words, "care") << " letters\n";
    std::cout << "  contains(ca) = " << words.contains("ca") << ": the letters are there, but no star\n";
    std::cout << "  contains(zebra) = " << words.contains("zebra") << " after " << letters(words, "zebra") << " letter: nothing starts with z\n";

    std::cout << "\nWhat the phone suggests\n";
    std::cout << "  c, a, r: " << words.suggest("car", 10) << '\n';
    std::cout << "  d: " << words.suggest("d", 10) << '\n';
    std::cout << "  only the first two after c, a: " << words.suggest("ca", 2) << '\n';
    std::cout << "  the letters lead to one node, and every word below it is a suggestion, already in order\n";

    std::cout << "\nA word taken out\n";
    words.remove("card");
    std::cout << "  without card its d goes: " << shape(words.root()) << '\n';
    words.remove("do");
    std::cout << "  without do only a star goes, because dog still needs the letters: " << shape(words.root()) << '\n';

    std::cout << "\nGood days and bad days\n";
    Trie many;
    for (int i = 0; i < 1000; i++) {
        many.insert(made_up(i));
    }
    std::cout << "  among 1,000 words, finding one of six letters takes " << letters(many, made_up(500)) << " steps, and among a million it would too\n";
    std::cout << "  contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter\n";
    std::cout << "  suggestions: O(letters typed), and then the part of the trie that is shown\n";
    std::cout << "  call stack: one call for each letter and one for the end of the word, " << letters(many, made_up(500)) + 1 << " deep here\n";
    std::cout << "  space: those 1,000 words need " << nodes(many.root()) << " nodes of " << sizeof(Trie::Node) << " bytes, and nearly all their places are empty\n";
    std::cout << "  already in C++: nothing; std::set with lower_bound can find where the suggestions start\n";
    return 0;
}
