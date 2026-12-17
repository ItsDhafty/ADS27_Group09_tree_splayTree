# Splay Trees

## History

20% Primary sources, design, setting, context.

## Reconstruction

The original paper included pseudocode written in Dijkstra's guarded command
language, we decided to translate it to pseudo code that is closer to the
implementation.

We kept the notation for the attributes similar to the original paper as such:

For a node `n` we have `left(n)` for the left child, `right(n)` for the right
child, `p(n)` for the parent, `key(n)` for the key and `value(n)` for the
value. Additionally the children and parent of the _null_ node are defined as
_null_.

For a tree `t` we have `root(t)` and a tree with no nodes is called _empty_.

The splaying algorithm is the following:

```text
procedure splay(t: Tree, x: Node)
    while p(x) != null do
        y := p(x)
        z := g(x)
        if left(y) = x then
            if z = null then
                rot_right(y)
            else if y = left(z) then
                rot_right(z)
                rot_right(y)
            else
                rot_right(y)
                rot_left(z)
            end
        else
            if z = null then
                rot_left(y)
            else if y = right(z) then
                rot_left(z)
                rot_left(y)
            else
                rot_left(y)
                rot_right(z)
            end
        end
    end

    root(t) := x
end
```

Where the utility functions are:

```text
// Grandparent
procedure g(x: Node) -> Node
    return p(p(x))
end

// Left rotation
procedure rotate_left(y: Node)
    x := right(y)
    z := p(y)
    if z != null then
        if left(z) = y then
            left(z) := x
        else
            right(z) := x
        end
    end

    right(y) := left(x)
    if right(y) != null then
        p(right(y)) := y
    end

    left(x) = y
    p(x) := z
    p(y) := x
end

// The right rotation is symmetrical.
```

Finally we can write the pseudocode for the other tree operations. As in the
paper insertion and deletion were described using `join` and `split` we
implemented those operations as well.

In this section the code was fully developed by us from a high-level description
of the procedures in the paper and there were some ambiguities to resolve which
had to do with the handling of empty trees when splitting and joining. It is
stated that empty trees are a special case but not how they should be treated.
Additionally there were also some ambiguities reguarding insertion and deletion.
We decided to do the following:

1. if the key being inserted already exists, replace the old value with the new
   one;
2. if the key being removed is not present we still try to access it but no
   node is removed afterwards;
3. when splitting an empty tree the result is two empty trees; and
4. when joining if one of the trees is empty return the one that is not and if
   both are empty then the result is an empty tree.

```text
procedure max(t: Tree) -> Node
    n := root(t)
    while right(n) != null do
        n := right(n)
    end
    return n
end

// min is symmetrical using the left child

procedure find(t: Tree, v: int) -> (bool, int)
    n := root(t)
    result := (false, 0)

    while n != null do
        if key(n) = v then
            result := (true, value(n))
            break
        else if v < key(n) then
            if left(n) = null then
                break
            else
                n := left(n)
            end
        else
            if right(n) = null then
                break
            else
                n := right(n)
        end
    end

    splay(t, n)
    return result
end

procedure split(t: Tree, p: int) -> (Tree, Tree)
    if root(t) = null then
        return (empty, empty)
    end
    _ := find(t, p) // The result is ignored

    l := new_tree()
    r := new_tree()

    if key(root(t)) <= p then
        root(l) := root(t)
        root(r) := right(root(t))
        right(root(l)) := null
        if (root(r) != null) then
            p(root(r)) := null
        end
    else
        root(l) := left(root(t))
        root(r) := root(t)
        left(root(r)) := null
        if (root(l) != null) then
            p(root(l)) := null
        end
    end

    root(t) := null
    return (l, r)
end

procedure join(l: Tree, r: Tree) -> (Tree)
    if root(l) = null then
        return r
    end
    splay(max(l), l)

    t := new_tree()
    root(t) := root(l)
    root(l) := null

    right(root(t)) := root(r)
    parent(root(r)) := root(t)
    root(r) := null

    return t
end

procedure insert(t: Tree, k: int, v: int)
    l, r := split(t, k)
    if root(l) != null and key(root(l)) = k then
        value(root(l)) = v
    else
        n := new_node
        key(n), value(n) := k, v
        p(n), left(n) := null, root(l)
        root(l) := n
    end

    root(t) := root(l)
    root(l) := null

    right(root(t)) := root(r)
    root(r) := null
end

procedure remove(t: Tree, k: int) -> (bool, int)
    found, v := find(t, k)
    if (found = false) then
        return (false, 0)
    end

    l := left(root(t))
    r := right(root(t))
    delete(root(t))
    t := join(l, r)
    return (true, v)
end

procedure clear(t: Tree)
    n, next := root, null

    while n != null do
        if left(n) != null then
            next := left(n)
            left(n) := null
        else if right(n) != null then
            next := right(n)
            right(n) := null
        else
            next := p(n)
            delete(n)
        end
        n := next
    end

    root(t) := null
end

procedure inorder_sub(n: Node, buf: Array, cap: int) -> int
    if n = null then
        return 0
    end
    len := inorder_sub(left(n), buf, cap)
    if len < cap then
        buf[len] = key(n)
        len := len + 1
    end

    return len + inorder_sub(right(n), buf[len:], cap - len)
end

procedure inorder(t: Tree, buf: Array, cap: int)
    inorder_sub(root(t), buf, cap)
end

procedure size(t: Tree)
    return inorder_sub(root(t), [], 0)
end
```

## Evaluation

10% Asymptotic analysis vs. experimental measures.

## Legacy

5% Modern descendents.

### Reality Check

Modern systems rarely choose classic splay trees for two main reasons. First, in
multi-core processors, parallel threads often share a single tree in RAM.
Because every lookup mutates the root, reads effectively become writes,
requiring locks that serialize threads and create a severe contention
bottleneck. Second, they cause cache friction: writing to memory during simple
lookups triggers cache-line invalidations across cores, making rigidly balanced
trees or hash tables faster in most workloads.

To mitigate these issues, researchers designed CBTree, LazyCBTree, Splay-List,
and Concurrent Splay-Like Hybrids, while Tango and Multi-Splay trees target
tighter worst-case theoretical bounds. Still, classic splay trees survive in
single-threaded or low-memory niches, and their descendants drive active
research in networking and concurrent systems.

### Fields of application, **evolution, and legacy**

In operating systems, Windows NT and FreeBSD historically used splay trees to
manage virtual memory regions (and networking tables in Windows NT). Today,
they both still include splay tree routines or macros in their kernel libraries,
but have largely replaced them with Red-Black trees (FreeBSD) and AVL trees
(Windows NT) which, alongside radix trees, are modern OS standards for
multi-core scaling and predictable worst-case latency.

Because splay trees stay balanced over time without storing any balancing
metadata, the GCC compiler ecosystem still maintains a lightweight splay tree
implementation. Text editors also occasionally use splay trees in
*rope data structures* (trees of text chunks), exploiting their clean split and
join operations for frequent edits in large files.

In networking, splay trees (with their workload-adaptive self-organization
property) have been applied to IP routing caches and packet-classification
lookups to keep active paths quickly accessible. They also inspired SplayNet, a
network architecture that dynamically reconfigures server links so frequently
communicating machines sit closer together.

In data compression, Douglas W. Jones introduced splay-prefix coding (1988), an
adaptive algorithm that assigns shorter bit codes to recurring symbols in a
single pass without pre-scanning the input (it needed barely 2.3 KB of RAM and
it was evaluated for image compression aboard the ISTP POLAR satellite).
However, it never displaced Huffman, arithmetic, or dictionary-based algorithms
due to weaker compression ratios and error fragility.

| Assessment area                            | Weight |
| ------------------------------------------ | ------:|
| Historical paper and sources               |    10% |
| Historical context, notes, and curiosities |    10% |
| Algorithm reconstruction and pseudocode    |    15% |
| Implementation                             |    20% |
| Correctness and testing                    |    10% |
| Complexity and performance analysis        |    15% |
| Experimental evaluation                    |    10% |
| Reality check, evolution, and legacy       |     5% |
| Documentation and reproducibility          |     5% |
| **Total**                                  |   100% |
