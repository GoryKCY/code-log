第九课: 自定义工具 (Custom Tools)
定义
写一个 TS/JS 函数, 放在 .opencode/tools/ 目录下, Agent 就能像调用内置工具一样调用它。不需要起独立进程、不需要实现 MCP 协议

机制	Agent 怎么调用	你的代码跑在哪
Custom Tool	Agent 自己判断需要时调用	opencode 主进程内执行你的函数

这个很好理解, 就是纯粹的工具, 比如你给 ai 说, 给我现在的精确时间
你可以写一个随机数生成比如
// .opencode/tools/time-now.ts
import { tool } from "@opencode-ai/plugin"

export default tool({
  description: "获取当前系统时间",
  args: {},                                    // 无参数
  async execute(args) {
    return new Date().toISOString()            // 返回值即工具输出
  }
})


下面的是优点

让 Agent 自己写 bash 命令	                              封装成 Custom Tool
!g++ src/main.cpp -o out.exe 2>&1 — 每次手动敲	        cpp-compile main.cpp — Agent 自动调
参数容易拼错	                                          Zod 校验参数类型
输出是原始文本，Agent 要自己解析	                         你的代码可以预处理，返回结构化数据
无复用	                                                所有项目、所有 Agent 都能用


另外: 
定义文件必须是 TS/JS，但实际逻辑不受限：
部分	语言限制	原因
Plugin 定义文件	TS 或 JS	opencode 用 Bun 加载它，只能 import JS/TS 模块
Custom Tool 定义文件	TS 或 JS	同上，需要 export default tool({...})
Plugin / Tool 内部逻辑	任意语言	定义文件里用 Bun.$ 或 child_process spawn 子进程即可
MCP 服务器	任意语言	协议走的 stdio/HTTP，只要会收发 JSON-RPC 就行


哦哦 就是我可以写一个 ts 壳子, 调用 py 程序, 拿到 py 的输出结果 再返回去 呗

对。外壳负责三件事:
1. 用 Zod 告诉 Agent "我的参数类型是 string、返回值是文本"
2. 用 Bun.$ 或 child_process 把参数传给你真正的程序
3. 把子进程的输出原样或处理后返回给 Agent