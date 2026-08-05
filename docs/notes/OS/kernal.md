[What does the Kernal is ?](https://www.bilibili.com/video/BV1o7PSzZEke/)


现代计算机为了避免 软件直接和 硬件打交道, 会写一个 内核, 在你启动电脑的时候 
提前把一个软件加载到内存中去, 然后所有的软件都会尝试调用内核的功能来和硬件进行交互

而且为了切断普通软件和硬件的联系
![alt text](image.png)
cpu 提供了两种模式, 如果没有内核, 那么 用户的程序这辈子都只能在受限模式下运行

以 unix/linux 系统为例子, kernal 长这个样子
![alt text](image-1.png)

这个提前加载到内存里面的软件就是 kernal, 引导 kernal 加载到内存里的东西叫引导程序

一、按下电源后硬件先动

加电自检（POST）：CPU 复位到固定地址（x86 下是 0xFFFFFFF0），执行 BIOS/UEFI 代码，做内存、显卡、磁盘等硬件自检。

找启动设备：BIOS/UEFI 按启动顺序读第一个可用设备（硬盘、U 盘、SSD…）的启动扇区。

传统 BIOS 模式：读硬盘第 0 扇区（512 字节）的 MBR（主引导记录）。

UEFI 模式：读 EFI 系统分区里的 .efi 文件（如 grubx64.efi）。

移交控制权：硬件把启动扇区加载到内存 0x7C00，跳过去执行——这时引导程序才真正开始跑。

CPU 不是“知道”要去执行 EFI 文件的，CPU 根本不知道什么是 EFI。它只是硬件复位后 PC 被钉死在一个固定地址（x86 是 0xFFFFFFF0），而主板芯片组把那个地址在硬件上映射到了 SPI Flash 里的 UEFI 固件。所谓“执行 EFI 文件”，是 UEFI 固件自己跑起来之后才干的事

主板通电 → 板上烧的代码把 CPU 甩到一个内存地址 → 那地址里有条神秘指令 → CPU 开始跑 → 跑的就是引导程序

[爆肝一晚上，希望用动画带你理解操作系统的启动](https://www.bilibili.com/video/BV1mm4y1u7G6/)

`linux 内核 + gnu 软件 = linux os`

接下来从kernal加载完毕开始说
一旦 kernal 的全部组件被加载完毕, 内核就会加载一个且仅有的一个 超级无敌无情哈拉少之雷霆骚刚牛逼进程, 这就是 操作系统的第一个 进程(PID = 1)
其实这个进程叫 init 进程

简单来说 就是 linux 系统里面 这四个地方 可能有 init 文件, 执行他就可以收获一个 init 进程
```c
if (!try_to_run_init_process("/sbin/init") ||
    !try_to_run_init_process("/etc/init") ||
    !try_to_run_init_process("/bin/init") ||
    !try_to_run_init_process("/bin/sh"))
  return 0;
```

这才是一个 os 的基本构成(软件不全)
![alt text](image-3.png)
注意了 只有内核 kernal 是牛逼模式, 其他所有的一切, 都是 usermode, 都没有 cpu 的最高权限
他们都是用 syscall 来调用 kernal, kernal 再调用 hardware

所以 os 的定义是: 他是一堆软件的集合, 一部分运行在受限模式下(一些基本功能, 比如 屏幕渲染, 网络连接等等), 一部分运行在特权模式下(内核)
内核只管内存访问等功能

当 init 进程加载完毕之后, init 就会不断分裂一些进程, 这些进程被初始化成 os 的各种软件(屏幕显示等等)
另外提一嘴 windows
Windows 不是“从 init 里调用 init 的函数来创建新进程”​
而是：
内核 → 创建 Smss.exe（第一个用户态进程） → Smss 调用 Windows API → 创建更多进程
 
linux 则是一直 fork
init 只是一个 通用的概念名字, 以前老的版本都是 sysVinit, OpenRC runit, 现在都是更复杂更牛逼的 systemd 

与此同时, 如果一个进程的父亲死亡, 那么 孤儿进程会被托管给 init 进程

对了, 再强调一下, init 本身并不在 kernal space 中运行, 他只是在 user space 中运行 