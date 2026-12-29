"""The inverted index: the index at the back of a book, built by a program."""

from animkit import step
from stories.common import costs, side

TITLE = "Inverted Index"
SUBTITLE = "For each word, the list of the pages it is on, like the index at the back of a book."
BOOK = ["Apple pie with cream", "Pear and apple salad", "Pear pie", "Cream of tomato soup", "Apple soup with cream"]
WORDS = [("and", [2]), ("apple", [1, 2, 5]), ("cream", [1, 4, 5]), ("of", [4]), ("pear", [2, 3]), ("pie", [1, 3]),
         ("salad", [2]), ("soup", [4, 5]), ("tomato", [4]), ("with", [1, 5])]


def story(v):
    def book(marks=None):
        return dict(type="grid", rows=[[page] for page in BOOK], row_labels=["page %d" % (i + 1) for i in range(5)],
                    cell_w=250, cell_h=42, marks={"%d,0" % i: m for i, m in (marks or {}).items()})

    def index(marks=None):
        rows = [pages + [""] * (3 - len(pages)) for _, pages in WORDS]
        m = {"%d,%d" % (i, k): how for i, (_, pages) in enumerate(WORDS) for k in range(len(pages))
             for how in [(marks or {}).get(WORDS[i][0])] if how}
        return dict(type="grid", rows=rows, row_labels=[w for w, _ in WORDS], cell_w=54, cell_h=34, marks=m)

    def lists(*named):
        """Lists of pages, one below the other: (word, pages, marks)."""
        return side(*[dict(type="array", index=False, cells=pages, title=word, marks={str(k): m for k, m in marks.items()})
                      for word, pages, marks in named], vertical=True)

    steps = [
        step("A cookbook without an index", "A cookbook without an index",
             """Here is a very small cookbook with five pages. I have some apples. What can I cook? Without help, I have to read the whole book, page by page. With five pages that is easy. With a thousand pages it is not.""",
             book({0: "hi", 1: "hi", 4: "hi"}), "where are the apples?"),
        step("The index at the back", "The index at the back",
             """So a program goes through the book once. For each word it writes down on which pages it is. Apple is on the pages one, two and five. Soup is on four and five. You know this from the last pages of a real book.
             A book goes from the page to its words. This goes from the word to its pages, the other way round. That is why it is called an inverted index.""",
             side(book(), index()), "from the word to its pages"),
        step("Looking up a word", "Looking up a word",
             """Now the question about the apples is easy. We look up the word apple, and there is the answer: pages one, two and five. The words are kept in a hash table, so the right one is found at once. And what about bananas? The word
             is not in the index, so it is nowhere in the book.""",
             index({"apple": "ok"}), "one look, and three pages"),
        step("Two words at once", "Two words at once",
             """I also have cream. Which pages have both, apple and cream? We take both lists, and begin at the front of each. Page one is in both, so that is the first answer. Then we go on in both lists.""",
             lists(("apple", [1, 2, 5], {0: "ok"}), ("cream", [1, 4, 5], {0: "ok"})), "page 1 is in both lists"),
        step("Two words at once", "Go on where the page is smaller",
             """Now there is a two above and a four below. The lists are sorted, so the two cannot come any more in the lower list. We always go on where the page is smaller. After the two comes five, and five is more than four, so we go on
             below.""",
             lists(("apple", [1, 2, 5], {0: "dim", 1: "hi"}), ("cream", [1, 4, 5], {0: "dim", 1: "hi"})), "2 is smaller, so go on in the upper list"),
        step("Two words at once", "Found in four steps",
             """And there is a five in both lists. So the pages with apple and cream are one and five, and it took four steps. Pears and cream are never together. Not yet.""",
             lists(("apple", [1, 2, 5], {0: "ok", 1: "dim", 2: "ok"}), ("cream", [1, 4, 5], {0: "ok", 1: "dim", 2: "ok"})), "pages 1 and 5",
             show=["1, 5, found in 4 steps"]),
        step("One more page", "One more page",
             """A page is added to the book: pear cake with cream, cream, and more cream. It is page six, and six is larger than all pages before it. So it just goes to the end of each list, and the lists stay sorted. The word cream is there three times,
             but the page is written down only once.""",
             lists(("cream", [1, 4, 5, 6], {3: "new"}), ("pear", [2, 3, 6], {2: "new"})), "6 goes to the end of each list"),
        step("Good days and bad days", "What it costs",
             """What does it cost? In a book with one hundred thousand words, a word is found after about two looks, and five at most. So finding a word is O of one on average. In the worst case, when all words are in the same bucket of the
             hash table, it is O of W, for W words. For two words we walk through both lists, so that is O of A plus B. The space is one number for each word on each page. Every search engine is built around such an index. To sum up:
             read everything once, and then just look it up. Thanks for watching.""",
             costs("looks to find a word", "best 1", "average 2.3", "worst 5"), "O(1) on average to find a word"),
    ]
    return index(), steps
