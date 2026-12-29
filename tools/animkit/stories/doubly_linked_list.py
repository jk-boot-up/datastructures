"""The doubly linked list: a photo viewer with a next and a previous button."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Doubly Linked List"
SUBTITLE = "A photo viewer that goes forwards and backwards, because every photo knows both of its neighbours."
SIZE = dict(beach="4MB", harbour="5MB", blurry="3MB", sunset="6MB", airport="2MB", lunch="1MB")
JAVA = dict(beach="400KB", harbour="520KB", blurry="310KB", sunset="640KB", airport="210KB", lunch="150KB")


def story(v):
    sizes = JAVA if v.lang == "java" else SIZE

    def album(names, marks=None, pointers=None, **more):
        names = names.split()
        ends = [[0, "head"], [len(names) - 1, "tail"]] if len(names) > 1 else [[0, "head and tail"]]
        return dict(type="linked", double=True, nodes=[n + " " + sizes[n] if v.generic else n for n in names],
                    marks={str(names.index(k)): m for k, m in (marks or {}).items()}, pointers=pointers or ends, **more)

    steps = [
        step("A viewer that can only go forwards", "Only forwards",
             """A photo viewer shows an album, one picture after another. If each photo only points at the next one,
             the next button is easy. But the previous button is not. The viewer would have to start again at the
             first photo, and walk until it stands one before the photo on the screen.""",
             dict(album("beach harbour blurry sunset", {"blurry": "hi"}, [[2, "on the screen"]]), double=False), "how do we go back?"),
        step("A pointer each way", "A pointer each way",
             """So each photo gets a second pointer, to the one before it. This is a doubly linked list. The list also
             remembers both ends: the head is the first photo, and the tail is the last. Now next is one step, and
             previous is one step too. The whole album can be shown from either end.""",
             album("beach harbour blurry sunset"), "next and previous: one step each"),
        step("The bad photo goes", "The bad photo goes",
             """One photo is blurry, and it is deleted. Harbour and sunset are its neighbours, and now they point at
             each other. Because the blurry photo knows both of them, nobody has to search for the one before it.""",
             album("beach harbour sunset", {"harbour": "hi", "sunset": "hi"}), "the two neighbours point at each other", ["harbour and sunset"]),
        step("The bad photo goes", "Taking the last one",
             """The last photo is taken away as well. In a list with one pointer, that means walking along the whole
             album. Here, the tail knows the photo before it, and it is done in one step.""",
             album("beach harbour", {"harbour": "ok"}), "one step at the end too", ["delete_at_end|deleteAtEnd"]),
        step("Photos added anywhere", "Photos added anywhere",
             """A photo of the airport goes in front, and lunch goes in between. For a new photo in the middle, four
             pointers are set: two in the new photo, and one in each neighbour. That is the price of the second
             pointer. There is a little more to keep in order at each change.""",
             album("airport beach lunch harbour", {"airport": "new", "lunch": "new"}), "four pointers for one photo in the middle", ["lunch at position 2|insertAtPosition(2, lunch)", "search"]),
        step("Photos added anywhere", "Newest first",
             """The visitor wants the newest photo first. Each photo swaps its two pointers, so that next becomes
             previous, and previous becomes next. Head and tail change places. No photo is moved or copied.""",
             album("harbour lunch beach airport", {"harbour": "hi", "airport": "hi"}), "every pair of pointers is swapped", ["newest first"]),
        step("The last photo", "The last photo",
             """In the end one photo is left. It is the head and the tail at the same time, and both of its pointers
             are null. This is where many programs go wrong, so it is worth a test. When that one is gone too, the
             album is empty, and there is nothing more to delete.""", album("airport"), "head and tail at the same time"),
    ]
    if v.recursive:
        steps.append(step("How deep the calls go", "How deep the calls go",
                          """The walks along the album are written with functions that call themselves, one call for each
                          photo. """ + OVERFLOW + """At the two ends there is no walk, and so no waiting calls at all.""",
                          calls("photo 1", "photo 2", "photo 3", "..."), "one waiting call for each photo"))
    if v.generic:
        steps.append(step("One list, any type", "One list, any type",
                          """The list does not know that it holds photos. The same list can hold their sizes, which are
                          plain numbers. """ + generic(v), dict(type="linked", double=True, nodes=[400, 520] if v.lang == "java" else [4, 5, 6]), "the same list, now with numbers"))
    steps += [
        step("Good days and bad days", "Fast at both ends",
             """What does it cost? Adding or taking away at either end is one step, in the best, the average and the
             worst case: O of one. That is what the second pointer buys.""",
             costs("at the front, and at the end", "best 1", "average 1", "worst 1"), "O(1) at both ends", ["either end"]),
        step("Good days and bad days", "Slow to search",
             """Searching is as slow as in any linked list: one step at best, five hundred on average among a thousand,
             and a thousand at worst. That is O of n. The space is two pointers for each photo instead of one. """ +
             ("The recursive walks also need one waiting call for each photo. " if v.recursive else "") +
             """To sum up: a doubly linked list goes both ways, and is quick at both ends. It is used where things come
             and go at both sides, such as a browser's history. Thanks for watching.""",
             costs("nodes looked at, among 1,000", "best 1", "average 500.5", "worst 1,000"), "O(n) to search", ["search, and", "space:", "already in"]),
    ]
    return album("beach harbour blurry sunset"), steps
