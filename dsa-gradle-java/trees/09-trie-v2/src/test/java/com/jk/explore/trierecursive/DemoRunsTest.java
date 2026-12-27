package com.jk.explore.trierecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveTrieDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void theRestOfAWord() {
        prints("  you type c, a, r, and the phone already offers card, care and cart");
        prints("  it must find every word that starts with those letters, again after each letter typed");
    }

    @Test
    void aTreeOfLetters() {
        prints("  car is three steps down, with a star where a word ends: (c(a(r*)))");
        prints("  card, care and cat share its beginning: (c(a(r*(d* e*) t*)))");
        prints("  cart, do and dog: (c(a(r*(d* e* t*) t*)) d(o*(g*)))");
        prints("  7 words with 23 letters fit in 11 nodes, counting the empty one at the top");
    }

    @Test
    void isItAWord() {
        prints("  contains(care) = true after 4 letters");
        prints("  contains(ca) = false: the letters are there, but no star");
        prints("  contains(zebra) = false after 1 letter: nothing starts with z");
    }

    @Test
    void whatThePhoneSuggests() {
        prints("  c, a, r: car, card, care, cart");
        prints("  d: do, dog");
        prints("  only the first two after c, a: car, card");
        prints("  the letters lead to one node, and every word below it is a suggestion, already in order");
    }

    @Test
    void aWordTakenOut() {
        prints("  without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*)))");
        prints("  without do only a star goes, because dog still needs the letters: (c(a(r*(e* t*) t*)) d(o(g*)))");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too");
        prints("  contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter");
        prints("  suggestions: O(letters typed), and then the part of the trie that is shown");
        prints("  call stack: one call for each letter and one for the end of the word, 7 deep here");
        prints("  space: those 1,000 words need 4,111 nodes with 26 places each, and nearly all places are empty");
        prints("  already in Java: nothing; TreeSet.tailSet can find where the suggestions start");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"The rest of a word",
            "A tree of letters",
            "Is it a word?",
            "What the phone suggests",
            "A word taken out",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
