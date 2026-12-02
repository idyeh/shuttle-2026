# 课外练习题册 · Practice Workbook

> **适用课程**：《编程语言》（Programming · Closed Loop · C99）  
> **参考解答与自动化测试**：全部 36 道编程题的 C99 参考代码按题号保存在 [`solutions/`](solutions/) 目录，可运行 `python3 run_tests.py` 一键完成 `-std=c99 -Wall -Wextra -Werror` 编译与 116 组用例验证。
> **编排方式**：严格同步 `L01`–`L12` 教学进度，但**脱离课堂 SHUTTLE 仓库机器人脚手架**，采用生活、工程与算法小场景，帮助你把课堂知识迁移到全新问题，训练从零编写 `main()` 与独立推理的计算思维。

---

## 使用说明与在线编译指引

本课程网站不内置在线编译器。建议优先使用本地终端（`cc -std=c99 -Wall -Wextra main.c -o main`），或在浏览器中打开免费在线编译环境练习：

- **推荐在线环境**：[OneCompiler · C](https://onecompiler.com/c)（免注册登录，支持 GCC 编译与标准输入）
- **在 OneCompiler 中提供输入的方法**：
  1. 左侧代码区粘贴你的 C99 代码；
  2. 右侧（或下方）打开 **STDIN** 输入框，粘贴题目给定的「样例输入」；
  3. 点击 **RUN** 查看 **STDOUT** 输出，并与「样例输出」逐字符比对。

### 推荐练习闭环

沿用课堂的「闭环（Closed Loop）」习惯，每道编程题建议按以下四步完成：

1. **先预测（Predict）**：动键盘前，先在纸上用一组**边界输入**手推预期输出；
2. **从零写（Implement）**：从 `#include <stdio.h>` 和 `int main(void)` 写起，把核心逻辑封装成题目要求的函数；
3. **测边界（Verify）**：不仅测题目给的常规样例，还要自己构造 `0`、负数、最大值、空输入等边界测试；
4. **记差异（Reflect）**：若实际输出与预测不符，记录第一处差异与修改原因。

### 起步模板（可直接复制到 OneCompiler）

```c
#include <stdio.h>

int main(void) {
    /* 在此声明变量、读取输入并输出结果 */
    return 0;
}
```

### 难度标注说明

- `★ 基础巩固`：直接迁移本单元核心语法与概念，贴合上机测验（A2 / A5）节奏。
- `★★ 综合应用`：组合边界判断、状态或数据结构完成独立小任务。
- `★★★ 思维挑战`：稍具启发性的计算思维训练题，鼓励思考数学抽象、不变量或算法优化。

---

## 单元进度速查表

| 单元 | 课堂主题 | 课外训练核心 C99 知识点 | 关联考核 | 题量 |
| :--- | :--- | :--- | :--- | :--- |
| [L01](#l01-启动-boot) | 启动 · Boot | 编译与运行、变量、`scanf`/`printf`、整数除法与取余 | A1 / A2 | 4 单选 + 3 编程 |
| [L02](#l02-条件决策-reflex) | 条件决策 · Reflex | 比较与逻辑运算、短路求值、`if/else`、边界与函数返回 | A1 / A2 | 4 单选 + 3 编程 |
| [L03](#l03-状态-mode) | 状态 · Mode | `enum`、`switch/case/break`、有限状态机与锁存状态 | A1 / A2 | 4 单选 + 3 编程 |
| [L04](#l04-滤波-filter) | 滤波 · Filter | 一维数组、`for` 循环、移位方向、滑动窗口与原地算法 | A1 / A2 | 4 单选 + 3 编程 |
| [L05](#l05-地图-map) | 地图 · Map | 二维数组行优先、字符数组 vs C 字符串、`fgets`、嵌套遍历 | A3 / A4 / A5 | 4 单选 + 3 编程 |
| [L06](#l06-闭环反馈-close-the-loop) | 闭环反馈 · Close the Loop | `struct`、指针基础（`&`/`*`/`->`）、`const` 指针、闭环确认 | A3 / A5 | 4 单选 + 3 编程 |
| [L07](#l07-路线-route) | 路线 · Route | 方向向量与模 4 循环转向、路径翻译、缓冲区容量保护 | A4 / A5 | 4 单选 + 3 编程 |
| [L08](#l08-遥测-telemetry) | 遥测 · Telemetry | 无符号位掩码（`& \| ^ ~ <<`）、优先级、十六进制、`stderr` | A4 / A5 | 4 单选 + 3 编程 |
| [L09](#l09-订单-orders) | 订单 · Orders | 结构体数组、固定容量 FIFO 队列、不变量、循环队列 | A4 / A7 | 4 单选 + 3 编程 |
| [L10](#l10-能量管理-energy) | 能量管理 · Energy | 双阈值迟滞（hysteresis）、`.h`/`.c` 模块化、`static` 封装 | A6 / A7 | 4 单选 + 3 编程 |
| [L11](#l11-车队-fleet) | 车队 · Fleet | 同步更新与双缓冲、冲突仲裁、实体 ID 与数组下标解耦 | A6 / A7 | 4 单选 + 3 编程 |
| [L12](#l12-闭环日-loop-day) | 闭环日 · Loop Day | 综合调试排错、跨概念代码追踪、回归测试与 C/Python 分工 | A7 / A8 | 4 单选 + 3 编程 |

---

## L01 · 启动 · Boot

> **知识点边界**：`int` 变量、算术运算（`+ - * / %`）、`scanf` 与 `printf` 格式化、整数除法截断（truncation）、源文件与可执行文件。本单元编程题**不要求使用 `if` 或循环**。

### 一、概念单项选择题

**L01-Q1.** 小明修改了 `hello.c` 中的打印内容并按了保存，随后直接在终端再次运行了之前生成的 `./hello`，却发现输出结果没有任何变化。最可能的原因是：

- A. C 语言需要重启终端才能加载新代码
- B. 只修改了源文件，没有重新编译生成新的可执行文件
- C. `printf` 会缓存上一次运行的输出结果
- D. 源文件后缀名必须是 `.cpp` 才能立即生效

<details>
<summary>查看答案与解析</summary>

**答案：B**  
C 是编译型语言。编辑并保存 `.c` 源文件不会自动更新已编译出的可执行程序，必须重新运行编译器（如 `cc -std=c99 ...`）生成新可执行文件后再运行。
</details>

---

**L01-Q2.** 阅读下面代码片段，它的输出结果是：

```c
int done = 37;
int total = 50;
int pct1 = done / total * 100;
int pct2 = done * 100 / total;
printf("%d %d\n", pct1, pct2);
```

- A. `74 74`
- B. `0 74`
- C. `1 74`
- D. `0 0`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
乘除同级从左到右结合。`pct1` 先计算整数除法 `37 / 50`，小数部分被截断得 `0`，再乘 `100` 仍为 `0`；`pct2` 先算 `37 * 100 = 3700`，再整除 `50` 得 `74`。
</details>

---

**L01-Q3.** 执行 `int n = scanf("%d %d %d", &a, &b, &c);` 时，用户在标准输入中只输入了 `42 18` 便结束了输入（EOF）。此时 `n` 的值是：

- A. `60`
- B. `42`
- C. `2`
- D. `3`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
`scanf` 的返回值是**成功匹配并赋值的输入项个数**。此处只成功读入了 `a` 和 `b` 两个整数，因此返回 `2`，且 `c` 仍处于未初始化状态。
</details>

---

**L01-Q4.** 变量 `int rate = 15;` 保存了折扣百分比。若要准确打印 `discount=15%` 并换行，下面哪一条语句正确？

- A. `printf("discount=%d%\n", rate);`
- B. `printf("discount=%d\%\n", rate);`
- C. `printf("discount=%d%%\n", rate);`
- D. `printf("discount=rate%%\n");`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
在 `printf` 格式字符串中，`%` 是格式说明符的引导字符，要输出字面量百分号 `%` 必须写为 `%%`。
</details>

---

### 二、课外编程练习

#### L01-P1 · 秒数拆分为「时:分:秒」 `★ 基础巩固`

**题目描述**  
读入一个非负整数 `total_sec`（`0 <= total_sec <= 86399`），表示从午夜起经过的秒数。请将其拆分为小时、分钟、秒，并按 `H:M:S` 格式输出。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `3665` | `1:1:5` | 1 小时 1 分 5 秒 |
| `0` | `0:0:0` | 零点边界 |
| `59` | `0:0:59` | 不足 1 分钟 |
| `3600` | `1:0:0` | 整小时边界 |

<details>
<summary>思考提示（Hint）</summary>

1 小时 = `3600` 秒，1 分钟 = `60` 秒。先用 `total_sec / 3600` 求小时，再对 `3600` 取余得到剩余秒数，继续拆分钟和秒。  
*可选进阶*：试着把 `%d:%d:%d` 改成 `%02d:%02d:%02d`，观察 `3665` 的输出变成什么。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L01-P1.c</code>）</summary>

源文件：[`solutions/L01-P1.c`](solutions/L01-P1.c)

```c
/* L01-P1: 秒数拆分为「时:分:秒」 (不使用 if 或循环) */
#include <stdio.h>

int main(void) {
    int total_sec = 0;
    if (scanf("%d", &total_sec) != 1) {
        return 1;
    }

    int hours = total_sec / 3600;
    int rem = total_sec % 3600;
    int minutes = rem / 60;
    int seconds = rem % 60;

    printf("%d:%d:%d\n", hours, minutes, seconds);
    return 0;
}
```
</details>
---

#### L01-P2 · 货箱向上取整装箱（不用 `if`） `★★ 综合应用`

**题目描述**  
某快递分拣点有 `n` 件包裹（`1 <= n <= 100000`），每个货箱最多装 `cap` 件（`1 <= cap <= 1000`）。要求**不使用任何 `if` 语句**，仅通过整数算术运算，输出两个整数：
1. 至少需要准备多少个货箱（向上取整）；
2. 最后一个货箱里实际装了几件包裹（注意：如果恰好装满，最后一箱应输出 `cap`，而不是 `0`）。

**输入格式**：一行两个正整数 `n cap`。  
**输出格式**：`boxes=<箱数> last=<最后一箱件数>`。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `10 3` | `boxes=4 last=1` | 前 3 箱各装 3 件，第 4 箱装 1 件 |
| `9 3` | `boxes=3 last=3` | 恰好装满，最后一箱是 3 件而非 0 件 |
| `1 5` | `boxes=1 last=1` | 包裹数小于箱容量 |
| `7 1` | `boxes=7 last=1` | 单件装箱边界 |

<details>
<summary>思考提示（Hint）</summary>

- 向上取整常用公式：`(n + cap - 1) / cap`，试着用 `n=9, 10, 11` 且 `cap=3` 手算验证为什么减 `1` 刚好对齐边界。
- 想让余数范围从 `0 .. cap-1` 映射为 `1 .. cap`，可以先把 `n` 减 1 再取余，最后加 1：`(n - 1) % cap + 1`。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L01-P2.c</code>）</summary>

源文件：[`solutions/L01-P2.c`](solutions/L01-P2.c)

```c
/* L01-P2: 货箱向上取整装箱 (不用 if 处理整除边界) */
#include <stdio.h>

int main(void) {
    int n = 0;
    int cap = 1;
    if (scanf("%d %d", &n, &cap) != 2) {
        return 1;
    }

    int boxes = (n + cap - 1) / cap;
    int last = (n - 1) % cap + 1;

    printf("boxes=%d last=%d\n", boxes, last);
    return 0;
}
```
</details>
---

#### L01-P3 · 纯整数四舍五入百分比 `★★★ 思维挑战`

**题目描述**  
在没有浮点运算单元（FPU）的嵌入式设备上，常需要只用整数运算完成四舍五入。读入两个整数 `done` 和 `total`（`0 <= done <= total <= 10000`，且 `total >= 1`），要求**不使用 `float`、`double` 和 `if`**，计算 `done / total` 对应的**四舍五入整数百分比**（约定 `.5` 向上入），按 `<数值>%` 格式输出。

**样例**

| 样例输入 | 样例输出 | 精确百分比 |
| :--- | :--- | :--- |
| `1 3` | `33%` | 33.33% |
| `2 3` | `67%` | 66.67% |
| `1 2` | `50%` | 50.0% |
| `5 8` | `63%` | 62.5%（半数向上入） |
| `49 80` | `61%` | 61.25% |
| `0 10` | `0%` | 0% |

<details>
<summary>思考提示（Hint）</summary>

整数截断相当于「丢弃余数」。要实现 `A / B`（非负整数）四舍五入，可以在分子上先加上「半个除数」：`B / 2`，再除以 `B`，即 `(A + B / 2) / B`（或 `(2 * A + B) / (2 * B)`）。  
动手检验一下：当 `B` 是奇数（如 `B = 3`）和偶数（如 `B = 8`）时，`(done * 100 + total / 2) / total` 是否都准确成立？另外想一想，如果 `done` 很大（比如 `10^8`），`done * 100` 会遇到什么问题？
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L01-P3.c</code>）</summary>

源文件：[`solutions/L01-P3.c`](solutions/L01-P3.c)

```c
/* L01-P3: 纯整数四舍五入百分比 (不使用浮点数或 if) */
#include <stdio.h>

int main(void) {
    int done = 0;
    int total = 1;
    if (scanf("%d %d", &done, &total) != 2) {
        return 1;
    }

    int pct = (done * 100 + total / 2) / total;
    printf("%d%%\n", pct);
    return 0;
}
```
</details>
---

## L02 · 条件决策 · Reflex

> **知识点边界**：`L01` + 比较运算符（`== != < <= > >=`）、逻辑运算符（`&& || !`）、`if / else if / else`、短路求值、函数定义与 `return` 返回值。

### 一、概念单项选择题

**L02-Q1.** 阅读下面代码，程序的输出结果是：

```c
int x = 0;
if (x = 5) {
    printf("A:%d\n", x);
} else {
    printf("B:%d\n", x);
}
```

- A. `A:0`
- B. `A:5`
- C. `B:0`
- D. 编译直接报错，无法运行

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`x = 5` 是赋值表达式而非比较 `x == 5`。它先把 `5` 存入 `x`，表达式本身的值也是 `5`；C 语言中非零即为真，因此进入 `if` 分支并输出 `A:5`。开启 `-Wall` 编译警告可以帮助捕捉此类隐患。
</details>

---

**L02-Q2.** 某游乐场规定：「身高严格低于 120 cm 的儿童免费，120 cm 及以上需购票。」若想设计一个测试用例，**专门区分** `height < 120` 与错误写法 `height <= 120`，最有效的输入是：

- A. `119`
- B. `120`
- C. `121`
- D. `0`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
在 `119`、`121`、`0` 上，两个表达式给出完全相同的真假值；只有恰好落在临界点 `120` 上时，`120 < 120` 为假（0），而 `120 <= 120` 为真（1）。
</details>

---

**L02-Q3.** 已知 `int count = 0, total = 180;`，比较以下两种条件写法：
- 写法一：`if (count > 0 && total / count >= 60)`
- 写法二：`if (total / count >= 60 && count > 0)`

下列判断正确的是：

- A. 两种写法完全等价，都会安全跳过 `if` 分支
- B. 两种写法都会触发除以零错误
- C. 写法一安全，因为 `&&` 具有短路求值特性，左侧为假时不会计算右侧；写法二会先执行除以零
- D. 写法二更快，且编译器会自动把 `count > 0` 提前

<details>
<summary>查看答案与解析</summary>

**答案：C**  
C 语言保证 `&&` 和 `||` 从左到右求值并短路（short-circuit）。利用这一特性把「前置保护条件」写在左侧，可以避免除零、空指针解引用或数组越界。
</details>

---

**L02-Q4.** 题目要求编写函数 `int is_even(int n)`，当 `n` 为偶数时返回 `1`，否则返回 `0`。某同学写成：

```c
int is_even(int n) {
    if (n % 2 == 0) {
        printf("1\n");
    } else {
        printf("0\n");
    }
}
```

关于这段代码，下列说法最准确的是：

- A. 完全正确，因为屏幕输出了 1 或 0
- B. 错误，函数把「打印到屏幕」和「向调用者返回值」混淆了，调用方无法用 `if (is_even(x))` 判断，且缺少 `return` 会导致未定义行为
- C. 只要把 `printf` 里的 `\n` 去掉就正确了
- D. 只有当 `n` 是负数时才会出错

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`return` 将结果交回给调用者参与后续逻辑判断；`printf` 只是往标准输出写文字。有非 `void` 返回类型的函数到达末尾未执行 `return`，在调用者使用返回值时属于未定义行为。
</details>

---

### 二、课外编程练习

#### L02-P1 · 阶梯电价计费函数 `★ 基础巩固`

**题目描述**  
为避免浮点精度问题，电费单位统一用**角**（1 元 = 10 角）。请实现函数 `int calc_bill(int kwh)`，按以下阶梯规则计算电费：
- `kwh < 0`：非法输入，返回 `-1`；
- `0 <= kwh <= 100`：每度 `5` 角；
- `101 <= kwh <= 200`：前 100 度每度 `5` 角，超出 100 的部分每度 `6` 角；
- `kwh > 200`：前 100 度每度 `5` 角，101–200 度每度 `6` 角，超出 200 的部分每度 `8` 角。

在 `main` 中读入一个整数 `kwh`，输出 `calc_bill(kwh)` 的结果。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `0` | `0` | 零用电边界 |
| `100` | `500` | 第一档上边界 |
| `101` | `506` | 第二档起始边界 |
| `200` | `1100` | 第二档上边界（500 + 600） |
| `250` | `1500` | 第三档（500 + 600 + 400） |
| `-5` | `-1` | 非法输入 |

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L02-P1.c</code>）</summary>

源文件：[`solutions/L02-P1.c`](solutions/L02-P1.c)

```c
/* L02-P1: 阶梯电价计费函数 (单位：角) */
#include <stdio.h>

int calc_bill(int kwh) {
    if (kwh < 0) {
        return -1;
    }
    if (kwh <= 100) {
        return kwh * 5;
    }
    if (kwh <= 200) {
        return 100 * 5 + (kwh - 100) * 6;
    }
    return 100 * 5 + 100 * 6 + (kwh - 200) * 8;
}

int main(void) {
    int kwh = 0;
    if (scanf("%d", &kwh) != 1) {
        return 1;
    }
    printf("%d\n", calc_bill(kwh));
    return 0;
}
```
</details>
---

#### L02-P2 · 三角形合法性与分类 `★★ 综合应用`

**题目描述**  
实现函数 `int triangle_type(int a, int b, int c)`，根据输入的三条整数边长（**不保证已排序**），返回：
- `0`：不能构成三角形（任一边 `<= 0`，或任意两边之和 `<=` 第三边）；
- `1`：等边三角形；
- `2`：等腰三角形（非等边）；
- `3`：普通三角形。

在 `main` 中读入 `a b c`，输出对应的类型编号。

**样例**

| 样例输入 | 样例输出 |
| :--- | :--- |
| `3 3 3` | `1` |
| `5 3 5` | `2` |
| `3 4 5` | `3` |
| `1 2 3` | `0` |
| `0 4 4` | `0` |

<details>
<summary>思考提示（Hint）</summary>

注意分支的**检查顺序**：必须先检查能否构成三角形，再检查等边，最后检查等腰——否则 `(3, 3, 3)` 也会满足「存在两边相等」而被误判为 `2`，`(0, 4, 4)` 会被误判为等腰三角形！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L02-P2.c</code>）</summary>

源文件：[`solutions/L02-P2.c`](solutions/L02-P2.c)

```c
/* L02-P2: 三角形合法性与分类 */
#include <stdio.h>

int triangle_type(int a, int b, int c) {
    if (a <= 0 || b <= 0 || c <= 0) {
        return 0;
    }
    if (a + b <= c || a + c <= b || b + c <= a) {
        return 0;
    }
    if (a == b && b == c) {
        return 1;
    }
    if (a == b || a == c || b == c) {
        return 2;
    }
    return 3;
}

int main(void) {
    int a = 0, b = 0, c = 0;
    if (scanf("%d %d %d", &a, &b, &c) != 3) {
        return 1;
    }
    printf("%d\n", triangle_type(a, b, c));
    return 0;
}
```
</details>
---

#### L02-P3 · 会议室区间重叠时长 `★★★ 思维挑战`

**题目描述**  
某会议室收到两段预约时间 `[s1, e1]` 和 `[s2, e2]`（单位：分钟，保证 `0 <= s1 <= e1 <= 1440` 且 `0 <= s2 <= e2 <= 1440`）。请实现函数：

```c
int overlap_minutes(int s1, int e1, int s2, int e2);
```

返回两段预约重叠的分钟数；如果不重叠或仅在端点相接（如 `[10, 20]` 与 `[20, 40]`），返回 `0`。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `10 30 20 50` | `10` | 部分重叠 `[20, 30]` |
| `10 50 20 30` | `10` | 完全包含 `[20, 30]` |
| `10 20 20 40` | `0` | 端点相接，不重叠 |
| `30 40 10 20` | `0` | 完全分离 |
| `15 15 10 20` | `0` | 零时长区间 |

<details>
<summary>思考提示（Hint）</summary>

千万不要用 6、7 层嵌套 `if` 穷举「左交、右交、A 包含 B、B 包含 A、相离」——既繁琐又极易漏掉边界！  
试着用两个辅助函数 `max2(x, y)` 和 `min2(x, y)`：两段区间如果有公共部分，公共部分的起点一定是 `start = max2(s1, s2)`，终点一定是 `end = min2(e1, e2)`。那么什么时候有重叠？重叠多长？三行代码就能覆盖全部情况！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L02-P3.c</code>）</summary>

源文件：[`solutions/L02-P3.c`](solutions/L02-P3.c)

```c
/* L02-P3: 会议室区间重叠时长 (用 max/min 消除分支爆炸) */
#include <stdio.h>

static int max2(int a, int b) {
    return (a > b) ? a : b;
}

static int min2(int a, int b) {
    return (a < b) ? a : b;
}

int overlap_minutes(int s1, int e1, int s2, int e2) {
    int start = max2(s1, s2);
    int end = min2(e1, e2);
    if (end > start) {
        return end - start;
    }
    return 0;
}

int main(void) {
    int s1 = 0, e1 = 0, s2 = 0, e2 = 0;
    if (scanf("%d %d %d %d", &s1, &e1, &s2, &e2) != 4) {
        return 1;
    }
    printf("%d\n", overlap_minutes(s1, e1, s2, e2));
    return 0;
}
```
</details>
---

## L03 · 状态 · Mode

> **知识点边界**：`L01`–`L02` + `typedef enum`、`switch / case / break / default`、有限状态机（FSM）转移表与锁存状态（latching state）。（本单元可在 `main` 中用简单循环读取事件序列来驱动你的单步状态转移函数。）

### 一、概念单项选择题

**L03-Q1.** 阅读下面代码，它的输出结果是：

```c
int x = 1;
int res = 0;
switch (x) {
    case 1: res += 10;
    case 2: res += 20; break;
    default: res += 100;
}
printf("%d\n", res);
```

- A. `10`
- B. `30`
- C. `130`
- D. `20`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`case 1:` 末尾缺少 `break;`，触发了 `switch` 贯穿（fall-through），程序继续顺序执行 `case 2:` 的 `res += 20;`，直到遇到 `break;` 才跳出，因此 `res = 10 + 20 = 30`。
</details>

---

**L03-Q2.** 给定枚举定义：

```c
typedef enum {
    STATE_OFF,
    STATE_RUN = 5,
    STATE_PAUSE,
    STATE_ERR
} State;
```

`STATE_OFF` 与 `STATE_ERR` 对应的整数值分别是：

- A. `0` 和 `2`
- B. `1` 和 `7`
- C. `0` 和 `7`
- D. `4` 和 `7`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
枚举首项默认从 `0` 开始，因此 `STATE_OFF == 0`；指定 `STATE_RUN = 5` 后，后续未指定值的枚举常量依次递增 1：`STATE_PAUSE == 6`，`STATE_ERR == 7`。
</details>

---

**L03-Q3.** 音乐播放器上只有一个「播放/暂停」复用按键：暂停时按它开始播放，播放时按它转为暂停。为什么不能仅靠判断当前输入 `if (key == PLAY_PAUSE)` 来决定动作？

- A. 因为 C 语言的 `if` 语句不能比较枚举值
- B. 因为相同输入在不同历史下产生不同输出，必须显式保存「当前状态」才能决定下一状态
- C. 因为按键事件只能用 `switch` 处理而不能用 `if`
- D. 因为播放器必须使用二维数组

<details>
<summary>查看答案与解析</summary>

**答案：B**  
这正是状态机（FSM）的核心动机：输出和下一状态由**（当前状态，当前事件）**共同决定，而不是仅由当前输入决定。
</details>

---

**L03-Q4.** 某密码门锁一旦连续输错 3 次进入 `MODE_LOCKED`（锁定状态），此后即使输入正确密码也**必须保持锁定**，直到收到管理员复位事件 `EV_ADMIN_RESET` 才能回到 `MODE_READY`。在编写 `Mode next_mode(Mode cur, Event ev)` 时，下列结构最清晰且最不易出错的是：

- A. 先判断 `if (ev == EV_CORRECT_PIN) return MODE_READY;`，再判断 `cur`
- B. 按 `switch (cur)` 分流，在 `case MODE_LOCKED:` 中只对 `EV_ADMIN_RESET` 返回 `MODE_READY`，其余事件一律返回 `MODE_LOCKED`
- C. 用全局变量覆盖 `cur` 并忽略返回值
- D. 不设 `MODE_LOCKED`，只在 `main` 里提前 `return 0;`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
选项 A 会破坏锁存状态规则（处于锁定时输入正确密码意外解锁）；按当前状态 `switch (cur)` 编写与状态转移表一一对应，能确保每个状态的合法出口清晰可审。
</details>

---

### 二、课外编程练习

#### L03-P1 · 智能台灯三档循环开关 `★ 基础巩固`

**题目描述**  
定义 `typedef enum { LAMP_OFF, LAMP_LOW, LAMP_HIGH } LampState;`。请实现状态转移函数：

```c
LampState lamp_step(LampState cur, char event);
```

转移规则如下：
- 收到 `'P'`（短按电源）：按 `OFF → LOW → HIGH → OFF` 循环切换；
- 收到 `'L'`（长按熄灯）：无论当前处于哪一档，立即切换到 `OFF`；
- 收到其他字符：状态保持不变。

在 `main` 中从 `LAMP_OFF` 出发，先读入事件个数 `n`，再依次读入 `n` 个事件字符（使用 `scanf(" %c", &ev)` 跳过空格与换行），每处理一个事件打印当前状态名称（`OFF` / `LOW` / `HIGH`）。

**样例**

样例输入：
```text
5
P P P P L
```
样例输出：
```text
LOW
HIGH
OFF
LOW
OFF
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L03-P1.c</code>）</summary>

源文件：[`solutions/L03-P1.c`](solutions/L03-P1.c)

```c
/* L03-P1: 智能台灯三档循环开关 (enum + switch) */
#include <stdio.h>

typedef enum {
    LAMP_OFF,
    LAMP_LOW,
    LAMP_HIGH
} LampState;

LampState lamp_step(LampState cur, char event) {
    if (event == 'L') {
        return LAMP_OFF;
    }
    if (event != 'P') {
        return cur;
    }
    switch (cur) {
        case LAMP_OFF:  return LAMP_LOW;
        case LAMP_LOW:  return LAMP_HIGH;
        case LAMP_HIGH: return LAMP_OFF;
        default:        return LAMP_OFF;
    }
}

void print_state(LampState s) {
    switch (s) {
        case LAMP_OFF:  printf("OFF\n");  break;
        case LAMP_LOW:  printf("LOW\n");  break;
        case LAMP_HIGH: printf("HIGH\n"); break;
        default:        printf("OFF\n");  break;
    }
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    LampState state = LAMP_OFF;
    for (int i = 0; i < n; ++i) {
        char ev = '\0';
        if (scanf(" %c", &ev) != 1) {
            break;
        }
        state = lamp_step(state, ev);
        print_state(state);
    }
    return 0;
}
```
</details>
---

#### L03-P2 · 投币自动售货机状态机 `★★ 综合应用`

**题目描述**  
某自动售货机的饮料统一定价 **3 元**，只接收 `1` 元和 `2` 元硬币，并设有退币键（用 `0` 表示）。请用 `typedef enum { M0, M1, M2 } BalanceState;` 表示当前已投余额（0/1/2 元），根据每次输入事件 `ev` 执行转移并输出动作：

- 投入 `1` 或 `2` 后，若新余额 `< 3`，转移到对应余额状态，输出 `WAIT <新余额>`；
- 若新余额 `== 3`，出货并归零到 `M0`，输出 `DISPENSE 0`；
- 若新余额 `== 4`（即在 `M2` 投入 `2`），出货并找零 1 元、归零到 `M0`，输出 `DISPENSE 1`；
- 收到 `0`（退币），退还当前余额并归零到 `M0`，输出 `REFUND <原余额>`。

**输入格式**：第一行整数 `n`，第二行 `n` 个事件整数（取值 `0`、`1` 或 `2`）。  
**输出格式**：共 `n` 行，每行对应一次事件后的售货机动作。

**样例**

样例输入：
```text
6
1 2 2 2 1 0
```
样例输出：
```text
WAIT 1
DISPENSE 0
WAIT 2
DISPENSE 1
WAIT 1
REFUND 1
```

<details>
<summary>思考提示（Hint）</summary>

先在草稿纸上画一张 **3 行（M0/M1/M2）× 3 列（事件 0/1/2）** 的完整状态转移表，确保 9 个格子的下一状态和输出动作全部明确，再对照表格写 `switch (state)`。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L03-P2.c</code>）</summary>

源文件：[`solutions/L03-P2.c`](solutions/L03-P2.c)

```c
/* L03-P2: 投币自动售货机状态机 */
#include <stdio.h>

typedef enum {
    M0 = 0,
    M1 = 1,
    M2 = 2
} BalanceState;

BalanceState vending_step(BalanceState cur, int ev) {
    if (ev == 0) {
        printf("REFUND %d\n", (int)cur);
        return M0;
    }

    switch (cur) {
        case M0:
            if (ev == 1) {
                printf("WAIT 1\n");
                return M1;
            }
            if (ev == 2) {
                printf("WAIT 2\n");
                return M2;
            }
            return M0;
        case M1:
            if (ev == 1) {
                printf("WAIT 2\n");
                return M2;
            }
            if (ev == 2) {
                printf("DISPENSE 0\n");
                return M0;
            }
            return M1;
        case M2:
            if (ev == 1) {
                printf("DISPENSE 0\n");
                return M0;
            }
            if (ev == 2) {
                printf("DISPENSE 1\n");
                return M0;
            }
            return M2;
        default:
            return M0;
    }
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    BalanceState state = M0;
    for (int i = 0; i < n; ++i) {
        int ev = 0;
        if (scanf("%d", &ev) != 1) {
            break;
        }
        state = vending_step(state, ev);
    }
    return 0;
}
```
</details>
---

#### L03-P3 · 3 状态自动机判断超长二进制数能否被 3 整除 `★★★ 思维挑战`

**题目描述**  
输入一个仅由字符 `'0'` 和 `'1'` 组成的非空二进制数，长度可达 **1000 位**（远超 `int` 甚至 `long long` 的存储上限，因此**不可能**先转成整数再 `% 3`）。  
请定义一个 3 状态枚举 `typedef enum { REM0, REM1, REM2 } RemState;` 表示「目前已读前缀除以 3 的余数」，从 `REM0` 出发，用 `switch` 逐位读入字符并更新状态。读完后判断整个二进制数能否被 3 整除，输出 `YES` 或 `NO`。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `110` | `YES` | 十进制 6，能被 3 整除 |
| `1001` | `YES` | 十进制 9，能被 3 整除 |
| `1010` | `NO` | 十进制 10，余 1 |
| `0` | `YES` | 十进制 0，能被 3 整除 |
| `111111111111111111111111111111111111` | `YES` | 36 个 1，远超 32 位整数，依然准确 |

<details>
<summary>思考提示（Hint）</summary>

思考：在二进制数 $x$ 的右侧追加一个新比特 $b \in \{0, 1\}$，新数是多少？是 $2x + b$！  
根据同余性质，$(2x + b) \bmod 3$ 只取决于 $x \bmod 3$（即当前状态 `REM0/1/2`）和新读到的字符 $b$：
- 在 `REM0`：读 `'0'` → `REM0`，读 `'1'` → `REM1`
- 在 `REM1`：读 `'0'` → `REM2`，读 `'1'` → `REM0`
- 在 `REM2`：读 `'0'` → `REM1`，读 `'1'` → `REM2`

读取字符时可用 `int ch; while ((ch = getchar()) != EOF)`，并只处理 `ch == '0' || ch == '1'`（自动忽略末尾换行符）。这就是编译原理与自动机理论中最经典的确定性有限自动机（DFA）！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L03-P3.c</code>）</summary>

源文件：[`solutions/L03-P3.c`](solutions/L03-P3.c)

```c
/* L03-P3: 3 状态自动机判断超长二进制数能否被 3 整除 */
#include <stdio.h>

typedef enum {
    REM0,
    REM1,
    REM2
} RemState;

RemState rem_step(RemState cur, char bit) {
    switch (cur) {
        case REM0: return (bit == '0') ? REM0 : REM1;
        case REM1: return (bit == '0') ? REM2 : REM0;
        case REM2: return (bit == '0') ? REM1 : REM2;
        default:   return REM0;
    }
}

int main(void) {
    RemState state = REM0;
    int ch = 0;
    int seen_bit = 0;

    while ((ch = getchar()) != EOF) {
        if (ch == '0' || ch == '1') {
            state = rem_step(state, (char)ch);
            seen_bit = 1;
        }
    }

    if (!seen_bit) {
        return 1;
    }
    printf("%s\n", (state == REM0) ? "YES" : "NO");
    return 0;
}
```
</details>
---

## L04 · 滤波 · Filter

> **知识点边界**：`L01`–`L03` + 一维数组、`for` / `while` 循环、`const int arr[]`、数组移位方向、滑动窗口与预热期（warm-up）。

### 一、概念单项选择题

**L04-Q1.** 已知数组 `int a[4] = {10, 20, 30, 40};`，希望把旧元素整体向右移动一格并将新读数 `99` 放到 `a[0]`（期望结果为 `{99, 10, 20, 30}`）。某同学误写了如下代码：

```c
for (int i = 1; i < 4; ++i) {
    a[i] = a[i - 1];
}
a[0] = 99;
```

执行后，数组 `a` 的内容实际变成了：

- A. `{99, 10, 20, 30}`
- B. `{99, 10, 10, 10}`
- C. `{99, 20, 30, 40}`
- D. `{99, 99, 99, 99}`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
从低下标向高下标拷贝时，`a[1]` 先被 `a[0]`（10）覆盖，紧接着 `a[2] = a[1]` 又把刚刚被覆盖的 `10` 传下去，导致原始的 `20, 30` 全部丢失。向右移位必须**从高下标向低下标**反向遍历：`for (int i = 3; i > 0; --i) a[i] = a[i - 1];`。
</details>

---

**L04-Q2.** 声明 `int data[5] = {2, 4, 6, 8, 10};`，以下哪个循环会触发数组越界访问？

- A. `for (int i = 0; i < 5; ++i) sum += data[i];`
- B. `for (int i = 4; i >= 0; --i) sum += data[i];`
- C. `for (int i = 0; i <= 5; ++i) sum += data[i];`
- D. `for (int i = 1; i < 5; ++i) sum += data[i];`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
长度为 `5` 的数组合法下标范围是 `0` 到 `4`。`i <= 5` 会在最后一次迭代访问 `data[5]`，属于典型的差一（off-by-one）越界错误。
</details>

---

**L04-Q3.** 一个容量为 `4` 的移动平均滤波器初始数组为 `{0, 0, 0, 0}`。前两个时刻分别输入真实温度 `20` 和 `30`（此时有效样本数 `count = 2`）。若程序直接计算 `(w[0] + w[1] + w[2] + w[3]) / 4` 得到 `12`，而不是正确的 `25`，问题出在：

- A. 整数除法没有四舍五入
- B. 预热期尚未达到满窗口，却把未使用的占位 `0` 计入了分母，应当除以有效样本数 `count`
- C. 数组中不能存放 `0`
- D. 应该把数组初始化为 `-1`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
预热阶段（`count < capacity`）只有前 `count` 个槽位存放着真实观测值，求和与除数都必须严格限定在 `count` 范围内。
</details>

---

**L04-Q4.** 预测下面代码的输出结果：

```c
int a[5] = {5, 1, 5, 2, 5};
int best = a[0], idx = 0;
for (int i = 1; i < 5; ++i) {
    if (a[i] >= best) {
        best = a[i];
        idx = i;
    }
}
printf("%d %d\n", best, idx);
```

- A. `5 0`
- B. `5 2`
- C. `5 4`
- D. `2 3`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
条件是 `>=`，遇到与当前最大值相等的元素时仍会更新 `idx`，因此最终保留的是**最后一个**最大值的下标 `4`；若题目要求保留**第一个**最大值的下标，条件必须写为严格大于 `>`。
</details>

---

### 二、课外编程练习

#### L04-P1 · 评委打分：去掉一个最高分和一个最低分 `★ 基础巩固`

**题目描述**  
比赛中有 `n` 位评委（`3 <= n <= 50`），输入 `n` 个整数分数。请实现函数：

```c
int trimmed_mean(const int scores[], int n);
```

去掉**一个**最高分和**一个**最低分后，返回剩余 `n - 2` 个分数的整数平均值（向零截断）。

**注意边界**：如果有多个并列最高分（例如 `10, 10, 8, 6`），只能去掉**一个** `10`，不能把所有等于 `10` 的分数都删掉。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `4` / `10 10 8 6` | `9` | `(34 - 10 - 6) / 2 = 9` |
| `5` / `5 5 5 5 5` | `5` | 全相同边界 |
| `3` / `100 0 50` | `50` | 最小人数 `n = 3` |

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L04-P1.c</code>）</summary>

源文件：[`solutions/L04-P1.c`](solutions/L04-P1.c)

```c
/* L04-P1: 评委打分：去掉一个最高分和一个最低分 */
#include <stdio.h>

int trimmed_mean(const int scores[], int n) {
    int sum = scores[0];
    int min_val = scores[0];
    int max_val = scores[0];

    for (int i = 1; i < n; ++i) {
        sum += scores[i];
        if (scores[i] < min_val) {
            min_val = scores[i];
        }
        if (scores[i] > max_val) {
            max_val = scores[i];
        }
    }
    return (sum - min_val - max_val) / (n - 2);
}

int main(void) {
    int n = 0;
    int scores[50];
    if (scanf("%d", &n) != 1 || n < 3 || n > 50) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &scores[i]) != 1) {
            return 1;
        }
    }
    printf("%d\n", trimmed_mean(scores, n));
    return 0;
}
```
</details>
---

#### L04-P2 · 3 点滑动中值滤波 `★★ 综合应用`

**题目描述**  
均值滤波虽然简单，但遇到偶发尖峰干扰（如 `20, 21, 999, 22, 20`）时会被严重拉偏。工程上常采用**中值滤波（median filter）**来剔除孤立毛刺。  
读入长度 `n`（`3 <= n <= 100`）的整数序列，对每个中心位置 `i`（`1 <= i <= n - 2`），计算 `a[i-1], a[i], a[i+1]` 三个数的**中位数**并按空格分隔输出。

**样例**

样例输入：
```text
5
20 21 999 22 20
```
样例输出：
```text
21 22 22
```

<details>
<summary>思考提示（Hint）</summary>

先写一个干净的小函数 `int median3(int x, int y, int z)`。除了比较交换排序外，还有一种极简思路：三个数的中位数 = `x + y + z - min3(x, y, z) - max3(x, y, z)`！试着验证当有两个数相等（如 `20, 22, 22`）时这个公式是否同样准确。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L04-P2.c</code>）</summary>

源文件：[`solutions/L04-P2.c`](solutions/L04-P2.c)

```c
/* L04-P2: 3 点滑动中值滤波 */
#include <stdio.h>

int median3(int x, int y, int z) {
    int min_v = x;
    int max_v = x;
    if (y < min_v) min_v = y;
    if (z < min_v) min_v = z;
    if (y > max_v) max_v = y;
    if (z > max_v) max_v = z;
    return x + y + z - min_v - max_v;
}

int main(void) {
    int n = 0;
    int a[100];
    if (scanf("%d", &n) != 1 || n < 3 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    for (int i = 1; i <= n - 2; ++i) {
        if (i > 1) {
            printf(" ");
        }
        printf("%d", median3(a[i - 1], a[i], a[i + 1]));
    }
    printf("\n");
    return 0;
}
```
</details>
---

#### L04-P3 · $O(1)$ 额外空间的数组原地循环右移 `★★★ 思维挑战`

**题目描述**  
读入数组长度 `n`（`1 <= n <= 100`）、右移步数 `k`（`0 <= k <= 100000`）以及 `n` 个整数，要求**不开辟第二个数组**，原地将数组循环右移 `k` 位并输出结果。  
例如 `{1, 2, 3, 4, 5}` 右移 2 位后变成 `{4, 5, 1, 2, 3}`。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `5 2` / `1 2 3 4 5` | `4 5 1 2 3` | 常规右移 |
| `5 7` / `1 2 3 4 5` | `4 5 1 2 3` | `k > n` 需先取模化简 |
| `5 0` / `1 2 3 4 5` | `1 2 3 4 5` | `k = 0` 边界 |
| `1 99` / `42` | `42` | 单元素数组 |

<details>
<summary>思考提示（Hint）</summary>

1. 第一步先做 `k %= n;`（如果 `k == 0` 直接结束）。
2. 如果每次只右移 1 位重复 `k` 次，时间复杂度是 $O(n \cdot k)$。有没有 $O(n)$ 的原地方法？  
   试试经典的**「三次反转法」**：编写 `void reverse(int a[], int l, int r)` 原地翻转区间 `[l, r]`，然后依次执行：
   - 反转整个数组 `[0, n - 1]` → `{5, 4, 3, 2, 1}`
   - 反转前 `k` 个 `[0, k - 1]` → `{4, 5, 3, 2, 1}`
   - 反转剩余部分 `[k, n - 1]` → `{4, 5, 1, 2, 3}`  
   用纸笔体会为什么「整体倒置再局部倒置」恰好等价于循环移位！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L04-P3.c</code>）</summary>

源文件：[`solutions/L04-P3.c`](solutions/L04-P3.c)

```c
/* L04-P3: O(1) 额外空间的数组原地循环右移 (三次反转法) */
#include <stdio.h>

void reverse_range(int a[], int l, int r) {
    while (l < r) {
        int tmp = a[l];
        a[l] = a[r];
        a[r] = tmp;
        ++l;
        --r;
    }
}

void rotate_right(int a[], int n, int k) {
    if (n <= 1) {
        return;
    }
    k %= n;
    if (k == 0) {
        return;
    }
    reverse_range(a, 0, n - 1);
    reverse_range(a, 0, k - 1);
    reverse_range(a, k, n - 1);
}

int main(void) {
    int n = 0, k = 0;
    int a[100];
    if (scanf("%d %d", &n, &k) != 2 || n < 1 || n > 100 || k < 0) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    rotate_right(a, n, k);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", a[i]);
    }
    printf("\n");
    return 0;
}
```
</details>
---

## L05 · 地图 · Map

> **知识点边界**：`L01`–`L04` + 二维数组 `grid[row][col]`、字符数组 vs 以 `'\0'` 结尾的 C 字符串、`fgets` 行读取与 `\n`/`\r` 清理、嵌套循环与索引前越界检查。

### 一、概念单项选择题

**L05-Q1.** 若要用字符数组保存 4 个字母的字符串 `"GRID"`，并且能安全传给 `printf("%s", s)`，该数组声明的最小长度是：

- A. `3`
- B. `4`
- C. `5`
- D. `8`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
C 语言字符串以空字符 `'\0'` 作为结束标志，`"GRID"` 实际占用 `'G','R','I','D','\0'` 共 5 个字节。若只开 `char s[4]`，丢失结束符会导致 `printf("%s", s)` 越界读取内存。
</details>

---

**L05-Q2.** 阅读下面代码，输出结果是：

```c
char cells[2][4] = {"ABC", "DEF"};
printf("%c\n", cells[1][2]);
```

- A. `'B'`
- B. `'D'`
- C. `'F'`
- D. 越界未定义

<details>
<summary>查看答案与解析</summary>

**答案：C**  
二维数组按「行优先」组织：`cells[1]` 是第 1 行 `"DEF"`，其中下标 `2` 的字符是 `'F'`。注意每个字符串末尾还有 `'\0'`，因此列宽是 `4` 而不是 `3`。
</details>

---

**L05-Q3.** 在测试一个二维网格查询函数 `get_cell(grid, x, y)` 时，为什么使用 `3 × 3` 的对称图案（如全是对角对称的格子）可能掩盖「行列下标写反」的错误？

- A. 因为 `3 × 3` 数组在 C 语言中会被自动转置
- B. 因为对称矩阵中 `grid[y][x]` 与 `grid[x][y]` 的字符可能恰好相同，且宽高相等不会触发越界；应改用非方形（如 `2 × 4`）或不对称测试图
- C. 因为 `3 × 3` 太小，编译器不会分配内存
- D. 因为只有奇数维数组才会掩盖下标错误

<details>
<summary>查看答案与解析</summary>

**答案：B**  
设计测试用例的重要技巧是**打破对称性**：构造宽高不等（例如 2 行 4 列）且各格字符各异的小网格，一旦 `x` 和 `y` 写反就会立刻露出马脚。
</details>

---

**L05-Q4.** 在 Linux/macOS 环境下，用 `char line[16]; fgets(line, sizeof(line), stdin);` 读取输入行 `AB`（后按回车）。读入后 `line` 数组前 4 个元素依次是：

- A. `'A', 'B', '\0', ?`
- B. `'A', 'B', '\n', '\0'`
- C. `'A', 'B', ' ', '\0'`
- D. `'\n', 'A', 'B', '\0'`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`fgets` 会把行尾的换行符 `'\n'` 一并读入缓冲区，然后追加 `'\0'`。如果不剥离行尾的 `'\n'`（以及 Windows 文本中可能存在的 `'\r'`），计算出的行宽会多出 1～2 个字符。
</details>

---

### 二、课外编程练习

#### L05-P1 · 影院选座：统计可连坐的排数 `★ 基础巩固`

**题目描述**  
输入影院座位的行数 `R`、列数 `C`（`1 <= R, C <= 20`）和结伴观影人数 `k`（`1 <= k <= C`），接下来 `R` 行每行是一个长度为 `C` 的字符串，`'.'` 表示空座，`'#'` 表示已售。  
请统计共有**多少排**能满足 `k` 位同学坐在**同一排且左右紧挨着**（连续至少 `k` 个 `'.'`）。

**样例**

样例输入：
```text
3 5 2
##..#
.#.#.
.....
```
样例输出：
```text
2
```
（第 1 排有 2 个连续空座，第 2 排最长连续空座仅 1 个，第 3 排有 5 个连续空座，共 2 排满足。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L05-P1.c</code>）</summary>

源文件：[`solutions/L05-P1.c`](solutions/L05-P1.c)

```c
/* L05-P1: 影院选座：统计存在至少 k 个连续空座的排数 */
#include <stdio.h>

int main(void) {
    int R = 0, C = 0, k = 0;
    char seats[20][24];

    if (scanf("%d %d %d", &R, &C, &k) != 3) {
        return 1;
    }
    if (R < 1 || R > 20 || C < 1 || C > 20 || k < 1 || k > C) {
        return 1;
    }

    for (int r = 0; r < R; ++r) {
        if (scanf("%23s", seats[r]) != 1) {
            return 1;
        }
    }

    int good_rows = 0;
    for (int r = 0; r < R; ++r) {
        int streak = 0;
        int ok = 0;
        for (int c = 0; c < C; ++c) {
            if (seats[r][c] == '.') {
                ++streak;
                if (streak >= k) {
                    ok = 1;
                }
            } else {
                streak = 0;
            }
        }
        if (ok) {
            ++good_rows;
        }
    }

    printf("%d\n", good_rows);
    return 0;
}
```
</details>
---

#### L05-P2 · 扫雷数字棋盘生成器 `★★ 综合应用`

**题目描述**  
输入 `R` 行 `C` 列（`1 <= R, C <= 20`）的雷区地图，`'*'` 表示地雷，`'.'` 表示安全格。请输出完整的提示棋盘：地雷格保持 `'*'`，每个安全格替换为它周围 **8 个方向**（上下左右及 4 个对角线）内地雷的总数（字符 `'0'` 到 `'8'`）。

**样例**

样例输入：
```text
3 4
*...
..*.
....
```
样例输出：
```text
*211
12*1
0111
```

<details>
<summary>思考提示（Hint）</summary>

不要手写 8 段几乎一模一样的 `if`！利用两个长度为 8 的偏移数组：
```c
const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};
```
在循环中算出 `nr = r + dr[d]`、`nc = c + dc[d]`，**先检查** `nr >= 0 && nr < R && nc >= 0 && nc < C`，再读取 `grid[nr][nc]`。这样代码既短又不会越界！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L05-P2.c</code>）</summary>

源文件：[`solutions/L05-P2.c`](solutions/L05-P2.c)

```c
/* L05-P2: 扫雷数字棋盘生成器 (8 方向偏移数组 + 索引前边界检查) */
#include <stdio.h>

int main(void) {
    int R = 0, C = 0;
    char grid[20][24];
    const int dr[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
    const int dc[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

    if (scanf("%d %d", &R, &C) != 2 || R < 1 || R > 20 || C < 1 || C > 20) {
        return 1;
    }
    for (int r = 0; r < R; ++r) {
        if (scanf("%23s", grid[r]) != 1) {
            return 1;
        }
    }

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '*') {
                putchar('*');
            } else {
                int mines = 0;
                for (int d = 0; d < 8; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
                        if (grid[nr][nc] == '*') {
                            ++mines;
                        }
                    }
                }
                putchar('0' + mines);
            }
        }
        putchar('\n');
    }
    return 0;
}
```
</details>
---

#### L05-P3 · 顺时针螺旋矩阵 `★★★ 思维挑战`

**题目描述**  
读入正整数 `n`（`1 <= n <= 10`），将整数 `1` 到 `n * n` 按**顺时针由外向内螺旋**的顺序填入 `n × n` 的二维数组中，并按行打印（每个数字占 3 格宽度 `%3d` 或以空格分隔）。

**样例**

样例输入：
```text
3
```
样例输出：
```text
  1  2  3
  8  9  4
  7  6  5
```
再试一组 `n = 4`：
```text
  1  2  3  4
 12 13 14  5
 11 16 15  6
 10  9  8  7
```

<details>
<summary>思考提示（Hint）</summary>

推荐两种优雅的建模思路，任选其一实现：
- **思路 A（四边界收缩）**：维护 `top = 0, bottom = n - 1, left = 0, right = n - 1`，每填完一条边就把对应边界向内收缩 1 格，直到填满 `n * n` 个数。
- **思路 B（方向向量 + 撞墙右转）**：把数组全部清零；从 `(0, 0)` 出发，方向数组按「右、下、左、上」排列。每填一个数后试探下一格 `(nr, nc)`：如果越界或者 `mat[nr][nc] != 0`（已经填过），就执行 `dir = (dir + 1) % 4` 顺时针右转！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L05-P3.c</code>）</summary>

源文件：[`solutions/L05-P3.c`](solutions/L05-P3.c)

```c
/* L05-P3: 顺时针螺旋矩阵 (方向向量 + 碰撞右转) */
#include <stdio.h>

int main(void) {
    int n = 0;
    int mat[10][10] = {{0}};
    const int dr[4] = {0, 1, 0, -1}; /* 右、下、左、上 */
    const int dc[4] = {1, 0, -1, 0};

    if (scanf("%d", &n) != 1 || n < 1 || n > 10) {
        return 1;
    }

    int r = 0, c = 0, dir = 0;
    for (int val = 1; val <= n * n; ++val) {
        mat[r][c] = val;
        int nr = r + dr[dir];
        int nc = c + dc[dir];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || mat[nr][nc] != 0) {
            dir = (dir + 1) % 4;
            nr = r + dr[dir];
            nc = c + dc[dir];
        }
        r = nr;
        c = nc;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            printf("%3d", mat[i][j]);
        }
        printf("\n");
    }
    return 0;
}
```
</details>
---

## L06 · 闭环反馈 · Close the Loop

> **知识点边界**：`L01`–`L05` + `struct` 与 `typedef struct`、指针基础（`&`、`*`、`->`）、按值传递 vs 按指针传递、`const T *` 只读指针、闭环（意图与反馈确认）建模。

### 一、概念单项选择题

**L06-Q1.** 阅读下面代码，输出结果是：

```c
typedef struct {
    int x;
    int y;
} Point;

void shift_val(Point p) { p.x += 10; }
void shift_ptr(Point *p) { p->x += 10; }

int main(void) {
    Point a = {1, 2};
    shift_val(a);
    shift_ptr(&a);
    printf("%d %d\n", a.x, a.y);
    return 0;
}
```

- A. `1 2`
- B. `11 2`
- C. `21 2`
- D. `11 12`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`shift_val(a)` 按值传递，只修改了参数副本 `p.x`，调用方 `a.x` 仍是 `1`；`shift_ptr(&a)` 传入 `a` 的地址，通过指针直接修改了 `a.x`，最终变为 `11`。
</details>

---

**L06-Q2.** 已知 `Point a = {3, 4}; Point *ptr = &a;`，以下哪个表达式与 `ptr->x` 等价且语法正确？

- A. `*ptr.x`
- B. `(*ptr).x`
- C. `&ptr.x`
- D. `ptr.x`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
成员运算符 `.` 的优先级高于解引用 `*`，所以 `*ptr.x` 会被解析为 `*(ptr.x)` 而编译失败；必须加括号写成 `(*ptr).x`，而 `ptr->x` 正是它的简写。
</details>

---

**L06-Q3.** 函数声明为 `int is_overdrawn(const Account *acc);`，参数中的 `const` 表达的契约是：

- A. 调用者必须把全局变量传给该函数
- B. 该函数承诺只读取 `acc` 指向的账户信息，不会通过 `acc` 修改账户内容；若误写修改语句编译器会报错
- C. 账户余额从此永远不能被任何函数修改
- D. 函数返回的是常量指针

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`const T *p` 是 C 接口设计中最重要的自我保护手段之一：一眼区分「只读输入对象（如 `const Sense *`）」与「可写状态对象（如 `State *`）」。
</details>

---

**L06-Q4.** 下列哪项对比最准确地概括了「开环（open-loop）」与「闭环（closed-loop）」控制的区别？

- A. 开环用 `for` 循环，闭环用 `while` 循环
- B. 开环发出指令后不检查执行结果就继续下一步；闭环根据传感器的实际反馈确认上一步结果，再决定下一步动作
- C. 开环不能使用结构体，闭环必须使用结构体
- D. 开环一定比闭环慢

<details>
<summary>查看答案与解析</summary>

**答案：B**  
「指令只是意图，反馈才是事实。」闭环通过对比预期与观测结果，能在外部扰动或失败发生时及时调整，而不是盲目推进。
</details>

---

### 二、课外编程练习

#### L06-P1 · 通过指针实现「多返回值」函数 `★ 基础巩固`

**题目描述**  
C 函数只能 `return` 一个值，但借助指针参数可以一次传回多个结果。请实现以下两个函数并在 `main` 中测试：
1. `void swap_int(int *a, int *b)`：交换两个整数变量的值；
2. `void min_max(const int arr[], int n, int *out_min, int *out_max)`：在 `n >= 1` 时，将数组最小值写入 `*out_min`，最大值写入 `*out_max`。

**输入格式**：第一行 `n`（`1 <= n <= 100`），第二行 `n` 个整数。  
**输出格式**：先输出 `min=<最小值> max=<最大值>`，再调用 `swap_int` 交换这两个变量后输出 `after_swap: <前值> <后值>`。

**样例**

样例输入：
```text
5
-3 7 0 12 -8
```
样例输出：
```text
min=-8 max=12
after_swap: 12 -8
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L06-P1.c</code>）</summary>

源文件：[`solutions/L06-P1.c`](solutions/L06-P1.c)

```c
/* L06-P1: 通过指针实现「多返回值」函数与交换 */
#include <stdio.h>

void swap_int(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void min_max(const int arr[], int n, int *out_min, int *out_max) {
    int mn = arr[0];
    int mx = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] < mn) mn = arr[i];
        if (arr[i] > mx) mx = arr[i];
    }
    *out_min = mn;
    *out_max = mx;
}

int main(void) {
    int n = 0;
    int arr[100];
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &arr[i]) != 1) {
            return 1;
        }
    }

    int mn = 0, mx = 0;
    min_max(arr, n, &mn, &mx);
    printf("min=%d max=%d\n", mn, mx);

    swap_int(&mn, &mx);
    printf("after_swap: %d %d\n", mn, mx);
    return 0;
}
```
</details>
---

#### L06-P2 · 带日限额与冻结保护的银行账户 `★★ 综合应用`

**题目描述**  
定义账户结构体：

```c
typedef struct {
    int balance;
    int daily_spent;
    int daily_limit;
    int frozen; /* 0 = 正常, 1 = 冻结 */
} Account;
```

实现两个操作函数（成功返回 `1`，失败返回 `0` 且**不得修改任何字段**）：
- `int deposit(Account *acc, int amount)`：账户未冻结且 `amount > 0` 时增加余额；
- `int withdraw(Account *acc, int amount)`：账户未冻结、`amount > 0`、`amount <= acc->balance` 且 `acc->daily_spent + amount <= acc->daily_limit` 时，同时扣减 `balance` 并累加 `daily_spent`。

在 `main` 中读入初始 `balance daily_limit` 和操作数 `n`，随后处理 `n` 条指令：`D <金额>`（存款）、`W <金额>`（取款）、`F`（冻结账户）。对 `D`/`W` 输出 `OK <当前余额>` 或 `FAIL <当前余额>`；对 `F` 输出 `FROZEN <当前余额>`。

**样例**

样例输入：
```text
500 300 5
W 200
W 150
D 100
F
W 50
```
样例输出：
```text
OK 300
FAIL 300
OK 400
FROZEN 400
FAIL 400
```
（第 2 笔取款 150 虽未超余额 300，但当日累计支出 `200 + 150 = 350` 超过限额 300，故失败且余额保持 300。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L06-P2.c</code>）</summary>

源文件：[`solutions/L06-P2.c`](solutions/L06-P2.c)

```c
/* L06-P2: 带日限额与冻结保护的银行账户结构体 */
#include <stdio.h>

typedef struct {
    int balance;
    int daily_spent;
    int daily_limit;
    int frozen; /* 0 = 正常, 1 = 冻结 */
} Account;

int deposit(Account *acc, int amount) {
    if (acc->frozen || amount <= 0) {
        return 0;
    }
    acc->balance += amount;
    return 1;
}

int withdraw(Account *acc, int amount) {
    if (acc->frozen || amount <= 0) {
        return 0;
    }
    if (amount > acc->balance) {
        return 0;
    }
    if (acc->daily_spent + amount > acc->daily_limit) {
        return 0;
    }
    acc->balance -= amount;
    acc->daily_spent += amount;
    return 1;
}

int main(void) {
    Account acc = {0, 0, 0, 0};
    int n = 0;

    if (scanf("%d %d %d", &acc.balance, &acc.daily_limit, &n) != 3) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'D') {
            int amt = 0;
            if (scanf("%d", &amt) != 1) break;
            printf("%s %d\n", deposit(&acc, amt) ? "OK" : "FAIL", acc.balance);
        } else if (cmd == 'W') {
            int amt = 0;
            if (scanf("%d", &amt) != 1) break;
            printf("%s %d\n", withdraw(&acc, amt) ? "OK" : "FAIL", acc.balance);
        } else if (cmd == 'F') {
            acc.frozen = 1;
            printf("FROZEN %d\n", acc.balance);
        }
    }
    return 0;
}
```
</details>
---

#### L06-P3 · 带「待确认回执」的闭环门禁发卡器 `★★★ 思维挑战`

**题目描述**  
一台自动发卡机发送「出卡指令」后，卡片可能正常弹出，也可能卡纸。为了避免重复扣费或漏记编号，控制器用结构体维护闭环状态：

```c
typedef struct {
    int next_id;       /* 下一个待发卡片编号，初始由输入给定 */
    int issued_count;  /* 已确认成功发出的卡片总数 */
    int pending;       /* 0 = 空闲, 1 = 已发指令、等待传感器确认 */
    int pending_id;    /* 正在等待确认的卡片编号 */
} Dispenser;
```

实现函数处理每条事件字符，并输出对应日志：
- `'R'`（Request 请求发卡）：
  - 若 `pending == 0`：置 `pending = 1`，`pending_id = next_id`，输出 `SEND <pending_id>`；
  - 若 `pending == 1`：拒绝重复发卡，输出 `BUSY`；
- `'K'`（OK 传感器回报卡片已弹出）：
  - 若 `pending == 1`：确认成功，`issued_count++`，`next_id++`，`pending = 0`，输出 `CONFIRMED <pending_id>`；
  - 若 `pending == 0`：视为传感器误触发噪声，忽略且不改计数，输出 `IGNORE`；
- `'J'`（JAM 卡纸故障）：
  - 若 `pending == 1`：清除 `pending = 0`，**不递增 `next_id` 和 `issued_count`**（下次请求重发同一编号），输出 `RETRY <pending_id>`；
  - 若 `pending == 0`：输出 `IGNORE`。

读入起始编号 `start_id`、事件数 `n` 和 `n` 个事件字符，输出每步日志，最后一行输出 `TOTAL <issued_count>`。

**样例**

样例输入：
```text
101 7
R K K R J R K
```
样例输出：
```text
SEND 101
CONFIRMED 101
IGNORE
SEND 102
RETRY 102
SEND 102
CONFIRMED 102
TOTAL 2
```

<details>
<summary>思考提示（Hint）</summary>

观察样例中的第 3 个事件 `K`（多余确认）和第 5 个事件 `J`（卡纸重试）：正是因为引入了 `pending` 标志，才避免了「无指令却凭空多计一张卡」和「卡纸后跳号」两类经典开环 Bug。这与课堂 L06 的 `awaiting_feedback` 机制完全同源！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L06-P3.c</code>）</summary>

源文件：[`solutions/L06-P3.c`](solutions/L06-P3.c)

```c
/* L06-P3: 带「待确认回执」的闭环门禁发卡器 */
#include <stdio.h>

typedef struct {
    int next_id;
    int issued_count;
    int pending;
    int pending_id;
} Dispenser;

void dispenser_step(Dispenser *d, char ev) {
    if (ev == 'R') {
        if (!d->pending) {
            d->pending = 1;
            d->pending_id = d->next_id;
            printf("SEND %d\n", d->pending_id);
        } else {
            printf("BUSY\n");
        }
    } else if (ev == 'K') {
        if (d->pending) {
            d->issued_count += 1;
            d->next_id += 1;
            d->pending = 0;
            printf("CONFIRMED %d\n", d->pending_id);
        } else {
            printf("IGNORE\n");
        }
    } else if (ev == 'J') {
        if (d->pending) {
            d->pending = 0;
            printf("RETRY %d\n", d->pending_id);
        } else {
            printf("IGNORE\n");
        }
    }
}

int main(void) {
    int start_id = 0, n = 0;
    if (scanf("%d %d", &start_id, &n) != 2) {
        return 1;
    }

    Dispenser d = {start_id, 0, 0, 0};
    for (int i = 0; i < n; ++i) {
        char ev = '\0';
        if (scanf(" %c", &ev) != 1) {
            break;
        }
        dispenser_step(&d, ev);
    }
    printf("TOTAL %d\n", d.issued_count);
    return 0;
}
```
</details>
---

## L07 · 路线 · Route

> **知识点边界**：`L01`–`L06` + 方向编码与模 4 循环运算、坐标差分 `(dx, dy)`、指令序列翻译、输出缓冲区容量检查（`cap`）。

### 一、概念单项选择题

**L07-Q1.** 约定方向编号 `0=N, 1=E, 2=S, 3=W`，顺时针右转 90° 可写为 `(dir + 1) % 4`。在 C99 中，若要实现**逆时针左转 90°**，为什么应写 `(dir + 3) % 4` 而不是 `(dir - 1) % 4`？

- A. `(dir - 1) % 4` 会编译报错
- B. 当 `dir == 0` 时，C99 中 `(-1) % 4` 的结果是 `-1` 而不是 `3`，会导致非法方向下标
- C. `%` 运算符不能和减法一起使用
- D. 两者结果完全相同，只是习惯不同

<details>
<summary>查看答案与解析</summary>

**答案：B**  
C99 规定整数除法向零截断，因此被除数为负时 `%` 的结果也为负（`(-1) % 4 == -1`），这与 Python 的取模不同！加一个周期 `4` 再减 `1`（即 `(dir + 3) % 4`）可保证结果恒落在 `0..3`。
</details>

---

**L07-Q2.** 在屏幕坐标系下（`N: y-1`, `S: y+1`, `E: x+1`, `W: x-1`），小车初始位于 `(2, 3)` 朝向 `N`，依次执行指令 `R F F L F` 后，它的最终位置和朝向是：

- A. `(4, 2)` 朝向 `N`
- B. `(4, 4)` 朝向 `N`
- C. `(0, 2)` 朝向 `N`
- D. `(4, 2)` 朝向 `E`

<details>
<summary>查看答案与解析</summary>

**答案：A**  
逐步追踪：`R` 原地转向 `E` `(2,3)` → `F` `(3,3)` → `F` `(4,3)` → `L` 原地转向 `N` `(4,3)` → `F` 沿 `N`（`y-1`）到达 `(4,2)`，朝向 `N`。
</details>

---

**L07-Q3.** 在 `0=N, 1=E, 2=S, 3=W` 编码下，已知当前朝向 `cur` 和目标朝向 `target`，令 `diff = (target - cur + 4) % 4`。当 `diff == 3` 时，最少次数的转向方案是：

- A. 不转向
- B. 右转 1 次（`R`）
- C. 左转 1 次（`L`）
- D. 掉头 2 次（`R R`）

<details>
<summary>查看答案与解析</summary>

**答案：C**  
顺时针转 3 次（270°）与逆时针左转 1 次（90°）到达完全相同的朝向，因此 `diff == 3` 对应单条指令 `'L'`。
</details>

---

**L07-Q4.** 函数 `int path_to_cmds(..., char out[], int cap)` 将生成的指令依次写入调用者提供的数组 `out`。当生成过程中发现需要写入的指令条数即将超过 `cap` 时，正确的处理方式是：

- A. 继续写入，相信调用者实际开了更大的数组
- B. 每次写入前检查 `len >= cap`，若已满则停止写入并返回错误码（如 `-1`）
- C. 把多余指令覆盖写到 `out[0]`
- D. 在函数内部调用 `exit(0)` 直接正常退出整个程序

<details>
<summary>查看答案与解析</summary>

**答案：B**  
写前检查容量并在超限时返回显式错误码，是 C 语言中防范缓冲区溢出并保持函数可测试性的基本规范。
</details>

---

### 二、课外编程练习

#### L07-P1 · 简易海龟模拟器 `★ 基础巩固`

**题目描述**  
在网格坐标系中（`N: y-1`, `S: y+1`, `E: x+1`, `W: x-1`），读入海龟初始状态 `x y heading`（`heading` 为 `'N'/'E'/'S'/'W'`）和一行不含空格的指令串（长度 `1..100`）：
- `'F'`：沿当前朝向前进 1 格；
- `'L'`：原地左转 90°；
- `'R'`：原地右转 90°；
- `'B'`：原地掉头 180°。

输出执行完所有指令后的 `x y heading`。

**样例**

| 样例输入 | 样例输出 |
| :--- | :--- |
| `0 0 N` / `RFFLF` | `2 -1 N` |
| `1 1 E` / `BF` | `0 1 W` |
| `3 5 S` / `LLLL` | `3 5 S` |

<details>
<summary>思考提示（Hint）</summary>

利用查找表把方向编号 `0..3` 映射到位移和字母：
```c
const int dx[4] = {0, 1, 0, -1};
const int dy[4] = {-1, 0, 1, 0};
const char dir_ch[4] = {'N', 'E', 'S', 'W'};
```
有了这三张小表，前进、左转、右转、掉头全部变成一行算术运算！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L07-P1.c</code>）</summary>

源文件：[`solutions/L07-P1.c`](solutions/L07-P1.c)

```c
/* L07-P1: 简易海龟模拟器 (方向查找表 + 模 4 转向) */
#include <stdio.h>

static int heading_to_dir(char h) {
    switch (h) {
        case 'N': return 0;
        case 'E': return 1;
        case 'S': return 2;
        case 'W': return 3;
        default:  return -1;
    }
}

int main(void) {
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};
    const char dir_ch[4] = {'N', 'E', 'S', 'W'};

    int x = 0, y = 0;
    char h = 'N';
    char cmds[128];

    if (scanf("%d %d %c", &x, &y, &h) != 3) {
        return 1;
    }
    if (scanf("%127s", cmds) != 1) {
        return 1;
    }

    int dir = heading_to_dir(h);
    if (dir < 0) {
        return 1;
    }

    for (int i = 0; cmds[i] != '\0'; ++i) {
        switch (cmds[i]) {
            case 'F':
                x += dx[dir];
                y += dy[dir];
                break;
            case 'R':
                dir = (dir + 1) % 4;
                break;
            case 'L':
                dir = (dir + 3) % 4;
                break;
            case 'B':
                dir = (dir + 2) % 4;
                break;
            default:
                break;
        }
    }

    printf("%d %d %c\n", x, y, dir_ch[dir]);
    return 0;
}
```
</details>
---

#### L07-P2 · 路径坐标翻译为最简移动指令 `★★ 综合应用`

**题目描述**  
给定一条包含 `k` 个网格点的路径 `(x[0], y[0]), ..., (x[k-1], y[k-1])`（`1 <= k <= 50`）、初始朝向 `start_h`（`N/E/S/W`，约定 `N: y-1, E: x+1, S: y+1, W: x-1`）以及指令缓冲区容量 `cap`。请实现函数：

```c
int path_to_cmds(const int xs[], const int ys[], int k,
                 char start_h, char cmds[], int cap);
```

要求：
- 若 `k <= 1`，返回 `0`（不需要任何指令）；
- 若存在相邻两点不是正交相邻一格（即 `|dx| + |dy| != 1`），返回 `-2`（非法路径）；
- 每一步用最少的转向指令（`0` 次、`'R'`、`'L'` 或掉头 `'R','R'`）再接一个 `'F'` 写入 `cmds`；
- 若所需指令总数超过 `cap`，绝不越界写入，返回 `-1`；
- 正常完成时返回写入的指令条数。在 `main` 中若返回值 `<= 0` 直接打印该整数，若 `> 0` 打印 `<长度> <指令串>`。

**样例**

| 样例输入（`k start_h cap` + `k` 对坐标） | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `3 N 10` / `0 0` / `1 0` / `1 1` | `4 RFRF` | 正常翻译 4 条指令 |
| `3 N 3` / `0 0` / `1 0` / `1 1` | `-1` | 容量不足 |
| `2 N 10` / `0 0` / `1 1` | `-2` | 对角跳格非法 |
| `1 E 10` / `5 5` | `0` | 单点无需移动 |

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L07-P2.c</code>）</summary>

源文件：[`solutions/L07-P2.c`](solutions/L07-P2.c)

```c
/* L07-P2: 路径坐标翻译为最简移动指令 (含非法步检查与容量保护) */
#include <stdio.h>

static int heading_to_dir(char h) {
    switch (h) {
        case 'N': return 0;
        case 'E': return 1;
        case 'S': return 2;
        case 'W': return 3;
        default:  return -1;
    }
}

static int step_to_dir(int dx, int dy) {
    if (dx == 0 && dy == -1) return 0; /* N */
    if (dx == 1 && dy == 0)  return 1; /* E */
    if (dx == 0 && dy == 1)  return 2; /* S */
    if (dx == -1 && dy == 0) return 3; /* W */
    return -1;
}

static int push_cmd(char cmds[], int cap, int *len, char c) {
    if (*len >= cap) {
        return 0;
    }
    cmds[*len] = c;
    *len += 1;
    return 1;
}

int path_to_cmds(const int xs[], const int ys[], int k,
                 char start_h, char cmds[], int cap) {
    if (k <= 1) {
        return 0;
    }
    int cur_dir = heading_to_dir(start_h);
    if (cur_dir < 0 || cap < 0) {
        return -2;
    }

    int len = 0;
    for (int i = 0; i < k - 1; ++i) {
        int target_dir = step_to_dir(xs[i + 1] - xs[i], ys[i + 1] - ys[i]);
        if (target_dir < 0) {
            return -2;
        }
        int diff = (target_dir - cur_dir + 4) % 4;
        if (diff == 1) {
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
        } else if (diff == 2) {
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
        } else if (diff == 3) {
            if (!push_cmd(cmds, cap, &len, 'L')) return -1;
        }
        if (!push_cmd(cmds, cap, &len, 'F')) return -1;
        cur_dir = target_dir;
    }
    return len;
}

int main(void) {
    int k = 0, cap = 0;
    char start_h = 'N';
    int xs[50], ys[50];
    char cmds[256];

    if (scanf("%d %c %d", &k, &start_h, &cap) != 3 || k < 1 || k > 50) {
        return 1;
    }
    if (cap > 256) {
        cap = 256;
    }
    for (int i = 0; i < k; ++i) {
        if (scanf("%d %d", &xs[i], &ys[i]) != 2) {
            return 1;
        }
    }

    int res = path_to_cmds(xs, ys, k, start_h, cmds, cap);
    if (res <= 0) {
        printf("%d\n", res);
    } else {
        printf("%d ", res);
        for (int i = 0; i < res; ++i) {
            putchar(cmds[i]);
        }
        putchar('\n');
    }
    return 0;
}
```
</details>
---

#### L07-P3 · 转向指令代数化简器 `★★★ 思维挑战`

**题目描述**  
机器人生成的原始指令串中，常包含许多相互抵消或绕远路的连续转向（例如 `LR` 等于没转，`RRR` 等价于 `L`，`LLLL` 等于没转）。  
读入一条仅包含 `'F'`、`'L'`、`'R'` 的指令串（长度 `1..200`）。请把其中**每一段连续的转向字符**合并化简为最短等价转向（0 个字符、`'R'`、`'RR'` 或 `'L'`），同时保留所有 `'F'` 及其相对顺序，输出化简后的指令串；若全部抵消为空，输出 `EMPTY`。

**样例**

| 样例输入 | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `FLRFRRRFL` | `FFLFL` | `LR` 抵消，`RRR` 化简为 `L`，末尾 `L` 保留 |
| `LLLL` | `EMPTY` | 原地转一圈全部抵消 |
| `RRLFLLR` | `RFL` | `RRL` 净右转 1 次→`R`；`LLR` 净左转 1 次→`L` |
| `RRLR` | `RR` | 净转 2 次（掉头） |

<details>
<summary>思考提示（Hint）</summary>

把一次 `'R'` 记作 `+1`，一次 `'L'` 记作 `+3`（模 4 下等价于 `-1`）。扫描字符串时维护当前累积净旋转量 `turn = 0`：
- 遇到 `'R'`：`turn = (turn + 1) % 4;`
- 遇到 `'L'`：`turn = (turn + 3) % 4;`
- 遇到 `'F'`（或字符串结束）时，先把 `turn` 对应的最短转向吐出来（`0`: 无、`1`: `'R'`、`2`: `"RR"`、`3`: `'L'`），再把 `turn` 清零，最后输出 `'F'`！

这种「把离散操作映射到模 4 循环群上做代数合并」的技巧，是编译器指令优化的缩影。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L07-P3.c</code>）</summary>

源文件：[`solutions/L07-P3.c`](solutions/L07-P3.c)

```c
/* L07-P3: 转向指令代数化简器 (模 4 循环群合并) */
#include <stdio.h>

static void flush_turns(int *turn, int *printed) {
    if (*turn == 1) {
        putchar('R');
        *printed = 1;
    } else if (*turn == 2) {
        printf("RR");
        *printed = 1;
    } else if (*turn == 3) {
        putchar('L');
        *printed = 1;
    }
    *turn = 0;
}

int main(void) {
    char cmds[256];
    if (scanf("%255s", cmds) != 1) {
        return 1;
    }

    int turn = 0;
    int printed = 0;
    for (int i = 0; cmds[i] != '\0'; ++i) {
        if (cmds[i] == 'R') {
            turn = (turn + 1) % 4;
        } else if (cmds[i] == 'L') {
            turn = (turn + 3) % 4;
        } else if (cmds[i] == 'F') {
            flush_turns(&turn, &printed);
            putchar('F');
            printed = 1;
        }
    }
    flush_turns(&turn, &printed);

    if (!printed) {
        printf("EMPTY");
    }
    putchar('\n');
    return 0;
}
```
</details>
---

## L08 · 遥测 · Telemetry

> **知识点边界**：`L01`–`L07` + 无符号整数 `unsigned`、位运算（`& | ^ ~ << >>`）、位运算优先级陷阱、十六进制字面量（`0x..`）、`stdout` 与 `stderr` 分离。

### 一、概念单项选择题

**L08-Q1.** 执行下面代码片段后，`flags` 的十六进制值是多少？

```c
unsigned flags = 0x05u; /* 二进制 0101 */
flags |= (1u << 1);
flags &= ~(1u << 2);
```

- A. `0x07`
- B. `0x03`
- C. `0x01`
- D. `0x02`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`1u << 1` 是 `0010`，按位或后 `0101 | 0010 = 0111`；`1u << 2` 是 `0100`，取反后与 `0111` 按位与清掉第 2 位，得 `0011`，即十六进制 `0x03`。
</details>

---

**L08-Q2.** 某同学想检测 `unsigned flags` 的第 2 位（掩码 `4u`）是否为 1，却漏掉了括号，写成 `if (flags & 4u != 0)`。当 `flags = 4u` 时，该条件的结果是：

- A. 真（`1`）
- B. 假（`0`），因为 `!=` 优先级高于 `&`，等价于 `flags & (4u != 0)` 即 `4u & 1u`
- C. 编译报错
- D. 取决于大小端字节序

<details>
<summary>查看答案与解析</summary>

**答案：B**  
这是 C 语言最著名的运算符优先级陷阱之一：`==` 和 `!=` 的优先级**高于**按位与 `&`、按位异或 `^` 和按位或 `|`。检测标志位时**务必加括号**：`(flags & 4u) != 0`。
</details>

---

**L08-Q3.** 下面哪一项业务信息最适合用**位掩码（bit mask）**而不是单个 `enum` 表示？

- A. 交通信号灯当前的灯色（红、黄、绿）
- B. 用户的权限集合（可同时拥有「读、写、执行、删除」的任意组合）
- C. 订单的当前生命周期阶段（待支付、已发货、已完成、已取消）
- D. 棋盘格子的唯一坐标

<details>
<summary>查看答案与解析</summary>

**答案：B**  
`enum` 适合表示**互斥单选**的有限状态；位掩码适合把多个**可同时成立的布尔属性**紧凑地保存在一个无符号整数中。
</details>

---

**L08-Q4.** 当一个 C 程序通过管道把结果数据输出给下游 Python 脚本解析时，为什么调试信息应当写到 `stderr`（`fprintf(stderr, ...)`）而不是 `stdout`（`printf(...)`）？

- A. `stderr` 比 `stdout` 支持更多格式说明符
- B. `stdout` 承载结构化协议数据，混入人类阅读的调试文字会破坏下游解析；`stderr` 是独立的诊断输出流
- C. `printf` 不能打印十六进制数
- D. `stderr` 会自动过滤掉重复行

<details>
<summary>查看答案与解析</summary>

**答案：B**  
分离数据流（`stdout`）与诊断日志流（`stderr`）是 Unix 与系统编程的重要约定，也方便单独把日志重定向保存到文件。
</details>

---

### 二、课外编程练习

#### L08-P1 · 文件权限位（`rwx`）编解码器 `★ 基础巩固`

**题目描述**  
定义三个权限位掩码：
- `PERM_READ  = 1u << 2`（值 `4`，字符 `'r'`）
- `PERM_WRITE = 1u << 1`（值 `2`，字符 `'w'`）
- `PERM_EXEC  = 1u << 0`（值 `1`，字符 `'x'`）

实现两个函数：
1. `unsigned apply_perm(unsigned cur, char op, unsigned mask)`：`op == '+'` 添加权限，`'-'` 移除权限，`'='` 直接设为 `mask`（只保留低 3 位 `& 7u`）；
2. `void perm_to_str(unsigned p, char out[4])`：转为形如 `"rwx"`、`"r-x"`、`"---"` 的 3 字符 C 字符串（含 `'\0'`）。

读入初始权限（0–7）与操作次数 `n`，再读入 `n` 条 `<op> <mask>` 操作，输出最终数值和权限串。

**样例**

样例输入：
```text
6 2
+ 1
- 2
```
样例输出：
```text
5 r-x
```
（初始 `6` 即 `rw-`，加执行权 `1` 变 `7` 即 `rwx`，移除写权限 `2` 变 `5` 即 `r-x`。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L08-P1.c</code>）</summary>

源文件：[`solutions/L08-P1.c`](solutions/L08-P1.c)

```c
/* L08-P1: 文件权限位 (rwx) 编解码器 */
#include <stdio.h>

#define PERM_READ  (1u << 2)
#define PERM_WRITE (1u << 1)
#define PERM_EXEC  (1u << 0)

unsigned apply_perm(unsigned cur, char op, unsigned mask) {
    mask &= 7u;
    if (op == '+') {
        return (cur | mask) & 7u;
    }
    if (op == '-') {
        return (cur & ~mask) & 7u;
    }
    if (op == '=') {
        return mask;
    }
    return cur & 7u;
}

void perm_to_str(unsigned p, char out[4]) {
    out[0] = ((p & PERM_READ)  != 0u) ? 'r' : '-';
    out[1] = ((p & PERM_WRITE) != 0u) ? 'w' : '-';
    out[2] = ((p & PERM_EXEC)  != 0u) ? 'x' : '-';
    out[3] = '\0';
}

int main(void) {
    unsigned perm = 0u;
    int n = 0;
    if (scanf("%u %d", &perm, &n) != 2) {
        return 1;
    }
    perm &= 7u;

    for (int i = 0; i < n; ++i) {
        char op = '\0';
        unsigned mask = 0u;
        if (scanf(" %c %u", &op, &mask) != 2) {
            break;
        }
        perm = apply_perm(perm, op, mask);
    }

    char text[4];
    perm_to_str(perm, text);
    printf("%u %s\n", perm, text);
    return 0;
}
```
</details>
---

#### L08-P2 · 物联网数据帧 XOR 校验与状态字解码 `★★ 综合应用`

**题目描述**  
某传感器每次上报一帧 `n` 个字节（`2 <= n <= 32`，输入为十六进制数如 `0x05`）：
- 前 `n - 1` 个字节为有效载荷，其中第 0 个字节是**设备状态字**；
- 最后一个字节是前 `n - 1` 个字节依次按位异或（`^`）得到的**校验和（checksum）**。

状态字各位含义：
- `bit 0` (`0x01u`)：`OVERHEAT`
- `bit 1` (`0x02u`)：`LOW_VOLT`
- `bit 2` (`0x04u`)：`DOOR_OPEN`
- `bit 3` (`0x08u`)：`OFFLINE`

请读入 `n` 和 `n` 个十六进制无符号整数（用 `scanf("%x", &byte)` 读取）：
1. 若校验和不一致，只输出 `CORRUPT`；
2. 若校验和一致，第一行输出 `VALID`，第二行按 bit 0 → bit 3 顺序用空格输出所有置位的告警名；若低 4 位全为 0，则输出 `OK`。

**样例**

样例输入 1：
```text
4
0x05 0x10 0x20 0x35
```
样例输出 1：
```text
VALID
OVERHEAT DOOR_OPEN
```

样例输入 2：
```text
3
0x00 0x2A 0x2B
```
样例输出 2：
```text
CORRUPT
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L08-P2.c</code>）</summary>

源文件：[`solutions/L08-P2.c`](solutions/L08-P2.c)

```c
/* L08-P2: 物联网数据帧 XOR 校验与状态字解码 */
#include <stdio.h>

int main(void) {
    int n = 0;
    unsigned bytes[32];
    if (scanf("%d", &n) != 1 || n < 2 || n > 32) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%x", &bytes[i]) != 1) {
            return 1;
        }
        bytes[i] &= 0xFFu;
    }

    unsigned xor_sum = 0u;
    for (int i = 0; i < n - 1; ++i) {
        xor_sum ^= bytes[i];
    }

    if (xor_sum != bytes[n - 1]) {
        printf("CORRUPT\n");
        return 0;
    }

    printf("VALID\n");
    unsigned status = bytes[0];
    const unsigned masks[4] = {0x01u, 0x02u, 0x04u, 0x08u};
    const char *names[4] = {"OVERHEAT", "LOW_VOLT", "DOOR_OPEN", "OFFLINE"};

    int printed = 0;
    for (int i = 0; i < 4; ++i) {
        if ((status & masks[i]) != 0u) {
            if (printed) {
                putchar(' ');
            }
            printf("%s", names[i]);
            printed = 1;
        }
    }
    if (!printed) {
        printf("OK");
    }
    putchar('\n');
    return 0;
}
```
</details>
---

#### L08-P3 · 位运算代数技巧：寻落单编号 & 判 2 的幂 `★★★ 思维挑战`

**题目描述**  
借助位运算的代数性质，不使用嵌套循环或辅助统计数组，实现两个高效函数：
1. `int find_single(const int ids[], int n)`：数组长度 `n` 为奇数，除**恰好一个**编号只出现 1 次外，其余所有编号均恰好出现 **2 次**。请在 $O(n)$ 时间、$O(1)$ 空间内返回那个落单的编号。
2. `int is_power_of_two(unsigned x)`：**不使用循环**，用一行位运算表达式判断无符号整数 `x` 是否为 2 的整数次幂（如 `1, 2, 4, 8, ...`），是返回 `1`，否返回 `0`（注意 `x == 0` 应返回 `0`）。

**输入格式**：第一行奇数 `n`（`1 <= n <= 100`），第二行 `n` 个整数，第三行一个无符号整数 `x`。  
**输出格式**：`single=<落单编号> pow2=<0或1>`。

**样例**

| 样例输入 | 样例输出 |
| :--- | :--- |
| `5` / `4 1 2 1 2` / `16` | `single=4 pow2=1` |
| `5` / `9 -3 7 9 -3` / `0` | `single=7 pow2=0` |
| `1` / `99` / `1` | `single=99 pow2=1` |
| `3` / `8 5 8` / `12` | `single=5 pow2=0` |

<details>
<summary>思考提示（Hint）</summary>

1. 异或满足两条神奇性质：`a ^ a == 0` 且 `a ^ 0 == a`，同时满足交换律与结合律！把数组全部元素依次异或起来，成对出现的编号会自动两两湮灭。
2. 2 的幂在二进制中有什么特征？只有**恰好一个 `1`**（如 `8 = 1000`），而 `x - 1` 会把那个唯一的 `1` 变成 `0`、它右侧所有 `0` 变成 `1`（`7 = 0111`）。看看 `x & (x - 1)` 等于什么！为什么还要额外写 `x != 0`？
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L08-P3.c</code>）</summary>

源文件：[`solutions/L08-P3.c`](solutions/L08-P3.c)

```c
/* L08-P3: 位运算代数技巧：寻落单编号 (XOR) & 判 2 的幂 */
#include <stdio.h>

int find_single(const int ids[], int n) {
    int acc = 0;
    for (int i = 0; i < n; ++i) {
        acc ^= ids[i];
    }
    return acc;
}

int is_power_of_two(unsigned x) {
    return (x != 0u) && ((x & (x - 1u)) == 0u);
}

int main(void) {
    int n = 0;
    int ids[100];
    unsigned x = 0u;

    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &ids[i]) != 1) {
            return 1;
        }
    }
    if (scanf("%u", &x) != 1) {
        return 1;
    }

    printf("single=%d pow2=%d\n", find_single(ids, n), is_power_of_two(x));
    return 0;
}
```
</details>
---

## L09 · 订单 · Orders

> **知识点边界**：`L01`–`L08` + 结构体数组、固定容量 FIFO 队列、队满/队空失败码契约、不变量（invariant）、循环队列（ring buffer）。

### 一、概念单项选择题

**L09-Q1.** 一个容量固定为 `4` 的订单队列当前已经存满 4 条订单（`count == 4`）。此时调用 `enqueue(&q, new_order)`，最合理的接口行为是：

- A. 静默覆盖下标 `0` 的最旧订单
- B. 写入 `data[4]` 并把 `count` 增加到 `5`
- C. 拒绝入队并返回失败状态（如 `0`），同时保持原有 4 条订单和 `count == 4` 完整不变
- D. 清空整个队列后再把新订单放进去

<details>
<summary>查看答案与解析</summary>

**答案：C**  
「容量是接口契约的一部分。」队满属于正常可预期的边界情况，应当通过返回值通知调用者处理，既不能越界写内存，也不能悄悄丢失未完成订单。
</details>

---

**L09-Q2.** 出队函数签名为 `int dequeue(OrderQueue *q, Order *out);`（成功返回 `1` 并把队首写入 `*out`，队空返回 `0`）。调用方写出：

```c
Order next;
dequeue(&q, &next);
process(next);
```

这段调用代码隐藏的严重风险是：

- A. `Order` 结构体不能作为局部变量
- B. 没有检查 `dequeue` 的返回值；当队列为空时 `next` 未被初始化，`process(next)` 会读取随机垃圾数据
- C. `&next` 必须写成 `*next`
- D. 队列不能为空

<details>
<summary>查看答案与解析</summary>

**答案：B**  
输出参数指针只有在函数返回「成功」时才保证被写入有效值。正确写法是 `if (dequeue(&q, &next)) { process(next); }`。
</details>

---

**L09-Q3.** 在容量为 `N` 的数组中实现 FIFO 队列，对比两种方案：
- 方案一（左移队列）：每次出队取 `data[0]`，然后用循环把 `data[1..count-1]` 全部左移 1 位；
- 方案二（循环队列）：维护 `head` 和 `count`，每次出队取 `data[head]`，然后 `head = (head + 1) % N; count--;`。

当队列中已有 `N` 个元素时，执行一次出队操作，方案一和方案二分别需要搬移多少个元素？

- A. 方案一搬移 `N - 1` 个，方案二搬移 `0` 个
- B. 方案一搬移 `0` 个，方案二搬移 `N - 1` 个
- C. 两者都搬移 `N` 个
- D. 两者都搬移 `1` 个

<details>
<summary>查看答案与解析</summary>

**答案：A**  
左移方案易于直观调试，但每次出队时间复杂度为 $O(N)$；循环队列通过取模让下标首尾相连，把入队和出队都优化为 $O(1)$。
</details>

---

**L09-Q4.** 在容量 `CAP = 5` 的循环队列中，当前 `head = 3`，元素个数 `count = 3`（已存元素依次位于下标 `3, 4, 0`）。此时新入队一个元素，应写入数组的哪个下标？

- A. `0`
- B. `1`
- C. `2`
- D. `6`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
队尾插入位置公式为 `(head + count) % CAP = (3 + 3) % 5 = 1`。
</details>

---

### 二、课外编程练习

#### L09-P1 · 门诊分诊叫号队列（固定容量 FIFO） `★ 基础巩固`

**题目描述**  
定义病患结构体 `typedef struct { int id; char name[16]; } Patient;` 以及容量固定为 `4` 的队列 `PatientQueue`。实现：
- `void pq_init(PatientQueue *q)`
- `int pq_enqueue(PatientQueue *q, Patient p)`（满返 `0`，成功返 `1`）
- `int pq_dequeue(PatientQueue *q, Patient *out)`（空返 `0`，成功返 `1`）

读入操作数 `n`，逐行执行指令：
- `E <id> <name>`：入队，成功输出 `OK`，队满输出 `FULL`；
- `D`：叫号出队，成功输出 `CALL <id> <name>`，队空输出 `EMPTY`；
- `S`：输出 `COUNT <当前人数>`。

**样例**

样例输入：
```text
7
E 101 Lin
E 102 Zhou
E 103 Wu
E 104 Chen
E 105 Sun
D
S
```
样例输出：
```text
OK
OK
OK
OK
FULL
CALL 101 Lin
COUNT 3
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L09-P1.c</code>）</summary>

源文件：[`solutions/L09-P1.c`](solutions/L09-P1.c)

```c
/* L09-P1: 门诊分诊叫号队列 (固定容量 FIFO) */
#include <stdio.h>

#define PQ_CAP 4

typedef struct {
    int id;
    char name[16];
} Patient;

typedef struct {
    Patient items[PQ_CAP];
    int count;
} PatientQueue;

void pq_init(PatientQueue *q) {
    q->count = 0;
}

int pq_enqueue(PatientQueue *q, Patient p) {
    if (q->count >= PQ_CAP) {
        return 0;
    }
    q->items[q->count] = p;
    q->count += 1;
    return 1;
}

int pq_dequeue(PatientQueue *q, Patient *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->items[0];
    for (int i = 1; i < q->count; ++i) {
        q->items[i - 1] = q->items[i];
    }
    q->count -= 1;
    return 1;
}

int main(void) {
    PatientQueue q;
    pq_init(&q);

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'E') {
            Patient p;
            if (scanf("%d %15s", &p.id, p.name) != 2) break;
            printf("%s\n", pq_enqueue(&q, p) ? "OK" : "FULL");
        } else if (cmd == 'D') {
            Patient out;
            if (pq_dequeue(&q, &out)) {
                printf("CALL %d %s\n", out.id, out.name);
            } else {
                printf("EMPTY\n");
            }
        } else if (cmd == 'S') {
            printf("COUNT %d\n", q.count);
        }
    }
    return 0;
}
```
</details>
---

#### L09-P2 · $O(1)$ 循环队列（Ring Buffer）与不变量自检 `★★ 综合应用`

**题目描述**  
定义一个容量为 `5` 的整数循环队列：

```c
#define RB_CAP 5
typedef struct {
    int data[RB_CAP];
    int head;
    int count;
} RingQueue;
```

要求**禁止在出队时用循环搬移元素**，实现 `rb_init`、`rb_push`、`rb_pop` 和不变量检查函数 `int rb_valid(const RingQueue *q)`（检查 `q->head >= 0 && q->head < RB_CAP && q->count >= 0 && q->count <= RB_CAP`）。  
在 `main` 中读入若干指令（`P <值>` 入队，`G` 出队），每步操作后验证不变量，并打印当前 `head`、`count` 以及操作结果（`OK` / `FULL` / `EMPTY` / 出队值），检验 `head` 多次绕回下标 `0` 后是否依然严格遵循 FIFO。

**样例**

样例输入：
```text
8
P 10
P 20
P 30
G
G
P 40
P 50
G
```
样例输出：
```text
PUSH OK (head=0 count=1)
PUSH OK (head=0 count=2)
PUSH OK (head=0 count=3)
POP 10 (head=1 count=2)
POP 20 (head=2 count=1)
PUSH OK (head=2 count=2)
PUSH OK (head=2 count=3)
POP 30 (head=3 count=2)
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L09-P2.c</code>）</summary>

源文件：[`solutions/L09-P2.c`](solutions/L09-P2.c)

```c
/* L09-P2: O(1) 循环队列 (Ring Buffer) 与不变量自检 */
#include <stdio.h>

#define RB_CAP 5

typedef struct {
    int data[RB_CAP];
    int head;
    int count;
} RingQueue;

void rb_init(RingQueue *q) {
    q->head = 0;
    q->count = 0;
}

int rb_valid(const RingQueue *q) {
    return (q->head >= 0 && q->head < RB_CAP &&
            q->count >= 0 && q->count <= RB_CAP);
}

int rb_push(RingQueue *q, int val) {
    if (q->count >= RB_CAP) {
        return 0;
    }
    int tail = (q->head + q->count) % RB_CAP;
    q->data[tail] = val;
    q->count += 1;
    return 1;
}

int rb_pop(RingQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->data[q->head];
    q->head = (q->head + 1) % RB_CAP;
    q->count -= 1;
    return 1;
}

int main(void) {
    RingQueue q;
    rb_init(&q);

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'P') {
            int val = 0;
            if (scanf("%d", &val) != 1) break;
            if (rb_push(&q, val)) {
                printf("PUSH OK (head=%d count=%d)\n", q.head, q.count);
            } else {
                printf("PUSH FULL (head=%d count=%d)\n", q.head, q.count);
            }
        } else if (cmd == 'G') {
            int val = 0;
            if (rb_pop(&q, &val)) {
                printf("POP %d (head=%d count=%d)\n", val, q.head, q.count);
            } else {
                printf("POP EMPTY (head=%d count=%d)\n", q.head, q.count);
            }
        }
        if (!rb_valid(&q)) {
            fprintf(stderr, "INVARIANT VIOLATED\n");
            return 2;
        }
    }
    return 0;
}
```
</details>
---

#### L09-P3 · 防饥饿的双队列急诊调度器 `★★★ 思维挑战`

**题目描述**  
医院同时维护「急诊队列 `urgent`」和「普通队列 `normal`」（容量各为 `8`，均存整数病患 ID）。如果永远先叫急诊，急诊源源不断时普通病人会永远等不到（操作系统中称为**饥饿 starvation**）。  
现约定公平防饥饿策略，维护计数器 `urgent_streak`（连续呼叫急诊次数，初值 `0`）：
- 当收到叫号指令 `C` 时：
  1. 两队均空：输出 `EMPTY`；
  2. 仅一队非空：呼叫非空那一队（若叫到急诊 `urgent_streak++`，若叫到普通 `urgent_streak = 0`）；
  3. 两队均非空：若 `urgent_streak < 2`，呼叫急诊并 `urgent_streak++`；否则**强制呼叫普通队列一次**并将 `urgent_streak` 归零！

读入指令数 `n` 及 `n` 条指令：`U <id>`（急诊入队）、`N <id>`（普通入队）、`C`（叫号）。入队若满输出 `FULL`（成功不输出），每次 `C` 输出 `CALL <id>` 或 `EMPTY`。

**样例**

样例输入：
```text
10
U 1
U 2
U 3
N 10
N 11
C
C
C
C
C
```
样例输出：
```text
CALL 1
CALL 2
CALL 10
CALL 3
CALL 11
```
（前两次叫了急诊 1、2，此时 `urgent_streak == 2` 且普通队非空，第 3 次强制叫出普通病人 `10` 并重置计数，第 4 次再叫急诊 `3`！）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L09-P3.c</code>）</summary>

源文件：[`solutions/L09-P3.c`](solutions/L09-P3.c)

```c
/* L09-P3: 防饥饿的双队列急诊调度器 */
#include <stdio.h>

#define Q_CAP 8

typedef struct {
    int ids[Q_CAP];
    int head;
    int count;
} IntQueue;

static void iq_init(IntQueue *q) {
    q->head = 0;
    q->count = 0;
}

static int iq_push(IntQueue *q, int id) {
    if (q->count >= Q_CAP) {
        return 0;
    }
    q->ids[(q->head + q->count) % Q_CAP] = id;
    q->count += 1;
    return 1;
}

static int iq_pop(IntQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->ids[q->head];
    q->head = (q->head + 1) % Q_CAP;
    q->count -= 1;
    return 1;
}

int main(void) {
    IntQueue urgent, normal;
    iq_init(&urgent);
    iq_init(&normal);
    int urgent_streak = 0;

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'U') {
            int id = 0;
            if (scanf("%d", &id) != 1) break;
            if (!iq_push(&urgent, id)) {
                printf("FULL\n");
            }
        } else if (cmd == 'N') {
            int id = 0;
            if (scanf("%d", &id) != 1) break;
            if (!iq_push(&normal, id)) {
                printf("FULL\n");
            }
        } else if (cmd == 'C') {
            int id = 0;
            if (urgent.count == 0 && normal.count == 0) {
                printf("EMPTY\n");
            } else if (urgent.count > 0 && normal.count == 0) {
                iq_pop(&urgent, &id);
                urgent_streak += 1;
                printf("CALL %d\n", id);
            } else if (urgent.count == 0 && normal.count > 0) {
                iq_pop(&normal, &id);
                urgent_streak = 0;
                printf("CALL %d\n", id);
            } else {
                if (urgent_streak < 2) {
                    iq_pop(&urgent, &id);
                    urgent_streak += 1;
                } else {
                    iq_pop(&normal, &id);
                    urgent_streak = 0;
                }
                printf("CALL %d\n", id);
            }
        }
    }
    return 0;
}
```
</details>
---

## L10 · 能量管理 · Energy

> **知识点边界**：`L01`–`L09` + 迟滞控制（hysteresis）双阈值、多条件守卫、纯决策函数解耦、多文件模块化（`.h` 声明 vs `.c` 定义、`static` 内部私有函数）。

### 一、概念单项选择题

**L10-Q1.** 某储藏室排风扇如果只采用单一阈值「温度 `>= 25°C` 开启，`< 25°C` 关闭」，当室温受传感器微小抖动在 `24.9°C` 与 `25.1°C` 之间来回跳变时，会出现什么问题？

- A. 风扇永远不会启动
- B. 风扇会高频反复启停震荡（chattering），损耗设备；引入上下两个分离阈值（迟滞控制）可有效防抖
- C. 温度变量会溢出
- D. 必须改用位运算才能解决

<details>
<summary>查看答案与解析</summary>

**答案：B**  
迟滞（hysteresis）通过设置不同的进入阈值与退出阈值，在两者之间形成「保持带（deadband）」，避免了边界噪声引发的频繁抖动。
</details>

---

**L10-Q2.** 某蓄水池水泵规则为：水位 `<= 20` 启动抽水（`1`），水位 `>= 80` 停止抽水（`0`），介于两者之间保持原状态。水泵初始为**关闭（`0`）**，依次测得水位序列 `50, 20, 45, 79, 80, 60`，每一步后的水泵状态依次是：

- A. `0, 1, 0, 0, 0, 0`
- B. `0, 1, 1, 1, 0, 0`
- C. `0, 1, 1, 1, 0, 1`
- D. `1, 1, 1, 1, 0, 0`

<details>
<summary>查看答案与解析</summary>

**答案：B**  
追踪每步：`50` 在保持带内维持 `0`；`20 <= 20` 开启变为 `1`；`45` 和 `79` 在保持带内维持 `1`；`80 >= 80` 停止变为 `0`；`60` 在保持带内维持 `0`。注意 `50` 和 `60` 都在区间 `(20, 80)` 内，但因为之前状态不同，处于保持带时表现出不同的结果。
</details>

---

**L10-Q3.** 一个多文件 C 项目包含 `policy.h`、`policy.c` 和 `main.c`（两个 `.c` 文件都 `#include "policy.h"`）。下列哪一项**不应该**直接写在 `policy.h` 中？

- A. 函数原型声明，如 `int should_charge(int soc, int low);`
- B. 结构体与枚举类型定义，如 `typedef struct { int low, high; } Config;`
- C. 带函数体的非 `static` 函数实现或全局变量定义，如 `int calls = 0;`
- D. 头文件保护宏 `#ifndef POLICY_H` / `#define POLICY_H` / `#endif`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
多个 `.c` 文件包含同一份头文件时，若头文件里直接放了非 `static` 的变量或函数定义，链接器会把两份完全同名的符号拼在一起，导致 `multiple definition` 链接错误。
</details>

---

**L10-Q4.** 在 `energy.c` 内部定义了一个仅本文件使用的辅助函数 `static int clamp_int(int v, int lo, int hi)`，加上 `static` 关键字的主要作用是：

- A. 让函数的运行速度提高 10 倍
- B. 把该函数的可见范围限制在 `energy.c` 编译单元内部，隐藏实现细节并避免与其他 `.c` 文件同名函数冲突
- C. 让函数返回值永远保持不变
- D. 允许它在未声明的情况下被 `main.c` 直接调用

<details>
<summary>查看答案与解析</summary>

**答案：B**  
文件作用域的 `static` 表示内部链接（internal linkage），是 C 语言实现模块封装与信息隐藏的核心机制。
</details>

---

### 二、课外编程练习

#### L10-P1 · 双阈值智能恒温器（纯决策函数） `★ 基础巩固`

**题目描述**  
将温控策略写成不含任何 `printf`/`scanf` 的纯函数：
- `int thermostat_step(int is_cooling, int temp, int low_th, int high_th)`：
  - 若配置不合法（`low_th >= high_th`），返回 `-1`；
  - 若当前未制冷（`is_cooling == 0`），当 `temp >= high_th` 时返回 `1`，否则保持 `0`；
  - 若当前正在制冷（`is_cooling == 1`），当 `temp <= low_th` 时返回 `0`，否则保持 `1`。

在 `main` 中读入 `low_th high_th init_state n` 及 `n` 个整数温度，输出每一步后的状态序列，以及全过程发生**启停状态切换**的总次数。

**样例**

样例输入：
```text
22 26 0 6
24 26 25 22 23 26
```
样例输出：
```text
0 1 1 0 0 1
switches=3
```

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L10-P1.c</code>）</summary>

源文件：[`solutions/L10-P1.c`](solutions/L10-P1.c)

```c
/* L10-P1: 双阈值智能恒温器 (纯决策函数 + 迟滞控制) */
#include <stdio.h>

int thermostat_step(int is_cooling, int temp, int low_th, int high_th) {
    if (low_th >= high_th) {
        return -1;
    }
    if (!is_cooling) {
        return (temp >= high_th) ? 1 : 0;
    }
    return (temp <= low_th) ? 0 : 1;
}

int main(void) {
    int low_th = 0, high_th = 0, state = 0, n = 0;
    if (scanf("%d %d %d %d", &low_th, &high_th, &state, &n) != 4) {
        return 1;
    }
    if (low_th >= high_th || n < 0) {
        printf("INVALID\n");
        return 0;
    }

    int switches = 0;
    for (int i = 0; i < n; ++i) {
        int temp = 0;
        if (scanf("%d", &temp) != 1) {
            break;
        }
        int next = thermostat_step(state, temp, low_th, high_th);
        if (next != state) {
            ++switches;
            state = next;
        }
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", state);
    }
    printf("\nswitches=%d\n", switches);
    return 0;
}
```
</details>
---

#### L10-P2 · 电动快递车安全返航策略与边界自测 `★★ 综合应用`

**题目描述**  
假设电动快递车每行驶 1 公里消耗 `1` 单位电量。请编写纯决策函数：

```c
int must_charge_now(int soc, int dist_home, int next_round_trip,
                    int low_soc, int reserve);
```

满足以下**任意一条**时必须立即返站充电（返回 `1`），否则可以继续派送下一单（返回 `0`）：
1. 当前电量触发低电阈值：`soc <= low_soc`；
2. 当前电量不足以安全回站：`soc <= dist_home + reserve`；
3. 若去送下一单再回站（总里程 `next_round_trip`）会跌破安全余量：`soc < next_round_trip + reserve`。

**任务要求**：在 `main` 中不要只读键盘输入，请参考单元测试写法，自行构造至少 **5 组有针对性的断言用例**（分别让 3 个条件各自**单独**触发、让 3 个条件同时刚好**不**触发，以及 `soc == next_round_trip + reserve` 临界值），逐项打印 `PASS` / `FAIL` 并汇总通过数。

<details>
<summary>思考提示（Hint）</summary>

验证一个多条件守卫（`A || B || C`）最好的测试策略是「控制变量法」：测试条件 B 时，让 A 和 C 都为假，只把输入调到 B 的边界两侧（如 `soc = dist_home + reserve` 与 `soc = dist_home + reserve + 1`），这样就能确保每一条规则都真的生效了。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L10-P2.c</code>）</summary>

源文件：[`solutions/L10-P2.c`](solutions/L10-P2.c)

```c
/* L10-P2: 电动快递车安全返航策略与边界单元测试 */
#include <stdio.h>

int must_charge_now(int soc, int dist_home, int next_round_trip,
                    int low_soc, int reserve) {
    if (soc <= low_soc) {
        return 1;
    }
    if (soc <= dist_home + reserve) {
        return 1;
    }
    if (soc < next_round_trip + reserve) {
        return 1;
    }
    return 0;
}

static int run_case(const char *name, int actual, int expected) {
    if (actual == expected) {
        printf("PASS: %s\n", name);
        return 1;
    }
    printf("FAIL: %s (expected %d, got %d)\n", name, expected, actual);
    return 0;
}

int main(void) {
    int passed = 0;
    int total = 0;

    /* 1. 仅触发条件 1: soc <= low_soc (soc=20, low=20, dist=5, rt=10, res=5) */
    ++total;
    passed += run_case("trigger_low_soc_only",
                       must_charge_now(20, 5, 10, 20, 5), 1);

    /* 2. 仅触发条件 2: soc <= dist_home + reserve (soc=40, dist=35, rt=30, low=20, res=5) */
    ++total;
    passed += run_case("trigger_dist_home_only",
                       must_charge_now(40, 35, 30, 20, 5), 1);

    /* 3. 仅触发条件 3: soc < next_round_trip + reserve (soc=44, dist=10, rt=40, low=20, res=5) */
    ++total;
    passed += run_case("trigger_round_trip_only",
                       must_charge_now(44, 10, 40, 20, 5), 1);

    /* 4. 条件 3 临界不触发: soc == next_round_trip + reserve (45 == 40 + 5) */
    ++total;
    passed += run_case("boundary_round_trip_exact_ok",
                       must_charge_now(45, 10, 40, 20, 5), 0);

    /* 5. 条件 1 和条件 2 临界均刚好不触发 (soc=26 > 25, soc=26 > 20+5, soc=26 >= 21+5) */
    ++total;
    passed += run_case("all_conditions_just_clear",
                       must_charge_now(26, 20, 21, 25, 5), 0);

    printf("SUMMARY: %d/%d passed\n", passed, total);
    return (passed == total) ? 0 : 1;
}
```
</details>
---

#### L10-P3 · 带「时间去抖（Debounce）」的迟滞告警器 `★★★ 思维挑战`

**题目描述**  
工业传感器不仅有幅值波动，还常出现持续 1 个采样周期的瞬时毛刺。请在双阈值迟滞基础上加入**时间去抖**：
- 当前处于正常（`alarm == 0`）时，必须**连续 `K` 个周期**测得 `val >= high` 才触发告警（`alarm = 1`）；中途只要有 1 次 `< high`，连续计数立刻清零。
- 当前处于告警（`alarm == 1`）时，必须**连续 `K` 个周期**测得 `val <= low` 才解除告警（`alarm = 0`）；中途只要有 1 次 `> low`，连续计数立刻清零。

用结构体 `DebouncedAlarm` 封装配置和内部计数，实现 `int alarm_update(DebouncedAlarm *a, int val)` 返回更新后的告警状态。

**输入格式**：`low high K n`，第二行 `n` 个采样整数（初始 `alarm = 0`）。  
**输出格式**：一行 `n` 个整数（`0` 或 `1`），表示每个采样后的告警状态。

**样例**

样例输入：
```text
20 30 2 8
35 25 31 32 18 25 19 15
```
样例输出：
```text
0 0 0 1 1 1 1 0
```
（第 1 个 `35` 是单点毛刺被成功过滤；`31, 32` 连续两次 `>= 30` 触发告警；`18` 之后反弹到 `25` 重置解除计数；最后 `19, 15` 连续两次 `<= 20` 确认解除。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L10-P3.c</code>）</summary>

源文件：[`solutions/L10-P3.c`](solutions/L10-P3.c)

```c
/* L10-P3: 带「时间去抖 (Debounce)」的迟滞告警器 */
#include <stdio.h>

typedef struct {
    int low;
    int high;
    int k;
    int alarm;
    int hi_streak;
    int lo_streak;
} DebouncedAlarm;

void alarm_init(DebouncedAlarm *a, int low, int high, int k) {
    a->low = low;
    a->high = high;
    a->k = k;
    a->alarm = 0;
    a->hi_streak = 0;
    a->lo_streak = 0;
}

int alarm_update(DebouncedAlarm *a, int val) {
    if (!a->alarm) {
        if (val >= a->high) {
            a->hi_streak += 1;
            if (a->hi_streak >= a->k) {
                a->alarm = 1;
                a->hi_streak = 0;
                a->lo_streak = 0;
            }
        } else {
            a->hi_streak = 0;
        }
    } else {
        if (val <= a->low) {
            a->lo_streak += 1;
            if (a->lo_streak >= a->k) {
                a->alarm = 0;
                a->lo_streak = 0;
                a->hi_streak = 0;
            }
        } else {
            a->lo_streak = 0;
        }
    }
    return a->alarm;
}

int main(void) {
    int low = 0, high = 0, k = 1, n = 0;
    if (scanf("%d %d %d %d", &low, &high, &k, &n) != 4 || k < 1 || n < 0) {
        return 1;
    }

    DebouncedAlarm a;
    alarm_init(&a, low, high, k);

    for (int i = 0; i < n; ++i) {
        int val = 0;
        if (scanf("%d", &val) != 1) {
            break;
        }
        int st = alarm_update(&a, val);
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", st);
    }
    putchar('\n');
    return 0;
}
```
</details>
---

## L11 · 车队 · Fleet

> **知识点边界**：`L01`–`L10` + 同步状态更新与双缓冲（double buffering）、冲突检测与优先级仲裁、实体 `id` 与数组下标的区分。

### 一、概念单项选择题

**L11-Q1.** 一维格子轨道上，时刻开始时车 A 在格 `2` 想前进到格 `3`，车 B 在格 `1` 想前进到格 `2`。若物理世界按「依据**时刻开始时**的占位**同步**判定所有移动」的规则执行，本拍结果是：

- A. 车 A 移到格 `3`，车 B 移到格 `2`
- B. 车 A 移到格 `3`，车 B 因目标格 `2` 在时刻开始时已被车 A 占用而停留在格 `1`
- C. 两车都停在原地
- D. 取决于先遍历数组里的哪一辆车

<details>
<summary>查看答案与解析</summary>

**答案：B**  
同步判定使用 tick 开始时的旧占位快照，不会因为车 A 打算离开格 `2` 就提前把格 `2` 当成空位。如果错误地在循环里原地先移动车 A 再判断车 B，就会产生依赖遍历顺序的 Bug。
</details>

---

**L11-Q2.** 某车队数组 `Robot fleet[2]` 中存放着两台机器人：`fleet[0].id = 105`，`fleet[1].id = 102`。下面哪种写法存在严重错误？

- A. `if (fleet[0].id < fleet[1].id)`
- B. `int bat = fleet[1].battery;`
- C. `int bat = fleet[fleet[0].id].battery;`
- D. `for (int i = 0; i < 2; ++i) printf("%d\n", fleet[i].id);`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
实体的业务编号（`id = 105`）和它在数组中的存储下标（`i = 0`）是两个完全不同的概念！把 `id` 直接当作数组下标会立刻造成越界崩溃。
</details>

---

**L11-Q3.** 同步网格上，车 0 在 `(1, 1)` 打算前进到 `(2, 1)`，车 1 在 `(2, 1)` 打算前进到 `(1, 1)`（迎面对换格子）。按照同步占位规则，控制器若直接把两个 `'F'` 都发出去，会发生什么？

- A. 两车完美擦肩而过、互换位置
- B. 两车的目标格在时刻起点都已被对方占用，两车均被阻挡，无法移动
- C. 编号小的车 0 自动撞开并进入 `(2, 1)`
- D. 随机放行一辆

<details>
<summary>查看答案与解析</summary>

**答案：B**  
双向对换属于典型死锁冲突，两者的目标格在时刻起点均非空；除非其中一辆提前让道，否则两者都无法直接交换。
</details>

---

**L11-Q4.** 在模拟网格细胞或智能体同时演化一步时，常开辟 `cur[]` 和 `next[]` 两个数组，先只读 `cur[]` 把新值写入 `next[]`，等全部算完后再把 `next[]` 复制回 `cur[]`。这种「双缓冲」手法的核心目的是：

- A. 节省一半内存空间
- B. 防止前面已经更新的元素覆盖旧值，污染同一时刻后续元素的邻居判定
- C. 让程序自动变成多线程并行执行
- D. C 语言不允许在同一行里既读又写同一个数组

<details>
<summary>查看答案与解析</summary>

**答案：B**  
双缓冲保证了同一演化步内「所有个体看到的都是完全一致的上一时刻快照」，消除了遍历顺序带来的偏差。
</details>

---

### 二、课外编程练习

#### L11-P1 · 双车目标格冲突仲裁器 `★ 基础巩固`

**题目描述**  
定义结构体描述每辆车在当前 tick 开始时的位置和提议意图：

```c
typedef struct {
    int id;
    int x, y;      /* 当前起点坐标 */
    int tx, ty;    /* 执行意图后的目标坐标（若 intent=='W' 则 tx==x, ty==y） */
    char intent;   /* 'F' 或 'W' */
} Car;
```

实现仲裁函数 `void arbitrate(const Car cars[2], char actions[2])`，规则如下：
1. 原意图为 `'W'` 的车，最终动作仍为 `'W'`；
2. 若车 `i` 意图 `'F'`，且其目标格 `(tx, ty)` 恰好是另一辆车的**当前起点** `(other.x, other.y)`（尾随或迎面对换），则车 `i` 必须改为 `'W'`；
3. 若两车都意图 `'F'` 且目标格相同（争抢同一空位），`id` **较小**的车保留 `'F'`，`id` **较大**的车改为 `'W'`（注意：按 `cars[i].id` 比较，不要按数组下标 `0` 和 `1` 比较！）。

读入两辆车的 `id x y tx ty intent`，输出 `actions[0] actions[1]`。

**样例**

| 样例输入（两行分别对应 `cars[0]` 和 `cars[1]`） | 样例输出 | 说明 |
| :--- | :--- | :--- |
| `20 1 1 2 1 F` / `10 3 1 2 1 F` | `W F` | 争抢空位 `(2,1)`，`id=10` 优先于 `id=20` |
| `1 1 1 2 1 F` / `2 2 1 3 1 F` | `W F` | `id=1` 尾随进入 `id=2` 起点，必须等待 |
| `1 1 1 2 1 F` / `2 2 1 1 1 F` | `W W` | 迎面对换，双双等待 |
| `1 1 1 2 1 F` / `2 1 2 2 2 F` | `F F` | 平行前进，互不冲突 |

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L11-P1.c</code>）</summary>

源文件：[`solutions/L11-P1.c`](solutions/L11-P1.c)

```c
/* L11-P1: 双车目标格冲突仲裁器 (按同步起点占位 + 实体 ID 优先) */
#include <stdio.h>

typedef struct {
    int id;
    int x, y;
    int tx, ty;
    char intent;
} Car;

void arbitrate(const Car cars[2], char actions[2]) {
    actions[0] = (cars[0].intent == 'F') ? 'F' : 'W';
    actions[1] = (cars[1].intent == 'F') ? 'F' : 'W';

    /* 规则 2: 若目标格为另一辆车的 tick 起点，则必须等待 (含尾随与迎面对换) */
    if (actions[0] == 'F' &&
        cars[0].tx == cars[1].x && cars[0].ty == cars[1].y) {
        actions[0] = 'W';
    }
    if (actions[1] == 'F' &&
        cars[1].tx == cars[0].x && cars[1].ty == cars[0].y) {
        actions[1] = 'W';
    }

    /* 规则 3: 两车都意图前进到同一空位，id 较小者优先 */
    if (actions[0] == 'F' && actions[1] == 'F' &&
        cars[0].tx == cars[1].tx && cars[0].ty == cars[1].ty) {
        if (cars[0].id < cars[1].id) {
            actions[1] = 'W';
        } else {
            actions[0] = 'W';
        }
    }
}

int main(void) {
    Car cars[2];
    for (int i = 0; i < 2; ++i) {
        if (scanf("%d %d %d %d %d %c",
                  &cars[i].id, &cars[i].x, &cars[i].y,
                  &cars[i].tx, &cars[i].ty, &cars[i].intent) != 6) {
            return 1;
        }
    }

    char actions[2];
    arbitrate(cars, actions);
    printf("%c %c\n", actions[0], actions[1]);
    return 0;
}
```
</details>
---

#### L11-P2 · 会议室预订冲突全面排查 `★★ 综合应用`

**题目描述**  
输入 `n`（`1 <= n <= 20`）条会议室预订记录，每条包含 `id start end`（保证 `id` 互不相同，时间区间左闭右开 `[start, end)`，且 `start < end`）。  
请找出所有存在时间冲突的预订对（提示：两个左闭右开区间重叠当且仅当 `a.start < b.end && b.start < a.end`），每对冲突按 `较小id 较大id` 格式输出；若有多对冲突，按 `较小id` 升序（相同时按 `较大id` 升序）输出；若完全无冲突，输出 `NO CONFLICT`。

**样例**

样例输入：
```text
4
103 10 12
101 9 11
104 12 14
102 11 13
```
样例输出：
```text
101 103
102 103
102 104
```
（提示：`[10,12)` 与 `[12,14)` 端点相接不算冲突。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L11-P2.c</code>）</summary>

源文件：[`solutions/L11-P2.c`](solutions/L11-P2.c)

```c
/* L11-P2: 会议室预订冲突全面排查 */
#include <stdio.h>

typedef struct {
    int id;
    int start;
    int end;
} Booking;

typedef struct {
    int a;
    int b;
} Pair;

static int conflicts(const Booking *x, const Booking *y) {
    return (x->start < y->end) && (y->start < x->end);
}

int main(void) {
    int n = 0;
    Booking list[20];
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d", &list[i].id, &list[i].start, &list[i].end) != 3) {
            return 1;
        }
    }

    Pair pairs[200];
    int pcount = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (conflicts(&list[i], &list[j])) {
                int lo = (list[i].id < list[j].id) ? list[i].id : list[j].id;
                int hi = (list[i].id < list[j].id) ? list[j].id : list[i].id;
                pairs[pcount].a = lo;
                pairs[pcount].b = hi;
                ++pcount;
            }
        }
    }

    if (pcount == 0) {
        printf("NO CONFLICT\n");
        return 0;
    }

    /* 简单选择排序：按 (a, b) 字典序升序排列 */
    for (int i = 0; i < pcount; ++i) {
        int best = i;
        for (int j = i + 1; j < pcount; ++j) {
            if (pairs[j].a < pairs[best].a ||
                (pairs[j].a == pairs[best].a && pairs[j].b < pairs[best].b)) {
                best = j;
            }
        }
        if (best != i) {
            Pair tmp = pairs[i];
            pairs[i] = pairs[best];
            pairs[best] = tmp;
        }
    }

    for (int i = 0; i < pcount; ++i) {
        printf("%d %d\n", pairs[i].a, pairs[i].b);
    }
    return 0;
}
```
</details>
---

#### L11-P3 · 一维元胞自动机（同步演化与双缓冲实验） `★★★ 思维挑战`

**题目描述**  
一行有 `n`（`3 <= n <= 40`）个细胞排成直线，初始状态为 `0`（休眠）或 `1`（活跃），随后演化 `T` 步（`1 <= T <= 20`）。每一步，**所有细胞依据上一步的状态同时更新**：
- 超出左右边界的虚拟邻居恒视为 `0`；
- 细胞 `i` 的下一状态 = `left ^ right`（即左邻居和右邻居**恰好有一个**为 `1` 时变为 `1`，否则为 `0`）。

请使用 `cur[]` 和 `next[]` 双缓冲实现同步演化，依次输出第 `1` 步到第 `T` 步的图案（`1` 输出 `'#'`，`0` 输出 `'.'`）。

**样例**

样例输入：
```text
5 2
00100
```
样例输出：
```text
.#.#.
#...#
```

<details>
<summary>思考提示（Hint）</summary>

1. 第 1 步：`00100` 的每个位置左右异或后是 `0^0=0, 0^1=1, 0^0=0, 1^0=1, 0^0=0` → `01010`（`.#.#.`）。
2. 第 2 步：`01010` 演化为 `0^1=1, 0^0=0, 1^1=0, 0^0=0, 1^0=1` → `10001`（`#...#`）。
3. **对比实验**：把 `next[]` 删掉，直接在 `cur[]` 上原地计算，看看同样的 `00100` 第 1 步会错成什么样子！再用 `n = 31, T = 15`、中间放一个 `1` 跑一遍，看看屏幕会出现什么惊人的分形图案（谢尔宾斯基三角形）！
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L11-P3.c</code>）</summary>

源文件：[`solutions/L11-P3.c`](solutions/L11-P3.c)

```c
/* L11-P3: 一维元胞自动机 (同步演化 + 双缓冲) */
#include <stdio.h>

int main(void) {
    int n = 0, T = 0;
    char init_str[64];
    int cur[40];
    int next[40];

    if (scanf("%d %d", &n, &T) != 2 || n < 3 || n > 40 || T < 1 || T > 20) {
        return 1;
    }
    if (scanf("%63s", init_str) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        cur[i] = (init_str[i] == '1') ? 1 : 0;
    }

    for (int step = 0; step < T; ++step) {
        for (int i = 0; i < n; ++i) {
            int left = (i > 0) ? cur[i - 1] : 0;
            int right = (i + 1 < n) ? cur[i + 1] : 0;
            next[i] = left ^ right;
        }
        for (int i = 0; i < n; ++i) {
            cur[i] = next[i];
            putchar(cur[i] ? '#' : '.');
        }
        putchar('\n');
    }
    return 0;
}
```
</details>
---

## L12 · 闭环日 · Loop Day

> **知识点边界**：全课程 `L01`–`L11` 综合复盘，涵盖跨概念代码阅读、复合 Bug 定位与最小反例构造、回归测试与不变量、以及 C 与 Python 的工程分工（适配 A7 代码口试与 A8 个人反思）。

### 一、概念单项选择题

**L12-Q1.** 阅读下面跨概念代码片段，程序的输出结果是：

```c
typedef struct {
    int val;
    unsigned flags;
} Node;

void update(Node *p) {
    if (p->val / 10 >= 5) {
        p->flags |= 2u;
    }
    p->val %= 10;
}

int main(void) {
    Node n = {58, 1u};
    update(&n);
    printf("%d %u\n", n.val, n.flags);
    return 0;
}
```

- A. `58 1`
- B. `8 2`
- C. `8 3`
- D. `5 3`

<details>
<summary>查看答案与解析</summary>

**答案：C**  
综合考查结构体指针、整数除法与位掩码：`58 / 10 == 5 >= 5` 为真，故 `p->flags |= 2u` 将 `1u | 2u` 更新为 `3u`；随后 `58 % 10` 把 `n.val` 更新为 `8`。
</details>

---

**L12-Q2.** 某 300 行的程序在运行长达 500 步的仿真输入时，在第 480 步输出了异常结果。以下哪一种调试策略最符合工程闭环方法？

- A. 随机改几行代码再重跑 500 步看报错是否消失
- B. 构造一个仅需 2～3 步就能稳定复现同一故障的**最小边界输入**，先写出预期值，再定位第一处实际值偏离预期的位置
- C. 把 300 行代码全部删掉重写
- D. 只要前 100 步没报错就忽略第 480 步的异常

<details>
<summary>查看答案与解析</summary>

**答案：B**  
缩小复现样本（Minimal Reproducible Example）能剥离无关干扰，让你在秒级时间内看清触发错误的本质条件，同时该小样例本身还能沉淀为永久的回归测试用例。
</details>

---

**L12-Q3.** 在代码口试（A7）的现场修改环节，你调高了充电退出阈值 `high_thresh`。做完修改重新编译后，除了验证「单次充电停留时间确实变长」，为什么还应当同时验证一个**不应改变的行为**（例如「遇到障碍仍能及时等待」）？

- A. 纯粹为了多跑几个命令凑时间
- B. 确认修改在达成目标的同时，没有意外破坏系统的安全不变量（回归验证）
- C. 因为 C 编译器每次编译必须至少跑两次程序
- D. 只有改了头文件才需要这样做

<details>
<summary>查看答案与解析</summary>

**答案：B**  
优秀的改动验证由两部分组成：**预期变化（expected delta）**和**保持不变的底线（preserved invariant）**，缺一不可。
</details>

---

**L12-Q4.** 在一个包含「毫秒级实时控制核心 + 离线 CSV 日志统计与绘图」的系统中，常用 C 编写核心控制器、用 Python 编写分析工具。下列解释最准确的是：

- A. Python 不能做加减乘除，C 不能读写文本文件
- B. C 提供显式的数据类型、可控的内存布局与高确定性执行效率，适合底层核心循环；Python 文本处理与数据生态丰富、原型迭代快，适合外围实验与分析，两者通过清晰的数据协议解耦
- C. 因为 C 语言没有数组，必须靠 Python 处理数组
- D. Python 程序永远比 C 程序运行更快

<details>
<summary>查看答案与解析</summary>

**答案：B**  
工具选择服从问题特征。理解不同语言的抽象层级与取舍，并通过简洁稳定的接口（如 CSV / 标准输入输出）把它们粘合起来，是工程化编程的关键视角。
</details>

---

### 二、课外编程练习

#### L12-P1 · 综合排错诊所：捕捉 4 处经典复合 Bug `★ 基础巩固`

**题目描述**  
下面是一段用于统计班级成绩的程序，它本应实现：
1. 计算 `n` 位同学的整数平均分（`0..100`）；
2. 统计**严格大于**平均分的人数；
3. 计算及格率（分数 `>= 60` 的人数占总人数的整数百分比，向零截断）；
4. 用状态位掩码记录：`bit 0`（`1u`）表示存在满分 100 分，`bit 1`（`2u`）表示存在不及格（`< 60`）。

但代码中埋藏了 **4 处贯穿本学期的经典 Bug**：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {100, 80, 70, 50, 50};
    int n = 5;
    int sum = 0;
    int pass_count = 0;
    int above_avg = 0;
    unsigned flags = 0u;

    for (int i = 0; i <= n; ++i) {        /* 仔细检查！ */
        sum += scores[i];
        if (scores[i] >= 60) ++pass_count;
        if (scores[i] = 100) flags = 1u;  /* 仔细检查！ */
        if (scores[i] < 60)  flags = 2u;  /* 仔细检查！ */
    }

    int avg = sum / n;
    for (int i = 0; i < n; ++i) {
        if (scores[i] > avg) ++above_avg;
    }

    int pass_pct = pass_count / n * 100;  /* 仔细检查！ */
    printf("avg=%d above=%d pass_pct=%d%% flags=0x%02X\n",
           avg, above_avg, pass_pct, flags);
    return 0;
}
```

**你的任务**：
1. 把代码复制到 OneCompiler，先**不运行**，手工找出全部 4 处 Bug 并用中文写清成因；
2. 预测修复后对 `{100, 80, 70, 50, 50}` 的正确输出；
3. 在 OneCompiler 修复并运行验证，再额外用 `{100, 55}`（既有满分又有不及格）验证 `flags` 是否为 `0x03`。

<details>
<summary>参考核对（请先独立排查再展开）</summary>

4 处 Bug 分别是：
1. **数组越界**：`i <= n` 应为 `i < n`（L04）；
2. **赋值误作比较**：`if (scores[i] = 100)` 把每个元素都改成了 `100` 且恒为真，应为 `==`（L02/L03）；
3. **标志位覆盖而非置位**：`flags = 1u` / `flags = 2u` 会抹掉之前已置的标志位，应改为 `flags |= 1u` 和 `flags |= 2u`（L08）；
4. **整数除法截断**：`pass_count / n * 100` 先做整除变 `0`，应改为 `pass_count * 100 / n`（L01）。

修复后，对 `{100, 80, 70, 50, 50}`：`sum=350`, `avg=70`, `above=2`（100 和 80）, `pass_count=3`, `pass_pct=60%`, `flags=0x03`（既有 100 又有 <60）。  
正确输出：`avg=70 above=2 pass_pct=60% flags=0x03`。
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L12-P1.c</code>）</summary>

源文件：[`solutions/L12-P1.c`](solutions/L12-P1.c)

```c
/* L12-P1: 综合排错诊所 (4 处经典复合 Bug 的修复版) */
#include <stdio.h>

static void analyze_scores(const int scores[], int n) {
    int sum = 0;
    int pass_count = 0;
    int above_avg = 0;
    unsigned flags = 0u;

    for (int i = 0; i < n; ++i) {           /* 修复 1: i < n 避免越界 */
        sum += scores[i];
        if (scores[i] >= 60) ++pass_count;
        if (scores[i] == 100) flags |= 1u;  /* 修复 2 & 3: == 比较，|= 置位 */
        if (scores[i] < 60)   flags |= 2u;  /* 修复 3: |= 置位不覆盖已有标志 */
    }

    int avg = sum / n;
    for (int i = 0; i < n; ++i) {
        if (scores[i] > avg) ++above_avg;
    }

    int pass_pct = pass_count * 100 / n;    /* 修复 4: 先乘 100 再整除 */
    printf("avg=%d above=%d pass_pct=%d%% flags=0x%02X\n",
           avg, above_avg, pass_pct, flags);
}

int main(void) {
    int case1[5] = {100, 80, 70, 50, 50};
    int case2[2] = {100, 55};

    analyze_scores(case1, 5);
    analyze_scores(case2, 2);
    return 0;
}
```
</details>
---

#### L12-P2 · 微型命令行成绩分析器 `★★ 综合应用`

**题目描述**  
综合运用结构体、数组、函数与位掩码，从零编写一个小型成绩分析程序：
- 输入学生人数 `n`（`1 <= n <= 30`），随后 `n` 行每行输入 `id s1 s2 s3`（学号及三门课程整数成绩 `0..100`）；
- 为每位学生计算整数平均分 `avg = (s1 + s2 + s3) / 3`，并计算无符号标志字 `flags`：
  - `bit 0` (`1u`)：存在任意一科 `< 60`（需补考）；
  - `bit 1` (`2u`)：平均分 `>= 90`（优秀）；
  - `bit 2` (`4u`)：三门均 `>= 80`（均衡良好）。
- 按 CSV 格式输出表头 `id,avg,flags` 及每位学生的一行记录（`flags` 用 `0x%02X`）；
- 最后一行输出全班汇总：`SUMMARY,fail_students=<需补考人数>,top_id=<平均分最高者学号>`（平均分并列时取 `id` **较小**者）。

**样例**

样例输入：
```text
3
202 90 92 88
201 95 95 50
203 90 90 90
```
样例输出：
```text
id,avg,flags
202,90,0x06
201,80,0x01
203,90,0x06
SUMMARY,fail_students=1,top_id=202
```
（学号 `202` 与 `203` 平均分均为 `90`，且三科均 `>= 80`，故 `flags = 2u | 4u = 0x06`；最高分并列取较小 `id = 202`。）

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L12-P2.c</code>）</summary>

源文件：[`solutions/L12-P2.c`](solutions/L12-P2.c)

```c
/* L12-P2: 微型命令行成绩分析器 (结构体 + 数组 + 位掩码 + CSV 输出) */
#include <stdio.h>

#define FLAG_FAIL (1u << 0)
#define FLAG_HIGH (1u << 1)
#define FLAG_BAL  (1u << 2)

typedef struct {
    int id;
    int s1, s2, s3;
    int avg;
    unsigned flags;
} Student;

static void compute_student(Student *st) {
    st->avg = (st->s1 + st->s2 + st->s3) / 3;
    st->flags = 0u;
    if (st->s1 < 60 || st->s2 < 60 || st->s3 < 60) {
        st->flags |= FLAG_FAIL;
    }
    if (st->avg >= 90) {
        st->flags |= FLAG_HIGH;
    }
    if (st->s1 >= 80 && st->s2 >= 80 && st->s3 >= 80) {
        st->flags |= FLAG_BAL;
    }
}

int main(void) {
    int n = 0;
    Student list[30];
    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d %d",
                  &list[i].id, &list[i].s1, &list[i].s2, &list[i].s3) != 4) {
            return 1;
        }
        compute_student(&list[i]);
    }

    printf("id,avg,flags\n");
    int fail_students = 0;
    int top_idx = 0;

    for (int i = 0; i < n; ++i) {
        printf("%d,%d,0x%02X\n", list[i].id, list[i].avg, list[i].flags);
        if ((list[i].flags & FLAG_FAIL) != 0u) {
            ++fail_students;
        }
        if (list[i].avg > list[top_idx].avg ||
            (list[i].avg == list[top_idx].avg && list[i].id < list[top_idx].id)) {
            top_idx = i;
        }
    }

    printf("SUMMARY,fail_students=%d,top_id=%d\n",
           fail_students, list[top_idx].id);
    return 0;
}
```
</details>
---

#### L12-P3 · 带不变量自检的单部电梯模拟器 `★★★ 思维挑战`

**题目描述**  
为 10 层写字楼（楼层 `1..10`）编写一个小型离散时间（tick）电梯仿真器：
- 电梯状态用 `enum { EL_IDLE, EL_UP, EL_DOWN }` 表示，初始位于第 `1` 层、`EL_IDLE`；
- 读入 `k`（`1 <= k <= 10`）个按时间顺序到达的目标楼层请求（简单起见，假设都在 `tick 0` 进入固定容量 FIFO 队列）；
- 按「一次服务当前队首目标」规则逐 tick 推进：
  - 若当前无目标，从队列取出下一个目标楼层；队列为空则保持 `EL_IDLE` 并结束仿真；
  - 若 `floor < target`：状态 `EL_UP`，动作 `'U'`，本拍结束后 `floor++`；
  - 若 `floor > target`：状态 `EL_DOWN`，动作 `'D'`，本拍结束后 `floor--`；
  - 若 `floor == target`：停靠开门动作 `'O'`，当前目标完成，准备下一拍接新目标。
- **工程化要求**：每拍输出一行 CSV 日志 `tick,floor,target,action`，并且在每一拍末尾调用一次不变量检查函数 `check_invariants(&el)`，验证：
  1. `1 <= el.floor && el.floor <= 10`；
  2. 执行 `'O'` 时必须满足 `el.floor == el.target`；
  3. 若检查失败，向 `stderr` 打印诊断错误并中止。

**样例**

样例输入：
```text
2
3 1
```
样例输出：
```text
tick,floor,target,action
0,1,3,U
1,2,3,U
2,3,3,O
3,3,1,D
4,2,1,D
5,1,1,O
```

<details>
<summary>思考提示（Hint）</summary>

完成后可以试着做两个进阶思考（类似 A7 口试的「预测 → 修改 → 验证」）：
1. 如果输入连续两个相同楼层（如 `3 3`）或起点就是目标（如 `1`），你的模拟器会怎样输出？是否会触发死循环或漏开门？
2. 如果改用「顺路捎带（SCAN）」策略（例如去 5 楼的途中如果 3 楼也有请求就先停一下），需要把 FIFO 队列换成什么数据结构？（提示：10 个楼层正好可以用一个 `unsigned` 位掩码 `pending_floors` 表示！）
</details>

<details>
<summary>参考解答（C99，已通过编译与测试 · <code>solutions/L12-P3.c</code>）</summary>

源文件：[`solutions/L12-P3.c`](solutions/L12-P3.c)

```c
/* L12-P3: 带不变量自检的单部电梯模拟器 */
#include <stdio.h>

#define EL_MIN_FLOOR 1
#define EL_MAX_FLOOR 10
#define EL_Q_CAP 10

typedef enum {
    EL_IDLE,
    EL_UP,
    EL_DOWN
} ElevatorState;

typedef struct {
    int floor;
    int target;
    int has_target;
    ElevatorState state;
    char last_action;
} Elevator;

typedef struct {
    int floors[EL_Q_CAP];
    int head;
    int count;
} FloorQueue;

static void fq_init(FloorQueue *q) {
    q->head = 0;
    q->count = 0;
}

static int fq_push(FloorQueue *q, int f) {
    if (q->count >= EL_Q_CAP || f < EL_MIN_FLOOR || f > EL_MAX_FLOOR) {
        return 0;
    }
    q->floors[(q->head + q->count) % EL_Q_CAP] = f;
    q->count += 1;
    return 1;
}

static int fq_pop(FloorQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->floors[q->head];
    q->head = (q->head + 1) % EL_Q_CAP;
    q->count -= 1;
    return 1;
}

static int check_invariants(const Elevator *el) {
    if (el->floor < EL_MIN_FLOOR || el->floor > EL_MAX_FLOOR) {
        fprintf(stderr, "INVARIANT ERROR: floor=%d out of range\n", el->floor);
        return 0;
    }
    if (el->last_action == 'O' && el->floor != el->target) {
        fprintf(stderr, "INVARIANT ERROR: opened at %d != target %d\n",
                el->floor, el->target);
        return 0;
    }
    return 1;
}

int main(void) {
    int k = 0;
    if (scanf("%d", &k) != 1 || k < 1 || k > EL_Q_CAP) {
        return 1;
    }

    FloorQueue q;
    fq_init(&q);
    for (int i = 0; i < k; ++i) {
        int f = 0;
        if (scanf("%d", &f) != 1 || !fq_push(&q, f)) {
            fprintf(stderr, "INVALID REQUEST\n");
            return 1;
        }
    }

    Elevator el = {1, 1, 0, EL_IDLE, 'I'};
    printf("tick,floor,target,action\n");

    int tick = 0;
    while (1) {
        if (!el.has_target) {
            if (!fq_pop(&q, &el.target)) {
                el.state = EL_IDLE;
                break;
            }
            el.has_target = 1;
        }

        if (el.floor < el.target) {
            el.state = EL_UP;
            el.last_action = 'U';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.floor += 1;
        } else if (el.floor > el.target) {
            el.state = EL_DOWN;
            el.last_action = 'D';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.floor -= 1;
        } else {
            el.state = EL_IDLE;
            el.last_action = 'O';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.has_target = 0;
        }

        if (!check_invariants(&el)) {
            return 2;
        }
        ++tick;
    }
    return 0;
}
```
</details>
