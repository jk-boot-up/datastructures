"""The ternary search tree: a word list that must be small."""

from animkit import step
from stories.common import calls, costs, side, three_ways

TITLE = "Ternary Search Tree"
SUBTITLE = "A spell-checker's word list: each node has one letter and three ways on, so there are no empty places."
FOUR = "t>h>(a>n* e>n* i>(- n* s*))"
BIG = dict(text=21, box_h=42, dy=72)


def story(v):
    steps = [
        step("A word list that must be small", "Too many empty places",
             """A spell-checker needs a list of all words. A tree of letters, called a trie, finds any word in a few steps. But each of its nodes has
             twenty six places for the next letter, one for each letter of the alphabet, and nearly all of them are empty. That is a lot of
             memory for nothing.""",
             dict(type="array", index=False, size=0, cells=["", "", "e", "", "", "", "", "", "i", "", ""], marks={"2": "ok", "8": "ok"}), "most places are never used"),
        step("One letter, three ways on", "One letter, three ways on",
             """Here a node has only one letter, and three ways to go on. If our letter is the same, go down in the middle, to the next
             letter of the word. If it is smaller, go left. If it is larger, go right. The word then goes straight down the
             middle: t, h, e, n.""",
             three_ways("t>h>e>n*", {"t": "hi", "th": "hi", "the": "hi", "then": "new"}, **BIG), "the same letter: down the middle", ["one letter"]),
        step("One letter, three ways on", "Smaller left, larger right",
             """Than begins with t, h as well, but then it needs an a, and there is an e. A is smaller than e, so it goes to the
             left of e. Thin needs an i, which is larger, and goes to the right. This also has the i, and needs an s, to the right of
             the n. So at each place in a word, the letters make a small search tree.""",
             three_ways(FOUR, {"the": "hi", "tha": "new", "thi": "new", "thin": "hi", "this": "new"}, **BIG), "a is left of e, and i is right of it", ["than fits", "thin needs"]),
        step("Is it a word?", "Is it a word?",
             """Is this in the list? Compare t, and go down. H, and go down. E is not i, so go to the right. I, and go down. N is not s, so go
             right again. There is the s, with a star. Six letters were compared. For thus, the search ends after four, because
             nothing stands to the right of the i.""",
             three_ways(FOUR, {"t": "hi", "th": "hi", "the": "hi", "thi": "hi", "thin": "hi", "this": "ok"}, **BIG), "six letters compared"),
        step("What could it have been?", "An unreadable letter",
             """Somebody could not read one letter of a word: t, h, something, n. Which words fit? At the unreadable letter, the search goes all three ways, and
             everywhere else only one. It finds than, then and thin. Words with the same beginning are found in the
             same way as in a trie.""",
             three_ways(FOUR, {"tha": "hi", "the": "hi", "thi": "hi", "than": "ok", "then": "ok", "thin": "ok"}, **BIG), "all three ways, at one place only"),
        step("A word taken out", "Taking a word out",
             """Then is taken out, so its e and its n are no longer needed. But the e had two neighbours, the a on its left and the i on its right.
             They are joined, just as in a search tree, and all other words are still found.""",
             three_ways("t>h>(a>n* i>(- n* s*) -)", {"tha": "hi", "thi": "hi"}, **BIG), "a and i are joined"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each comparison",
             """In this project, the search is a function that calls itself. Each call compares one letter, and then goes left, right, or down
             the middle. The deepest search among one thousand words is thirty three calls, which is no danger.""",
             calls("t: middle", "h: middle", "e: right", "i: middle", "n: right", "s: a star"), "one call for each letter compared", ["call stack"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Among one thousand words of six letters, thirteen letters are compared on average, if the words arrived in a
             mixed order. If they arrived from A to Z, each new letter goes to the right of the last, and it takes longer. On average that is
             O of the length of the word, plus log n. There are as many nodes as in a trie, but each has three ways on instead of twenty six. To sum
             up: it is a little slower than a trie, and needs much less memory. Thanks for watching.""",
             side(costs("letters compared, mixed order", "best 6", "average 13.0", "worst 20"), costs("letters compared, from A to Z", "best 6", "average 19.5", "worst 33"), vertical=True),
             "O(length + log n) on average", ["mixed order", "from A to Z", "contains", "space", "already in"]))
    return three_ways(FOUR, **BIG), steps
