内置 Primary Agent(2 个)
Agent	工具权限
build	全部开放
plan	edit: deny, bash: ask
Tab 键循环切换, 右下角有标识

内置 Subagent(3 个)
Agent	权限	用途
general	    全部开放(除 todo)	      通用子任务, 可并行跑多份
explore	    只读	                 快速扫代码库找文件/搜索模式
scout	      只读	                 克隆外部依赖仓库到缓存, 查源码实现

Session 嵌套导航: subagent 被调用后开启子 session, 可以按 <Leader>+↓ 进入子 session, 用左右箭头切换子 session, 用上箭头返回父 session。

还有 3 个隐藏 Agent(不可选, 自动触发)
Agent	作用
compaction	上下文太长时自动压缩历史
title	自动给会话起标题
summary	自动生成会话摘要

除此之外, 还可以自定义 agent 来干活
核心配置参数是: 
{
  "agent": {
    "my-agent": {
      "mode": "primary",        // primary | subagent | all
      "description": "...",     // 必填, Agent 何时被调用的判断依据
      "model": "provider/model",// 独立选择模型
      "temperature": 0.1,       // 0=确定性, 1=创造性
      "steps": 20,              // 最大迭代步数限制
      "permission": {...},      // 覆盖全局权限
      "hidden": true,           // 从 @ 菜单隐藏(只能程序化调用)
      "color": "#FF5733"        // UI 中显示的颜色
    }
  }
}

ai 给出的建议是 写到 opencode.json 里面

两种定义方式对比
 	JSON 内联 (opencode.json)	Markdown 文件 (agents/xxx.md)
位置	opencode.json 的 "agent" 字段	.opencode/agents/ 或 ~/.config/opencode/agents/
适合	配置简单，主要改 model/permission/temperature	有长段系统提示词 (prompt)
prompt	"prompt": "一行简短指令"	Markdown body 直接写多段指令
可读性	配置一多 json 里混在一起不好找	一个文件一个 Agent，职责清晰
团队共享	和 opencode.json 一起提交	独立文件，可按需单独覆盖

subagent 的作用在于, 当普通的 agent, 你每次提问他都会把 一堆上下文塞到这次你对 ai 的提问中去, 对于一些小任务这样做显然是非常浪费的
所以如果想要做一些轻量化的任务, 就直接开一个 subagent, 子 agent 是一次“带裁剪上下文、带重写 system prompt、带独立生命周期”的模型调用, 包装成一个 Session
由于是一个新开的 sessions 上下文自然就少了很多, 

控制一个 Agent可以调用哪些 Subagent:
"permission": {
  "task": {
    "*": "deny",               // 默认禁止调用
    "code-reviewer": "allow",   // 允许调这个
    "explore": "ask"           // 调这个需确认
  }
}
subagent_depth 控制嵌套深度(默认 1, 即 Subagent 不能再调 Subagent)。

你可以写一些 主 agent, 再写一些 subagent
唯一区分点在 mode
mode: primary    → 可被 Tab 切换，是会话的"主脑"
mode: subagent   → 只能被 @ 调用或自动委派，是"后台执行者"

一个主 agent
<!-- .opencode/agents/cpp-dev.md -->
---
description: C++ 竞赛开发模式
mode: primary
model: deepseek/deepseek-v4-pro
temperature: 0.1
permission:
  bash:
    "g++ *": "allow"
    "cmake *": "allow"
    "git *": "allow"
    ".\*.exe": "ask"
  edit:
    "*.cpp": "allow"
    "*.hpp": "allow"
    "*.h": "allow"
    "*.md": "allow"
    "CMakeLists.txt": "allow"
    "*": "ask"
---

一个 subagent
<!-- .opencode/agents/algo-reviewer.md -->
---
description: 审查算法实现，给出正确性/性能优化建议
mode: subagent
model: deepseek/deepseek-v4-pro
temperature: 0
permission:
  edit: "deny"
  bash: "deny"
---


一个问题: 一个功能变成 agent 好还是 skill 好呢? 本质上都是功能的包装啊  

取决于它需不需要独立执行工具操作。决策线：
需要自己读文件、搜索、对比代码？ → Agent(Subagent)
只是指导主 Agent 怎么总结？    → Skill
具体对比
场景	选	原因
"每次我说总结代码，你按这个格式输出"	Skill	注入一套规则，主 Agent 照做
"后台扫描这个目录，每个文件写一行摘要"	Subagent	需要独立读文件、写 .md 输出
"审查代码后生成一份总结报告"	看情况	读文件在 Agent 范围 → Skill 够用；需要写输出文件 → Subagent
"回忆总结当前对话上下文"	不用做	opencode 内置 compaction Agent 自动干这事 

抽象成 agent 调用工具, 和抽象成 skill 然后 主 agent 再调用工具 好像区别不大啊?
最关键的就在于上下文啦 还是前面 subagent 的问题 

而且更关键的是 subagent 可以并行很多任务, 这是抽象成 skill 以后用 主 agent 调用做不到的
