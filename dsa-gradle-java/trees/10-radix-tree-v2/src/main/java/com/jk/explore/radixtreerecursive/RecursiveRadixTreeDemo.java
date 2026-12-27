package com.jk.explore.radixtreerecursive;

/** Follows the phone keyboard again, when its words are long and share long beginnings. */
public final class RecursiveRadixTreeDemo {

    private RecursiveRadixTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes the tree with a star after each word: (inter(net* view*)). */
    static String shape(Node node) {
        StringBuilder out = new StringBuilder(node.piece()).append(node.isWord() ? "*" : "");
        for (Node below = node.below(); below != null; below = below.next()) {
            out.append(below == node.below() ? "(" : " ").append(shape(below));
        }
        return out.append(node.below() != null ? ")" : "").toString();
    }

    /** The nodes a trie would need for the same words: one for each letter, and the empty one at the top. */
    private static int trieNodes(Node node) {
        int n = node.piece().isEmpty() ? 1 : node.piece().length();
        for (Node below = node.below(); below != null; below = below.next()) {
            n += trieNodes(below);
        }
        return n;
    }

    /** One of 1,000 made-up words that end in "ing", from aaaing to jjjing. */
    private static String word(int i) {
        return "" + (char) ('a' + i / 100) + (char) ('a' + i / 10 % 10) + (char) ('a' + i % 10) + "ing";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Lonely letters");
        out.add("  a trie keeps a phone's words as a tree with one letter in each node");
        out.add("  for interview it needs nine nodes in a row, though there is nowhere else to go on the way");

        out.heading("A whole piece in one node");
        RecursiveRadixTree words = new RecursiveRadixTree();
        words.insert("interview");
        out.add("  so keep the letters together until something branches off: " + shape(words.root()));
        words.insert("internet");
        out.add("  internet leaves that piece after inter, so the piece is cut there: " + shape(words.root()));
        words.insert("interval");
        out.add("  interval goes along one letter further, v: " + shape(words.root()));
        words.insert("intern");
        out.add("  intern ends in the middle of net, so that is cut as well: " + shape(words.root()));
        out.add("  " + words.size() + " words in " + words.nodes() + " nodes, where a trie would need " + trieNodes(words.root()));

        out.heading("Is it a word?");
        words.steps().reset();
        out.add("  contains(internet) = " + words.contains("internet") + ", through " + words.steps().visits() + " nodes: inter, n, et");
        out.add("  contains(inter) = " + words.contains("inter") + ": a piece, but not a word");
        out.add("  contains(interest) = " + words.contains("interest") + ": after inter, no piece starts with e");

        out.heading("What the phone suggests");
        out.add("  i, n, t, e, r, v: " + words.suggest("interv", 10));
        out.add("  i, n: " + words.suggest("in", 10));
        out.add("  the letters typed may end in the middle of a piece; then the rest of the piece comes with them");

        out.heading("A word taken out");
        words.remove("interval");
        out.add("  without interval nothing branches after v, so v and iew are one piece again: " + shape(words.root()));
        words.remove("intern");
        out.add("  without intern, n and et are too: " + shape(words.root()));

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveRadixTree many = new RecursiveRadixTree();
        for (int i = 0; i < n; i++) {
            many.insert(word(i));
        }
        many.steps().reset();
        many.contains(word(500));
        out.add("  among 1,000 words of six letters, finding one goes through " + many.steps().visits() + " nodes instead of 6");
        out.add("  contains, insert and remove: O(length of the word), since all its letters are still compared");
        out.add("  best O(1), when no word starts with its first letter");
        many.steps().reset();
        many.contains(word(500));
        out.add("  call stack: one call for each piece and one for the end of the word, " + many.steps().maxDepth() + " deep here");
        out.add("  space: " + Costs.number(many.nodes()) + " nodes, where a trie needs " + Costs.number(trieNodes(many.root())));
        out.add("  at worst it needs two nodes for each word, and never more, however long the words are");
        out.add("  already in Java: nothing; computers on the internet use such a tree to decide where to send data");
        return out.text();
    }
}
