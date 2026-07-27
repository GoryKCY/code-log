第七课: 插件系统 (Plugin)
定义
插件是 JavaScript/TypeScript 模块, 通过订阅 opencode 运行时事件来注入自定义行为 
本质是一个事件驱动框架——你的代码不会主动运行, 而是 opencode 在特定时刻调用你注册的回调函数

插件 vs 其他机制的区别
机制	              作用	                           触发方
instructions	     告诉 Agent"怎么做"	               Agent 自己读
Skill	             按需注入知识	                      Agent 判断加载
Command	           包装提示词模板	                    用户手动 /
Agent	             委派任务给独立进程	                 用户 @ 或自动
Plugin	           拦截/修改 opencode 运行时行为	     opencode 引擎主动触发

加载方式
方式	               配置
本地文件	            放到 .opencode/plugins/ 或 ~/.config/opencode/plugins/
npm 包	             在 opencode.json 的 plugin 字段写包名

插件一般做什么
围绕"拦截 + 注入 + 通知"三个动作展开：
类别	具体场景	用的 Hook
安全	禁止读 .env，禁止 rm -rf，拦截 git push --force	tool.execute.before
注入	给所有命令自动加 MY_API_KEY 环境变量	shell.env
通知	任务完成后发系统通知/叮一声	session.idle
日志	记录每次工具调用的参数和耗时	tool.execute.before + tool.execute.after
防夹带	会话压缩时注入当前进度，防止压缩后丢失状态	experimental.session.compacting
定制工具	注册一个 query-db 工具让 Agent 查数据库	Plugin 内 tool 注册
UI 增强	消息发出前自动追加前缀，TUI 弹 toast	tui.prompt.append, tui.toast.show
一句话总结: Plugin 是唯一能改变 opencode 自身行为的机制——其他所有机制（Agent/Command/Skill）都是"给 AI 下指令"，只有 Plugin 是"给 opencode 引擎下指令"。

Hook 翻成中文叫"钩子"。它是一种编程模式：你在系统运行流程的特定节点上挂一个函数，系统跑到那个节点时自动调用你的函数