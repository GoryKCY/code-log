进程是分割应用之间的 容器
每个容器都有一个句柄表, 里面装的都是句柄指针

进程
 ├─ 代码
 ├─ 内存数据
 └─ 句柄表（手里攥着的资源名单）
      ├─ 0x04 → 文件 a.txt
      ├─ 0x08 → 端口 8080
      ├─ 0x0C → 事件对象

每个进程里面有一个 _EPROCESS 的数据结构(就是一个结构体)
里面有 PID, name, 链表指针, 句柄表, 安全令牌, 身份信息, 创建/退出时间

你双击一个 .exe 时操作系统做的事：
1. 从硬盘把 .exe 文件的机器指令和静态数据加载到内存里
2. 创建一个进程对象，分配一个 PID (整数编号)
3. 给这个进程划定一块独立的虚拟地址空间 (每个进程都以为整个 4GB/8GB 是它自己独占的，实际上 OS 在背后把虚拟地址映射到物理内存的不同区域)
4. 创建主线程，让 CPU 开始执行入口点

进程和线程的关系：进程管资源 (内存、文件句柄)，线程管执行。一个进程至少有一个线程，但可以有多个 (比如 Chrome 每个标签页内还可能有多个工作线程)。
进程间通信 (IPC)：因为内存隔离了，进程 A 不能直接读写进程 B 的内存。要传数据必须走 OS 提供的通道——管道、共享内存、消息队列、Socket。

每个线程有自己独立的：
- 栈：函数调用链和局部变量。默认 1MB，用完了就栈溢出
- CPU 寄存器快照：当线程被切出 CPU 时，所有寄存器值保存到上下文结构中，下次切回来时恢复
- *线程本地存储 (TLS)*：每个线程有自己独享的一小块内存，__declspec(thread) 变量就放这里

线程之间共享进程的：
- 全局变量、堆内存只要是有效指针就能互相读写 (所以多线程会"打架"，需要同步)
- 句柄表 (一个线程打开的文件，同进程的其他线程通过句柄号也能用)

```c
HANDLE hThread = CreateThread(
  NULL,              // 安全属性
  0,                 // 栈大小 (0=默认 1MB)
  lpStartAddress,    // 你的线程函数入口
  lpParameter,       // 传给线程函数的参数
  0,                 // 创建标志 (0=立即跑, CREATE_SUSPENDED=暂停)
  &threadId          // 输出: 线程 ID
);
```

一个 process 包括 
_EPROCESS
Handles
```c
typedef struct _KPROCESS {
  // [调度器头 — 等待/通知/定时器通用结构]
  DISPATCHER_HEADER Header;

  // 属于该进程的所有线程串成的双向环链表
  LIST_ENTRY ThreadListHead;

  // [页目录基址 — 切进这个进程时加载到 CR3 寄存器]
  ULONG_PTR DirectoryTableBase;

  // CPU 亲缘性位掩码 (该进程的线程可以跑在哪些核上)
  KAFFINITY Affinity;

  // 进程的基准优先级 (启动时的优先级类: 2=Idle, 8=Normal, 13=High, 24=Realtime)
  SCHAR BasePriority;

  // 该进程线程的默认时间片 (以时钟滴答为单位)
  CHAR DefaultQuantum;

  // 进程状态: ProcessInMemory=0, ProcessOutOfMemory, ProcessInTransition
  UCHAR State;

  // 进程内的线程总数
  ULONG StackCount;
} KPROCESS;

typedef struct _EPROCESS {
  KPROCESS Pcb;  // [嵌入式 — 调度器侧进程块]

  EX_PUSH_LOCK ProcessLock;  // [自旋锁 — 保护进程状态突变]
  LARGE_INTEGER CreateTime;  // [FILETIME — 进程创建时刻]
  LARGE_INTEGER ExitTime;    // [FILETIME — 进程退出时刻; 没退出则值为 0]

  HANDLE UniqueProcessId;  // [进程 ID — 任务管理器看到的 PID]

  // [系统全局进程链表 — 通过这个遍历系统所有 EPROCESS]
  LIST_ENTRY ActiveProcessLinks;

  PVOID ObjectTable;  // [句柄表 — 每个句柄号 → 内核对象的映射]

  PVOID Token;                // [安全令牌 — SID/组/特权/完整性级别]
  PVOID WorkingSetPage;       // [工作集 — 当前已映射的物理页位图]
  PVOID AddressCreationLock;  // [锁 — 保护虚拟地址空间变更操作]

  PVOID VadRoot;  // [VAD 树根 — 虚拟地址描述符红黑树, 记录每一段地址区间]

  PVOID PEB;  // [PEB 指针 → 用户态进程环境块]

  PVOID SectionObject;  // [主 EXE 的 Section 对象 — 就是 .exe 的内存映射文件]

  CHAR ImageFileName[16];  // [映像名, 截断到 15 字符 — 如 "notepad.exe"]

  ULONG QuotaUsage[3];  // [PagedPool / NonPagedPool / Pagefile 当前用量(字节)]
  ULONG QuotaPeak[3];   // [上面三项的历史峰值]

  SIZE_T VirtualSize;      // [当前申请的虚拟地址空间总大小]
  SIZE_T PeakVirtualSize;  // [VirtualSize 的历史峰值]

  SIZE_T PagefileUsage;      // [当前提交的内存量 (物理页面 + pagefile 合)]
  SIZE_T PeakPagefileUsage;  // [历史峰值]

  SIZE_T WorkingSetSize;      // [当前真实在物理内存中的页面数对应的大小]
  SIZE_T PeakWorkingSetSize;  // [历史峰值]

  SIZE_T PrivatePageCount;  // [未与其他进程共享的物理页数]

  // [错误处理端口 — 异常投递目标 (Win32 时指向 CSRSS)]
  PVOID ExceptionPortData;

  PVOID DebugPort;  // [调试端口 — 如非空则说明正被调试器附加]

  PVOID Job;  // [Job 对象 — 所属的 Job; 没有则为 NULL]

  ULONG Flags;  // [标志位: ProcessTerminating, ImageNotifyDone, Wow64...]
  ULONG CreateReported : 1;  // [位域: 是否已向 CSRSS 报告创建完成]
} EPROCESS;
```

1. 身份信息
PID、父进程 PID、映像名 ("notepad.exe")、创建时间、退出时间和退出码、该进程在系统全局进程链表中的节点

2. 控制执行
- 优先级
- 页表基址 (CPU 切换进这个进程时塞进 CR3 的值——它决定了进程的虚拟地址翻译到哪片物理内存)
- 时间片大小
- CPU 亲和性掩码 (线程能跑在哪些核心上)

3. 资源表
- 句柄表 — 这个进程打开的所有文件/管道/互斥体/Event 的索引
- 线程链表 — 所有属于本进程的 ETHREAD 串在一起
- VAD 红黑树 — 记录虚拟地址空间每一段 起始, 结束, 保护属性 的描述符

4. 内存统计
虚拟地址总量、物理内存占用(工作集)、进程独占页面数、页文件用量——以及它们的峰值

5. 安全与隔离
- 安全令牌 (Token) — 你是谁、属于哪些组、有什么特权、完整性级别
- Job 对象 — 有没有被关在资源限制笼子里
- 调试端口 — 有没有调试器挂在上面

6. 对外通道
- 异常端口 — 崩溃时内核把异常丢给 CSRSS 的处理端口
- Win32 进程结构 — CSRSS 为 GUI 进程额外挂载的窗口链表和相关状态

```c
typedef struct _KPROCESS {
  // ═══════════════════════════════════════════════
  // === [2] 控制执行 (调度器侧) ===
  // ═══════════════════════════════════════════════
  DISPATCHER_HEADER Header;           // 等待/通知/定时器通用头
  LIST_ENTRY       ThreadListHead;    // ↪ 本进程所有线程的双向环链表 (也是第 3 块的线程资源)
  ULONG_PTR        DirectoryTableBase; // ★ 页表基址 — 切进此进程时加载到 CR3
  KAFFINITY        Affinity;          // ★ CPU 亲和性掩码 (线程能跑在哪些核上)
  SCHAR            BasePriority;      // ★ 进程基准优先级 (2=Idle, 8=Normal, 13=High, 24=Realtime)
  CHAR             DefaultQuantum;    // ★ 线程默认时间片 (时钟滴答数)
  UCHAR            State;             //   进程状态: InMemory / OutOfMemory / InTransition
  ULONG            StackCount;        //   线程总数 (也是第 3 块的资源计数)
} KPROCESS;

typedef struct _EPROCESS {
  KPROCESS          Pcb;           // 嵌入式 KPROCESS — 以上所有字段

  EX_PUSH_LOCK      ProcessLock;   // 自旋锁 — 保护进程状态突变 (公用工具, 不归属某一类)

  // ═══════════════════════════════════════════════
  // === [1] 身份信息 ===
  // ═══════════════════════════════════════════════
  LARGE_INTEGER     CreateTime;          // FILETIME — 进程创建时刻
  LARGE_INTEGER     ExitTime;            // FILETIME — 进程退出时刻; 没死则为 0
  HANDLE            UniqueProcessId;     // PID — 任务管理器看到的那个数字
  LIST_ENTRY        ActiveProcessLinks;  // 系统全局进程链表 — 通过它遍历所有 EPROCESS
  CHAR              ImageFileName[16];   // 映像名 — 截断到 15 字符, 如 "notepad.exe"
  ULONG             CreateReported : 1;  // 位域 — 是否已向 CSRSS 报告创建完成

  // ═══════════════════════════════════════════════
  // === [3] 资源表 ===
  // ═══════════════════════════════════════════════
  PVOID             ObjectTable;          // ★ 句柄表 — 句柄号 (HANDLE) → 内核对象映射
  PVOID             VadRoot;              // ★ VAD 红黑树根 — 记录每一段虚拟地址 [起始, 结束, 保护属性]
  PVOID             PEB;                  // ★ PEB 指针 → 用户态进程环境块 (含已加载 DLL 模块链表)
  PVOID             SectionObject;        // 主 EXE 的 Section 对象 — .exe 的内存映射文件

  // ═══════════════════════════════════════════════
  // === [4] 内存统计 ===
  // ═══════════════════════════════════════════════
  ULONG             QuotaUsage[3];        // PagedPool / NonPagedPool / Pagefile 当前用量 (字节)
  ULONG             QuotaPeak[3];         // 上面三项的历史峰值
  SIZE_T            VirtualSize;          // 已申请虚拟地址空间总量
  SIZE_T            PeakVirtualSize;      // VirtualSize 的历史峰值
  SIZE_T            PagefileUsage;        // 当前提交的内存量 (物理页面 + pagefile 合)
  SIZE_T            PeakPagefileUsage;    // 历史峰值
  SIZE_T            WorkingSetSize;       // 物理内存占用量 (页数)
  SIZE_T            PeakWorkingSetSize;   // 历史峰值
  SIZE_T            PrivatePageCount;     // 进程独占页面数 (不与其他进程共享的物理页)
  PVOID             WorkingSetPage;       // 工作集位图 — 当前已映射的物理页
  PVOID             AddressCreationLock;  // 锁 — 保护 VirtualAlloc/VirtualFree 时 VAD 树变更

  // ═══════════════════════════════════════════════
  // === [5] 安全与隔离 ===
  // ═══════════════════════════════════════════════
  PVOID             Token;      // ★ 安全令牌 — SID / 组 / 特权 / 完整性级别
  PVOID             Job;        // ★ Job 对象 — 所属的 Job; 没有则为 NULL
  PVOID             DebugPort;  // ★ 调试端口 — 正被调试器附加时非空

  // ═══════════════════════════════════════════════
  // === [6] 对外通道 ===
  // ═══════════════════════════════════════════════
  PVOID             ExceptionPortData;  // 异常投递端口 — 崩溃时内核把异常丢给 CSRSS 的处理端口

  // ═══════════════════════════════════════════════
  // === 状态标志位 ===
  // ═══════════════════════════════════════════════
  ULONG             Flags;  // ProcessTerminating / ImageNotifyDone / Wow64 / ...
} EPROCESS;
```

创建一个进程的过程: 
1. initialize the process address
windows 会直接创建一个新的, linux 是不断 fork 
  - 
    1. 映射 KUSER_SHARED_DATA — 一块只读共享物理页，固定挂在用户态 0x7FFE0000。存系统时间、版本号等全局信息，让用户程序不用走 syscall 就能读到这些数据。
    2. 映射 .exe 映像 — 把你要运行的可执行文件作为内存映射文件塞进进程地址空间，CPU 才能找到指令和数据在哪。
    3. 映射 ntdll.dll — 所有用户态到内核态的必经桥梁。Win32 API 最终都走到 ntdll 里的 Nt*/Zw* 函数、执行 syscall 指令切进 Ring 0。没有它，进程没法跟内核对话。
  - 
  关于 ntdll.dll
  你的程序 (exe)
   ↓ 调用
  Win32 API (kernel32.dll / user32.dll ...)
   ↓ 调用
  ntdll.dll  ← 用户态最底层
   ↓ 系统调用 (syscall / int 2e)
  Windows 内核 (ntoskrnl.exe)
  
所以 ntdll 做的事就三样：
- 把参数打包成内核能懂的格式
- 执行 syscall 指令切进内核
- 系统启动时当加载器 (Ldr)，把主 EXE 和所有依赖 DLL 映射进内存