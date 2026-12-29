"""The gap buffer: typing in a text editor."""

from animkit import step
from stories.common import costs

TITLE = "Gap Buffer"
SUBTITLE = "A text editor keeps its free places at the cursor, so typing moves nothing."


def story(v):
    def page(text, marks=None, **more):
        """'.' is a free place, '_' is a space."""
        m = {str(i): "dim" for i, c in enumerate(text) if c == "."}
        m.update({str(k): x for k, x in (marks or {}).items()})
        p = dict(type="array", index=False, cells=["" if c in "._" else c for c in text], marks=m)
        if "." in text:
            p["pointers"] = [[text.index("."), "cursor"]]
        return dict(p, **more)

    steps = [
        step("Typing in the middle of a text", "Typing in the middle",
             """A text is a row of letters. When somebody types a letter in the middle, all later letters have to make room for it. In a text of ten thousand letters, that would be five thousand moves for
             every key that is pressed. A text editor has to do better.""",
             page("Dear_An,", {3: "new", 4: "hi", 5: "hi", 6: "hi", 7: "hi"}), "all later letters would have to move"),
        step("A gap at the cursor", "A gap at the cursor",
             """The trick is to keep some free places, and to keep them where the cursor is. Here somebody has typed eight letters, and there are four free places right behind them. This is called the gap. The next letter just goes
             into it.""",
             page("Dear_An,...."), "eight letters and four free places"),
        step("The cursor moves", "The cursor moves",
             """But an N is missing in the name Ann. So the cursor goes one place back. The gap has to be where the cursor is, so the comma jumps over the gap to the other side. That is one move.""",
             page("Dear_An....,", {11: "hi"}), "one letter jumps over the gap"),
        step("The cursor moves", "The letter goes into the gap",
             """Now the N is typed. It goes into the first free place, and nothing else moves. The gap is one place smaller.""",
             page("Dear_Ann...,", {7: "new"}), "no moves at all"),
        step("Deleting makes the gap larger", "The cursor goes further back",
             """Then the first word shall be changed. The cursor goes behind it, and so four places back. Four letters jump over the gap, one after another.""",
             page("Dear..._Ann,", {7: "hi", 8: "hi", 9: "hi", 10: "hi"}), "four moves for four places"),
        step("Deleting makes the gap larger", "Deleting makes the gap larger",
             """Now the word is deleted, with four strokes of the delete key. Nothing is moved. The gap just begins four places earlier, so it is larger now.""",
             page("......._Ann,"), "the gap begins earlier, that is all"),
        step("Deleting makes the gap larger", "Another word is typed",
             """And another word is typed: Hello. Its five letters fill five free places, and two are left.""",
             page("Hello.._Ann,", {i: "new" for i in range(5)}), "five letters, no moves"),
        step("The gap is full", "The gap is full",
             """Five more letters are typed, but there are only two free places. When the gap is full, the array is doubled, and all letters are copied once. Since it is doubled each time, that happens very rarely. The text is now: Hello dear
             Ann.""",
             page("Hello_dear........._Ann,", {i: "new" for i in range(5, 10)}),
             "the array is doubled, and all is copied once"),
        step("Good days and bad days", "What it costs",
             """What does it cost? In a text of ten thousand letters, a jump to the middle takes five thousand moves, but only once. Then one thousand letters are typed there without a single move. So typing is O of one on average, and O of n when
             the gap is full. Deleting is O of one. Moving the cursor is O of n for a far jump. If each letter is typed at quite another place, that is more than three thousand moves each time. But nobody writes like that. The space is
             O of n, the text and the gap. To sum up: keep the free places where the work is. Thanks for watching.""",
             costs("moves for each letter, typed at one place", "best 0", "average 0.0", "worst 0"), "O(1) to type, O(n) for a far jump", show=["takes 5,000 moves, once", "best 0, average 0.0, worst 0"]),
    ]
    return page("Dear_An,...."), steps
