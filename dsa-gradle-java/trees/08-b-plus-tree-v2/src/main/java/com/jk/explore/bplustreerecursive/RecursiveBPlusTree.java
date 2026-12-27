package com.jk.explore.bplustreerecursive;

/**
 * A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.
 *
 * <p>The pages above hold only signposts: keys that say which page to open. To read everything between
 * two keys, go down once to the first, and then simply read on from page to page. A B-tree would have
 * to climb up and down between its rows for that.
 *
 * <p>A full page is split in two. When it is one of the lowest, a copy of the first key of its right
 * half goes up as a signpost, and the entry itself stays below.
 *
 * <p>Going down is written recursively, with one call for each row. Reading along the lowest row is a
 * loop even here, because a call for every page would need a call stack as long as the range.
 */
public final class RecursiveBPlusTree {

    private final int most;
    /** The fewest keys on any page but the top one. */
    private final int fewest;
    private Node root;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** @param most the most keys on one page: an odd number, 3 or more */
    public RecursiveBPlusTree(int most) {
        if (most < 3 || most % 2 == 0) {
            throw new IllegalArgumentException("a page must hold an odd number of keys, 3 or more, not " + most);
        }
        this.most = most;
        this.fewest = most / 2;
        this.root = new Node(most, true);
    }

    public Node root() {
        return root;
    }

    public int size() {
        return size;
    }

    /** The number of rows, the same on every way down. O(log n). */
    public int height() {
        int rows = 1;
        for (Node node = root; !node.leaf; node = node.below[0]) {
            rows++;
        }
        return rows;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The value that belongs to a key, or null. O(log n): always one page in each row. */
    public String get(int key) {
        Node leaf = leafFor(root, key);
        int i = placeOf(leaf, key);
        return isAt(leaf, i, key) ? leaf.value(i) : null;
    }

    /**
     * Shows a visitor every entry from one key to another, both included, in order. O(log n) to find the
     * first, and then one page after another. @return the number of entries
     */
    public int range(int from, int to, Visitor visitor) {
        int found = 0;
        Node leaf = leafFor(root, from);
        int i = placeOf(leaf, from);
        while (true) {
            if (i == leaf.count) {              // this page is finished: on to the next
                leaf = leaf.next;
                i = 0;
                if (leaf == null) {
                    return found;
                }
                steps.open();
            }
            if (leaf.count == 0 || compare(leaf.key(i), to) > 0) {
                return found;
            }
            visitor.visit(leaf.key(i), leaf.value(i));
            found++;
            i++;
        }
    }

    /** Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. @return the old value, or null */
    public String put(int key, String value) {
        if (root.count == most) {               // the only way the tree gets a new row
            Node top = new Node(most, false);
            top.below[0] = root;
            root = top;
            split(root, 0);
        }
        return put(root, key, value);
    }

    private String put(Node node, int key, String value) {
        steps.enter();
        String old = null;
        if (!node.leaf) {
            int i = wayFor(node, key);
            if (node.below[i].count == most) {
                split(node, i);
                i = wayFor(node, key);          // there is one signpost more now
            }
            old = put(node.below[i], key, value);
        } else {                                // base case: entries are only in the lowest row
            int i = placeOf(node, key);
            if (isAt(node, i, key)) {
                old = node.value(i);
                node.values[i] = value;
            } else {
                node.insertEntry(i, key, value);
                size++;
            }
        }
        steps.exit();
        return old;
    }

    /**
     * Removal, from the lowest row. A signpost with the same key may stay: it still points the right way.
     * Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages.
     * @return the value removed, or null
     */
    public String remove(int key) {
        String removed = remove(root, key);
        if (root.count == 0 && !root.leaf) {
            root = root.below[0];               // the only way the tree loses a row
        }
        return removed;
    }

    private String remove(Node node, int key) {
        steps.enter();
        String removed = null;
        if (!node.leaf) {
            int i = wayFor(node, key);
            if (node.below[i].count == fewest) {
                refill(node, i);
                i = wayFor(node, key);          // the signposts may have changed
            }
            removed = remove(node.below[i], key);
        } else {
            int i = placeOf(node, key);
            if (isAt(node, i, key)) {
                removed = node.value(i);
                node.removeKey(i);
                size--;
            }
        }
        steps.exit();
        return removed;
    }

    private Node leafFor(Node node, int key) {
        steps.enter();
        steps.open();
        Node leaf = node.leaf ? node : leafFor(node.below[wayFor(node, key)], key);
        steps.exit();
        return leaf;
    }

    private int compare(int a, int b) {
        return Integer.compare(a, b);
    }

    /** On a leaf: the place of the first key that is not smaller than the one sought, by halving. */
    private int placeOf(Node leaf, int key) {
        int from = 0;
        int to = leaf.count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (compare(leaf.key(middle), key) < 0) {
                from = middle + 1;
            } else {
                to = middle;
            }
        }
        return from;
    }

    private boolean isAt(Node leaf, int i, int key) {
        return i < leaf.count && compare(leaf.key(i), key) == 0;
    }

    /** On a page of signposts: which page to open for a key. It is right of every signpost that is not larger. */
    private int wayFor(Node node, int key) {
        int from = 0;
        int to = node.count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (compare(node.key(middle), key) <= 0) {
                from = middle + 1;
            } else {
                to = middle;
            }
        }
        return from;
    }

    /** Splits the full page at place i below another. */
    private void split(Node above, int i) {
        Node left = above.below[i];
        Node right = new Node(most, left.leaf);
        int start = left.leaf ? fewest : fewest + 1;    // a signpost in the middle moves up; an entry is copied
        for (int j = start; j < most; j++) {
            right.keys[j - start] = left.keys[j];
            if (left.leaf) {
                right.values[j - start] = left.values[j];
                left.values[j] = null;
            }
        }
        for (int j = start; !left.leaf && j <= most; j++) {
            right.below[j - start] = left.below[j];
            left.below[j] = null;
        }
        right.count = most - start;
        above.insertSign(i, left.key(fewest), right);
        left.count = fewest;
        if (left.leaf) {
            right.next = left.next;
            left.next = right;
        }
    }

    /** Joins the pages on both sides of signpost i. Both hold the fewest keys allowed. */
    private void join(Node above, int i) {
        Node left = above.below[i];
        Node right = above.below[i + 1];
        if (!left.leaf) {
            left.keys[left.count++] = above.keys[i];
        }
        for (int j = 0; j < right.count; j++) {
            left.keys[left.count + j] = right.keys[j];
            if (left.leaf) {
                left.values[left.count + j] = right.values[j];
            }
        }
        for (int j = 0; !left.leaf && j <= right.count; j++) {
            left.below[left.count + j] = right.below[j];
        }
        left.count += right.count;
        left.next = right.next;
        above.removeKey(i);
        above.removeBelow(i + 1);
    }

    /** Gives the page at place i one more key: from a neighbour if one has a key to spare, or else by joining two pages. */
    private void refill(Node above, int i) {
        Node node = above.below[i];
        if (i > 0 && above.below[i - 1].count > fewest) {
            Node left = above.below[i - 1];
            int last = left.count - 1;
            node.makeRoom(0);
            if (node.leaf) {
                node.keys[0] = left.keys[last];
                node.values[0] = left.values[last];
            } else {
                node.keys[0] = above.keys[i - 1];
                for (int j = node.count; j > 0; j--) {
                    node.below[j] = node.below[j - 1];
                }
                node.below[0] = left.below[last + 1];
                left.below[last + 1] = null;
            }
            above.keys[i - 1] = left.keys[last];
            left.removeKey(last);
        } else if (i < above.count && above.below[i + 1].count > fewest) {
            Node right = above.below[i + 1];
            if (node.leaf) {
                node.insertEntry(node.count, right.key(0), right.value(0));
                right.removeKey(0);
                above.keys[i] = right.keys[0];
            } else {
                node.insertSign(node.count, above.key(i), right.below[0]);
                above.keys[i] = right.keys[0];
                right.removeKey(0);
                right.removeBelow(0);
            }
        } else {
            join(above, i < above.count ? i : i - 1);
        }
    }
}
