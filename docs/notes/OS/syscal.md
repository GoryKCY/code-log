
|                  | Windows                                 | Unix / POSIX                     |
|------------------|-----------------------------------------|----------------------------------|
| **Process control** | `CreateProcess()`<br>`ExitProcess()`<br>`WaitForSingleObject()` | `fork()`<br>`exit()`<br>`wait()` |
| **File management** | `CreateFile()`<br>`ReadFile()`<br>`WriteFile()`<br>`CloseHandle()` | `open()`<br>`read()`<br>`write()`<br>`close()` |
| **Device management** | `SetConsoleMode()`<br>`ReadConsole()`<br>`WriteConsole()` | `ioctl()`<br>`read()`<br>`write()` |
| **Information maintenance** | `GetCurrentProcessID()`<br>`SetTimer()`<br>`Sleep()` | `getpid()`<br>`alarm()`<br>`sleep()` |
| **Communications** | `CreatePipe()`<br>`CreateFileMapping()`<br>`MapViewOfFile()` | `pipe()`<br>`shm_open()`<br>`mmap()` |
| **Protection** | `SetFileSecurity()`<br>`InitializeSecurityDescriptor()`<br>`SetSecurityDescriptorGroup()` | `chmod()`<br>`umask()`<br>`chown()` |

程序移植的困难: 
1. syscal 不同
2. 即使有功能相同的 syscal, 实现细节也不一样
比如 windows 的 CreateProcess 和 linux 的 fork + exec() 
实现细节完全不懂

syscal 的区分是不同的编号
程序进行 syscal 之前, 会把 syscal 存到寄存器
当切换到 kernal mode 的时候, os 会检查kernal syscal table 有没有这个编号

所以相同的编号在不同系统上有不同的作用, 参数, 等等都不同
如果不同操作系统指定不同的寄存器是编号, 也会出错
即使以上问题都解决了, 那么传递参数的方式也并非相同
有的要求把参数写到寄存器, 有的要求写到内存里面, 有的两者并行, 分类情况的标准也不一样
linux 中 cnt_para < 6 就要全部用 寄存器传递
如果参数包含指针, 内存位置 内存位置宽度 也是一个阻碍

这些以上的东西叫做 ABI(Application Binary Interface), 不同于 API(application Program Interface)
ABI 规定了二进制代码在特定操作系统和架构中和硬件的交互方式
API 规定了应用层面函数交互的范式

还有一些 compiler 上的区别, 不同的操作系统在机器码上的约定也不一样
这方面可以研究 linux 的 ELF(Executable and linkable format), 和 windows 的 PE(Portable Executable)

