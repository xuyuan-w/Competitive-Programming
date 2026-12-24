# [NOISG 2025 Finals] Flooding

Statement Links:
- <https://qoj.ac/problem/4327>
- <https://www.luogu.com.cn/problem/P10873>

Submission Link:
- <https://qoj.ac/submission/3703033>

Code:
- [Code](main.cpp)

注意到一个人在看到某种状态时的选择，在两个对应全局状态中，必定有一个猜对，另一个猜错。在这两个点之间建一条边即可，这个人做出的选择相当于给边定向，题目的要求相当于出边个数小于等于入边个数 + 1。从奇数度数的点向新建的虚点连一条边，跑欧拉回路即可。