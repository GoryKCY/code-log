之前我们已经了解了
Process.md 和 Thread.md
这些笔记的基本前提是 cpu 是单核的
现实中 cpu 有多个核心,  他们能实现 *并行(parallelism)*
并行有两种
程序本质上是 data + function

1. DATA PARALLELISM
  - 拆数据, 比如算 1000 个加法, 把 1000 个拆成 100 个一组 算出来
2. TASK PARALLELISM
  - 拆函数, 比如算 1000 个式子, 先让一部分核心只算乘法, 一部分只算除法... 算出来

