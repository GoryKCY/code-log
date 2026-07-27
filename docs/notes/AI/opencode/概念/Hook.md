# Hook (钩子) 模式

## 是什么

一种编程模式: **你在系统流程的特定节点上挂一个函数, 系统跑到那个节点时自动调用你的函数.**

## 和普通函数调用的区别

普通函数调用: **你**控制什么时候调.

```powershell
function DoSomething { ... }
DoSomething    # 你主动调
```

Hook 模式: **框架**控制什么时候调. 你只负责写"被调用时做什么".

```typescript
// 你把函数注册给框架
"tool.execute.before": async (input, output) => {
    if (input.tool === "read") throw new Error("禁止")
}
// opencode 在每次要执行工具前回头调用你的函数
```

这叫 "控制反转" (Inversion of Control).

## opencode 内 Hook 的两类

| 类型 | 签名 | 能做什么 |
|------|------|----------|
| 纯通知 | `async (event) => {}` | 只读事件数据, 不能改流程 |
| 拦截器 | `async (input, output) => {}` | 读 input, 改 output 改变后续行为 |

拦截器的 `output` 是**可变的** -- 你改它, opencode 下一步用的数据就变了.

## 底层实现

框架内部就是 if + 循环:

```typescript
async function executeTool(toolName, args) {
    if (hooks["tool.execute.before"]) {
        for (const fn of hooks["tool.execute.before"]) {
            await fn({ tool: toolName }, args)
        }
    }
    // 真正执行工具...
}
```

Hook 不是后台监听, 没有轮询, 没有守护线程. 它就是一组被框架在确定时刻同步调用的普通函数.

## 和 Qt 信号槽的区别

两者都是观察者模式. 但 Hook 更进一步 -- 连 "谁观察谁" 都从你的代码里抽走了, 全由框架约定.

| | Qt 信号槽 | Hook |
|---|-----------|------|
| 连接 | `connect(obj1, obj2)` -- 横向 | return 对象, 框架自动挂 -- 纵向 |
| 阻止 | 槽不能阻止信号 | 拦截器可以 throw |
| 控制权 | 你 emit, 你控制时序 | 框架触发, 你放弃时序权 |
