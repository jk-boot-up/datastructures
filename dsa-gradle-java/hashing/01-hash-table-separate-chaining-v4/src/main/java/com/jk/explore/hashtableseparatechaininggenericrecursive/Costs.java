package com.jk.explore.hashtableseparatechaininggenericrecursive;

import java.util.Locale;

/** Sums up costs the demo has measured, and prints numbers the same way on every machine. */
final class Costs {

    private Costs() {
    }

    /** The smallest, the mean and the largest of the measured costs. */
    static String bestAverageWorst(long[] costs) {
        long best = costs[0];
        long worst = costs[0];
        long total = 0;
        for (int i = 0; i < costs.length; i++) {
            if (costs[i] < best) {
                best = costs[i];
            }
            if (costs[i] > worst) {
                worst = costs[i];
            }
            total += costs[i];
        }
        return "best " + number(best) + ", average " + oneDecimal((double) total / costs.length)
                + ", worst " + number(worst);
    }

    /** A whole number with commas: 1,000,000. */
    static String number(long n) {
        return String.format(Locale.ROOT, "%,d", n);
    }

    /** A number with one decimal place: 3.5. */
    static String oneDecimal(double x) {
        return String.format(Locale.ROOT, "%,.1f", x);
    }
}
