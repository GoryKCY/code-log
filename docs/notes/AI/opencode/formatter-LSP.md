formatter 就是字面意思, 写完代码按照范式格式化代码风格
Agent 每次写完或编辑文件后，opencode 检查文件后缀，用对应的格式化工具自动整理代码。默认关闭，需在 opencode.json 里启用。
"formatter": true   // 一键启用所有内置 formatter
内置支持约 25 种语言。以 C++ 为例，只要系统装好了 clang-format 并且项目根有 .clang-format 配置文件，Agent 改完 .cpp 文件后自动跑。
你自定义也简单：
"formatter": {
  "clang-format": {
    "command": ["clang-format", "-i", "$FILE"],
    "extensions": [".cpp", ".hpp", ".h"]
  }
}
$FILE 是占位符，opencode 自动替换成刚改完的文件路径。
本质上就是调用个 bash 脚本

Formatter 只作用于文件——edit/write 工具修改磁盘上的文件后，引擎自动跑格式化命令

LSP: 
你平时用 VS Code 写 C++ 时，clangd 进程在后台偷偷跑。你按 F12 跳转定义时，VS Code 内部做的是：
VS Code → 问 clangd: "第 42 行第 5 列的变量在哪定义的?"
clangd → 回 VS Code: "main.cpp 第 10 行"
VS Code → 光标跳过去
这个"VS Code 怎么问、clangd 怎么答"的固定通信格式，就叫 LSP。


你知道 VS Code（笔记里"会"级别）。VS Code 的跳转定义(F12)、悬停显示类型、自动补全、查找引用(Shift+F12)——这些功能你用过。LSP 就是它们背后的通信协议。
没有 LSP 之前: 每个编辑器要为每种语言单独写分析插件。VS Code 写一遍 C++ 分析、Sublime 再写一遍、Vim 再写一遍——N 个编辑器 × M 种语言 = N×M 份重复工作。
有了 LSP 之后: clangd 这一份程序，只要实现了 LSP 协议，VS Code、Vim、Sublime、甚至 opencode 都能用它。变成 N + M。



三层分工，各干各的：
AI 模型 (DeepSeek V4)
  │  "帮我把 solve() 函数删掉"
  │  → opencode: 我要改代码
  │
  ▼
opencode (中间人)
  │  "我得知道 solve 的起止行号"
  │  → clangd: 第 42 行的 solve 在哪定义的?
  │
  ▼
clangd (真正干活的 LSP 服务器, 独立进程)
  │  已提前解析完 AST
  │  → opencode: solve() 定义在 main.cpp 第 10-18 行
  │
  ▼
opencode 
  │  → AI 模型: solve() 在 main.cpp:10-18
  │
  ▼
AI 模型
  │  知道精确行号，生成 edit 指令
  │  → opencode: 删掉 main.cpp 第 10-18 行
  │
  ▼
opencode → 执行 edit 工具 → 文件改完了

注意是 clangd 不是 clang