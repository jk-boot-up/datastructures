package com.jk.explore.kdtree;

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
 * <p>Written with loops. The sides left for later wait in an array, which needs one place for each row.
 */
public final class KdTree {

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
        Node above = null;
        Node node = root;
        boolean byX = true;
        int side = 0;
        int row = 1;
        while (node != null) {
            side = order(stop, node.stop, byX);
            if (side == 0) {
                return false;
            }
            above = node;
            node = side < 0 ? node.left : node.right;
            byX = !byX;
            row++;
        }
        Node fresh = new Node(stop, byX);
        if (above == null) {
            root = fresh;
        } else if (side < 0) {
            above.left = fresh;
        } else {
            above.right = fresh;
        }
        size++;
        rows = Math.max(rows, row);
        return true;
    }

    /** Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). */
    public void insertBalanced(Stop[] stops) {
        Stop[] all = stops.clone();
        int[] froms = new int[33];              // parts still to do; each is half as long as the one before
        int[] tos = new int[33];
        boolean[] byXs = new boolean[33];
        int waiting = 1;
        tos[0] = all.length - 1;
        byXs[0] = true;
        while (waiting > 0) {
            waiting--;
            int from = froms[waiting];
            int to = tos[waiting];
            boolean byX = byXs[waiting];
            if (from > to) {
                continue;
            }
            int middle = from + (to - from + 1) / 2;
            select(all, from, to, middle, byX);
            insert(all[middle]);
            froms[waiting] = middle + 1;
            tos[waiting] = to;
            byXs[waiting++] = !byX;
            froms[waiting] = from;
            tos[waiting] = middle - 1;
            byXs[waiting++] = !byX;
        }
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
        Node best = null;
        Node[] others = new Node[rows];         // the other sides of the lines, for later
        long[] gaps = new long[rows];
        int waiting = 0;
        Node node = root;
        while (node != null) {
            steps.look();
            if (best == null || distance(node, x, y) < distance(best, x, y)) {
                best = node;
            }
            long gap = gap(node, x, y);
            others[waiting] = gap < 0 ? node.right : node.left;
            gaps[waiting++] = gap;
            node = gap < 0 ? node.left : node.right;
            while (node == null && waiting > 0) {
                waiting--;
                if (gaps[waiting] * gaps[waiting] < distance(best, x, y)) {     // the line is closer than the best stop
                    node = others[waiting];
                }
            }
        }
        return best == null ? null : best.stop;
    }

    /** The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. */
    public String inside(int fromX, int toX, int fromY, int toY) {
        StringBuilder out = new StringBuilder();
        Node[] parts = new Node[rows + 1];
        int waiting = 0;
        parts[waiting++] = root;
        while (waiting > 0) {
            Node node = parts[--waiting];
            if (node == null) {
                continue;
            }
            steps.look();
            Stop stop = node.stop;
            if (fromX <= stop.x() && stop.x() <= toX && fromY <= stop.y() && stop.y() <= toY) {
                out.append(out.length() > 0 ? ", " : "").append(stop.name());
            }
            if (node.byX ? stop.x() <= toX : stop.y() <= toY) {
                parts[waiting++] = node.right;
            }
            if (node.byX ? fromX <= stop.x() : fromY <= stop.y()) {
                parts[waiting++] = node.left;
            }
        }
        return out.toString();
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
