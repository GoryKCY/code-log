竞态条件（Race Condition）：多个线程/进程同时访问共享数据，且最终结果取决于它们谁跑得快——也就是取决于操作系统调度器给谁先分配 CPU 的不可预测的时序

合理的调度确保 正确性, 而不能只考虑性能
所以锁和 RT throttling 本质上都是在强行给调度器加约束，告诉它"这段你不能切"或者"你给它最多跑 950ms 就必须停"。性能调度是机器的本能，正确性调度是程序员的意志——调度器只管跑得快，不管跑得对
我的目前的理解就是 在 考虑性能的基础上, 解决 线程之间的顺序问题

Race Conditions: A software bug that occurs  when the outcome program depends on the unpridictable  order in which multiple threads, or process, access and modify shared  resources

[Race-Condition](https://www.bilibili.com/video/BV19h48zoEeB?p=10)
也就是属于 preemitive os 的副作用了箱单于是
