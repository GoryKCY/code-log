# LSP (Language Server Protocol)

## 是什么

2016 年由微软发布的一个 JSON-RPC 2.0 协议, 规范了代码编辑器和语言分析后端之间的通信格式.

它解决的问题: **每个编辑器都要给每种语言单独写分析插件. 一个协议统一后, 一个语言写一份 LSP 服务器, 所有编辑器共用.**

## 你每天在用但没意识到

VS Code 的 F12 跳定义、悬停显示类型、自动补全、Shift+F12 查引用 -- 这些背后是 `clangd` 进程在跑. VS Code 和 clangd 之间的通信就是 LSP.

```
VS Code -> 问 clangd: "第 42 行第 5 列的变量在哪定义?"
clangd  -> 回 VS Code: "main.cpp 第 10 行"
VS Code -> 光标跳过去
```

## 通信模型

```
编辑器 (LSP 客户端) -- JSON-RPC over stdio --> LSP 服务器 (独立进程)
```

尽管叫"服务器", 它不开端口不监听网络 -- 本地 LSP 是通过 stdio 通信的子进程.

## opencode 怎么用

opencode 作为 LSP 客户端连上 clangd, Agent 要查定义/引用时走 LSP 通道拿到精确结果, 不走 grep 全文搜索.

```
AI 模型 -> opencode: "solve 在哪定义的"
opencode -> clangd: 查询
clangd   -> opencode: main.cpp 第 10 行
opencode -> AI 模型: main.cpp 第 10 行
```

opencode 自己不懂 C++ 语法. 它只是搬运工.

## 常见实现

| 语言 | LSP 服务器 |
|------|-----------|
| C/C++ | clangd |
| Rust | rust-analyzer |
| Python | pyright |
| TypeScript | typescript-language-server |
