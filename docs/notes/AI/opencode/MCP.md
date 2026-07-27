*语义层——MCP 规定了你发什么样的 JSON 叫"列出你有哪些工具"、什么样的 JSON 叫"调用你的某个工具"*。
层级	HTTP API	MCP
传输	TCP → HTTP	stdio / HTTP + SSE
格式	JSON	JSON-RPC 2.0
语义	每个 API 自定义	固定三种: tools/list, tools/call, resources/read

2024 年由 Anthropic 发布，开源规范托管在 github.com/modelcontextprotocol/specification。传输层使用 JSON-RPC 2.0 格式，通过 stdio (本地) 或 HTTP + SSE (远程) 承载。核心文件是 schema.ts 中定义的请求/响应类型。 

就是规范了 api 调用时候的 json 的范式


"MCP 集成"就是 opencode 作为 MCP 客户端，连接外部 MCP 服务器，把服务器上的工具接入 Agent 的工具池


第一步: 启动连接
opencode 根据你的 opencode.json 配置，要么 spawn 一个本地子进程（Local MCP），要么向远程 URL 发 HTTP 请求（Remote MCP）。这一步建立通信管道。

第二步: 询问工具列表
连接建立后，opencode 向服务器发送 tools/list 请求：
opencode → 服务器: "你能提供什么工具?"
服务器 → opencode: "我有 search_docs, resolve_package, get_latest_version"

第三步: 注册到 Agent
服务器返回的工具以 服务器名_工具名 的格式注册到 Agent 的工具池中，和内置工具（read, write, bash）平级。Agent 调用它们时，opencode 把调用请求翻译成 tools/call 发回服务器，服务器执行后返回结果。

"集成"的意思就是：opencode 为你搭好了这座桥，你只需要在配置里写一个 URL 或命令，剩下的协议握手、工具注册、请求转发、结果回传全部由 opencode 内部完成。

MCP 不是只是一种协议吗 MCP 集成 就是 在 MCP 这个协议基础上 把很多工具搞到一起搞成一个大工具的 这个行为就叫 MCP 集成, 这还要一个专门的名字? 好扯淡啊

你说得对。拆开来看就是两个东西：
1. MCP — 一个 JSON-RPC 协议规范
2. 集成 — opencode 配置里写 "mcp": { "xxx": { ... } }，然后启动连接、注册工具
本质就是"按某个协议接入外部工具"。叫"MCP 集成"只是因为文档需要一个标题——就跟"HTTP 集成"指的是"你的后端接入了微信支付的 HTTP API"一样，谁也不会觉得这是一门学问。
搞懂协议本身就行了，配置那部分是八股文，到时候抄模板即可。要接着第九课自定义工具吗？