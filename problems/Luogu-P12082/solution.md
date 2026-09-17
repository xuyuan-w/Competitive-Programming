# [Ynoi1998] Frühlingsbeginn & [JRKSJ ExR] 昼寝

Statement:
- <https://www.luogu.com.cn/problem/P12082>
- <https://www.luogu.com.cn/problem/P11695>

Submission:
- <https://www.luogu.com.cn/record/298159736>

Code:
- [Code](main.cpp)

Divide and conqueer. Handle all the queries that is divided by the middle line. There are two types of segments: all on one side of the middle line, or cross the middle line. For the first kind, iterate from l to mid, and maintain the answer of every query on a segment tree indexed by the operation time. For the second kind, we want a left border and a right border and we get them separately. Iterate over time, and maintain the minimum right border for each left border on a segement tree.

Heavy implementation. One possible approach is only check for the left side, and reverse the sequence and do it again. Also, some border cases must be considered.