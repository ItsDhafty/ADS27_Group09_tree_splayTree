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

### Asymptotic analysis

All bounds are derived under the unit-cost RAM model. Keys and values are 
fixed-size `int` words, so every elementary operation is assumed to take $\Theta(1)$ time.

Let $n$ be the number of nodes currently stored in the tree, and let $h$ be its 
height, defined as the number of edges on the longest path from the root to a leaf 
(with $h = 0$ for a single node). The splay tree shape can range from a near-complete
binary tree ($h = \Theta(\log n)$) to a degenerate chain ($h = n - 1 = \Theta(n)$).

#### Time Complexity

Operations under examination are:

- Rotations (`rot_left`, `rot_right`) and Node Accessors (`parent`, `left`, `right`, `grandpa`):
every call updates or inspects a fixed number of pointers, running in $\Theta(1)$ worst-case time.
- `min`, `max`: Follow a single downward spine iteratively, taking $O(h + 1)$ time.
    - *Best case:* $\Theta(1)$, the tree is empty or the root has no child in the search direction.
    - *Worst case:* $\Theta(n)$, the tree is a single-sided chain of height $n - 1$.
- `splay(x)`: Moves node `x` from depth $d$ to the root using an iterative loop of zig, zig-zig,
and zig-zag steps. Each single rotation reduces $d$ by $1$ and each double rotation reduces
$d$ by $2$, executing $d$ rotations in total for $\Theta(d + 1) = O(h + 1)$ time per call.
    - *Best case:* $\Theta(1)$, when `x` is `nullptr` or already the root ($d = 0$).
    - *Worst case (single operation):* $\Theta(n)$, when splaying the deepest node of a chain ($d = n - 1$).
- `find`: Performs an iterative BST descent of length $d \le h$ followed by `splay` on the 
matched node (or the last visited node). By the summation rule, its single-operation cost 
is $\Theta(d + 1) = O(h + 1)$.
    - *Best case:* $\Theta(1)$, the tree is empty or the searched key is at the root.
    - *Worst case (single operation):* $\Theta(n)$, when descending and splaying from the bottom 
    of a degenerate chain.
    - *Amortized case (sequence of operations):* $O(\log n)$ per operation. Over a sequence of
    $m$ operations starting from an empty tree, the total time is $O(m \log n)$.
- `split`: Calls `find(pivot)` and then severs one child link in $\Theta(1)$ time. By the summation
rule, its bounds match `find`: $\Theta(1)$ best case, $\Theta(n)$ single-operation worst case,
and $O(\log n)$ amortized.
- `join(l, r)`: If `l` is empty, it returns `r` in $\Theta(1)$ time. Otherwise, it calls `l.max()`
and `l.splay()`, then attaches `r` in $\Theta(1)$ time. Letting $n = n_l + n_r$, its cost is 
$\Theta(1)$ best case (empty `l`, or `l`'s root has no right child), $\Theta(n_l) = O(n)$ 
single-operation worst case (`l` is a right-skewed chain), and $O(\log n)$ amortized.
- `insert`: Calls `split(key)`, allocates at most one `Node` ($\Theta(1)$), and reconnects `l` 
and `r` ($\Theta(1)$).
    - *Best case:* $\Theta(1)$.
    - *Worst case (single operation):* $\Theta(n)$, when `split` descends a full chain.
    - *Amortized case:* $O(\log n)$ per operation.
- Deletion (`remove`): Calls `find(key)` ($\Theta(d + 1)$), frees the root ($\Theta(1)$),
and calls `join(l, r)`. By the summation rule, it runs in $\Theta(1)$ best case, $\Theta(n)$
single-operation worst case, and $O(\log n)$ amortized.
- `clear()`: Destroys all nodes iteratively using `parent` pointers without recursion. 
Each edge is traversed at most twice (down and back up) and each node is deleted once,
giving $\Theta(n)$ time ($\Theta(1)$ on an empty tree).
- `inorder()` and `size()`: Both run in $\Theta(n)$ time in all cases.
- `SearchTree(const SearchTree&)`, `operator=`: Walk the source tree iteratively via 
`parent` pointers, visiting each node a constant number of times and allocating one 
copy per node, taking $\Theta(n)$ time.
- `operator==`: Recursively compares keys, values, and subtrees. Runs in $\Theta(1)$
best case and $\Theta(n)$ worst case.

#### Space Complexity

Each `Node` stores two `int` fields and three pointers, with no balancing metadata. 
Storing $n$ entries therefore requires **$\Theta(n)$** heap space.

Because `find`, `splay`, `min`, `max`, `split`, `join`, `insert`, `remove`, `clear`, 
and the copy constructor are all implemented iteratively using `parent` pointers, they
use $\Theta(1)$ auxiliary space (aside from the $\Theta(n)$ memory allocated for the 
copied tree itself). `inorder`, `size`, and `operator==` rely on the call stack and use
$\Theta(h + 1)$ auxiliary space. This is $\Theta(\log n)$ on a balanced tree and $\Theta(n)$
in the worst case on a degenerate chain.

#### Assumptions Behind the Bounds

All comparisons, pointer operations, and `new`/`delete` calls are treated as $\Theta(1)$.
In experimental measurements, cache misses, allocator overhead, and pointer chasing can
introduce visible constant-factor differences.
Duplicate insertions overwrite the existing value in place, keeping $n$ bounded by the 
number of distinct keys.
The $O(\log n)$ bound is amortized over a sequence of $m$ operations starting from an 
empty tree (or with an initial tree of size $n$).
`size()` takes $\Theta(n)$ time and $O(h + 1)$ stack space specifically because the 
`SearchTree` implementation does not maintain an integer counter field.

---

### Experimental measurements

**Compiled** **with:** g++ (Homebrew GCC 15.1.0) 15.1.0.
**Using**: raw-pointer `SearchTree` implementation (`sizeof(Node) = 32` bytes), while memory
safety and leak-free destruction were verified separately with AddressSanitizer (`-fsanitize=address`).
**Machine specs:** Intel(R) Core(TM) i5-8259U CPU @ 2.30GHz
L1 dcache: 32 KB, L2 cache: 256 KB, L3 cache: 6 MB.
Product: macOS 13.7.4, build 22H420.

We ran 8 distinct workloads, each measured at 5 different tree sizes ($n = 1{,}024,\;
4{,}096,\; 16{,}384,\; 65{,}536,\; 262{,}144$). Each case uses fixed `mt19937` seeds 
(base `42`), times only the target operations (excluding setup), and reports the median 
of 5 trials (after 1 warm-up) alongside `TreeMetrics` counters.

#### Comparisons, Constant Factors, Memory Access

**Logarithmic scaling** (`uniform_find`): Across 20,000 random lookups, comparisons
grow linearly with $\log_2 n$, from $23.89$ ($n = 1{,}024$) to $49.14$ ($n = 262{,}144$,
~$+6$ per $4\times$ growth in $n$). Rotations follow $\text{compares} = 2 \cdot \text{rotations} 
+ 1$ ($11.45 \to 24.07$), confirming the $O(\log n)$ amortized bound independently of hardware.

**Cache effects** (`uniform_find`): While comparisons grow $2.06\times$, time per lookup
grows **$3.86\times$**, nearly doubling cost per comparison ($10.0 \to 18.8\text{ ns}$).
Once nodes exceed the 256 KB L2 and 6 MB L3 caches, pointer-chasing misses inflate the 
constant factor beyond the unit-cost RAM model.

**Access locality** (`skewed_find`): Querying 1% of keys 90% of the time cuts comparisons
by $2.85\times$ ($n = 1{,}024$) to $1.46\times$ ($n = 262{,}144$), with an even larger time
speedup (**$3.15\times$** to **$2.11\times$**; $12.9\text{ ns/compare}$ at $n = 262{,}144$).
Splaying keeps hot nodes near the root and in cache, though the gain narrows as the 1% 
hot set grows ($10 \to 2{,}621$ keys). 

#### Allocation Overhead

**New insertions vs. updates (`insert_new` vs. `insert_update`):** Inserting 1,000 new 
keys takes $0.447$–$1.260\ \mu\text{s/op}$ versus $0.264$–$0.997\ \mu\text{s/op}$ for updates,
a $+26\%$ to $+69\%$ gap ($+0.165$–$0.263\ \mu\text{s/op}$). Absent keys always descend to a
leaf ($+10$–$12$ comparisons, $+4.6$–$5.3$ rotations), and `insert_new` also pays 
for `new Node` (`node_allocs = 1000` vs. $0$), raising cost per comparison 
($11.4$–$18.3\text{ ns}$ vs. $9.1$–$17.4\text{ ns}$) beyond the $\Theta(1)$ RAM assumption.

**Allocation at minimal tree work (`sorted_insert`):** Ascending inserts perform only $4$
comparisons and $0$ rotations per node, yet take $91$–$103\text{ ns/op}$ 
(~$24\text{ ns/compare}$, over $2\times$ `uniform_find` at $n = 1{,}024$).
With $\Theta(1)$ traversal work, heap allocation dominates the constant factor. 

#### Implementation-Dependent Extremes

**Sorted insertion best case (`sorted_insert`):** Because `insert()` uses `split()`,
ascending inserts stop at the root (`rotations = 0`, `max_depth = 1`, `key_compares`
$= 4n - 3$). Time stays flat at $0.091$–$0.103\ \mu\text{s/op}$ across all sizes, 
confirming the $\Theta(1)$/op ($\Theta(n)$ total) best case while building a chain of height $n - 1$.

**Single-operation worst case (`worst_find`):** Calling `find(0)` on that chain matches
theory exactly (`max_depth` $= \text{rotations} = n - 1$, `key_compares` $= 2n - 1$), 
scaling linearly from $7.0\ \mu\text{s}$ ($n = 1{,}024$) to $2{,}895\ \mu\text{s}$ 
($n = 262{,}144$). Its lower cost per comparison ($3.4$–$6.5\text{ ns}$ vs.
$10.0$–$18.8\text{ ns}$ in `uniform_find`) comes from sequential allocation aiding
hardware prefetching despite the $\Theta(n)$ bound.

#### Recursion, Iteration, and Deallocation

**Read-only recursion** (`size_recursive`): Scales linearly from $14\ \mu\text{s}$
($13.7\text{ ns/node}$) at $n = 1{,}024$ to $9{,}970\ \mu\text{s}$ ($38.0\text{ ns/node}$)
at $n = 262{,}144$, confirming $\Theta(n)$ time. On random trees ($h \le 59$),
its $\Theta(h + 1)$ call stack stays small, though a degenerate chain ($h = n - 1$)
risks stack overflow.

**Iterative deallocation** (`clear_iterative`): Also scales linearly 
($116 \to 63{,}842\ \mu\text{s}$; $113 \to 243.5\text{ ns/node}$), yet runs
$6.1\times$–$8.3\times$ slower than `size_recursive`. Avoiding recursion guarantees
$\Theta(1)$ auxiliary space even on chains, but child-link nullification, parent-pointer
walks, and per-node `delete` calls outweigh recursive call overhead. 

Overall, operation counts confirm the asymptotic analysis: $O(\log n)$ amortized
lookups, $\Theta(1)$ sorted inserts, $\Theta(n)$ worst-case chain access, and 
$\Theta(n)$ traversals. Execution times instead show the real-world costs ignored by
the RAM model: cache misses on large trees, cache hits on frequently accessed keys,
and the high overhead of `new`/`delete` compared to read-only recursion.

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

### Fields of application, evolution, and legacy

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

