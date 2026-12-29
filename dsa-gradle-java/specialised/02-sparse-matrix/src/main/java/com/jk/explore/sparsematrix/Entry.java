package com.jk.explore.sparsematrix;

/** One number of the matrix that is not zero, and where it is. */
public record Entry(int row, int column, int value) {
}
