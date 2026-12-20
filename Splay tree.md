## Introduction --> utility --> types --> history 


![[Pasted image 20261023092758.png]]

Introduction
History = historical paper and sources, historical context, notes and curiosity `20%`

___
# splay trees
The following paper present the notions of splay tree, analyzing how the latter works, examining the history and evaluating the complexity of the algorithms.
First things first, the splay tree belongs to the family of the self-adjusting trees, also called self-balancing trees, which are data structures that automatically adjust their own shape whenever it is needed, usually each time we perform a search or when we modify the structure of the tree (e.g. with insertion or deletion).
The splay tree is a structure developed by Daniel Dominic Sleator and Robert Endre Tarjan, as a self-adjusting binary search tree that does not require maintaining a rigid balancing structure or storing additional balancing information within each node.
Furthermore, it differs from other types of trees such as B-tree, AVL trees and similar, by assuring an amortized time limit of $O(\log n)$ per operation on an arbitrary long sequence of operations in a node tree `n`.
Precisely even though a single operation can take $O(n)$ in the worst case scenario, for a sequence of m operations the cost is at most $O(m \ \log n)$ and therefore the amortized, i.e. the average time, is $O(\log n)$.
The reason for such an evaluation is derived by the fundamental concept of splaying, from which the name "splay tree" also derives , a technique that moves a node `x` in the tree by a series of paired rotations.
The fundamental characteristics of any splay tree are:
+ **Adaptive integrated behavior**: Without knowing a priori the global structure of the tree, splay trees adapt to access patterns and achieve several desirable efficiency properties without maintaining explicit balancing constraints.
+ **Simplicity and space saving**: the splay tree is benefited by a reduction in the use of pointers and by the deletion of balancing bits, gaining a lighter weight in terms of memory.
+ **Application versatility**: The splaying technique can be applied in multiple applications and algorithms, such as, for instance, in a lexicographical tree[^1].
+ **Property of conjecture**: It is conjectured that splay trees have dynamic optimality, meaning they are as efficient as any other dynamic binary search tree algorithm, up to a constant factor.
[^1] A lexicographical tree is a tree-structure where each node contains a letter and any path from a root to a leaf characterize a string. Moreover children of each node are ordered by character so as to ensure lexicographical traversal.


In general, traditional data structures has specific drawbacks:
- **Balanced or constrained trees**: In this category, they can be found height-balanced trees,weight-balanced trees, B-trees etc. and they guarantees that in the worst case scenario we get a cost of $O(log \ n)$ per operation. Unfortunately though, they require more memory to handle the balancing and accesses.
- **Static optimality search trees**: They guarantee the minimum average time of access but have static access probabilities already known a priori. Additionaly they present high levels costs for insertion and deletion of nodes because, since they are built around fixed probability distribution of search keys tailored around the already present structure of the tree, inserting or deleting one or more nodes change that exact structure for which the mathematical distribution probability was based on.
- **Biased search trees**: They combine the average time of access of optimal trees with the fast update of balanced trees, but they have structural restrictions difficult to manage.
- **Finger trees**: They perform fast accesses near fixed pointers, called "fingers",  yet, all the extra pointers need to be allocated and therefore the algorithm increases memory overhead.

The following table shows pros and cons of auto-regulating structures like splay trees...

| Pros                  | Cons                    |
| --------------------- | ----------------------- |
| Amortized efficiency  | Frequent adjustments    |
| Less memory used      | Single operational cost |
| Conceptual simplicity |                         |

___
## Different applications for Splay trees
The first interesting application of splay trees is in lexicographical search trees, that are data structures designed to store and retrieve strings composed of a series of symbols belonging to a defined alphabet.
The organization of such structure is done by examining the combination of strings rather than relying on individual keys.
For instance if we consider the words cat and car, it is trivial to notice they share the same prefix "ca", therefore a lexicographic search tree allows strings to be organized according to their prefixes and the alphabetical order of characters.
These characteristics are important when searching for a string since we can compare its characters progressively rather than analyzing the string as a single key.
According to Sleator and Tarjan a lexicographic tree is a ternary tree, meaning each node can have at most three children, left child, middle child and right child.
The steps of a search for a string $\sigma$ starting at position $i$
 - If the symbol $\sigma(i)$ is less than the symbol stored in $x$, move to `left(x)`.
 - If $\sigma(i)$ is greater than the symbol in $x$, move to `right(x)`.
 - If $\sigma(i)$ equals the symbol in $x$ and $i$ is not the last position of the string, move to `middle(x)`  increasing $i$ by one.
 - If $\sigma(i)$ matches the symbol in $x$ and is the last character of the string, the search terminates successfully if $x$ is a  terminal node and fails if it is not.
Where a terminal node indicates that the string formed till the current node is a valid string (e.g. the node "t" after the previous "c" and "a" is a terminal node forming the valid string "cat" as well as the subsequent possible "s" forming "cats").
In this algorithm the time for an access is bounded by the length of the string and the number of left and right edges traversed.
 In order to minimize the latter, the depth of the solid subtree (concept that is explained below) must be small.

Although lexicographic search trees are ternary, they can be interpreted as a collection of interconnected binary search trees, in fact if we consider just the left and right children the structure behave like a binary search tree.
Sleator and Tarjan called those structures solid subtrees and the edges connecting nodes with their middle child called dashed edge.
At the end a lexicographic search tree can be interpreted as a hierarchy of binary search trees connected through middle edges, and therefore techniques that are valid for binary trees now they can be extended for the lexicographic trees, such as the splaying technique.
Specifically the authors Sleator and Tarjan explained that rotations can be applied to the the binary search tree components without altering the middle child relationships, therefore after an access, splaying can be applied within the relevant solid subtrees, and rotations reorganize the left-right relationships correctly.
The splaying mechanism for lexicographic trees in more detail, exploit the traditional splay adding the rule that whenever $x$ becomes a middle child, continue splaying from its parent $p(x)$ instead of $x$.

Another interesting application of splay trees can be found in link/cut trees, also called dynamic trees, which are data structure designed to maintain a collection of rooted trees, called forest, where connections can change over time.
While a common binary search trees focus on searching ordered keys, a link/cut tree purpose is to maintain node's relationship.
It's main characteristics are:
-  connect previously disconnected trees.
- Disconnects parts of an existing tree.
- Retrieve information about nodes and paths.
- Update information associated with paths.
These operations can be performed even without reconstructing the entire tree after every modification.
It is important to note that such structures can have more than two children per node, therefore they are not necessarily binary.
The original paper describes six fundamental supported operations:
- `find cost(n)` : Find the cost for the node $n$.
- `find root(n)` : Find the root of the tree containing the node $n$
-  `find min(n)`: Find the node of minimum cost along the path from $n$ to the root $r$ of its tree.
- `add cost(n, x)` : Add the number $x$ to the cost of every node on the path from $n$ to the root $r$ .
- `link(n, m)` : Add an edge from $n$ to $m$, making $n$  a child of $m$ (assumed $n$ is the root of one tree and $m$ belongs to another)
- `cut(n)` : Delete the edge between $n$ and its parent, splitting the tree in two subtrees

The implementation of a cut/link tree is formed by two actual structures; The actual tree composed of nodes and the logical relationships that are to be preserved, and a virtual tree with the exact same nodes but different connections that vary in order to support efficient operations using splaying.
In the original implementation, the virtual tree is composed of solid subtrees, each of them representing a path in the actual tree.
___
## Historical steps

The concept of splay trees was first introduced by the mathematicians and computer scientists Daniel Dominic Sleator and Robert Endre Tarjan at the 15th Annula ACM Symposium on Theory of Computing (STOC) at Boston in 1983, and then a more complete version was published in 1985 in the Journal of the Associative for Computing Machinery (JACM) with the paper "Self-Adjusting Binary Search Trees".

Before Splay trees were invented programmers used other famous structures for handling memory problems and dynamic searches.
These structures belongs to three main groups:
- **Explicitly constrained and balanced trees**: AVL trees, Balanced weight trees and B-trees are all such structures that guarantees an execution time of $O(\log\ n)$ per operation using strict constraints and using a lot of memory resources for storing extra information about height, weight. balancing ecc., for each node.  Furthermore they treated the access frequency as the same for every node, resulting in an efficiency when, in a real world situation, the types of data accessed by a program are clustered in a specific point (meaning the probability of accessing a node near the last accessed one is higher than a general node distant from it).
- **Static Optimal Search Trees and Biased Trees**: We can find optimal search  trees invented by Knuth, Hu and Tucker, and the biased trees developed by Bent, Sleator and tarjan and refined afterword by Feigenbaum and Tarjani. Optimal static trees reduce the amortized access time at minimum, but only if the access probabilities are fixed in time, known at priori and devoided from correlation in time.  In addition costs for insert and delete procedures are terribly high, leading to a structure with a lot of constraints and inefficiencies.  The biased search trees try to unify the average efficiency to dynamism but in contrast they introduce complex structural constraints.
- **Finger Search Trees**:The first contribution to finger search trees was made in 1977 by Guibas, McCreight, Plass and Roberts, proposing a structure to support fast access near designed positions, and just one year later in 1978 Brown and Tarjan updated it, presenting a simpler representation. Finally in 1980 Brown and Tarjan published a paper that further analyze structures supporting locality of reference.Finger search trees use additional pointers called "fingers", which reference specific nodes in the tree and allow faster access to nearby elements, but still the programmer must handle all the pointers of the tree which complicates the programming implementation.  Moreover all those "fingers" are logically stored in memory, increasing the weight of the program in a significant way.
