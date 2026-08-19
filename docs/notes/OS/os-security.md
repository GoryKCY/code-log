每个计算机的 cpu 都有一组 instructions 
os 的存在意义就是 让用户软件和 硬件之间 不能直接进行沟通
从而起到安全性和便利性

那么 os 和 普通的 programe 都是软件, 为什么 os 能起到这样的隔离效果呢
这需要一些硬件的支持

首先, 所有的 cpu 都有一个 instructions set
如果想让某个软件比别的软件有更多的系统权限
这组特殊的 instructions 就叫做 privileged instructions 

为了区分这两种指令, cpu 会有两种模式, 类似特权模式, 管理员模式
只有处于管理员模式的时候, cpu 才会不拒绝执行 priviledged instructions 
这个模式的区分靠一个 mode bit 来进行区分, 通过 cpu 的某个寄存器实现
分成 priviledged mode 

那么这个 priviledged mode 不能让软件随意更改切换, 否则就没有意义了
一般来说 是通过 中断机制来进行回收的(interrupt)
对 cpu 来说就是一个信号 通知 cpu 有事情发生了
比如 当你点击鼠标或者点击键盘的时候 操作系统会感受掉有时间发生了, 触发 interrupt 
当处理器收到信号的时候, 会中断档期爱你的进程, 然后跳转到特殊的位置进行处理

这个特定位置 存放则 cpu 用于处理中断的可执行代码
第一步 先 snapshot
第二步 tackle interrupt
第三步 restor cpu state
第四步 return last process

触发中断的时候, mode bit 会自动变成 1, return 的时候会变成 0

为了确保 计算机的安全, 这个特殊的区域 是让 os 进行常驻的
所以 cpu 的两种 mode 叫做 
kernal / user mode
一般来说 kernal mode 可以操作的东西有(或者说 user mode 被限制的不能运行的指令有)
: 和 
io devices 的交互
对于 MMU 的控制(Memory Manageent Unit)
Redfinition of the interrupt


| 类型 | 触发源 | 示例 | 同步/异步 |
| :--- | :--- | :--- | :---: |
| **硬件中断** | 外部设备通过 INTR 引脚 | 键盘按下、网卡收包、定时器滴答 | 异步 |
| **软件中断** | 程序执行 `int` / `syscall` | 系统调用 `int 0x80` / `syscall` | 同步 (由当前指令触发) |
| **异常 (Exception)** | CPU 执行指令时自身检测到错误 | 除零(`#DE`, 向量0)、缺页(`#PF`, 向量14) | 同步 |

关于软件中断, 现在 cpu 厂商已经做了优化
瞬间切换特权级（Ring3→Ring0）
直接跳转到OS预先设置好的系统调用入口地址
结束后用sysret瞬间切回用户态
一次系统调用现在只要几十个时钟周期，比老方法快3~5倍，完全甩开了“中断”的开销

API Application Programming Interface

![alt text](image-4.png)

软件触发中断机制就是通过 systemcall 来管理

interrupt 的优点就是 很安全, 提供硬件层面的抽象 更加方便开发
还有更好的可移植性, 对于同一个操作系统, 开发的时候 可以不用考虑 不同用户的不同硬件, 只要求同一个操作系统即可
缺点就是性能开销, 其次 systemcall 的权限让你不得不把一些任务交给 操作系统完成,
而且操作系统接到你的中断信号之后 他不一定会先处理你, 他可能会考虑一些别的程序先处理完了之后, 再处理你的中断信号

这个其实就是 软件 通过 system call 的形式 配合操作系统来确保 操作系统的权威
根据这个配合的方式, 可以把 os 进行分类
Non-Preemptive Operating System 非抢占式操作系统
Cooperative Operating System    协作式操作系统
这两类现在都淘汰了, 你看看这个 *软件 通过 system call 的形式 配合操作系统来确保 操作系统的权威* 
但凡有一个 无限循环, 没有 system call 的程序就直接炸了
所以现在的操作系统都是 Preemptive Operating System 

解决办法是通过 定时器(timer) 在 cpu 中

现代的的计算机只有软件中断这一种没有了
以前的老驱动, 整体都是在 kernal mode 下运行的
现在这十几年都在像 user mode 进行发展
哦对了, 所有 在 kernal mode 运行的代码 都共享同一个地址空间
如果 drivers 程序抽风篡改了 os  程序 , 所有的就全崩了

不仅仅是驱动程序, 一些第三方的软件 的代码也可以在内存中运行, 比如 游戏的反作弊

kernal mode 的代码不需要 system call, 所以运行速度非常牛逼

来回忆一下, kernal space 包括 kernal mode 下的 执行指令和程序
包括读取 cpu 内存器的状态, 这个功能也一定属于 kernal mode
所以对于 cpu 的 snapshot 这一功能 也一定在 kernal mode 中实现
cpu 中有一个参数  Program Counter, 此时已经切换到 kernal mode 了, 
所以此时的 Program Counter 并不能找到 刚才程序的地址在哪里

![alt text](image-9.png)
我们假设当前 cpu 是这样的, 而且中断机制采用的也是跳转地址法
首先 跳转到 kernal mode 的 process 里, stack pointer 和 program counter 已经没了
炸了 玩毛

解决办法 用cpu核组, 当处于 kernal mode 时 cpu 无所不能, 它可以访问所有的硬件信息
切换 mode 的时候也切换 cpu 组, 直接就解决了 
把上一组 cpu 状态辅助到当前组, 然后直接存一手就完事

但是 register set 的方式现在已经没了 原因不知道
现在新的方法是 Hardware-Assisted Switching
把这套直接硬件化
不同架构实现不同, 大概是两种方式
1. 硬件协助栈管理(Hardware-Assisted Stack Management)
2. 硬件任务切换(Hardware Task Switch)

1. 把系统栈硬编码到 cpu 里面, 切换之前直接存到系统栈, 然后剩下的软件管理

2. 更激进, 直接把 context switch 硬件化管理了
增加一个 task register 指向一个操作系统管理内存区域的段内存
一旦收到中断信号, cpu 直接把自己 copy 一份到这个task register 里面去
