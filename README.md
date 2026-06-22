# HyperMark

> 比 Markdown 更强大的标记语言

<div align="center">

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Zero Dependencies](https://img.shields.io/badge/Dependencies-0-green.svg)]()
[![Version](https://img.shields.io/badge/Version-v1.0-orange.svg)]()

[English](README.en.md) | [中文](README.md)

</div>

---

## 📖 项目简介

HyperMark 是一个增强版的 Markdown 解析器，用纯 C 语言实现，零第三方库依赖。它在标准 Markdown 的基础上，增加了表格增强、内置图表、数学公式、自定义组件、变量模板等功能，让 Markdown 不再只是简单的文本标记语言，而是成为一个强大的文档创作工具。

### 为什么选择 HyperMark？

- 🚀 **极速解析**：纯 C 实现，解析速度远超 JavaScript/Python 实现
- 📦 **零依赖**：单文件编译，不依赖任何第三方库
- 🎨 **即开即用**：生成的 HTML 包含所有样式，可直接在浏览器打开
- 🔧 **功能丰富**：表格、图表、公式、组件、变量，一站式解决
- 💻 **跨平台**：支持 Windows、Linux、macOS

---

## ✨ 特性

### 🎯 核心特性

| 特性 | 说明 |
|------|------|
| **纯 C 实现** | 零依赖，单文件编译，体积小，速度快 |
| **完全兼容** | 100% 兼容标准 Markdown 语法，无缝迁移 |
| **单文件输出** | 生成的 HTML 包含所有样式和脚本，可直接打开 |
| **跨平台** | 支持 Windows、Linux、macOS |
| **轻量级** | 可执行文件仅 ~100KB |

### 🚀 增强功能

| 功能 | 说明 |
|------|------|
| 📊 **内置图表** | 不用写代码，直接生成柱状图、折线图、饼图（纯 SVG 实现） |
| 🎨 **表格增强** | 单元格颜色标记、合并标记，让表格更直观 |
| 📐 **数学公式** | LaTeX 风格语法，支持分数、根号、希腊字母、求和积分等 |
| 🎯 **自定义组件** | 卡片、提示框（5种类型）、标签页、折叠面板 |
| 🔧 **变量和模板** | 定义变量，重复使用，提高文档可维护性 |
| 🎭 **主题系统** | 内置美观的默认样式，后续支持自定义主题 |

---

## 📦 快速开始

### 编译

#### Windows (MinGW)

```bash
build.bat
```

或者手动编译：

```bash
gcc -O2 -Wall -std=c99 -o hypermark.exe src\main.c src\hypermark.c -lm
```

#### Linux / macOS

```bash
make
```

或者手动编译：

```bash
gcc -O2 -Wall -std=c99 -o hypermark src/main.c src/hypermark.c -lm
```

### 使用

```bash
# 基本用法（输出到同名 .html 文件）
hypermark input.md

# 指定输出文件
hypermark input.md output.html

# 或使用 -o 选项
hypermark -o output.html input.md

# 查看帮助
hypermark --help

# 查看版本
hypermark --version
```

### 快速体验

```bash
# 编译后运行示例
./hypermark examples/full-demo.md -o demo.html

# 在浏览器中打开 demo.html 查看效果
```

---

## 📖 语法示例

### 1. 表格增强

支持单元格颜色标记，让数据更直观：

```markdown
| 任务 | 状态 | 负责人 | 进度 |
|------|------|--------|------|
| 项目设计 | {green}已完成 | 张三 | 100% |
| 开发实现 | {yellow}进行中 | 李四 | 75% |
| 测试验收 | {orange}待开始 | 王五 | 0% |
| 上线部署 | {gray}未开始 | 赵六 | 0% |
```

**支持的颜色**：`{red}` `{orange}` `{yellow}` `{green}` `{blue}` `{purple}` `{gray}`

### 2. 内置图表

不用写代码，用简单的配置就能生成专业图表：

#### 柱状图

```markdown
```chart
type: bar
title: 月度销售额
x-axis: 1月, 2月, 3月, 4月, 5月, 6月
data: 120, 200, 150, 180, 220, 250
```
```

#### 多系列对比图

```markdown
```chart
type: bar
title: 各部门季度业绩对比
x-axis: Q1, Q2, Q3, Q4
series:
  销售部: 300, 450, 400, 500
  技术部: 200, 350, 380, 420
  市场部: 150, 280, 320, 380
```
```

#### 折线图

```markdown
```chart
type: line
title: 网站访问量趋势
x-axis: 周一, 周二, 周三, 周四, 周五, 周六, 周日
data: 1200, 1500, 1800, 1600, 2000, 2500, 2200
```
```

#### 饼图

```markdown
```chart
type: pie
title: 流量来源分布
data:
  直接访问: 35
  搜索引擎: 40
  社交媒体: 15
  外链推荐: 10
```
```

### 3. 数学公式

支持 LaTeX 风格的数学公式语法：

```markdown
行内公式：$a^2 + b^2 = c^2$

块级公式：
$$
\sum_{i=1}^{n} i = \frac{n(n+1)}{2}
$$

积分公式：
$$
\int_{0}^{\infty} e^{-x^2} dx = \frac{\sqrt{\pi}}{2}
$$

二项式定理：
$$
(a+b)^n = \sum_{k=0}^{n} \binom{n}{k} a^{n-k} b^k
$$
```

**支持的功能**：
- 上标 `^` 和下标 `_`
- 分数 `\frac{a}{b}`
- 根号 `\sqrt{x}`、`\sqrt[n]{x}`
- 求和 `\sum`、乘积 `\prod`、积分 `\int`
- 极限 `\lim_{x \to \infty}`
- 希腊字母 `\alpha` ~ `\omega`
- 常用符号 `\leq` `\geq` `\neq` `\approx` `\pm` `\times` `\div` 等

### 4. 自定义组件

#### 卡片组件

```markdown
:::card 欢迎使用 HyperMark
这是一个功能强大的 Markdown 增强工具。

- ✅ 表格增强
- ✅ 内置图表
- ✅ 数学公式
- ✅ 自定义组件
:::
```

#### 提示框组件

```markdown
:::tip
这是一个普通提示框，用于显示提示信息。
:::

:::note
这是一个注意框，用于显示重要信息。
:::

:::warning
这是一个警告框，用于显示警告信息。
:::

:::danger
这是一个危险框，用于显示危险警告。
:::

:::success
这是一个成功框，用于表示操作成功。
:::
```

#### 标签页组件

```markdown
:::tabs
:::tab 简介
这是标签页 1 的内容。
:::
:::tab 安装
这是标签页 2 的内容。
:::
:::tab 使用
这是标签页 3 的内容。
:::
:::
```

#### 折叠面板

```markdown
:::collapse 点击展开更多内容
这里是折叠的内容，可以用来放置详细说明或次要信息。
:::
```

### 5. 变量和模板

定义变量，重复使用，让文档更易维护：

```markdown
@var product = HyperMark
@var version = v1.0
@var author = 爱折腾的实验室

# {{ product }} {{ version }}

欢迎使用 {{ product }}！本项目由 {{ author }} 开发。

## 产品特性

- 产品名称：{{ product }}
- 当前版本：{{ version }}
- 开发团队：{{ author }}
```

**内置变量**：
- `{{ date }}` - 当前日期
- `{{ time }}` - 当前时间
- `{{ datetime }}` - 当前日期时间
- `{{ year }}` - 当前年份

---

## 📁 项目结构

```
HyperMark/
├── src/                    # 源代码目录
│   ├── hypermark.h         # 头文件（数据结构和函数声明）
│   ├── hypermark.c         # 核心实现（解析器和渲染器）
│   └── main.c              # 主程序入口（命令行参数解析）
├── docs/                   # 文档目录
│   └── SYNTAX.md           # 完整语法规范文档
├── examples/               # 示例文件
│   ├── basic.md            # 基础语法示例
│   ├── table.md            # 表格增强示例
│   ├── chart.md            # 图表示例（柱状图、折线图、饼图）
│   ├── math.md             # 数学公式示例
│   ├── components.md       # 自定义组件示例
│   ├── variables.md        # 变量和模板示例
│   └── full-demo.md        # 完整功能演示
├── build.bat               # Windows 编译脚本（MinGW）
├── Makefile                # Linux/Mac 编译脚本
├── .gitignore              # Git 忽略文件
├── README.md               # 中文说明文档
└── README.en.md            # 英文说明文档
```

---

## 📚 文档

- [语法规范](docs/SYNTAX.md) - 完整的 HyperMark 语法说明
- [示例文件](examples/) - 各种功能的示例文件
- [完整演示](examples/full-demo.md) - 展示所有功能的完整示例

---

## 🛠️ 技术实现

### 技术栈

- **语言**：C99 标准
- **依赖**：零第三方库，仅使用标准 C 库
- **图表**：纯 SVG 实现，无需 JavaScript 或外部库
- **数学公式**：Unicode + HTML/CSS 混合实现，无需 MathJax
- **输出**：单文件 HTML，包含所有内联样式和脚本

### 架构设计

```
输入文本 → 预处理（变量替换）→ 块级解析 → 行内解析 → HTML 渲染 → 输出
```

### 性能特点

- **内存占用低**：输出缓冲区动态分配，按需使用
- **解析速度快**：单遍扫描，线性时间复杂度
- **零依赖**：不依赖任何外部库，可移植性强

---

## 📋 路线图

### v1.1 计划

- [ ] 更多图表类型（散点图、雷达图、面积图）
- [ ] 表格真正的 colspan/rowspan 实现
- [ ] 嵌套列表支持
- [ ] 代码高亮支持
- [ ] 目录自动生成（TOC）

### v1.2 计划

- [ ] 更多自定义组件
- [ ] 主题系统（支持切换主题）
- [ ] 模板功能完善
- [ ] 更多数学公式支持

### v2.0 计划

- [ ] 插件系统
- [ ] 自定义扩展语法
- [ ] 多输出格式支持（PDF、EPUB 等）
- [ ] 编辑器集成

---

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

### 贡献方式

1. Fork 本仓库
2. 创建你的特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交你的更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 Pull Request

### 报告问题

如果你发现了 bug 或有新功能建议，请在 [Issues](https://github.com/4uYS/HyperMark/issues) 中提交。

---

## ❓ 常见问题

### Q: HyperMark 和标准 Markdown 有什么区别？

A: HyperMark 完全兼容标准 Markdown，在此基础上增加了表格增强、内置图表、数学公式、自定义组件、变量模板等功能。你可以把现有的 Markdown 文件直接用 HyperMark 解析，不需要做任何修改。

### Q: 生成的 HTML 需要额外的 CSS 或 JS 文件吗？

A: 不需要。HyperMark 生成的 HTML 包含所有内联样式和必要的脚本，是一个完整的单文件，可以直接在浏览器中打开。

### Q: 支持哪些图表类型？

A: 目前支持柱状图（单系列/多系列）、折线图（单系列/多系列）和饼图。后续会增加更多图表类型。

### Q: 数学公式支持完整的 LaTeX 语法吗？

A: 目前支持常用的数学公式语法，包括上标下标、分数、根号、求和、积分、希腊字母、常用符号等。对于复杂的公式，可能有限制，但满足大部分日常使用需求。

### Q: 可以在哪些平台上运行？

A: HyperMark 用标准 C 语言编写，可以在 Windows、Linux、macOS 等平台上编译运行。

---

## 📄 许可证

MIT License

---

<div align="center">

**Made with ❤️ by 爱折腾的实验室**

*专注于创造有趣且实用的技术项目*

</div>
