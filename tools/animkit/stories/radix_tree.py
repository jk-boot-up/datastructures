"""The radix tree: whole pieces of words in one node."""

from animkit import step
from stories.common import calls, costs, letters, path

TITLE = "Radix Tree"
SUBTITLE = "Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on."
ALL = "(inter(n*(et*) v(al* iew*)))"
BIG = dict(text=22, box_h=48)


def story(v):
    steps = [
        step("Lonely letters", "Lonely letters",
             """A phone keeps its words as a tree of letters, which is called a trie. For the word interview, that makes nine nodes in a row. But on the
             way there is no other word, and so nowhere else to go. Nine nodes for one word is a waste.""",
             dict(type="linked", nodes=list("interv") + ["..."], null_end=False), "one node for each letter"),
        step("A whole piece in one node", "Keep the letters together",
             """So let us keep the letters together. Interview is one piece, in one node. Then comes internet. It is the same as far as inter, and then goes
             another way. So the piece is cut there. Now inter is on top, with net and view below it.""",
             letters("(inter(net* view*))", {"inter": "hi", "internet": "new"}, **BIG), "cut only where the ways part", ["until something branches", "internet leaves"]),
        step("A whole piece in one node", "Two more cuts",
             """Interval has one more letter in common with interview, the v. So view is cut after the v. And intern ends in the
             middle of net, so net is cut as well, and the n gets a star, because a word ends there. Four words now need seven nodes. A
             tree with single letters would need fifteen.""",
             letters(ALL, {"interv": "hi", "intern": "new", "interval": "new"}, **BIG), "four words in seven nodes", ["interval goes", "intern ends", "4 words"]),
        step("Is it a word?", "Is it a word?",
             """Is internet a word? Go down through inter, then n, then e t. There is a star, so yes, after only three
             nodes. Inter is a piece, but it has no star, so it is no word. Interest stops after inter, because no piece
             below starts with e.""",
             letters(ALL, {"inter": "hi", "intern": "hi", "internet": "ok"}, **BIG), "three nodes for eight letters"),
        step("What the phone suggests", "What the phone suggests",
             """You type i, n, t, e, r, v, and the phone suggests interval and interview. What if you type only i, n? That ends in the middle of the piece
             inter. This is no problem. The rest of the piece comes with it, and so all four words are suggested.""",
             letters(ALL, {"interv": "ok", "interval": "ok", "interview": "ok"}, **BIG), "every word below the piece"),
        step("A word taken out", "Pieces grow together again",
             """When interval is taken out, only one way goes on after the v. Then v and i e w are joined into one piece
             again. The same happens after intern is gone. So the tree is always as small as it can be.""",
             letters("(inter(net* view*))", {"internet": "hi", "interview": "hi"}, **BIG), "joined again: net, and view"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each piece",
             """In this project the search is a function that calls itself. Each call compares one piece, and hands the rest of the
             word to the next call. There are fewer pieces than letters, so there are only a few calls.""",
             calls("inter, then \"net\"", "n, then \"et\"", "et, then nothing", "a star: yes"), "one call for each piece", ["call stack"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Among one thousand words of six letters, a search goes through three nodes instead of six. All letters are
             still compared, so it is O of the length of the word. The gain is in the space. Those words need about one thousand one hundred
             nodes, where a trie needs more than four thousand. There are never more than two nodes for each word, however long the
             words are. To sum up: do not split what belongs together. Computers on the internet use such a tree to decide where
             to send data. Thanks for watching.""",
             costs("nodes for 1,000 words", "radix tree 1,111", "trie 4,111") | dict(marks={"0": "ok", "1": "bad"}), "the same speed, much less space", ["six letters", "contains", "space", "two nodes", "already in"]))
    return letters(ALL, **BIG), steps
