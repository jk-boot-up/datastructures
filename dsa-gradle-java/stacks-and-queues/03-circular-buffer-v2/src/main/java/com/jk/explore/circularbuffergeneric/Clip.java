package com.jk.explore.circularbuffergeneric;

/** One second of video: a type of our own, to show that the buffer holds any type of object. */
public record Clip(String time, int speed) {

    @Override
    public String toString() {
        return time + "@" + speed;
    }
}
