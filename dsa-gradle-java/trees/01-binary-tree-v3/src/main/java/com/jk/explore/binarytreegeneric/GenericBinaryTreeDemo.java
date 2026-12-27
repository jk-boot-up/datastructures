package com.jk.explore.binarytreegeneric;

/** Follows someone who draws a family tree: a person, two parents above, and their parents above them. */
public final class GenericBinaryTreeDemo {

    private GenericBinaryTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static Person person(String name, int born) {
        return new Person(name, born);
    }

    /** Ida's family, three generations back. */
    static GenericBinaryTree<Person> family() {
        GenericBinaryTree<Person> tree = new GenericBinaryTree<>();
        Node<Person> ida = tree.setRoot(person("Ida", 2001));
        Node<Person> ruth = tree.setLeft(ida, person("Ruth", 1972));
        Node<Person> omar = tree.setRight(ida, person("Omar", 1970));
        tree.setLeft(ruth, person("Nell", 1945));
        tree.setRight(ruth, person("Karl", 1941));
        tree.setRight(omar, person("Vera", 1938));
        return tree;
    }

    /** A tree of n nodes where every node has only a left one below it, or one that fills every row. */
    private static GenericBinaryTree<Integer> tree(int n, boolean chain) {
        GenericBinaryTree<Integer> tree = new GenericBinaryTree<>();
        Object[] nodes = new Object[n];
        nodes[0] = tree.setRoot(0);
        for (int i = 1; i < n; i++) {
            @SuppressWarnings("unchecked")
            Node<Integer> above = (Node<Integer>) nodes[chain ? i - 1 : (i - 1) / 2];
            nodes[i] = chain || i % 2 == 1 ? tree.setLeft(above, i) : tree.setRight(above, i);
        }
        return tree;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Everyone has two parents");
        GenericBinaryTree<Person> tree = family();
        out.add("  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's");
        out.add("  a list cannot show this: after Ruth, who comes next, Omar or Nell?");
        out.add("  in a tree each person has a place on the left and a place on the right for the two above them");
        out.add("  it holds " + tree.size() + " people in " + tree.height() + " generations, and the root is " + tree.root().data());

        out.heading("Reading it generation by generation");
        out.add("  level order: " + tree.levelOrder());

        out.heading("Following one side to the end");
        out.add("  pre-order, a person before the parents: " + tree.preOrder());
        out.add("  in-order, a person between the parents: " + tree.inOrder());
        out.add("  post-order, a person after both parents: " + tree.postOrder());
        out.add("  the three take the same path; they differ only in when they write the name down");

        out.heading("The way back");
        tree.steps().reset();
        tree.inOrder();
        out.add("  after Nell the walk must return to Ruth, but Nell has no pointer to Ruth");
        out.add("  so it keeps Ida and Ruth waiting on a stack: at most " + tree.mostWaiting() + " wait at once, one for each generation");

        out.heading("Is Karl in the family?");
        tree.steps().reset();
        tree.find(person("Karl", 1941));
        out.add("  find(Karl) visits " + tree.steps().visits() + " people");
        tree.steps().reset();
        out.add("  find(Zoe) = " + tree.find(person("Zoe", 1990)) + ", after all " + tree.steps().visits() + ", because nothing says which side to try");

        out.heading("One tree, any type");
        GenericBinaryTree<Character> sum = new GenericBinaryTree<>();
        Node<Character> times = sum.setRoot('x');
        Node<Character> plus = sum.setLeft(times, '+');
        sum.setLeft(plus, '2');
        sum.setRight(plus, '3');
        sum.setRight(times, '4');
        out.add("  GenericBinaryTree<Character> for the sum (2 + 3) x 4: post-order gives " + sum.postOrder());
        out.add("  a calculator works in that order: both numbers first, and then what to do with them");

        out.heading("Good days and bad days");
        GenericBinaryTree<Integer> full = tree(1023, false);
        GenericBinaryTree<Integer> chain = tree(1023, true);
        full.steps().reset();
        chain.steps().reset();
        full.inOrder();
        chain.inOrder();
        out.add("  1,023 people with every row full: " + Costs.number(full.steps().visits()) + " visits, height " + full.height()
                + ", " + full.mostWaiting() + " waiting at most");
        out.add("  1,023 people, each with one known parent: " + Costs.number(chain.steps().visits()) + " visits, height " + Costs.number(chain.height())
                + ", " + Costs.number(chain.mostWaiting()) + " waiting at most");
        out.add("  every walk visits every node once: O(n) time in the best, average and worst case");
        out.add("  space for the way back: O(height), from about log2(n) in a full tree to n in a chain");
        GenericBinaryTree<Integer> deep = tree(1_000_000, true);
        deep.steps().reset();
        deep.inOrder();
        out.add("  a chain of 1,000,000 is no problem: " + Costs.number(deep.steps().visits()) + " visits, because the waiting nodes are on the heap");
        out.add("  already in Java: nothing general; TreeMap has a tree inside, but does not show it");
        return out.text();
    }
}
