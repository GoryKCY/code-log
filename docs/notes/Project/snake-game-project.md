# 贪吃蛇项目学习笔记

---

## 一、Windows Console API

- console: Windows 控制台子系统, 即程序所在的那个命令行窗口
- `GetStdHandle(STD_OUTPUT_HANDLE)` — 获取控制台句柄, 后续所有操作都通过它
- `SetConsoleCursorInfo` + `CONSOLE_CURSOR_INFO` — 隐藏/显示光标
- `SetConsoleCursorPosition({0, Y})` — 光标跳转, 实现原地覆写刷新
- `GetConsoleScreenBufferInfo` — 动态读取当前光标位置, 避免硬编码
- `SHORT` == `short` — Windows SDK 的 typedef, 等价, 无实际区别, 纯历史风格

---

## 二、键盘输入的两套机制

| | 数据来源 | 消费? | 场景 |
|---|---|---|---|
| `_kbhit() + _getch()` | 控制台输入缓冲区 | 消费 | 方向键 / WASD |
| `GetAsyncKeyState` | 键盘硬件驱动 | 不消费 | P / Q / R 热键 |

- 两个函数用**同一个缓冲区**, 但 `GetAsyncKeyState` 不碰缓冲区, 所以不打架
- `_kbhit` = keyboard hit 缩写, 检测缓冲区有无待读按键
- 方向键在缓冲区是双字节序列: 前导 `224` + 方向码 (72↑ 80↓ 75← 77→)
- `GetAsyncKeyState & 0x8000` — 查询按键物理上是否正在被按下
  - `0x8000` 位: 当前是否按下中
  - `0x0001` 位: 自上次调用以来是否被按下过 (不常用)

---

## 三、Async 的含义

- 不是 promise/callback 那种"异步"
- 准确语义: **bypass the Windows message queue** — 绕过消息队列, 直接从硬件驱动读状态
- `GetKeyState` 需要消息循环 `GetMessage/DispatchMessage` 处理完 WM_KEYDOWN 后才反映
- `GetAsyncKeyState` 不依赖消息循环, **硬件直读, 实时**
- 核心思想: 不要排队, 各跑各的

---

## 四、边沿检测 (Edge Detection)

### 原理

```
prev = 上一帧状态
now  = 当前帧状态

上升沿 (按下边沿): now && !prev  → 刚按下的瞬间触发
下降沿 (抬手边沿): !now && prev  → 松手的瞬间触发
```

### 什么时候需要边沿检测

**核心法则**:

> 长按某键 → 执行动作 → 下一帧能否回到同一个检测点, 且检测条件不变?
> 能 → 需要边沿, 否则每帧重复触发
> 不能 (状态变了 / 直接退出了) → 不需要

更形式化: **状态迁移图里有环路 → 需要边沿; 无环 DAG → 不需要。**

| 键 | 状态迁移 | 有环? | 需要边沿? |
|----|---------|-------|-----------|
| P | PLAYING ↔ PAUSED | 是 | 需要 |
| Q | PLAYING → GAMEOVER → exit | 否 | 不需要 |
| R | GAMEOVER → PLAYING | 否 | 不需要 |

**Toggle 型用边沿, Transition 型不用。**

### Q 键边界问题

Q 在当前非 GAMEOVER 态下切到 GAMEOVER, GAMEOVER 下退出。没做边沿检测:
- 轻点 Q (<~100ms): 正常停在结束画面
- 按住 Q (>~100ms): 第一帧进结束画面, 第二帧直接 exit, 一闪而过

根因: Q 有两个语义串在一条链上, 由同一段按键时长同时触发。想稳定可拆成两个键, 或对 PLAYING 下的 Q 单独做边沿。

### 边沿检测 vs 长按不收束

**类比**:
- 无环 DAG: 长按 → 状态按次序滑过有限个分支 → 到达终态自然停止, 无循环风险
- 有环: 长按 → 状态来回振荡, 需要边沿在环上打断

---

## 五、工程实现细节

### grow/move 延迟增长

`grow()` 不对当前帧的蛇身做任何实际增长, 只是:
1. 往 deque 尾部 push_back 一个占位元素
2. 当前帧 `move()` 仍然 push_front + pop_back, 长度不变
3. 下一帧 `move()` 里 deque 多了一个元素, `pop_back()` 不会删掉真正的尾部 → 实现增长

代价: 吃食物和蛇变长之间有一帧延迟。

### 反方向判定

```cpp
if (((int)dir + (int)lastDirIdx) % 2 == 0 && dir != lastDirIdx)
```

利用枚举值 `UP=0 LEFT=1 DOWN=2 RIGHT=3`:
- UP + DOWN = 0 + 2 = 2, 偶数 → 反向
- LEFT + RIGHT = 1 + 3 = 4, 偶数 → 反向
- dir != lastDirIdx 排除自身

一行覆盖四种反向情况, 不用写四个 if。

### 地图实际分配 > 逻辑区域

`map.assign(height+10, vector<int>(width+10, 0))`
- 逻辑区域: `[1, height] × [1, width]`
- 多分配的 10 行/列做缓冲, 边界检测仍用逻辑区域

### Sleep 分散在各分支

| 分支 | Sleep |
|------|-------|
| PLAYING 末尾 | 200ms |
| PAUSED | 100ms |
| GAMEOVER | 100ms |

各状态独立帧率, PLAYING 比 PAUSED/GAMEOVER 更慢是因为需要跑完渲染和游戏逻辑。

---

## 六、渲染优化讨论

### 问题

`GameMap::getMap()` 按值返回, 每帧拷贝 1800 个 int (50×20+边距) 的二维 vector。

### 为什么不能直接换 const 引用

`Renderer::print()` 需要在 map 上临时标记蛇身位置写入 `2`, 再根据 0/1/2 决策打印字符。需要一份可写的副本做两层融合 (地图 + 蛇身)。

### 零拷贝替代方案

Renderer 现场建 `unordered_set<Position>` 存储蛇身位置, 逐格 O(1) 查询:

```cpp
unordered_set<Position> snakeSet(snake.getBody().begin(), snake.getBody().end());
for (int x = 1; x <= lim_x; ++x)
    for (int y = 1; y <= lim_y; ++y)
        if (snakeSet.count({x, y}))       → 'o'
        else if (map.hasFood({x, y}))     → '@'
        else                              → ' '
```

build set O(蛇长),  每格判断 O(1), 总 O(w×h + 蛇长), 零拷贝。

### 结论

- 拷贝 1800 个 int = O(n), 打印也是 O(n), 就是个 2 倍常数
- 在 50×20 这个规模下, 拷贝 1800 个 int 的代价甚至低于 `unordered_set` 建表+逐格 hash 查找
- **不值得优化**

---

## 七、工程架构

| 文件 | 角色 | 职责 |
|------|------|------|
| Types.hpp | 共享类型 | Position, Direction, GameState, dirs 偏移量数组 |
| Snake | Model | deque 蛇身, move/grow/chkAlive/isSnake |
| GameMap | Model | 20×50 网格, spawnFood/hasFood/eraseFood, 固定 5 个食物 |
| InputHandler | Controller | kbhit+getch, WASD+方向键双输入 |
| Renderer | View | 融合地图+蛇身, 打印 # / @ / o |
| Game | 主控 | 持有所有实例, 状态机 PLAYING/PAUSED/GAMEOVER, 主循环 |
| main.cpp | 入口 | cls → ASCII 横幅 → Sleep 1s → 启动 Game |
