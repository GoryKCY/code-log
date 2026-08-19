[CPU-Scheduler](https://www.bilibili.com/video/BV19h48zoEeB?p=9)
![alt text](image-10.png)

scheduling criteria

A technique used by os to determine which task or process gets to use the CPU at a given time, based on specific criteria

some important parametre:
  - responser time(任务响应时间, 任务到readyQueue - cpu执行该任务的 时间窗口大小)
  - cpu ultilization
  - thoughput(系统吞吐量, 单位时间内完成的任务数量)
  - turnaround time(任务周转时间, 从 admitting 到 terminated)
  - waiting time(队列中的等待时间)

A basic cpu scheduling criterria:  FCFS(First Come First Serve)
和优先队列没区别, 但是缺点是, 第一, 任务要是是个循环任务就完了
第二, 会有很多 I/O bursts
![alt text](image-11.png)
![alt text](image-12.png)

由于 I/O burst 不会占用 cpu, 所以我们通过合理的调度, 让 cpu 尽可能处于繁忙的状态 就是 cpu 调度算法一直在做的事情

一般来说一个进程的生命周期是这样的 
另注: RAM(Random Access Memory)
new: 一个刚刚启动的 program, 正在向 RAM 中加载
ready: 加载完成, 被放到 readyqueue中
running: 被 selected 到 cpu 中, context switch 后 cpu 跑这个 process
waiting: process 发出 syscall, 等待 io 设备进行响应(此时切换到 kernal mode), 然后回到 ready 阶段
![alt text](image-14.png)
terminate 可以细分为 terminating(释放资源中, 也就是进行 exit sysc) 和 terminated 这两种状态

dispacher(调度器) 当 cpu 陷入空闲, running 进程陷入 io brusts

队列中存放的是 PCB(Process Controler Block)   
![alt text](image-15.png)
Schuler 负责 ready queue, dispatcher 负责执行上下文切换

由于上下文切换本身就会造成 cpu 性能开销, 也叫做 dispatch latency, 所以这个过程应该尽可能的快

其实 FCFS 其实是F cpu-bursts CFS

![alt text](image-16.png)
进程有两类, 第一类 I/O 占比时间很长, 第二类 CPU 占用时间很长
FCFS 的短板在于有的时候会出现车队效应(Convey Effect): 当一个超长时间的 cpu task, 和很多非常短非常短的 cpu 任务
所有的任务都会等着那个大块头完成以后才能占用 cpu

以此延伸出了 SJF(shortest job first, shortest next cpu-bursts time first, if same, fifo)
![alt text](image-17.png)
Averge wating time opetimist solve
wating time 直接反映了, 当任务已经处于就绪状态的时候, 因为等待 cpu 资源从而产生的浪费 
但是这个方法有点扯淡, 在于 next, 你怎么预知下一个 cpu bursts  的时间长短?   

![alt text](image-18.png)
通过这个函数进行预测, 其中 alpha 决定了 历史数据, 和预测数据的比重
t 是历史数据(上次运行时间), 那个什么奇怪字符, 是上次预测时间
alpha 其实就是学习率, 通常是 1 / 2
当这个任务第一次被创建, 没有 t 的时候, 通常操作系统直接赋予一个常量, 或者系统全局平均值
效果: 
![alt text](image-19.png)

但是 SJF 也是有短板的, 有个超级大的 CPU Bursts 和上百个非常小的 cpu bursts, 
那个超级大的永远出不了队列, 造成 starvation

哦对了, 现代计算机系统都会采用 preemitive scheduler 强制性, 防止恶意软件死循环
non-preeemitive 会让当前的 cpu 一直干完这次, 但是如果他不产生系统调用就 gg 了

所以为了解决这些问题, scheduler 也会采用另一种策略, Round Robin, 引入抢占机制来解决这一问题
系统会指定一个 time quantum(时间片)
[interrupt](./os-security.md) 这不就是中断吗, 讲过
时间结构就会优化成这样
![alt text](image-20.png)

这个时间片的 长度也是很有说法的, 太长了, 效果不佳, 太短了, 上下文切换的开销就会很大 

然而任务过多的时候老师可能造成卡顿, 给每个任务分配优先等级即可
你的邮件晚了几秒收到真的很重要吗, 显然不是
关键是, 并发是为了解决多任务流畅进行, 目的是流畅, 所以我们只要看起来流畅, 而不影响功能即可

也就是 Priority-Scheduler

但是这样还是会出现 饥饿现象, 其实 SJF 本质上也是一种特殊的 Priority 调动制度
后来发展出了 *AGING* 机制, 老化机制, 低优先级的任务随着等待时间的增长, 优先级会逐步升高 

由于优先队列中的元素也可能不断更新,  一个非常好的做法是 直接对每个优先级维护一个优先队列(主流的操作系统优先级基本不会超过 150)
也就是  *Multi-Level queue Scheduling* 也就是 *MLQ*
我个人感觉有点类似于 二阶堆
![alt text](image-21.png)
我们可以在不同层级的队列上实行不同的调动制度, 这个确实很牛逼了

在此之上, 加上进程可以在多层队列中动态转移, 就是 *Multi-Level feedback queue Scheduling*
比如邮件软件, 一开始可能被分到后台执行, 但是切换为焦点时 要求很高的实时响应, 所以他需要从 background 调到前台程序的队列里面
不同的优先级队列有不同的时间片, 不同的策略, 就是很牛逼
一般来说更低级别的优先队列会有更长的时间片

也就是 高优先 --- 低优先 === I/O Bound --- CPU Bound

现在 linux 用的是 EEVDF(Earliset Eligible Virtual Deadline First)

当然了 实际实现存在很多变体

操作系统的职能可以从「管资源」和「服务人/程序」两条线来看。经典教材一般归纳为 5 大管理 + 2 个接口职能，但现代 OS 实际不止这些。给你一张完整图谱：

一、核心资源管理（传统五大职能）

1. 处理器管理（CPU Management）

• 进程/线程的创建、销毁、状态切换

• CPU 调度（就是你刚问的那块：调度算法、上下文切换、抢占）

• 多核负载均衡、亲和性

• 这是 OS 最复杂的部分之一

2. 内存管理（Memory Management）

• 物理内存分配与回收

• 虚拟地址空间、分页/分段

• 缺页中断、页面置换（LRU 等）

• 交换区（swap）、内存映射文件

• 内存保护（防止进程互相踩）

3. 文件管理（File System Management）

• 文件的增删改查、目录结构

• 磁盘块分配（inode、bitmap、B+树 等）

• 缓存层（page cache / buffer cache）

• 挂载、权限、硬链接/软链接

• 现在还涵盖网络文件系统（NFS、SMB）

4. 设备管理（I/O Management）

• 设备驱动模型（字符设备 / 块设备）

• I/O 调度（电梯算法、MQ-Deadline 等）

• 中断处理、DMA、缓冲区管理

• 设备抽象（一切皆文件）

5. 作业/任务管理（Job Management）

• 批处理系统的作业调度

• 现代 OS 里这部分弱化了，融进进程管理 + 服务管理器（systemd 之类）

二、用户与程序接口职能

6. 用户接口（User Interface）

• CLI：shell、终端

• GUI：窗口系统、桌面环境

• 系统调用 API（read/write/fork/exec…）

7. 程序执行环境

• 可执行文件加载（ELF/PE 解析）

• 动态链接、运行时环境

• 系统调用陷入内核的机制（syscall / int 0x80 / syscall 指令）

三、现代 OS 额外承担的职能（容易漏）

职能 说明

安全与保护 用户/内核态隔离、ACL、capabilities、SELinux、沙箱

网络协议栈 TCP/IP、socket、防火墙、命名空间（容器基础）

并发与同步 锁、信号量、条件变量、RCU、无锁结构

电源管理 休眠、CPU 调频、设备省电

错误处理与日志 panic、Oops、dmesg、watchdog

虚拟化支持 KVM、Hyper-V、VT-x/AMD-V 暴露给上层

容器/namespace/cgroup 资源隔离与限额，现代 Linux 的重头戏

一句话抽象

OS 的本质职能就两句：

1. 把硬件资源抽象成好用的接口

2. 在多个竞争方之间公平、安全、高效地仲裁