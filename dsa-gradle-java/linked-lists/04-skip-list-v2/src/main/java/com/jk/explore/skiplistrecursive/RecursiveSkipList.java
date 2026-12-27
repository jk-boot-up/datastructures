package com.jk.explore.skiplistrecursive;

/**
 * A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.
 *
 * <p>Every node is on level 1, the ordinary sorted list. About half are also on level 2, a quarter
 * on level 3, and so on: a coin decides. A search starts on the highest level, moves forward while
 * the next key is smaller than the key sought, then drops one level, and repeats. That takes about
 * log2(n) steps on average, and n in the worst case, when the coin is unlucky.
 *
 * <p>The search is written recursively, and each call makes one move: forward to the next node, or
 * down one level. Insertion and deletion change a level's pointers around the same recursion.
 */
public final class RecursiveSkipList {

    /** The most levels a node can be on. */
    public static final int MAX_LEVEL = 12;

    private final Node head = new Node(Integer.MIN_VALUE, null, MAX_LEVEL);
    private int level = 1;
    private int size;
    private final Coin coin;
    private final StepCounter steps = new StepCounter();

    /** An empty skip list whose node heights are decided by {@code coin}. */
    public RecursiveSkipList(Coin coin) {
        this.coin = coin;
    }

    public int size() {
        return size;
    }

    /** The number of levels in use: 1 when every node is on level 1 only. */
    public int levels() {
        return level;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Search: the value stored for {@code key}, or null. Best O(1), average O(log n), worst O(n). */
    public String find(int key) {
        Node found = find(head, level - 1, key);
        steps.step();
        return holds(found, key) ? found.value : null;
    }

    /** Insertion: the coin decides how many levels the node is on. Average O(log n), worst O(n). @return its levels */
    public int insert(int key, String value) {
        return insertWithLevel(key, value, tossForLevel());
    }

    /**
     * Insertion with a chosen number of levels, used to draw a perfectly regular list. On each of its
     * levels the new node is linked in after the last node whose key is smaller.
     *
     * @throws IllegalArgumentException when the key is already there
     */
    public int insertWithLevel(int key, String value, int height) {
        int top = height > level ? height : level;
        Node node = new Node(key, value, height);
        insert(head, top - 1, node);
        level = top;
        size++;
        return height;
    }

    /** Deletion: unlinks the node from every level it is on. Average O(log n), worst O(n). @return true if it was there */
    public boolean remove(int key) {
        boolean removed = remove(head, level - 1, key);
        while (level > 1 && head.forward[level - 1] == null) {
            level--;
        }
        if (removed) {
            size--;
        }
        return removed;
    }

    /** The total number of forward pointers in all nodes: the memory the extra levels cost. */
    public int pointers() {
        int n = 0;
        for (Node x = head.forward[0]; x != null; x = x.forward[0]) {
            n += x.forward.length;
        }
        return n;
    }

    /** One line per level, top first, listing the values on that level. */
    public String describe() {
        StringBuilder s = new StringBuilder();
        for (int i = level - 1; i >= 0; i--) {
            s.append("level ").append(i + 1).append(':');
            for (Node x = head.forward[i]; x != null; x = x.forward[i]) {
                s.append(' ').append(x.value);
            }
            s.append(i > 0 ? "\n" : "");
        }
        return s.toString();
    }

    /** The first node on the bottom level whose key is not smaller: one move, then the same question again. */
    private Node find(Node x, int i, int key) {
        steps.enter();
        Node next = x.forward[i];
        Node found;
        if (isBefore(next, key)) {
            steps.step();
            found = find(next, i, key);         // forward on this level
        } else if (i > 0) {
            found = find(x, i - 1, key);        // down one level
        } else {
            found = next;                       // base case: the bottom level, and nowhere further to go
        }
        steps.exit();
        return found;
    }

    /** Walks to the key's place first, and links the node in on the way back, so a duplicate changes nothing. */
    private void insert(Node x, int i, Node node) {
        steps.enter();
        Node next = x.forward[i];
        if (isBefore(next, node.key)) {
            steps.step();
            insert(next, i, node);
        } else {
            if (i > 0) {
                insert(x, i - 1, node);
            } else if (holds(next, node.key)) {
                throw new IllegalArgumentException("duplicate key " + node.key);
            }
            if (i < node.forward.length) {
                node.forward[i] = next;         // first the new node points on
                x.forward[i] = node;            // then the node before it points to it
                steps.pointer(2);
            }
        }
        steps.exit();
    }

    private boolean remove(Node x, int i, int key) {
        steps.enter();
        Node next = x.forward[i];
        boolean removed;
        if (isBefore(next, key)) {
            steps.step();
            removed = remove(next, i, key);
        } else {
            removed = holds(next, key);
            if (removed) {
                x.forward[i] = next.forward[i];
                steps.pointer(1);
            }
            if (i > 0) {
                removed = remove(x, i - 1, key);        // a node on this level is on every level below
            }
        }
        steps.exit();
        return removed;
    }

    private int tossForLevel() {
        int height = 1;
        while (height < MAX_LEVEL && coin.heads()) {
            height++;
        }
        return height;
    }

    private static boolean isBefore(Node node, int key) {
        return node != null && node.key < key;
    }

    private static boolean holds(Node node, int key) {
        return node != null && node.key == key;
    }
}
