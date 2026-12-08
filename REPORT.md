# Splay Trees

## History

20% Primary sources, design, setting, context.

## Reconstruction

15% Pseudocode, ambiguities.

## Evaluation

10% Asymptotic analysis vs. experimental measures.

## Legacy

5% Modern descendents.

### Reality Check

Modern systems rarely choose classic splay trees for two main reasons. First, in multi-core processors, parallel threads often share a single tree in RAM. Because every lookup mutates the root, reads effectively become writes, requiring locks that serialize threads and create a severe contention bottleneck. Second, they cause cache friction: writing to memory during simple lookups triggers cache-line invalidations across cores, making rigidly balanced trees or hash tables faster in most workloads.

To mitigate these issues, researchers designed CBTree, LazyCBTree, Splay-List, and Concurrent Splay-Like Hybrids, while Tango and Multi-Splay trees target tighter worst-case theoretical bounds. Still, classic splay trees survive in single-threaded or low-memory niches, and their descendants drive active research in networking and concurrent systems.

### Fields of application, **evolution, and legacy**

In operating systems, Windows NT and FreeBSD historically used splay trees to manage virtual memory regions (and networking tables in Windows NT). Today, they both still include splay tree routines or macros in their kernel libraries, but have largely replaced them with Red-Black trees (FreeBSD) and AVL trees (Windows NT) which, alongside radix trees, are modern OS standards for multi-core scaling and predictable worst-case latency.

Because splay trees stay balanced over time without storing any balancing metadata, the GCC compiler ecosystem still maintains a lightweight splay tree implementation. Text editors also occasionally use splay trees in *rope data structures* (trees of text chunks), exploiting their clean split and join operations for frequent edits in large files.

In networking, splay trees (with their workload-adaptive self-organization property) have been applied to IP routing caches and packet-classification lookups to keep active paths quickly accessible. They also inspired SplayNet, a network architecture that dynamically reconfigures server links so frequently communicating machines sit closer together.

In data compression, Douglas W. Jones introduced splay-prefix coding (1988), an adaptive algorithm that assigns shorter bit codes to recurring symbols in a single pass without pre-scanning the input (it needed barely 2.3 KB of RAM and it was evaluated for image compression aboard the ISTP POLAR satellite). However, it never displaced Huffman, arithmetic, or dictionary-based algorithms due to weaker compression ratios and error fragility.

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
