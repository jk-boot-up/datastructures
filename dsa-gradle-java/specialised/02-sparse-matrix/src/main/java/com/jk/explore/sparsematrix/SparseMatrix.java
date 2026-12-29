package com.jk.explore.sparsematrix;

/**
 * A large table of numbers in which nearly all are zero, so only the others are stored.
 *
 * <p>The entries stand one row after another, and in each row in the order of the columns. A small list tells where each
 * row begins. The matrix is made once, from all its entries, and does not change after that.
 */
public final class SparseMatrix {

    private final int rows;
    private final int columns;
    private final int[] starts;             // row r is from starts[r] up to, but not including, starts[r + 1]
    private final int[] columnOf;
    private final int[] values;
    private final StepCounter steps = new StepCounter();

    private SparseMatrix(int rows, int columns, int[] starts, int[] columnOf, int[] values) {
        this.rows = rows;
        this.columns = columns;
        this.starts = starts;
        this.columnOf = columnOf;
        this.values = values;
    }

    /** Makes a matrix from its entries, in any order. O(r + c + e) for e entries. */
    public static SparseMatrix of(int rows, int columns, Entry... entries) {
        int[] starts = new int[columns + 1];
        for (Entry e : entries) {
            if (e.row() < 0 || e.row() >= rows || e.column() < 0 || e.column() >= columns) {
                throw new IndexOutOfBoundsException("no such place: " + e);
            }
            starts[e.column() + 1]++;
        }
        addUp(starts);
        int[] next = copyOf(starts);
        int[] rowOf = new int[entries.length];
        int[] values = new int[entries.length];
        for (Entry e : entries) {                               // one column after another
            int place = next[e.column()]++;
            rowOf[place] = e.row();
            values[place] = e.value();
        }
        SparseMatrix matrix = new SparseMatrix(columns, rows, starts, rowOf, values).turned();
        for (int r = 0; r < rows; r++) {
            for (int i = matrix.starts[r] + 1; i < matrix.starts[r + 1]; i++) {
                if (matrix.columnOf[i] == matrix.columnOf[i - 1]) {
                    throw new IllegalArgumentException("two entries for row " + r + ", column " + matrix.columnOf[i]);
                }
            }
        }
        return matrix;
    }

    public int rows() {
        return rows;
    }

    public int columns() {
        return columns;
    }

    public int entries() {
        return values.length;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Where the entries of a row begin, and for the number of rows, where all entries end. */
    public int start(int row) {
        return starts[row];
    }

    public int column(int entry) {
        return columnOf[entry];
    }

    public int value(int entry) {
        return values[entry];
    }

    /** The number at a place, by halves in its row. O(log k) for k entries in the row. */
    public int get(int row, int column) {
        if (row < 0 || row >= rows || column < 0 || column >= columns) {
            throw new IndexOutOfBoundsException("row " + row + ", column " + column);
        }
        int low = starts[row];
        int high = starts[row + 1] - 1;
        while (low <= high) {
            int middle = (low + high) / 2;
            steps.look();
            if (columnOf[middle] == column) {
                return values[middle];
            }
            if (columnOf[middle] < column) {
                low = middle + 1;
            } else {
                high = middle - 1;
            }
        }
        return 0;
    }

    /** For each row: every number times the number of its column, added up. Zeros add nothing. O(r + e). */
    public long[] times(int... numbers) {
        if (numbers.length != columns) {
            throw new IllegalArgumentException("one number for each column, please");
        }
        long[] sums = new long[rows];
        for (int r = 0; r < rows; r++) {
            for (int i = starts[r]; i < starts[r + 1]; i++) {
                steps.look();
                sums[r] += (long) values[i] * numbers[columnOf[i]];
            }
        }
        return sums;
    }

    /** The matrix with rows and columns changed over. O(r + c + e). */
    public SparseMatrix turned() {
        int[] turnedStarts = new int[columns + 1];
        for (int column : columnOf) {
            turnedStarts[column + 1]++;
        }
        addUp(turnedStarts);
        int[] next = copyOf(turnedStarts);
        int[] rowOf = new int[values.length];
        int[] turnedValues = new int[values.length];
        for (int r = 0; r < rows; r++) {
            for (int i = starts[r]; i < starts[r + 1]; i++) {
                steps.look();
                int place = next[columnOf[i]]++;                // the rows come in order, so they stay in order
                rowOf[place] = r;
                turnedValues[place] = values[i];
            }
        }
        return new SparseMatrix(columns, rows, turnedStarts, rowOf, turnedValues);
    }

    /** From how many there are in each row, to where each row begins. */
    private static void addUp(int[] counts) {
        for (int i = 1; i < counts.length; i++) {
            counts[i] += counts[i - 1];
        }
    }

    private static int[] copyOf(int[] numbers) {
        int[] copy = new int[numbers.length];
        for (int i = 0; i < numbers.length; i++) {
            copy[i] = numbers[i];
        }
        return copy;
    }
}
