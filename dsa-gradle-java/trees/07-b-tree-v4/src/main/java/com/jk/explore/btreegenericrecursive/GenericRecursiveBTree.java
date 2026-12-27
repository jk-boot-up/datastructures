package com.jk.explore.btreegenericrecursive;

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
 * <p>Written recursively, with one call for each row. A node is made ready before going down into it,
 * so nothing has to be put right on the way back.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRecursiveBTree<K extends Comparable<K>> {

    private final int most;
    /** The fewest keys in any node but the top one, which is also half of what is left when one key goes up. */
    private final int fewest;
    private Node<K> root;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** @param most the most keys in one node: an odd number, 3 or more */
    public GenericRecursiveBTree(int most) {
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
        return contains(root, key);
    }

    /** Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. @return false if the key was there */
    public boolean insert(K key) {
        if (root.count == most) {               // the only way the tree gets a new row
            Node<K> top = new Node<>(most, false);
            top.below[0] = root;
            root = top;
            split(root, 0);
        }
        return insert(root, key);
    }

    /**
     * Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one,
     * which is then removed instead. Nodes on the way that hold the fewest keys allowed get one more
     * first. O(log n) nodes. @return false if the key was not there
     */
    public boolean remove(K key) {
        boolean removed = remove(root, key);
        if (root.count == 0 && !root.leaf) {
            root = root.below[0];               // the only way the tree loses a row
        }
        return removed;
    }

    /** Every key in order: what is below on the left of each key, then the key itself. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        inOrder(root, out);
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

    private boolean contains(Node<K> node, K key) {
        steps.enter();
        steps.open();
        int i = placeOf(node, key);
        boolean found = isAt(node, i, key) || !node.leaf && contains(node.below[i], key);
        steps.exit();
        return found;
    }

    private boolean insert(Node<K> node, K key) {
        steps.enter();
        int i = placeOf(node, key);
        boolean added = false;
        if (!isAt(node, i, key)) {
            if (node.leaf) {                    // base case: new keys always go into the lowest row
                node.insertKey(i, key);
                size++;
                added = true;
            } else if (node.below[i].count == most) {
                split(node, i);                 // a new key is now at place i: look at this node again
                added = insert(node, key);
            } else {
                added = insert(node.below[i], key);
            }
        }
        steps.exit();
        return added;
    }

    private boolean remove(Node<K> node, K key) {
        steps.enter();
        int i = placeOf(node, key);
        boolean found = isAt(node, i, key);
        boolean removed;
        if (node.leaf) {                        // base case: keys are only ever taken from the lowest row
            removed = found;
            if (found) {
                node.removeKey(i);
                size--;
            }
        } else if (found && node.below[i].count > fewest) {
            K smaller = largest(node.below[i]);
            node.keys[i] = smaller;
            removed = remove(node.below[i], smaller);
        } else if (found && node.below[i + 1].count > fewest) {
            K larger = smallest(node.below[i + 1]);
            node.keys[i] = larger;
            removed = remove(node.below[i + 1], larger);
        } else if (found) {
            join(node, i);
            removed = remove(node.below[i], key);
        } else {
            if (node.below[i].count == fewest) {
                refill(node, i);
                i = placeOf(node, key);         // the keys of this node may have changed
            }
            removed = remove(node.below[i], key);
        }
        steps.exit();
        return removed;
    }

    private void inOrder(Node<K> node, StringBuilder out) {
        steps.enter();
        for (int i = 0; i < node.count; i++) {
            if (!node.leaf) {
                inOrder(node.below[i], out);
            }
            write(out, node.key(i));
        }
        if (!node.leaf) {
            inOrder(node.below[node.count], out);
        }
        steps.exit();
    }
}
