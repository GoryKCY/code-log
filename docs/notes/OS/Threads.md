现在的计算机具有 物理并发的能力 
但是 逻辑并发也是一个重要的实现过程
也就是快速频繁的切换任务, 实现多个进程的 "同步" 推进
由于切换的太快了, 所以一有一种所有程序都 simultaneously 运行的感觉

并发不仅仅是 可以多个任务同时进行的体验的 实现方式
也同时有一个优点, 可以最大化利用计算机资源
比如 某个 process 可能在等待 io-resource 但是另一个进程打算下一步做一个运算, 肯定把资源分给他

还有服务器上的关于处理用户请求的代码, 为什么不把 receive, process, send 都放到一起
不光光是模块化设计, 假如 process 执行的是硬盘读写, 那么其实 在process 的过程中 cpu 资源是浪费的
创建一个 reveive, process, send 三个进程的话, 就恶意解决这个问题

但是这样, 服务器会对每个 client 都创建一个 process, 然后进行处理
这样会有大量的内存额外开销, 效率明显会降低, 如果这些进程要是和一个全局信息保持 sync 的状态
这个就需要 IPC 来实现就会有很大的开销
这样也会有很大的开销

一个 process 简要实例
![alt text](image-5.png)
那么要是能在最小开销的情况下, 对于一个 process 的不同部分也能实现并发就好了
别忘了我们是如何实现并发的, 通过一个 process_counter 计数器来实现的
那么不能单个 进程多并发的一个原因是, 只有一个计数器, 另外进程的不同部分也没有办法区分, 就算并发了 也不能跳转

解决办法是多个 counter 区分多个部分
这个 *多个部分* 也就是我们经常说的 *线程*

那么现在如果一个进程创建了多个 client 对象, 其中一个 在读磁盘, 
那么直接就并发别的 client 等好了以后再让这个 client 线程恢复并发

那么对于每个 thread 我们也需要维护单独的 cpu 状态
主要的区别开销在于 切换上下文, 线程之间的 context switch 开销更小, process 的更大
一个最小的线程至少是一次完整周期的函数调用, 所以自然而然, 每个线程都有一个独立的周期

另外不同线程访问的内存空间 完全 0 的额外开销
但是更推荐不同线程在 heap 内存中共享资源
![alt text](image-6.png)

** 进程（Process）是「操作系统资源分配的最小单位 **
** 线程是cpu资源调度的最小单元 **

有了线程以后的 process 实现
![alt text](image-7.png)
```C
struct thread_info {
	unsigned long flags;		/* low level flags */
	unsigned long ksp;		/* kernel mode stack top in __switch_to */
	int preempt_count;		/* 0 => preemptible, <0 => BUG */
	int cpu;			/* current CPU */
	unsigned long thr_ptr;		/* TLS ptr */
	struct task_struct *task;	/* main task structure */
};
```

[linux-process-source-code](https://elixir.bootlin.com/linux/v7.1.7/source/arch/alpha/kernel/process.c#L232)

for each process it should has a main thread 
when os create the process, it autoamtically create the main thread 

basically, the modern-os take dynamically allocate process strategies

return to our server example, when a new client visit, we just need to buidl a nwe thread, but with far less memory consumption and time consumption and system calls cost 

[thread-visualization(14:25)](https://www.bilibili.com/video/BV19h48zoEeB/?p=5)

在 c 语言中, 创建新的线程需要以函数指针为参数
因为实际上我们在指定这个线程即将要执行的代码的起点
线程的逻辑终点确实就是入口函数的结束
函数指针其实是 这个函数在 .text 区域的开始位置
指针函数是 returnType == ptr 的函数
![alt text](image-8.png)

