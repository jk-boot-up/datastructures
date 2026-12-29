"""The dynamic array: a playlist that grows."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Dynamic Array"
SUBTITLE = "A playlist that never says it is full: when the array has no room left, everything moves to one twice as long."

FOUR = ["Sunrise", "Rainfall", "Midnight", "Harbour"]
SIX = ["Harbour", "Sunrise", "Rainfall", "Midnight", "Lanterns", "Fireflies"]


def arr(songs, room, marks=None, pointers=(), **more):
    return dict(type="array", cells=songs + [""] * (room - len(songs)), size=len(songs), marks=marks or {},
                pointers=[list(p) for p in pointers], **more)


def story(v):
    song = "each song with its length" if v.generic else "songs"
    steps = [
        step("A playlist with a fixed length", "How long should it be?",
             """A music player keeps a playlist in an array. But an array has a fixed length, and nobody knows how many
             songs will be added. With four places, the fifth song has nowhere to go. With ten thousand places, nearly
             all of them stay empty. We want an array that grows when it has to.""",
             arr(FOUR + ["Lanterns?"], 5, {"4": "bad"}, [(4, "no room")]), "too short, or far too long"),
        step("Songs are added", "Size and capacity",
             """A dynamic array has a plain array inside, and remembers two numbers. The size is how many songs there
             are. The capacity is how many would fit. The new playlist has a capacity of four. The first four """ + song +
             """ go straight into the next free place, one step for each.""",
             arr(FOUR, 4, {"3": "new"}, [(3, "size 4, capacity 4")]), "four songs, and the array is full"),
        step("The fifth song", "Twice the room",
             """Now comes the fifth song, and there is no room. So a new array is made, twice as long, with eight
             places. The four songs are copied over one by one, the fifth is written behind them, and the old array
             is given back. That was five steps instead of one.""",
             side(arr(FOUR, 4, {str(i): "dim" for i in range(4)}, title="the old array: 4 places"),
                  arr(FOUR + ["Lanterns"], 8, {"4": "new", **{str(i): "hi" for i in range(4)}}, title="the new array: 8 places"), vertical=True),
             "four songs copied, one written", ["Lanterns"]),
        step("The fifth song", "Why twice as long?",
             """The next song is easy again: there is room, and nothing is copied. Why twice as long, and not just one
             place longer? With one more place, every single song would mean copying the whole list again. By
             doubling, each copy buys as many free places as there were songs. The longer the list, the rarer the
             copying.""",
             arr(FOUR + ["Lanterns", "Fireflies"], 8, {"5": "new"}, [(5, "one step")]), "room for two more", ["Fireflies"]),
        step("Finding and moving songs", "Moving a song to the front",
             """Everything else works as in any array. To find Harbour, we look at one song after another, four in all.
             To move it to the front, it is taken out, and two songs close the gap. Then five songs make room at the
             front. Reading a song by its number is still one single step.""",
             arr(SIX, 8, {"0": "new", **{str(i): "hi" for i in range(1, 6)}}, [(0, "Harbour")]), "five songs move to make room"),
        step("Songs are taken off", "Giving room back",
             """When songs are taken off, the array should not stay long for ever. When only a quarter of it is used,
             it is made half as long. Why not already at one half? Because then one song more and one song less could
             mean copying every time. And from an empty playlist, nothing can be taken: the program says so.""",
             side(arr(["Harbour", "Sunrise"], 8, title="2 songs in 8 places: a quarter"),
                  arr(["Harbour", "Sunrise"], 4, {"0": "ok", "1": "ok"}, title="now 4 places"), vertical=True), "a quarter full: half as long"),
    ]
    if v.generic:
        steps.append(step("One dynamic array, any type", "Songs, numbers, anything",
                          """The array does not care what it holds. Here it keeps whole songs, and in the next moment
                          plain numbers, the lengths in seconds. The growing and the copying are the same. """ + generic(v),
                          side(dict(type="array", cells=["Sunrise", "Rainfall"], title="songs"), dict(type="array", cells=[180, 215], title="lengths in seconds")),
                          "written once, used for any type"))
    if v.recursive:
        steps.append(step("How deep the calls go", "One call for each song",
                          """Here the copying is written without a loop: copy one song, and then let the function call
                          itself for the rest. For a playlist that is fine. """ + OVERFLOW + """A loop needs only one
                          variable, so long lists are copied with loops.""",
                          calls("copy song 0, then the rest", "copy song 1, then the rest", "copy song 2, then the rest", "copy song 3"),
                          "one waiting call for each song"))
    steps += [
        step("Good days and bad days", "Adding a song",
             """What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one
             step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that
             the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but
             spread over all of them, each one is cheap.""",
             costs("steps to add one song", "best 1", "average 3.0", "worst 1,025"), "O(1), spread over many songs", ["append", "amortised"]),
        step("Good days and bad days", "Searching, and space",
             """Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n.
             Adding or taking out at the front moves every song, and at the end none. For space, the array may have
             twice as many places as songs, just after it has grown. """ + ("""The copying function also needs one waiting
             call for each song. """ if v.recursive else "") + """To sum up: a dynamic array is an ordinary array
             that moves to a longer one before it is too late. Every programming language has one, and it is the list
             that you will use most. Thanks for watching.""",
             costs("songs looked at, among 1,025", "best 1", "average 513", "worst 1,025"), "space O(n), at most about twice the songs",
             ["search:", "at the beginning", "space:", "already in"]),
    ]
    return arr(FOUR, 4), steps
