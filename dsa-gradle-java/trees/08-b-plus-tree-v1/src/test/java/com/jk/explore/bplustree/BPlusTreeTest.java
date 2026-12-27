package com.jk.explore.bplustree;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.StringJoiner;
import java.util.TreeMap;

import org.junit.jupiter.api.Test;

class BPlusTreeTest {

    private static BPlusTree tree(int most, int... keys) {
        BPlusTree tree = new BPlusTree(most);
        for (int key : keys) {
            assertNull(tree.put(key, "v" + key));
        }
        return tree;
    }

    private static String shape(BPlusTree tree) {
        return BPlusTreeDemo.shape(tree.root());
    }

    /** Checks how full each page is and that the lowest pages are all in one row. @return the number of rows */
    private static int check(Node node, int fewest, boolean top) {
        assertTrue(top || node.count() >= fewest, "too few keys on a page");
        if (node.isLeaf()) {
            return 1;
        }
        int rows = check(node.below(0), fewest, false);
        for (int i = 1; i <= node.count(); i++) {
            assertEquals(rows, check(node.below(i), fewest, false));
        }
        return rows + 1;
    }

    @Test
    void anEmptyTreeHasNothing() {
        BPlusTree tree = tree(3);
        assertNull(tree.get(1));
        assertNull(tree.remove(1));
        assertEquals("", BPlusTreeDemo.entries(tree, 0, 100));
        assertEquals(1, tree.height());
    }

    @Test
    void aPageHoldsAnOddNumberOfKeys() {
        assertThrows(IllegalArgumentException.class, () -> new BPlusTree(1));
        assertThrows(IllegalArgumentException.class, () -> new BPlusTree(4));
    }

    @Test
    void aSplitCopiesAKeyUpAndKeepsTheEntryBelow() {
        BPlusTree tree = tree(3, 1, 2, 3, 4);
        assertEquals("([1] 2 [2 3 4])", shape(tree));
        assertEquals("v2", tree.get(2));
    }

    @Test
    void puttingAKeyAgainReplacesItsValue() {
        BPlusTree tree = tree(3, 1, 2, 3);
        assertEquals("v2", tree.put(2, "new"));
        assertEquals("new", tree.get(2));
        assertEquals(3, tree.size());
    }

    @Test
    void aRangeIncludesBothEndsAndNeedNotStartAtAKey() {
        BPlusTree tree = tree(3, 10, 20, 30, 40, 50);
        assertEquals("20 v20, 30 v30, 40 v40", BPlusTreeDemo.entries(tree, 20, 40));
        assertEquals("20 v20, 30 v30", BPlusTreeDemo.entries(tree, 11, 39));
        assertEquals("", BPlusTreeDemo.entries(tree, 51, 99));
        assertEquals("", BPlusTreeDemo.entries(tree, 21, 29));
        assertEquals("", BPlusTreeDemo.entries(tree, 40, 20));
    }

    @Test
    void itBehavesLikeATreeMapForPagesOfEverySize() {
        for (int most = 3; most <= 11; most += 2) {
            Random random = new Random(most);
            TreeMap<Integer, String> expected = new TreeMap<>();
            BPlusTree tree = tree(most);
            for (int i = 0; i < 10_000; i++) {
                int key = random.nextInt(300);
                if (random.nextInt(100) < (i / 1000 % 2 == 0 ? 70 : 30)) {
                    assertEquals(expected.put(key, "v" + i), tree.put(key, "v" + i));
                } else {
                    assertEquals(expected.remove(key), tree.remove(key));
                }
                int probe = random.nextInt(300);
                assertEquals(expected.get(probe), tree.get(probe));
                assertEquals(expected.size(), tree.size());
                if (i % 20 == 0) {
                    assertEquals(tree.height(), check(tree.root(), most / 2, true));
                    int to = probe + random.nextInt(100);
                    StringJoiner entries = new StringJoiner(", ");
                    expected.subMap(probe, true, to, true).forEach((k, v) -> entries.add(k + " " + v));
                    assertEquals(entries.toString(), BPlusTreeDemo.entries(tree, probe, to));
                }
            }
        }
    }
}
