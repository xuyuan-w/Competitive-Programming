# [RMI 2026 Day 2] Compressible

Statement Links:
- <https://qoj.ac/contest/5586/problem/30215>
- <https://www.luogu.com.cn/problem/P18301>

Submission Link:
- <https://www.luogu.com.cn/record/316533930>
- <https://qoj.ac/submission/3684585>

Code:
- [Code](main.cpp)

不会做啊。

操作形成一些树形结构。容易发现操作顺序不会影响这些树形结构，于是可以用栈模拟，建出这个森林。一个区间若合法，则其必须是某棵树的某个节点的一段连续儿子的并。

由于我们想统计被 $[l,r]$ 包含的区间，但是包含 $l$ 的树上节点不一定整个在 $l$ 的右边，于是转而考虑所有包含 $l-1$ 的节点，这些节点右边的任何节点一定在 $l$ 的右边；对 $r$ 同理，根据 $r+1$ 判断。可以想到去找 $l-1$ 和 $r+1$ 的 lca。我们要统计的就是 $l$ 到 lca 路径上的点右边兄弟选区间的方案数和；对 $r$ 同理。然后 lca 的儿子节点特殊处理一下即可。

复杂度单 $\log$，瓶颈在求 lca 和找 lca 下面的一个点。