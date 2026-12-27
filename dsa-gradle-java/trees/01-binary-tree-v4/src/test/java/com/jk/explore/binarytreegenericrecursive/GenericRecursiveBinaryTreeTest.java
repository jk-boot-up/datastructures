package com.jk.explore.binarytreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;

import org.junit.jupiter.api.Test;

class GenericRecursiveBinaryTreeTest {

    /** Builds the tree a full array describes: the nodes below place i are at 2i + 1 and 2i + 2. A dot is a gap. */
    private static GenericRecursiveBinaryTree<String> tree(String places) {
        GenericRecursiveBinaryTree<String> tree = new GenericRecursiveBinaryTree<>();
        List<Node<String>> nodes = new ArrayList<>();
        for (int i = 0; i < places.length(); i++) {
            String data = places.substring(i, i + 1);
            if (data.equals(".")) {
                nodes.add(null);
            } else if (i == 0) {
                nodes.add(tree.setRoot(data));
            } else {
                Node<String> above = nodes.get((i - 1) / 2);
                nodes.add(i % 2 == 1 ? tree.setLeft(above, data) : tree.setRight(above, data));
            }
        }
        return tree;
    }

    @Test
    void anEmptyTreeHasNothingToWalk() {
        GenericRecursiveBinaryTree<String> tree = new GenericRecursiveBinaryTree<>();
        assertEquals("", tree.preOrder() + tree.inOrder() + tree.postOrder() + tree.levelOrder());
        assertEquals(0, tree.size());
        assertEquals(0, tree.height());
        assertNull(tree.find("a"));
    }

    @Test
    void theFourWalksOfAFullTree() {
        GenericRecursiveBinaryTree<String> tree = tree("abcdefg");
        assertEquals("a, b, d, e, c, f, g", tree.preOrder());
        assertEquals("d, b, e, a, f, c, g", tree.inOrder());
        assertEquals("d, e, b, f, g, c, a", tree.postOrder());
        assertEquals("a, b, c, d, e, f, g", tree.levelOrder());
    }

    @Test
    void theWalksOfATreeWithGaps() {
        GenericRecursiveBinaryTree<String> tree = tree("abc.de...fg");
        assertEquals("a, b, d, f, g, c, e", tree.preOrder());
        assertEquals("b, f, d, g, a, e, c", tree.inOrder());
        assertEquals("f, g, d, b, e, c, a", tree.postOrder());
        assertEquals("a, b, c, d, e, f, g", tree.levelOrder());
        assertEquals(7, tree.size());
        assertEquals(4, tree.height());
    }

    @Test
    void aChainIsWalkedToTheEnd() {
        GenericRecursiveBinaryTree<String> tree = new GenericRecursiveBinaryTree<>();
        Node<String> node = tree.setRoot("0");
        for (int i = 1; i < 500; i++) {
            node = i % 2 == 0 ? tree.setLeft(node, "" + i) : tree.setRight(node, "" + i);
        }
        assertEquals(500, tree.size());
        assertEquals(500, tree.height());
        assertTrue(tree.levelOrder().endsWith("498, 499"));
        assertTrue(tree.postOrder().startsWith("499, 498"));
    }

    @Test
    void anElementIsFoundWhereverItIs() {
        GenericRecursiveBinaryTree<String> tree = tree("abcdefg");
        for (String s : List.of("a", "d", "e", "g")) {
            assertEquals(s, tree.find(s).data());
        }
        assertNull(tree.find("z"));
        assertSame(tree.root().right(), tree.find("c"));
    }
}
