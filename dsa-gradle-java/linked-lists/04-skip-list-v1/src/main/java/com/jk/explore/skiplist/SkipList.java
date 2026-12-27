package com.jk.explore.skiplist;

/**
 * A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.
 *
 * <p>Every node is on level 1, the ordinary sorted list. About half are also on level 2, a quarter
 * on level 3, and so on: a coin decides. A search starts on the highest level, moves forward while
 * the next key is smaller than the key sought, then drops one level, and repeats. That takes about
 * log2(n) steps on average, and n in the worst case, when the coin is unlucky.
 */
public final class SkipList {

    /** The most levels a node can be on. */
    public static final int MAX_LEVEL = 12;

    private final Node head = new Node(Integer.MIN_VALUE, null, MAX_LEVEL);
    private int level = 1;
    private int size;
    private final Coin coin;
    private final StepCounter steps = new StepCounter();

    /** An empty skip list whose node heights are decided by {@code coin}. */
    public SkipList(Coin coin) {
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
        Node x = head;
        for (int i = level - 1; i >= 0; i--) {
            while (isBefore(x.forward[i], key)) {
                x = x.forward[i];
                steps.step();
            }
        }
        Node found = x.forward[0];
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
        Node[] update = Node.levels(top);         // the last smaller node on each level
        Node x = head;
        for (int i = top - 1; i >= 0; i--) {
            while (isBefore(x.forward[i], key)) {
                x = x.forward[i];
                steps.step();
            }
            update[i] = x;
        }
        if (holds(x.forward[0], key)) {
            throw new IllegalArgumentException("duplicate key " + key);
        }
        for (int i = 0; i < height; i++) {
            node.forward[i] = update[i].forward[i];     // first the new node points on
            update[i].forward[i] = node;                // then the node before it points to it
            steps.pointer(2);
        }
        level = top;
        size++;
        return height;
    }

    /** Deletion: unlinks the node from every level it is on. Average O(log n), worst O(n). @return true if it was there */
    public boolean remove(int key) {
        boolean removed = false;
        Node x = head;
        for (int i = level - 1; i >= 0; i--) {
            while (isBefore(x.forward[i], key)) {
                x = x.forward[i];
                steps.step();
            }
            if (holds(x.forward[i], key)) {
                x.forward[i] = x.forward[i].forward[i];
                steps.pointer(1);
                removed = true;
            }
        }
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
