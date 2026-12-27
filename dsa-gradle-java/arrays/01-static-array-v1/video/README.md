# Static Array — Teaching Video

A narrated, slide-based video built by `./build_video.sh` with the course's videokit library.

| File | What it is |
| --- | --- |
| `static-array-v1-explained.mp4` | the video, 1920×1080 |
| `static-array-v1-explained.m4a` | audio only |
| `static-array-v1-explained.srt` | subtitles |
| `poster.png` | the opening frame |

**Narration:** Piper `en_US-amy-medium`, speed 0.8, longer pauses (the `amy-slow` voice). Scenes are generated from `../ds.toml` into `scenes.py`.

Suggested description:

> Static Array in Java, explained through one weather station and its list of temperatures. The week starts out in seven separate variables, where even finding the hottest day means writing every comparison by hand. One array fixes that, and we see how the computer reaches any reading in a single calculation. Then the station's own questions lead the way: finding a value with linear search, finding it faster with binary search on a sorted copy (20 comparisons instead of a million), making room for a reading that was left out, removing one that was wrong, and running out of space. Every cost is counted, not just claimed. We then look at the best, average and worst case of every operation, in time and in space, and at how the static array compares with a dynamic array and a linked list.
