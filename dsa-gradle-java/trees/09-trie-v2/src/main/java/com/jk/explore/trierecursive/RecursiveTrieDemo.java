package com.jk.explore.trierecursive;

/** Follows a phone keyboard that suggests the rest of a word while it is typed. */
public final class RecursiveTrieDemo {

    private RecursiveTrieDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes the trie with a star after each word: c(a(r*(d* e*) t*)). */
    static String shape(Node node) {
        StringBuilder out = new StringBuilder(node.isWord() ? "*" : "");
        String gap = "(";
        for (char letter = 'a'; letter <= 'z'; letter++) {
            if (node.below(letter) != null) {
                out.append(gap).append(letter).append(shape(node.below(letter)));
                gap = " ";
            }
        }
        return out.append(gap.equals(" ") ? ")" : "").toString();
    }

    /** One of 1,000 made-up words that end in "ing", from aaaing to jjjing. */
    private static String word(int i) {
        return "" + (char) ('a' + i / 100) + (char) ('a' + i / 10 % 10) + (char) ('a' + i % 10) + "ing";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("The rest of a word");
        out.add("  you type c, a, r, and the phone already offers card, care and cart");
        out.add("  it must find every word that starts with those letters, again after each letter typed");

        out.heading("A tree of letters");
        RecursiveTrie words = new RecursiveTrie();
        words.insert("car");
        out.add("  car is three steps down, with a star where a word ends: " + shape(words.root()));
        words.insert("card");
        words.insert("care");
        words.insert("cat");
        out.add("  card, care and cat share its beginning: " + shape(words.root()));
        words.insert("cart");
        words.insert("do");
        words.insert("dog");
        out.add("  cart, do and dog: " + shape(words.root()));
        out.add("  " + words.size() + " words with 23 letters fit in " + words.nodes() + " nodes, counting the empty one at the top");

        out.heading("Is it a word?");
        words.steps().reset();
        out.add("  contains(care) = " + words.contains("care") + " after " + words.steps().looks() + " letters");
        out.add("  contains(ca) = " + words.contains("ca") + ": the letters are there, but no star");
        words.steps().reset();
        out.add("  contains(zebra) = " + words.contains("zebra") + " after " + words.steps().looks() + " letter: nothing starts with z");

        out.heading("What the phone suggests");
        out.add("  c, a, r: " + words.suggest("car", 10));
        out.add("  d: " + words.suggest("d", 10));
        out.add("  only the first two after c, a: " + words.suggest("ca", 2));
        out.add("  the letters lead to one node, and every word below it is a suggestion, already in order");

        out.heading("A word taken out");
        words.remove("card");
        out.add("  without card its d goes: " + shape(words.root()));
        words.remove("do");
        out.add("  without do only a star goes, because dog still needs the letters: " + shape(words.root()));

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveTrie many = new RecursiveTrie();
        for (int i = 0; i < n; i++) {
            many.insert(word(i));
        }
        many.steps().reset();
        many.contains(word(500));
        out.add("  among 1,000 words, finding one of six letters takes " + many.steps().looks() + " steps, and among a million it would too");
        out.add("  contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter");
        out.add("  suggestions: O(letters typed), and then the part of the trie that is shown");
        many.steps().reset();
        many.contains(word(500));
        out.add("  call stack: one call for each letter and one for the end of the word, " + many.steps().maxDepth() + " deep here");
        out.add("  space: those 1,000 words need " + Costs.number(many.nodes()) + " nodes with 26 places each, and nearly all places are empty");
        out.add("  already in Java: nothing; TreeSet.tailSet can find where the suggestions start");
        return out.text();
    }
}
