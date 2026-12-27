/** Follows a phone keyboard that suggests the rest of a word while it is typed. */
#include <stdio.h>

#include "trie.h"

/** Writes the trie with a star after each word: c(a(r*(d* e*) t*)). */
static void shape(const struct node *node) {
    const char *gap = "(";
    printf("%s", node->word ? "*" : "");
    for (int i = 0; i < LETTERS; i++) {
        if (node->below[i] != NULL) {
            printf("%s%c", gap, 'a' + i);
            shape(node->below[i]);
            gap = " ";
        }
    }
    printf("%s", *gap == ' ' ? ")" : "");
}

static void show(const char *label, const Trie *trie) {
    printf("  %s", label);
    shape(&trie->root);
    printf("\n");
}

static int nodes(const struct node *node) {
    int n = 1;
    for (int i = 0; i < LETTERS; i++) {
        n += node->below[i] == NULL ? 0 : nodes(node->below[i]);
    }
    return n;
}

/** The letters a search looks at: up to the first that no word goes on with. */
static int letters(const Trie *trie, const char *word) {
    int n = 0;
    for (const struct node *node = &trie->root; word[n] != '\0' && node != NULL; n++) {
        node = node->below[word[n] - 'a'];
    }
    return n;
}

static void print(const char *word, void *comma) {
    const char **before = comma;
    printf("%s%s", *before, word);
    *before = ", ";
}

static void show_suggestions(const char *label, const Trie *trie, const char *start, int most) {
    const char *comma = "";
    printf("  %s: ", label);
    suggest(trie, start, most, print, &comma);
    printf("\n");
}

static const char *yes_or_no(int answer) {
    return answer ? "yes" : "no";
}

int main(void) {
    printf("The rest of a word\n");
    printf("  you type c, a, r, and the phone already offers card, care and cart\n");
    printf("  it must find every word that starts with those letters, again after each letter typed\n");

    printf("\nA tree of letters\n");
    Trie words;
    create(&words);
    insert(&words, "car");
    show("car is three steps down, with a star where a word ends: ", &words);
    insert(&words, "card");
    insert(&words, "care");
    insert(&words, "cat");
    show("card, care and cat share its beginning: ", &words);
    insert(&words, "cart");
    insert(&words, "do");
    insert(&words, "dog");
    show("cart, do and dog: ", &words);
    printf("  %d words with 23 letters fit in %d nodes, counting the empty one at the top\n", words.size, nodes(&words.root));

    printf("\nIs it a word?\n");
    printf("  contains care: %s, after %d letters\n", yes_or_no(contains(&words, "care")), letters(&words, "care"));
    printf("  contains ca: %s, the letters are there, but no star\n", yes_or_no(contains(&words, "ca")));
    printf("  contains zebra: %s, after %d letter, because nothing starts with z\n", yes_or_no(contains(&words, "zebra")), letters(&words, "zebra"));

    printf("\nWhat the phone suggests\n");
    show_suggestions("c, a, r", &words, "car", 10);
    show_suggestions("d", &words, "d", 10);
    show_suggestions("only the first two after c, a", &words, "ca", 2);
    printf("  the letters lead to one node, and every word below it is a suggestion, already in order\n");

    printf("\nA word taken out\n");
    delete_word(&words, "card");
    show("without card its d goes: ", &words);
    delete_word(&words, "do");
    show("without do only a star goes, because dog still needs the letters: ", &words);
    destroy(&words);

    printf("\nGood days and bad days\n");
    Trie many;
    create(&many);
    for (int i = 0; i < 1000; i++) {            /* made-up words that end in "ing", from aaaing to jjjing */
        char word[] = "aaaing";
        word[0] = (char) ('a' + i / 100);
        word[1] = (char) ('a' + i / 10 % 10);
        word[2] = (char) ('a' + i % 10);
        insert(&many, word);
    }
    printf("  among 1,000 words, finding one of six letters takes %d steps, and among a million it would too\n", letters(&many, "faaing"));
    printf("  contains, insert and delete: O(length of the word); best O(1), when nothing starts with its first letter\n");
    printf("  suggestions: O(letters typed), and then the part of the trie that is shown\n");
    printf("  call stack: one call for each letter and one for the end of the word, %d deep here\n", letters(&many, "faaing") + 1);
    printf("  space: those 1,000 words need %d nodes of %zu bytes, and nearly all their places are empty\n", nodes(&many.root), sizeof(struct node));
    printf("  already in C: nothing\n");
    destroy(&many);
    return 0;
}
