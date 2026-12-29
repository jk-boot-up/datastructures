"""Pictures and sentences that many stories share."""

import re


def costs(title, *cells):
    """The best, average and worst case side by side, such as costs("steps", "best 1", "average 4.0", "worst 7")."""
    same = len(cells) > 1 and len({t.split()[-1] for t in cells}) == 1      # just as good on a bad day
    marks = {str(i): "ok" if same or t.startswith("best") else "bad" if t.startswith("worst") else "hi" for i, t in enumerate(cells)}
    return dict(type="array", index=False, cells=list(cells), marks=marks, title=title)


def calls(*cells):
    """Waiting calls on the call stack; the one that runs now is on top."""
    return dict(type="stack", width=max(220, max(map(len, cells)) * 13 + 40), cells=list(cells), top_label="now",
                marks={str(len(cells) - 1): "hi"})


def side(*items, **more):
    return dict(type="group", items=list(items), **more)


def generic(v):
    """How one structure for every type is written in this language."""
    return {
        "java": """In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.""",
        "cpp": """In C++, this is a template. The compiler makes a separate one for each type that is used, and refuses
                a value of the wrong type.""",
        "c": """The C language has no special feature for this. The structure works with pointers that may point at
                anything, and the program hands over small functions that know how to compare or print one element.
                The compiler cannot notice a wrong type, so here the programmer has to be careful.""",
    }[v.lang]


OVERFLOW = """Each call that waits needs a little memory, on a part of the memory called the call stack. That part is
not large. With a million elements it is full, and the program is stopped. """


# ---------------------------------------------- trees, written as the demos print them ----

def _tokens(text):
    return re.findall(r"\[[^\]]*\]|[()]|[^\s()\[\]]+", text)


def tree(shape, marks=None, title=None, **more):
    """A binary tree from "((12 25 37) 50 (62 75 87))"; "-" is an empty side, "ant*" is red, "1:40" shows 40 small."""
    red, toks = {}, _tokens(shape)

    def label(t):
        if t.endswith("*"):
            red[t[:-1]] = "red"
            t = t[:-1]
        return re.sub("[:/]", "|", t)

    def node():
        t = toks.pop(0)
        if t == "-":
            return None
        if t != "(":
            return [label(t)]
        left, key, right = node(), label(toks.pop(0)), node()
        assert toks.pop(0) == ")", shape
        return [key, left, right]

    root = node()
    assert not toks, shape
    p = dict(type="tree", tree=root, marks=marks or {}, colours=red, **more)
    return dict(p, title=title) if title else p


def drawers(shape, marks=None, title=None, **more):
    """A tree with several keys in a node, from "([10] 20 [30 40])"."""
    toks = _tokens(shape)

    def node():
        t = toks.pop(0)
        if t.startswith("["):
            return [t[1:-1]]
        assert t == "(", shape
        kids, keys = [node()], []
        while toks[0] != ")":
            keys.append(toks.pop(0))
            kids.append(node())
        toks.pop(0)
        return ["s%s~%s" % ("_".join(keys), "  ".join(keys))] + kids

    p = dict(type="tree", boxes=True, tree=node(), marks=marks or {}, **more)
    assert not toks, shape
    return dict(p, title=title) if title else p


def letters(shape, marks=None, title=None, **more):
    """A tree of letters or pieces of words, from "(c(a(r*(d* e*) t*)))". A mark's key is all the letters down to a node."""
    toks = re.findall(r"[()]|[a-z]+\*?", shape)

    def nodes(before):
        found = []
        while toks and toks[0] != ")":
            t = toks.pop(0)
            path = before + t.rstrip("*")
            kids = []
            if toks and toks[0] == "(":
                toks.pop(0)
                kids = nodes(path)
                assert toks.pop(0) == ")", shape
            found.append(["%s~%s" % (path, t)] + kids)
        return found

    assert toks.pop(0) == "(", shape
    p = dict(type="tree", boxes=True, tree=["top~ "] + nodes(""), marks=marks or {}, **more)
    return dict(p, title=title) if title else p


def path(word, mark="hi", last=None):
    """The marks for all nodes on the way down a tree of letters."""
    marks = {word[:i]: mark for i in range(1, len(word) + 1)}
    return dict(marks, **({word: last} if last else {}))


def three_ways(shape, marks=None, title=None, **more):
    """A ternary search tree from "t>h>(a>n* e>n* -)". A mark's key is the letters before a node, and its own."""
    toks = re.findall(r"[()>-]|[a-z]\*?", shape)

    def node(before):
        t = toks.pop(0)
        if t == "-":
            return None
        if t == "(":
            left, me, right = node(before), node(before), node(before)
            assert toks.pop(0) == ")", shape
            return [me[0], left, me[1] if len(me) > 1 else None, right]
        path = before + t.rstrip("*")
        me = ["%s~%s" % (path, t)]
        if toks and toks[0] == ">":
            toks.pop(0)
            me.append(node(path))
        return me

    p = dict(type="tree", boxes=True, tree=node(""), marks=marks or {}, **more)
    assert not toks, shape
    return dict(p, title=title) if title else p


def rows(cells, marks=None, title=None, ways=2, **more):
    """A heap that is kept in an array, drawn as the tree it stands for, with the given number of ways down."""
    def node(i):
        kids = [node(k) if k < len(cells) else None for k in range(ways * i + 1, ways * i + ways + 1)]
        return [cells[i]] + (kids if any(kids) else [])

    p = dict(type="tree", tree=node(0), marks={str(k): m for k, m in (marks or {}).items()}, **more)
    return dict(p, title=title) if title else p


def family(shape, marks=None, title=None, **more):
    """Trees with any number of ways down, from "3(4(10) 7) | 5(8)", where "|" begins the next tree."""
    toks = re.findall(r"[()|]|[^\s()|]+", shape)

    def node():
        me = [toks.pop(0)]
        if toks and toks[0] == "(":
            toks.pop(0)
            while toks[0] != ")":
                me.append(node())
            toks.pop(0)
        return me

    trees = []
    while toks:
        t = node()
        names = set(re.findall(r"[^\s()|\[\]',]+", str(t)))
        trees.append(dict(type="tree", tree=t, marks={k: m for k, m in (marks or {}).items() if k in names}, **more))
        if toks:
            assert toks.pop(0) == "|", shape
    p = trees[0] if len(trees) == 1 else side(*trees)
    return dict(p, title=title) if title else p
