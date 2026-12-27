package com.jk.explore.btreegeneric;

/**
 * A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.
 *
 * <p>When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few
 * rows and wide nodes. Here a node holds up to {@code most} keys in order, and between any two of them
 * is the way down to the keys that lie between those two.
 *
 * <p>A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its
 * lowest nodes are always in the same row. Every node but the top one is kept nearly half full or
 * more, so there are never more than about log2(n) / log2(most / 2) rows.
 *
 * <p>Written with loops that go down once. A node is made ready before going down into it, so nothing
 * has to be put right on the way back.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericBTree<K extends Comparable<K>> {

    private final int most;
    /** The fewest keys in any node but the top one, which is also half of what is left when one key goes up. */
    private final int fewest;
    private Node<K> root;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** @param most the most keys in one node: an odd number, 3 or more */
    public GenericBTree(int most) {
        if (most < 3 || most % 2 == 0) {
            throw new IllegalArgumentException("a node must hold an odd number of keys, 3 or more, not " + most);
        }
        this.most = most;
        this.fewest = most / 2;
        this.root = new Node<>(most, true);
    }

    public Node<K> root() {
        return root;
    }

    public int size() {
        return size;
    }

    /** The number of rows, the same on every way down. O(log n). */
    public int height() {
        int rows = 1;
        for (Node<K> node = root; !node.leaf; node = node.below[0]) {
            rows++;
        }
        return rows;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Is the key in the tree? O(log n) keys compared, in at most one node of each row. */
    public boolean contains(K key) {
        Node<K> node = root;
        while (true) {
            steps.open();
            int i = placeOf(node, key);
            if (isAt(node, i, key)) {
                return true;
            }
            if (node.leaf) {
                return false;
            }
            node = node.below[i];
        }
    }

    /** Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. @return false if the key was there */
    public boolean insert(K key) {
        if (root.count == most) {               // the only way the tree gets a new row
            Node<K> top = new Node<>(most, false);
            top.below[0] = root;
            root = top;
            split(root, 0);
        }
        Node<K> node = root;
        while (true) {
            int i = placeOf(node, key);
            if (isAt(node, i, key)) {
                return false;
            }
            if (node.leaf) {
                node.insertKey(i, key);
                size++;
                return true;
            }
            if (node.below[i].count == most) {
                split(node, i);                 // a new key is now at place i: look at this node again
            } else {
                node = node.below[i];
            }
        }
    }

    /**
     * Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one,
     * which is then removed instead. Nodes on the way that hold the fewest keys allowed get one more
     * first. O(log n) nodes. @return false if the key was not there
     */
    public boolean remove(K key) {
        boolean removed = removeFromRoot(key);
        if (root.count == 0 && !root.leaf) {
            root = root.below[0];               // the only way the tree loses a row
        }
        return removed;
    }

    /** Every key in order: what is below on the left of each key, then the key itself. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        @SuppressWarnings("unchecked")
        Node<K>[] path = (Node<K>[]) new Node<?>[height()];
        int[] next = new int[path.length];      // the next key to write in each node of the path
        int row = 0;
        path[0] = root;
        while (row >= 0) {
            Node<K> node = path[row];
            if (!node.leaf) {                   // down on the left of the next key, as far as possible
                path[++row] = node.below[next[row - 1]];
                next[row] = 0;
                continue;
            }
            for (int i = 0; i < node.count; i++) {
                write(out, node.key(i));
            }
            row--;
            while (row >= 0 && next[row] == path[row].count) {
                row--;                          // this node is finished
            }
            if (row >= 0) {
                write(out, path[row].key(next[row]++));
            }
        }
        return out.toString();
    }

    private void write(StringBuilder out, K key) {
        out.append(out.length() > 0 ? ", " : "").append(key);
    }

    private int compare(K a, K b) {
        steps.compare();
        return a.compareTo(b);
    }

    /** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
    private int placeOf(Node<K> node, K key) {
        int from = 0;
        int to = node.count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (compare(node.key(middle), key) < 0) {
                from = middle + 1;
            } else {
                to = middle;
            }
        }
        return from;
    }

    private boolean isAt(Node<K> node, int i, K key) {
        return i < node.count && compare(node.key(i), key) == 0;
    }

    /** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
    private void split(Node<K> above, int i) {
        Node<K> full = above.below[i];
        Node<K> right = new Node<>(most, full.leaf);
        for (int j = 0; j < fewest; j++) {
            right.keys[j] = full.keys[fewest + 1 + j];
        }
        for (int j = 0; !full.leaf && j <= fewest; j++) {
            right.below[j] = full.below[fewest + 1 + j];
            full.below[fewest + 1 + j] = null;
        }
        right.count = fewest;
        full.count = fewest;
        above.insertKey(i, full.key(fewest));
        above.insertBelow(i + 1, right);
    }

    /** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
    private void join(Node<K> above, int i) {
        Node<K> left = above.below[i];
        Node<K> right = above.below[i + 1];
        left.keys[left.count++] = above.removeKey(i);
        above.removeBelow(i + 1);
        for (int j = 0; j < right.count; j++) {
            left.keys[left.count + j] = right.keys[j];
        }
        for (int j = 0; !left.leaf && j <= right.count; j++) {
            left.below[left.count + j] = right.below[j];
        }
        left.count += right.count;
    }

    /** Gives the node at place i one more key: from a neighbour if one has a key to spare, or else by joining two nodes. */
    private void refill(Node<K> above, int i) {
        Node<K> node = above.below[i];
        if (i > 0 && above.below[i - 1].count > fewest) {
            Node<K> left = above.below[i - 1];
            node.insertKey(0, above.key(i - 1));
            above.keys[i - 1] = left.removeKey(left.count - 1);
            if (!node.leaf) {
                node.insertBelow(0, left.below[left.count + 1]);
                left.below[left.count + 1] = null;
            }
        } else if (i < above.count && above.below[i + 1].count > fewest) {
            Node<K> right = above.below[i + 1];
            node.insertKey(node.count, above.key(i));
            above.keys[i] = right.removeKey(0);
            if (!node.leaf) {
                node.below[node.count] = right.removeBelow(0);
            }
        } else {
            join(above, i < above.count ? i : i - 1);
        }
    }

    private K largest(Node<K> part) {
        Node<K> node = part;
        while (!node.leaf) {
            node = node.below[node.count];
        }
        return node.key(node.count - 1);
    }

    private K smallest(Node<K> part) {
        Node<K> node = part;
        while (!node.leaf) {
            node = node.below[0];
        }
        return node.key(0);
    }

    private boolean removeFromRoot(K key) {
        K sought = key;
        Node<K> node = root;
        while (true) {
            int i = placeOf(node, sought);
            boolean found = isAt(node, i, sought);
            if (node.leaf) {                    // keys are only ever taken from the lowest row
                if (found) {
                    node.removeKey(i);
                    size--;
                }
                return found;
            }
            if (found && node.below[i].count > fewest) {
                sought = largest(node.below[i]);
                node.keys[i] = sought;
            } else if (found && node.below[i + 1].count > fewest) {
                sought = smallest(node.below[i + 1]);
                node.keys[i] = sought;
                i++;
            } else if (found) {
                join(node, i);
            } else if (node.below[i].count == fewest) {
                refill(node, i);
                i = placeOf(node, sought);      // the keys of this node may have changed
            }
            node = node.below[i];
        }
    }
}
