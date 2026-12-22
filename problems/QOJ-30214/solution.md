# [RMI 2026 Day 2] Two Sort

Statement Links:
- <https://qoj.ac/contest/5586/problem/30214>
- <https://www.luogu.com.cn/problem/P18302>

Submission Link:
- <https://qoj.ac/submission/3691126>
- <https://www.luogu.com.cn/record/316654872>

Code:
- [Code](main.cpp)

容易发现两个序列不动的点都是值域上面的一段前缀，且知道这两个前缀以后答案是容易求的。不妨设 A 上面的前缀的最大值较小，枚举这个值，设其为 $x$。设 B 序列中最大的在 $[1,x]$ 中的数的位置是 $p$。则 B 序列一定还会保留一段递增子序列，设这段子序列的最大值为 $y$。

具体的，这段递增子序列需要从 $p$ 开始，且权值最小。权值定义为此递增子序列的长度减去 A 序列中 $<=y$ 的个数，容易发现此时答案最小。

答案被分解到了 $x$，$y$，和 $x$ 到 $y$ 的最长上升子序列长度上面，BIT 优化 dp 即可。

不知道为啥代码写了好久，被奇怪的细节卡住了。