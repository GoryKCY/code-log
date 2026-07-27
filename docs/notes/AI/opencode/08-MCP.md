# MCP

## MCP 是啥

2024 年由 Anthropic 发布的一个 JSON-RPC 2.0 协议.

**这个协议规定了: 什么样的 JSON 叫"列出你有哪些工具", 什么样的 JSON 叫"调用你的某个工具".** 说白了就是规范化了 API 调用时的 JSON 格式.

```
# 没有 MCP -- 每个 API 自己定义
GET /api/search?q=xxx     -> GitHub 接口
POST /query               -> Sentry 接口
# 不同服务要学不同文档

# 有 MCP -- 所有服务器都走同一套格式
-> { "method": "tools/list" }
<- { "tools": ["search", "getIssue", "comment"] }

-> { "method": "tools/call", "params": {"name": "search", "arguments": {"q": "bug"}} }
<- { "content": [{"type": "text", "text": "找到 3 个结果..."}] }
```

| 层级 | HTTP API | MCP |
|------|----------|-----|
| 传输 | TCP -> HTTP | stdio / HTTP+SSE |
| 格式 | JSON | JSON-RPC 2.0 |
| 语义 | 每个 API 自定义 | 固定: `tools/list`, `tools/call`, `resources/read` |

## "MCP 集成" 是啥

opencode 作为 MCP 客户端, 连接外部 MCP 服务器, 把服务器的工具接入 Agent 的工具池.

三步:

1. **启动连接** -- 本地 spawn 子进程, 或远程 HTTP 请求
2. **问工具有哪些** -- 发 `tools/list` 请求
3. **注册到 Agent** -- 工具以 `服务器名_工具名` 格式注册, 和内置工具平级

"集成"就是: opencode 帮你搭好桥, 你只在配置里写 URL 或命令, 协议握手/工具注册/请求转发/结果回传全由 opencode 内部完成.

## 要不要配

对你的场景 (算法竞赛) 不需要. MCP 解决的是"让 Agent 查 Sentry 报错 / 翻 Jira 工单 / 搜 GitHub 源码 / 操作数据库"这类外部服务, 你暂时碰不到.
