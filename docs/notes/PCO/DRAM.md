![alt text](image-3.png)
这个就是 DRAM 的读写过程
![alt text](image-4.png)
这个是示意图, DRAM 不存在指定单个读取和单个修改, 只存在 行修改 行读取
通过 wordline 打开对应行的读取权限

如果是读取数据, 就存下来一整行, 然后和内存地址进行核对, 再输出, 由于读取是放电行为, 那么需要通过设置 baseline 来重写数据

读取的时候会把 baseline 冲到 VDD / 2, 然后通过 sense amplifier 来判断是 1 还是 0
baseline 之所以能充能 是因为 当 baseline 没有连接地线时就是个电池

如果是写入数据, 和读取是同样的, 写入回去的时候更改一下个别行的 basesline 就可以了

考虑写入, 1 的话直接充能 baseline 即可, 0 直接把 baseline 接入地线 然后统一打开 wordline 即可

读取中控制这一行输出哪一个叫 multiplxor, 写入更改baseline的叫做 de-mutiplxor
他们被集成为一个控制模块 mux/de-mux

关于 DRAM 可以看到为了保证数据的正确性, 需要付出一些常数上的代价 但是还会有一个问题, 当 gate 关闭的时候, drain 仍然会有电子溢出

我们直接无视不刻一直刷新(重写旧值) 即可

哦对了, 读写几 nanosec 即可, 刷新是每几十ms 一次即可, wr 要快三四个数量级


![alt text](image-5.png)
报错原理这一块, loop 很好理解, 就是一个 jump
还有 cpu 没有 comparator， 他会直接做一个减法 然后看 OZN 标志位
if 里面的条件 只有 == != >= <= > < 这几种, 所以最后注定是能化为算术运算