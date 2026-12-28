package com.jk.explore.kdtreerecursive;

/**
 * A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers;
 * here it is two, x and y.
 *
 * <p>The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x
 * again. To find the nearest stop, go to the side where you are standing, and look at the other side of a
 * line only when the line is closer than the best stop so far.
 *
 * <p>Taking a stop out is awkward, because each node divides the map for all below it. Most programs build
 * the tree again instead, and so this one has no removal.
 *
 * <p>Written recursively, one call for each row.
 */
public final class RecursiveKdTree {

    private Node root;
    private int size;
    private int rows;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    public int size() {
        return size;
    }

    /** The number of rows, which is the length of the longest way down. */
    public int rows() {
        return rows;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds a stop. Average O(log n), worst O(n). @return false if there is one in the same place */
    public boolean insert(Stop stop) {
        int before = size;
        root = insert(root, stop, true, 1);
        return size > before;
    }

    private Node insert(Node node, Stop stop, boolean byX, int row) {
        steps.enter();
        Node top = node;
        if (node == null) {                     // base case: an empty place takes the new node
            top = new Node(stop, byX);
            size++;
            rows = Math.max(rows, row);
        } else {
            int side = order(stop, node.stop, byX);
            if (side < 0) {
                node.left = insert(node.left, stop, !byX, row + 1);
            } else if (side > 0) {
                node.right = insert(node.right, stop, !byX, row + 1);
            }
        }
        steps.exit();
        return top;
    }

    /** Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). */
    public void insertBalanced(Stop[] stops) {
        Stop[] all = stops.clone();
        insertBalanced(all, 0, all.length - 1, true);
    }

    private void insertBalanced(Stop[] all, int from, int to, boolean byX) {
        if (from > to) {
            return;
        }
        int middle = from + (to - from + 1) / 2;
        select(all, from, to, middle, byX);
        insert(all[middle]);
        insertBalanced(all, from, middle - 1, !byX);
        insertBalanced(all, middle + 1, to, !byX);
    }

    /** Puts the stop that belongs in the middle there, with the smaller ones before it and the larger ones after it. */
    private static void select(Stop[] all, int first, int last, int middle, boolean byX) {
        int from = first;
        int to = last;
        while (from < to) {
            Stop pivot = all[(from + to) / 2];
            int i = from;
            int j = to;
            while (i <= j) {
                while (order(all[i], pivot, byX) < 0) {
                    i++;
                }
                while (order(all[j], pivot, byX) > 0) {
                    j--;
                }
                if (i <= j) {
                    Stop moved = all[i];
                    all[i++] = all[j];
                    all[j--] = moved;
                }
            }
            if (middle <= j) {
                to = j;
            } else if (middle >= i) {
                from = i;
            } else {
                return;
            }
        }
    }

    /** The stop nearest to a place, or null when there are no stops. Average O(log n), worst O(n). */
    public Stop nearest(int x, int y) {
        Node found = nearest(root, x, y, null);
        return found == null ? null : found.stop;
    }

    /** The nearest of the best stop so far and all those from this node on. */
    private Node nearest(Node node, int x, int y, Node best) {
        if (node == null) {
            return best;
        }
        steps.enter();
        steps.look();
        Node found = best == null || distance(node, x, y) < distance(best, x, y) ? node : best;
        long gap = gap(node, x, y);
        found = nearest(gap < 0 ? node.left : node.right, x, y, found);
        if (gap * gap < distance(found, x, y)) {        // the line is closer than the best stop
            found = nearest(gap < 0 ? node.right : node.left, x, y, found);
        }
        steps.exit();
        return found;
    }

    /** The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. */
    public String inside(int fromX, int toX, int fromY, int toY) {
        StringBuilder out = new StringBuilder();
        inside(root, fromX, toX, fromY, toY, out);
        return out.toString();
    }

    private void inside(Node node, int fromX, int toX, int fromY, int toY, StringBuilder out) {
        if (node == null) {
            return;
        }
        steps.enter();
        steps.look();
        Stop stop = node.stop;
        if (fromX <= stop.x() && stop.x() <= toX && fromY <= stop.y() && stop.y() <= toY) {
            out.append(out.length() > 0 ? ", " : "").append(stop.name());
        }
        if (node.byX ? fromX <= stop.x() : fromY <= stop.y()) {
            inside(node.left, fromX, toX, fromY, toY, out);
        }
        if (node.byX ? stop.x() <= toX : stop.y() <= toY) {
            inside(node.right, fromX, toX, fromY, toY, out);
        }
        steps.exit();
    }

    /** By x, and by y when they are equal; or the other way round. */
    private static int order(Stop a, Stop b, boolean byX) {
        int x = Integer.compare(a.x(), b.x());
        int y = Integer.compare(a.y(), b.y());
        return byX ? (x != 0 ? x : y) : (y != 0 ? y : x);
    }

    /** How far a place is from the line of a node; below 0 on the left side. */
    private static long gap(Node node, int x, int y) {
        return node.byX ? (long) x - node.stop.x() : (long) y - node.stop.y();
    }

    /** The distance multiplied by itself, which is enough to compare two distances. */
    private static long distance(Node node, int x, int y) {
        long dx = (long) x - node.stop.x();
        long dy = (long) y - node.stop.y();
        return dx * dx + dy * dy;
    }
}
