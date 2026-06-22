# HyperMark

> 比 Markdown 更强大的标记语言

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Zero Dependencies](https://img.shields.io/badge/Dependencies-0-green.svg)]()

HyperMark 是一个增强版的 Markdown 解析器，用纯 C 语言实现，零第三方库依赖。它在标准 Markdown 的基础上，增加了表格增强、内置图表、数学公式、自定义组件、变量模板等功能。

## ✨ 特性

### 🎯 核心特性

- **纯 C 实现**：零依赖，单文件编译，体积小，速度快
- **完全兼容**：100% 兼容标准 Markdown 语法
- **单文件输出**：生成的 HTML 包含所有样式，可直接打开
- **跨平台**：支持 Windows、Linux、macOS

### 🚀 增强功能

| 功能 | 说明 |
|------|------|
| 📊 **内置图表** | 不用写代码，直接生成柱状图、折线图、饼图（纯 SVG） |
| 🎨 **表格增强** | 合并单元格、单元格颜色标记 |
| 📐 **数学公式** | LaTeX 风格语法，支持分数、根号、希腊字母等 |
| 🎯 **自定义组件** | 卡片、提示框、标签页、折叠面板 |
| 🔧 **变量和模板** | 定义变量，重复使用，提高文档可维护性 |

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
# 基本用法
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

## 📖 语法示例

### 表格增强

```markdown
| 任务 | 状态 | 负责人 |
|------|------|--------|
| 项目设计 | {green}已完成 | 张三 |
| 开发实现 | {yellow}进行中 | 李四 |
| 测试验收 | {orange}待开始 | 王五 |
```

### 内置图表

```markdown
```chart
type: bar
title: 月度销售额
x-axis: 1月, 2月, 3月, 4月, 5月, 6月
data: 120, 200, 150, 180, 220, 250
```
```

### 数学公式

```markdown
行内公式：$a^2 + b^2 = c^2$

块级公式：
$$
\sum_{i=1}^{n} i = \frac{n(n+1)}{2}
$$
```

### 自定义组件

```markdown
:::card 欢迎使用 HyperMark

这是一个卡片组件。

- ✅ 表格增强
- ✅ 内置图表
- ✅ 数学公式

:::

:::tip
这是一个提示框。
:::
```

### 变量和模板

```markdown
@var product = HyperMark
@var version = v1.0

# {{ product }} {{ version }}

欢迎使用 {{ product }}！
```

## 📁 项目结构

```
HyperMark/
├── src/
│   ├── hypermark.h      # 头文件
│   ├── hypermark.c      # 核心实现
│   └── main.c           # 主程序入口
├── docs/
│   └── SYNTAX.md        # 语法规范
├── examples/
│   ├── basic.md         # 基础语法示例
│   ├── table.md         # 表格增强示例
│   ├── chart.md         # 图表示例
│   ├── math.md          # 数学公式示例
│   ├── components.md    # 组件示例
│   ├── variables.md     # 变量和模板示例
│   └── full-demo.md     # 完整演示
├── build.bat            # Windows 编译脚本
├── Makefile             # Linux/Mac 编译脚本
└── README.md            # 项目说明
```

## 📚 文档

- [语法规范](docs/SYNTAX.md) - 完整的 HyperMark 语法说明
- [示例文件](examples/) - 各种功能的示例文件

## 🛠️ 技术实现

- **语言**：C99
- **依赖**：零第三方库，仅使用标准 C 库
- **图表**：纯 SVG 实现，无需 JavaScript
- **数学公式**：Unicode + HTML/CSS 混合实现
- **输出**：单文件 HTML，包含所有内联样式

## 📋 路线图

- [ ] 更多图表类型（散点图、雷达图等）
- [ ] 更完善的数学公式支持
- [ ] 表格真正的 colspan/rowspan 实现
- [ ] 嵌套列表支持
- [ ] 更多自定义组件
- [ ] 主题系统
- [ ] 插件系统

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📄 许可证

MIT License

---

**Made with ❤️ by 4uYS**
