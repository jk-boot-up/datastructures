"""The trie: a phone that suggests the rest of a word."""

from animkit import step
from stories.common import calls, costs, letters, path, side

TITLE = "Trie"
SUBTITLE = "A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters."
ALL = "(c(a(r*(d* e* t*) t*)) d(o*(g*)))"


def story(v):
    steps = [
        step("The rest of a word", "The rest of a word",
             """You type c, a, r on your phone, and at once it offers card, care and cart. How does it find all words that
             begin with these letters, and again after every letter you type? Reading through the whole dictionary would be far too
             slow.""",
             dict(type="array", index=False, cells=["c", "a", "r", "?"], marks={"3": "hi"}), "which words begin with c, a, r?"),
        step("A tree of letters", "One letter at a time",
             """So the words are kept as a tree of letters. It begins with an empty node at the top. For the word car, go down
             three steps: c, a, r. At the r there is a star, which says: here a word ends.""",
             letters("(c(a(r*)))", path("car", last="new"), text=22, box_h=46), "the star says: a word ends here", ["car is"]),
        step("A tree of letters", "Words share their beginning",
             """Card, care and cat begin with the same letters, so they go the same way, and only the ends are new. Then come cart, do and dog. Seven
             words with twenty three letters fit in eleven nodes. This is called a trie. The word comes from the middle of retrieval,
             which means finding something again.""",
             letters(ALL, {"c": "hi", "ca": "hi", "car": "hi"}, text=22, box_h=46), "seven words in eleven nodes", ["share its beginning", "cart, do", "11 nodes"]),
        step("Is it a word?", "Is it a word?",
             """Is care a word? Go down, letter by letter. At the e there is a star, so yes. And c, a? The letters are there, but there is no
             star, so it is only a beginning. Zebra ends at once, because nothing starts with z.""",
             letters(ALL, path("care", last="ok"), text=22, box_h=46), "down the letters, and look for the star"),
        step("What the phone suggests", "What the phone suggests",
             """Now back to the phone. You type c, a, r. That leads to one node, and every word below it is a suggestion: car, card, care and cart. They are
             even in alphabetical order. If the screen has room for only two, the phone stops after two.""",
             letters(ALL, {"c": "hi", "ca": "hi", "car": "ok", "card": "ok", "care": "ok", "cart": "ok"}, text=22, box_h=46), "everything below this node"),
        step("A word taken out", "Taking a word out",
             """Without card, its letter d is no longer needed, and goes. Do is different. Its letters are still needed for dog. So only
             the star is taken away, and the nodes stay.""",
             letters("(c(a(r*(e* t*) t*)) d(o(g*)))", {"do": "hi"}, text=22, box_h=46), "do loses only its star"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "One call for each letter",
             """In this project, each step down is a function that calls itself with the rest of the word. The call that meets the end of
             the word looks for the star. So the calls are only as many as the word has letters, and one more. That is never
             dangerous.""",
             calls("c, then \"are\"", "a, then \"re\"", "r, then \"e\"", "e, then nothing", "a star: yes"), "as deep as the word is long", ["call stack"]))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? A word of six letters takes six steps, whether there are one thousand words or a million. So
             finding, putting in and taking out are O of the length of the word. The best case is one step, when no word starts with the first letter. The price is the
             space. Each node has twenty six places, one for each letter of the alphabet, and nearly all of them are empty. To sum up:
             a trie finds words by their beginning. Phones, search boxes and dictionaries do this all day. Thanks for
             watching.""",
             costs("steps for a word of 6 letters", "best 1", "worst 6"), "O(length of the word)", ["six letters", "contains", "suggestions", "space", "already in"]))
    return letters(ALL, text=22, box_h=46), steps
