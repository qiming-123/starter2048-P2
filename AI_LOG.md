# AI usage log — Project 2 (2048)

Every project submission must include a completed copy of this file. It is
worth marks. This file is a **log of the key prompts you gave to AI agents and
the responses you got back** — kept as you go, not rebuilt at the end. A log
that says "I asked it to write Minesweeper and it did" earns none of the marks.

**Student:** 刘铭宇
**Project:** P2-2048
**Assistant(s) and model(s) used:** Kimi（Moonshot AI，Kimi Work 桌面端）
**Course AI phase in force:** 2 = pair programmer
---

## 1. Key prompts and responses

### Entry 1 — 2026-11-18，任务理解（docs/P2_2048.md）

**Prompt:**

```text
读取D:\Starter\starter-P2\docs\P2_2048.md请你告诉我我该做什么
```

**Response:**

```text
项目分四个模块：grid（坐标换算，已给）、board（滑动/合并/生成新块/判胜判负）、
history（撤销栈，动态数组）、scores（排行榜读写）。每个模块一个 .h + .cpp，
加 include guard，把 .cpp 加进 COURSE_CORE_SOURCES，测试加进
tests/CMakeLists.txt 的 course_add_test(...)。[...]
```

**What I did with it:** 按这个顺序开发：board → history → scores → main。

---

### Entry 2 — 2026-11-18，include guard（src/board.h 等所有头文件）

**Prompt:**

```text
guard有什么用，怎么写
```

**Response:**

```text
防止同一个头文件被重复 include 导致类型重定义。写法：
#ifndef COURSE_BOARD_H
#define COURSE_BOARD_H
...声明...
#endif
名字不必是 COURSE_BOARD_H，只要全项目唯一；课程约定 COURSE_文件名_H 是为了
不撞名。[...]
```

**What I did with it:** 按课程约定命名，给 board.h / history.h / scores.h 都加了 guard。

---

### Entry 3 — 2026-11-18，CMake 接线（CMakeLists.txt、tests/CMakeLists.txt）

**Prompt:**

```text
Put each part in its own header and source file, with an include guard (week 5
Lecture 2). Add each .cpp to COURSE_CORE_SOURCES in CMakeLists.txt, and each
test file to tests/CMakeLists.txt with course_add_test(...).这是什么意思
```

**Response:**

```text
规格书不要求你懂 CMake 语法，只要做两件事：把每个新建的 .cpp 追加到根目录
CMakeLists.txt 的 COURSE_CORE_SOURCES 列表；每个测试文件在
tests/CMakeLists.txt 里加一行 course_add_test(test_xxx)。[...]
```

**What I did with it:** 照做，编译通过。

---

### Entry 4 — 2026-11-18，slide_line（src/board.cpp）

**Prompt:**

```text
first是什么
（随后贴出我自己写的两版 slide_line，都有 bug）
```

**Response:**

```text
first 是这一行/列第一个格子的指针，step 是相邻格子的距离（行=1，列=4），
count=4。所有下标都要写成 first[k*step]，你写的 first[j] 只在行方向碰巧对，
列方向全错。正确结构是三段式：压缩（去掉中间的 0）→ 合并相邻相同块
（每块最多合并一次，*gained += 新块的值）→ 再压缩。你的 while 版本会死循环，
而且尾巴没清零。[...]
```

**What I did with it:** 按三段式重写，下标统一 first[k*step]，合并段用
`first[(i+1)*step] = 0; i++` 保证每块只合并一次。手工追踪了
[2,2,2,2] → [4,4,0,0] 和 [2,0,2,2] → [4,2,0,0] 后理解。

---

### Entry 5 — 2026-11-18，slide_line 返回值语义

**Prompt:**

```text
返回的bool代表什么
```

**Response:**

```text
代表"这一行有没有发生变化"（移动或合并都算）。move_board 靠它决定要不要
生成新块、要不要把快照压入撤销栈。gained 是本次移动新得的分数，调用方
每次用前要自己归零，slide_line 内部用 += 累加。[...]
```

**What I did with it:** 返回值改成 changed 标记，全行无变化时返回 false。

---

### Entry 6 — 2026-11-18，move_board（src/board.cpp）

**Prompt:**

```text
（贴出编译警告：unused parameter / no return statement）
```

**Response:**

```text
警告说明你的函数体还是空的。move_board 不用为四个方向写四遍滑动逻辑：
对每一行/列算出"第一个格子的指针 + 步长"，调 slide_line 即可。查表：
Left: &board[r*4], 1；Right: &board[r*4+3], -1；Up: &board[c], 4；
Down: &board[12+c], -4。任何一个方向返回 true 整体就返回 true。[...]
```

**What I did with it:** 按查表法实现，加了 assert(count == CELL_COUNT)。

---

### Entry 7 — 2026-11-19，has_moves（src/board.cpp）

**Prompt:**

```text
（贴出自己写的 has_moves，随后贴出 UBSan 报错：
runtime error: execution reached the end of a value-returning function）
```

**Response:**

```text
报错信息已经告诉你在哪：board.cpp:132，函数有路径没 return。你的检查逻辑
（先查空格，再查右邻居，再查下邻居）是对的，但所有检查都不满足时控制流
走到了函数末尾，缺最后的 return false。[...]
```

**What I did with it:** 补上返回值，测试通过。学会了 sanitizer 报错怎么看：
函数名、文件、行号都在第一行。

---

### Entry 8 — 2026-11-19，history_push（src/history.cpp）

**Prompt:**

```text
把堆用delete[]删除，上面的数据还在吗
（随后贴出自己写的扩容代码，其中有 entries = &next;）
```

**Response:**

```text
delete[] 之后原内存失效，所以必须先 new 新数组、把旧数据拷过去，再
delete[] 旧的。你最后一行 entries = &next 是错的：&next 是局部变量的地址，
函数返回后悬空；应该写 *entries = next，让调用方的指针指向新数组。
capacity 为 0 时要先给初始容量 4 再翻倍。[...]
```

**What I did with it:** 按"new → 拷贝 → delete[] → *entries = next →
更新 *capacity"的顺序重写。理解了 int **entries 是为了能改调用方的指针。

---

### Entry 9 — 2026-11-19，history_pop / history_free（src/history.cpp）

**Prompt:**

```text
（贴出测试失败：history.cpp:26: Assertion `entries != nullptr' failed，
游戏开局按 u 直接 abort）
```

**Response:**

```text
这是我之前给你的骨架的问题：assert(entries != nullptr) 放在函数最前面，
但空栈撤销是合法操作（应该返回 false），空栈时 entries 本来就是 nullptr。
顺序应该是：先 if (*count == 0) return false; 再 assert 指针。[...]
```

**What I did with it:** 调整 assert 顺序，测试通过。

---

### Entry 10 — 2026-11-19，scores_insert（src/scores.cpp）

**Prompt:**

```text
（先后贴出我自己写的四版 scores_insert，分别有：index 语义错、
直接覆盖不腾位、硬编码下标 4、漏更新 count 等问题）
```

**Response:**

```text
四版的共同问题是没想清楚"插入"的两个步骤：先找到第一个比新分数小的位置
index（榜单降序），再把 index 开始的元素整体后移一位腾位，最后写入。
移动的方向必须从尾巴往 index 移（从前往后会自己覆盖自己）。count 只在
原本没满时才 +1。相等分数插到同分后面。
```

**What I did with it:** 手工追踪了
[100, 80, 60] 插入 80 → [100, 80, 80, 60] 的过程确认理解。

---

### Entry 11 — 2026-11-20，scores_load / scores_save（src/scores.cpp）

**Prompt:**

```text
我需要你把fprintf等需要的函数给我讲解用法
fget和strtol怎么用，干什么的
```

**Response:**

```text
fgets(buf, size, f) 读一行，返回 nullptr 表示读完。strtol(line, &end, 10)
把字符串转 long，end 停在第一个非数字字符；end == line 说明这行没有数字
（垃圾行，跳过）。num > INT_MAX 也要跳过，防止塞进 int 越界。
fprintf 返回负数说明写失败；fclose 只关成功打开的文件，save 里要把
fclose 的返回值也算进成败（缓冲区错误只在关闭时暴露），load 用
(void)std::fclose(f) 显式忽略。[...]
```

**What I did with it:** 自己写出 load 和 save，load 开头先 *count = 0 再打开文件。

---

### Entry 12 — 2026-11-27，main 主循环（src/main.cpp）

**Prompt:**

```text
告诉我逻辑，然后代码我自己写
```

**Response:**

```text
主循环每一步的流水线：打包快照（17 个 int：16 个格子 + 当前分数）→
move_board → 返回 true 才 history_push、score += gained、spawn_tile →
判胜判负。u 撤销：history_pop 成功就把棋盘和分数都恢复、lost 置 false。
r 和 q 都走 end_game（scores_insert + scores_save）。gained 是"这一步
新得的分数"，不是总分，所以每次移动前要归零。[...]
```

**What I did with it:** 自己写出 main 全流程（start_game / print_board /
key_to_move / end_game / 主循环），一次通过。

---

### Entry 13 — 2026-11-27~28，终端第一行消失之谜（src/main.cpp 显示）

**Prompt:**

```text
我又重新修改了源代码，但是奇怪的点是有时候编译完成第一次运行是正常的，
但是第二次和后面的运行就会把第一行卡消失
```

**Response:**

```text
[... 助手先怀疑过期二进制和窗口高度不足，PTY 字节级实验证明两次运行输出
逐字节相同、Windows Terminal 下画面完整，最后定位到是 VS Code 终端的
sticky scroll 功能把提示符钉在顶部盖住了棋盘第一行，不是程序 bug。]
```

**What I did with it:** 学到了"光标在最后一行再输出 \n 会触发整屏上滚"的
终端机制，以及用字节流对比排除代码问题的方法。

---

### Entry 14 — 2026-11-28，Undo 残影修复（src/main.cpp print_board）

**Prompt:**

```text
（助手自动化验收发现：Undo 从两位数变回一位数时屏幕显示残影，如 11→01）
如果超过四位数是不是就没法被覆盖了
```

**Response:**

```text
是的，setw(4) 只保证至少 4 个字符宽，旧值超过 4 位时收缩就盖不住。但一局
2048 移动数到不了五位数，所以够用；想无条件正确可以用 \x1b[K
（erase to end of line）。[...]
```

**What I did with it:** 用 `std::setw(4)` 修复（保持右对齐，不引入 std::left
的粘性问题），修复后助手复验 16 项全过。

---

## 2. Where the assistant was wrong

### 2a

**Entry number in section 1:** 13

**What it produced:**

```text
"基本可以确定是跑到了过期的二进制"（对终端第一行消失的第一次诊断）
```

**What was wrong with it:** 诊断不完整。strict 二进制其实是新的，窗口也够高；
真正原因是 VS Code 终端的 sticky scroll 把提示符钉在第一行盖住了画面。

**How I found out:** 助手自己继续做实验推翻了初步结论：同一 PTY 连跑两次
输出逐字节相同（排除代码和过期二进制），Windows Terminal 截图正常、
VS Code 截图异常（定位到终端差异）。

**What I replaced it with:** 接受"程序字节流正确、VS Code 渲染功能导致"的结论，
演示时用普通终端或关掉 sticky scroll。

### 2b

**Entry number in section 1:** 9

**What it produced:**

```cpp
bool history_pop(const int *entries, int *count, int snapshot_out[], int width) {
    assert(entries != nullptr);   // 放在最前面
    if (*count == 0) return false;
    ...
}
```

**What was wrong with it:** 空栈撤销是合法操作（应返回 false），但空栈时
entries 为 nullptr，assert 直接让程序 abort。

**How I found out:** ctest 跑 test_history 时 Subprocess aborted，
报 history.cpp:26 Assertion failed。

**What I replaced it with:** 先检查 *count == 0 返回 false，再 assert 指针。

## 3. Course-subset violations

| It suggested | Why that is banned in this course | What I wrote instead |
|---|---|---|
| 无 | 询问之前事先声明过禁用内容，所以助手全程使用裸数组、new[]/delete[]、指针运算，未建议使用 STL 容器、智能指针、<algorithm> 等被禁特性 | — |

## 4. Code I cannot fully explain

以下两处我能讲清思路，但细节是助手给的：

1. **scores_insert 的"定位 + 尾部后移"**：我能讲清"找第一个比新分小的位置、
   从尾巴往前腾位、写入"三步，但循环边界（last 的取值、count 何时 +1）
   是助手版本的写法，我需要手工再追踪几个用例确保能默写。
2. **move_board 的查表法**：四个方向的"起点指针 + 步长"我懂原理
   （Left 从行首步长 1，Right 从行尾步长 -1，列方向步长 ±4），
   但 `&board[12+c]` 这类下标是照着助手给的表写的，要能独立推导。

## 5. Declaration

> I understand every line of the code I am submitting and can explain any part
> of it on request. The design decisions are mine.

**Signed:** 刘铭宇
