[CPU如何与众多不同设备交互?](https://www.bilibili.com/video/BV1mKxqzPEze/)
其实 cpu 并不关心任何硬件如何运行, 内部的运行细节 和他没任何关系
主要是硬件上的自带的微型控制器起到作用
简单来说, 微型控制器相当于另一台计算机
我们的 cpu 不需要时刻扫描键盘的所有按键来判断什么时候按下了什么按键
这些都是微型处理器时刻返回给电脑的
还记得前面引用的关于服务器读写图片, 优化处理进程为线程吗
中间等待 SSD 对于文件的读写操作其实是不消耗 cpu 资源的
cpu 只需要对 SSD 发出简单的指令, 比如 find("data.txt"), 
然后等待磁盘的微型处理器返回信息即可
微型处理器的功能甚至包括 加密, 解读命令, 返回命令 等等, 牛逼的很

拿键盘举个例子, 上面的微型控制器
电路上和 cpu 直接相连接的线叫做 control bus
有自己的监视矩阵, 防抖, 还有自己的缓冲区, 还能接收指令并且处理
而且 还能发送信息
一次键盘活动可以被打包成一个 HID (8 bit 的装饰键) + 字节0 + 六个额外字节
然后写到 MCU 自己的 buffer 里面去, 电脑发送接受指令, 
通过一种神秘的格式 发送出去, 这里面有神秘的 时钟周期, 电脑通过这个周期来判断 0 和 1 bit 

下面我们来说 cpu 是如何和硬件进行交互的
只要实现两个部分即可
1. communication method 计算机和硬件的通信
2. data transfer technique 数据传输技术(how and when)

| Data transfer technique. | Memory-Mapped I/O | Port-Mapped I/O (Isolated I/O) |
| :--- | :---: | :---: |
| Programmed I/O (Polling) | 1 | 2 |
| Interrupt-Driven I/O | 3 | 4 |

1. memory mapped I/O
硬件可能会搭载板载内存, 通过地址映射(部分或全部), cpu 进行读写操作即可
内存只接到地址住主线上, 所以需要判断, 是谁在 写入或者读入内存, 这就是一些个简单的逻辑门即可
判断传输的地址 来自主内存还是板载内存
直接把硬件的 内存当作自己的内存的一部分了

2. isolated I/O
通过一条和 内存显分开的线 和 cpu 直接相连而得名
通信的内容的读取格式 通过 一些特殊的协议, 这块主要是 driver 程序负责处理

x86 架构支持 这两者, 而 ARM 架构只支持 前者
这也就是为什么 x86 被称为 CISC(Complex Instructions Set Computer)
ARM 架构被称为 RISC(Reduced Instruction Set Cumputer)

对了 CPU 不会对于 io 设备进行轮询来判断设备是否达到某种状态
而是 微处理器自己向 cpu 发送 interrupt 信号 [Interrupt](..//OS/os-security.md)
就是 cpu 的那个 kernal mode 的那个 interrupt 信号
另外 中断只需要硬件提供支持(几乎所有的现代 cpu)
而轮询可以用软件来实现

对于第一种 memory mapped I/O 通常来说 让他们模仿内存的行为不是很理想
所以其实会有一条主板上的 IO 总线, 来处理 I/O 的交互
这条 io 总线会接入总线当中, 这个中间需要一个转换路由, (转换 cpu 指令 识别操作的是谁)
历史上叫做内存控制器集成(Memory Controller Hub)

老电脑上会有两块芯片叫做 北桥和南桥, cpu 和内存没有直接连线, 直接流向北桥, 然后被芯片处理并重定向流向 io 设备或者内存
PCIe = PCI Express，是现代 PC 主板上连接高速扩展设备的总线标准——显卡、NVMe 固态、万兆网卡、采集卡都走它

现在的主板没有了南桥河北桥, 直接采用了 isolate 架构, 因为现在 cpu 太快了, 就多加两个指令而已 不差那点
北桥的落雨逻辑 还有传送到南桥的部分, 甚至南桥的一部分功能 都被集成到 cpu 内部了
南桥现在把 主板上洒落的芯片功能全部集中在一起了, 就在主板的散热片下方, 也就是 CHIPSET
那既然都直接把 io 设备连接到 cpu 上了, 为啥还要用地址映射啊, 答案不够 太 jb 小了, 就拿显卡来说 你渲染出好几个 G 存tm GPU里面啊? 
那跟用 cpu 的寄存器当 SSD 用区别不大

![alt text](image.png)

Driver 用来确定 receive 信号的 电信号特性, 数据包格式, 时序规范 等等, 还有翻译指令之类的东西 
