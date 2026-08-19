[4分钟看懂！MOS管工作原理 电子信息时代的基石！](https://www.bilibili.com/video/BV1WyCkBvEFh/)
从最基本的角度 看懂一个 MOS 单元
MOS 是一类使用最多的 transistor(当然也有别的)
MOS 可以分为 NMOS(negative) 和 PMOS(positive)
NMOS 栅极加正电导通 , PMOS 栅极加负电导通

[晶体管是如何工作的？ | Branch Education](https://www.bilibili.com/video/BV1CVNDz5EHa/)
MOS 通过组合形成 gate

[CoreDumped【中英⚡图解计算机体系结构|Computer architecture from scratch】](https://www.bilibili.com/video/BV1mBWzzAEek/?p=2)

gate 通过各种组合, 演变成运算器, 存储器等等...
![alt text](image.png)
具体内容自己看, 太厉害了

计算机处理数据的最小单位是字节
1 Bytes = 8 bits(8 gate Latch)
逻辑上的 1 Bytes 是连续的 8 bits, 但是物理上是这样的
![alt text](image-1.png)
看到了吗, 这是 16 字节, 物理上不是连续的, 是被打散到矩阵上的
![alt text](image-2.png)
这是逻辑上的视图
地址总线的输入维度是 n, 那么总共就有 2^n 个地址可以寻址
所以 32 位系统 只能支持 4 GB
上面介绍的模型属于 SRAM, 这类存储器速度超级无敌第一快, 就是 register 的组成
而并非 memory, 也就是 DRAM(MOSFET) 的组成
[Capacitors are terrible at remembering data. But for this reason we continue doi](https://www.bilibili.com/video/BV1VtCwYyExG/)
这个视频就是讲解 DRAM 的 之所以是 dynamic, 因为电容太小漏电, 要动态刷新

然后就是很多讲解 cpu 的一些部件, instruction register, address register, temp register
flag, ALU(Arithmetic Logic Unit), Z(zero sign), O(overflow sign), N(Negative sign)
比如全加器, 全减器, 乘法器, control unit(把指令翻译成一些 cpu 硬件上的行为)
还有一些 mux, demux 这些辅助部件

当 cpu 运行代码的时候, 首先 fetch code(从内存中加载指令到 instructions register)
然后 decode, cpu 解析 register 的指令, 通过硬件的映射 "激活" 东西
然后 execute, 进行运算, 移动, 等等等等...

一些小术语: WE(Write Enabled), RE(Read Enabled)
