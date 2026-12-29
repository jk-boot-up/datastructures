"""The suffix array: finding a phrase anywhere in a book."""

from animkit import step
from stories.common import costs, side

TITLE = "Suffix Array"
SUBTITLE = "Sort all endings of a text as in a dictionary, and any phrase is found by halves."
TEXT = "banana"
SORTED = sorted(range(6), key=lambda i: TEXT[i:])


def story(v):
    def endings(order, marks=None, title=None):
        """One row for each ending: its place, and its letters."""
        m = {}
        for i, (how, letters) in (marks or {}).items():
            m["%d,0" % i] = how
            m.update({"%d,%d" % (i, j + 1): how for j in range(letters)})
        p = dict(type="grid", rows=[[start] + list(TEXT[start:]) + [""] * start for start in order], cell_w=50, cell_h=40, marks=m)
        return dict(p, title=title) if title else p

    word = dict(type="array", cells=list(TEXT))
    steps = [
        step("A phrase can begin anywhere", "A phrase can begin anywhere",
             """A reader looks for a phrase in a book. It can begin at any letter, even in the middle of a word. Without help, we have to read the whole book, and for the next phrase we have to read it all again. How can we prepare the
             book, so that every phrase is found quickly?""",
             dict(type="array", index=False, cells=list("the_sea_and_the_ship"), marks={str(i): "hi" for i in range(5, 11)}), "where does it say: ea and?"),
        step("All endings of a text", "All endings of a text",
             """Let us take a very short text: banana. We look at all its endings. One begins at the first letter, and that is the whole word. The next one begins at the second letter: anana. And so on, down to a single A. There are six
             endings, one for each letter.""",
             side(word, endings(range(6)), vertical=True), "six letters, six endings"),
        step("All endings of a text", "A phrase begins an ending",
             """Now look for the phrase N, A, N. It begins at place two, and so it is the beginning of the ending that starts there. That is always so. Every phrase in the text is the beginning of one of the endings.""",
             side(dict(word, marks={"2": "hi", "3": "hi", "4": "hi"}), endings(range(6), {2: ("hi", 3)}), vertical=True), "nan is the beginning of nana"),
        step("Sorted as in a dictionary", "Sorted as in a dictionary",
             """So we sort the endings, as the words in a dictionary. First comes A, then ana, anana, banana, na, and nana. We do not have to store all these letters again. The place where each ending begins is enough: five, three, one, zero,
             four, two. This list of numbers is the suffix array.""",
             side(endings(SORTED), dict(type="array", index=False, cells=SORTED, marks={str(i): "ok" for i in range(6)}, title="only these numbers are stored"), vertical=True), "a list of six numbers"),
        step("Finding a phrase", "Finding a phrase",
             """Where is the phrase A, N? We search as in a dictionary. We open the list in the middle, see whether we are too far or not far enough, and go on in that half. All endings that begin with A, N stand together, so we find
             them all at once. It is at place three, and at place one.""",
             endings(SORTED, {1: ("ok", 2), 2: ("ok", 2)}), "both places stand together"),
        step("What is there twice", "What is there twice?",
             """The list can answer another question too. What is the longest phrase that is there twice? Endings that begin alike are neighbours. So we just compare each one with the next one. Ana and anana share three letters, and
             that is the most. So the answer is ana.""",
             endings(SORTED, {1: ("hi", 3), 2: ("hi", 3)}), "neighbours share the most letters"),
        step("Good days and bad days", "What it costs",
             """What does it cost? In a book of about five thousand letters, every phrase was found with about twenty-five looks, and at best and at worst it was nearly the same. So a search is O of m times log n, for a phrase of m letters
             in a text of n letters. Sorting the endings once takes O of n times log n comparisons, and they are slow when long parts of the text are alike. The space is O of n, one number for each letter. And there is a price: when the
             text changes, we have to sort again. To sum up: prepare the text once, and then ask as often as you like. Thanks for watching.""",
             costs("looks for one phrase in a book", "best 24", "average 24.8", "worst 26"), "O(m log n) for each phrase"),
    ]
    return endings(SORTED), steps

