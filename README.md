# 自习室计费单

- **姓名**：麻钞威
- **学号**：202614870202
- **项目**：第四至六章项目 · 第六章扩展任务
- **语言与标准**：C++17

## 功能

本作业在第四章 `Time`、`StudySession` 计费逻辑的基础上，完成第六章的扩展：为记录增加编号和带空格的姓名，用对象数组保存多条记录，通过返回地址的指针查找记录，并按记录条数遍历统计。

### 1. 基础类 `Time` 与 `StudySession`（`StudySession.h`）

- `Time`：表示合法的 24 小时制时刻，默认构造为 `00:00`；`Time(8, 10)` 为 `08:10`。内部保存为从当天 `00:00` 起经过的分钟数，`toMinutes()` 返回该分钟数（`Time(8, 10)` 为 `490`），`toString()` 输出两位补零的 `HH:MM`。
- `StudySession`：保存编号 `id`、姓名 `name`、座位类型 `SeatType`（`Standard` 标准座 / `Quiet` 安静座）、开始时间、结束时间、是否已结束、时长（分钟）与费用（元）。
  - 新记录初始为“使用中”，时长为 `0` 分钟，费用为 `0` 元。
  - `finish(endTime)`：只有记录尚未结束、两个时刻均合法且结束时间晚于开始时间，才返回 `true` 并完成结算；否则返回 `false`，记录的状态、结束时间、时长、费用都保持不变。因此结束时间等于或早于开始时间、重复结束都会被拒绝。
  - 计费规则：标准座 `2` 元 / 30 分钟，安静座 `3` 元 / 30 分钟；不足 30 分钟按一段计。即 `时长 = 结束分钟数 − 开始分钟数`，`段数 = (时长 + 29) / 30`，`费用 = 段数 × 单价`。
  - 姓名用 `std::string` 保存，`getName()` 读取、`setName()` 修改、`show()` 显示；空格是字符串内容的一部分，原样保留，例如 `Chen Ming`。

### 2. 对象数组与姓名

- `main.cpp` 使用 `StudySession records[3]` 连续存放 3 个独立对象，编号互不相同：`101 / 张同学`、`202 / 李同学`、`303 / Chen Ming`。

### 3. 三个数组函数

| 函数 | 作用 |
| --- | --- |
| `StudySession* findById(StudySession* a, int n, int id)` | 在前 `n` 个元素 `a[0] … a[n-1]` 中查找编号；找到返回该元素本身的地址 `&a[i]`，未找到返回 `nullptr`。 |
| `int countFinished(const StudySession* a, int n)` | 只读遍历前 `n` 条记录，返回 `isFinished()` 为真的条数。 |
| `int totalFee(const StudySession* a, int n)` | 只读遍历前 `n` 条记录，返回 `feeYuan()` 的总和。 |

三个函数都先用 `a == nullptr || n <= 0` 防护，循环条件统一为 `i < n`，不会越界；调用 `findById` 得到指针后先判空，再通过 `p->finish(...)` 结算。

### 4. 规定演示数据运行结果

`main.cpp` 的 `runDemo()` 通过 `findById` 找到 `101`、`202` 的地址并调用 `p->finish(...)` 结算，`303` 保持使用中。运行输出：

```text
101 | 张同学 | 标准座 | 08:10 - 09:05 | 已结束 | 55分钟 | 4元
202 | 李同学 | 安静座 | 09:00 - 10:31 | 已结束 | 91分钟 | 12元
303 | Chen Ming | 标准座 | 10:00 开始 | 使用中 | 0分钟 | 0元

已结束数量：2 条
使用中数量：1 条
总费用：16 元
```

| 编号 | 姓名 | 座位类型 | 时间 | 状态 | 时长 | 费用 |
| --- | --- | --- | --- | --- | --- | --- |
| 101 | 张同学 | 标准座 | 08:10 → 09:05 | 已结束 | 55 分钟 | 2 段 × 2 元 = 4 元 |
| 202 | 李同学 | 安静座 | 09:00 → 10:31 | 已结束 | 91 分钟 | 4 段 × 3 元 = 12 元 |
| 303 | Chen Ming | 标准座 | 10:00 开始 | 使用中 | 0 分钟 | 0 元 |

汇总：已结束 **2** 条，使用中 **1** 条，总费用 **16** 元。

## 编译与运行

项目包含两个各自带 `main` 的源程序，它们共用同一份 `StudySession.h`，因此**分别编译**即可；两个文件要在同一目录下。

### 方式一：g++（GCC / MinGW）

在项目目录下执行：

```bash
# 必做部分：演示 + 测试 1~11
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o studyroom
./studyroom

# 拓展 A：vector 版本
g++ -std=c++17 -O2 -Wall -Wextra -pedantic extension_vector.cpp -o studyroom_vector
./studyroom_vector
```

在 Windows 的 cmd / PowerShell 中，运行可执行文件改为 `.\studyroom.exe`、`.\studyroom_vector.exe`（或直接 `g++ ... -o studyroom.exe`）。也可以加上 `-Werror` 把所有警告视为错误。

### 方式二：MSVC（Visual Studio Developer Command Prompt / x64 Native Tools）

在已加载 MSVC 环境的命令行中、项目目录下执行：

```bat
cl /nologo /std:c++17 /EHsc /utf-8 /W4 /WX main.cpp /Fe:studyroom.exe
studyroom.exe

cl /nologo /std:c++17 /EHsc /utf-8 /W4 /WX extension_vector.cpp /Fe:studyroom_vector.exe
studyroom_vector.exe
```

- `/utf-8` 让编译器按 UTF-8 读取源码中的中文；`/W4 /WX` 表示最高常用警告级别并将警告视为错误。
- 编译产生的 `.obj`、`.exe` 是可重新生成的构建产物，不需要提交。

## 测试结果摘要

- **实际测试环境**：GCC 15.2（x86-64 Linux，Compiler Explorer），编译选项 `-std=c++17 -O2 -Wall -Wextra -pedantic -Werror`，编译无警告。
- **MSVC 编译检查**：同一份源码另经 MSVC 14.51 工具集（`/std:c++17 /EHsc /utf-8 /W4 /WX /permissive-`）编译通过，零警告。
- **运行结果**：`main.cpp` 退出码 `0`，必做测试 **通过 53 项，失败 0 项，11 组全部通过**；`extension_vector.cpp` 退出码 `0`，拓展 A 自检全部符合预期。原始输出见 `test_output.txt`。

| 测试组 | 验证内容 | 检查项 | 结果 |
| --- | --- | --- | --- |
| 1 | 默认 `Time` 显示 `00:00`、折算 `0` 分钟；`Time(8,10)` 显示 `08:10`、折算 `490` 分钟 | 2 | 通过 |
| 2 | 新记录 `isFinished()==false`、时长为 `0`、费用为 `0`、显示“使用中” | 4 | 通过 |
| 3 | 标准座 `08:10–09:05`：`55` 分钟、`2` 段 × `2` 元 = `4` 元；安静座 `09:00–10:31`：`91` 分钟、`4` 段 × `3` 元 = `12` 元 | 6 | 通过 |
| 4 | 标准座 `30` 分钟 → `1` 段 / `2` 元；`31` 分钟 → `2` 段 / `4` 元 | 4 | 通过 |
| 5 | `finish` 给 `08:10`、`08:00` 均为 `false` 且状态不变；再给 `08:40` 为 `true`，结算 `30` 分钟 / `2` 元 | 6 | 通过 |
| 6 | 已完成记录再次 `finish(10:00)` 返回 `false`，结束时间仍 `09:05`、时长仍 `55` 分钟、费用仍 `4` 元 | 4 | 通过 |
| 7 | `findById` 查 `101` 得 `&records[0]`，查 `303` 得 `&records[2]`，查 `999` 得 `nullptr` | 3 | 通过 |
| 8 | 通过 `p->finish(09:05)` 结算：`records[0]` 变为已结束 `55` 分钟 / `4` 元 / 结束 `09:05`；`records[1]`、`records[2]` 完全不变 | 7 | 通过 |
| 9 | 规定数据汇总为已结束 `2` 条、总费用 `16` 元（`4 + 12 + 0`）；`n=0` 时两函数均返回 `0` | 5 | 通过 |
| 10 | `backup = records[0]` 是独立对象；原记录结算 `09:05` → `55` 分钟 / `4` 元，`backup` 结算 `08:40` → `30` 分钟 / `2` 元，互不影响；原数组仍只有 `1` 条已结束、总费用 `4` 元，不含 `backup` | 7 | 通过 |
| 11 | `setName("Chen Ming")` 后读取为完整字符串（长度 `9`，下标 `4` 是空格），`show()`/`toString()` 显示完整姓名；构造时传入同样保留空格 | 5 | 通过 |
| **合计** | 必做测试 1~11 | **53** | **全部通过** |
| 拓展 A | `vector` 新增第 4 条、结算、统计、取址自检 | 1（整体自检） | 通过 |

## 拓展方向

**选择拓展 A：`std::vector` 容器。** 源码见 `extension_vector.cpp`，做法与结果如下：

- 用 `std::vector<StudySession> records;` 替代定长数组，先 `push_back` 原三条记录，再 `push_back` 新增第 4 条：`404 / 王芳 / 安静座 / 11:00 开始`，记录数变为 `4`。
- 等**所有** `push_back` 完成后再取地址：`n = records.size()`，用 `records.data()` 作为首地址传入 `findById(records.data(), n, id)`，并对返回的指针先判空再 `p->finish(...)`。这样做是因为 `push_back` 可能触发重新分配，使之前取得的元素地址失效。
- 结算：`101` → `09:05`（55 分钟 / 4 元）；`202` → `10:31`（91 分钟 / 12 元）；`404` → `12:05`（65 分钟 = `(65+29)/30` = 3 段 × 3 元 = **9 元**）；`303` 保持使用中。
- 统计：共 **4** 条，已结束 **3** 条，使用中 **1** 条，总费用 `4 + 12 + 0 + 9 = 25` 元。
- 新增完成后再查找：`findById(..., 202)` 返回 `&records[1]`（相对起始地址偏移 `1`），`findById(..., 404)` 返回 `&records[3]`。输出“**拓展 A 自检：全部符合预期。**”，退出码 `0`。

## 对象关系图说明（`design.pdf`，1 页）

- `records[3]` 是连续存放的 3 个独立 `StudySession` 对象。指针 `p` 由 `findById(records, 3, 101)` 得到，保存 `&records[0]`；它只存地址，不是对象副本，因此 `p->finish(...)` 修改的就是 `records[0]` 本身。
- `StudySession backup = records[0];` 是**值复制**：把 `records[0]` 当时（使用中）的全部成员值复制到独立存储中，包括 `std::string name` 的拷贝。之后原记录结束于 09:05（55 分钟 / 4 元），`backup` 结束于 08:40（30 分钟 / 2 元），各有自己的地址与成员，互不影响；`backup` 不在数组中，不计入统计。
- 姓名中的空格也是字符串内容的一部分：字面量 `"Chen Ming"` 与 `setName("Chen Ming")` 都会保留中间空格；若从键盘读取，需用 `std::getline(std::cin, name)`，不能用 `std::cin >> name`（遇到空白就停止）。

## GitHub 仓库地址

- **仓库地址**：https://github.com/eerwetty/ukhjifsdhuhuafe
- **本次提交**：`3405263`（Add files via upload，2026-12-17：主程序、拓展源码、README、设计图）
