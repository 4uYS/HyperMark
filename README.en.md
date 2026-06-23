# HyperMark

> A more powerful markup language than Markdown

<div align="center">

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Zero Dependencies](https://img.shields.io/badge/Dependencies-0-green.svg)]()
[![Version](https://img.shields.io/badge/Version-v1.0-orange.svg)]()

[English](README.en.md) | [中文](README.md)

</div>

---

## 📖 Introduction

HyperMark is an enhanced Markdown parser implemented in pure C with zero third-party library dependencies. Building on standard Markdown, it adds features like enhanced tables, built-in charts, math formulas, custom components, and variable templates, transforming Markdown from a simple text markup language into a powerful document creation tool.

### Why Choose HyperMark?

- 🚀 **Blazing Fast**: Pure C implementation, much faster than JavaScript/Python parsers
- 📦 **Zero Dependencies**: Single-file compilation, no third-party libraries required
- 🎨 **Ready to Use**: Generated HTML includes all styles, can be opened directly in browser
- 🔧 **Feature-Rich**: Tables, charts, formulas, components, variables - all in one
- 💻 **Cross-Platform**: Supports Windows, Linux, and macOS

---

## ✨ Features

### 🎯 Core Features

| Feature | Description |
|---------|-------------|
| **Pure C Implementation** | Zero dependencies, single-file compile, small size, fast speed |
| **Fully Compatible** | 100% compatible with standard Markdown syntax, seamless migration |
| **Single File Output** | Generated HTML includes all styles and scripts, ready to open |
| **Cross-Platform** | Supports Windows, Linux, and macOS |
| **Lightweight** | Executable file is only ~100KB |

### 🚀 Enhanced Features

| Feature | Description |
|---------|-------------|
| 📊 **Built-in Charts** | Generate bar, line, and pie charts without code (pure SVG) |
| 🎨 **Enhanced Tables** | Cell color markers, merge markers for more intuitive tables |
| 📐 **Math Formulas** | LaTeX-style syntax, supports fractions, roots, Greek letters, sums, integrals, etc. |
| 🎯 **Custom Components** | Cards, callouts (5 types), tabs, collapsible panels |
| 🔧 **Variables & Templates** | Define variables, reuse content, improve document maintainability |
| 🎭 **Theme System** | Beautiful default styles built-in, custom themes coming soon |

---

## 📦 Quick Start

### Compilation

#### Windows (MinGW)

```bash
build.bat
```

Or compile manually:

```bash
gcc -O2 -Wall -std=c99 -o hypermark.exe src\main.c src\hypermark.c -lm
```

#### Linux / macOS

```bash
make
```

Or compile manually:

```bash
gcc -O2 -Wall -std=c99 -o hypermark src/main.c src/hypermark.c -lm
```

### Usage

```bash
# Basic usage (outputs to .html file with same name)
hypermark input.md

# Specify output file
hypermark input.md output.html

# Or use -o option
hypermark -o output.html input.md

# View help
hypermark --help

# View version
hypermark --version
```

### Quick Demo

```bash
# After compilation, run the demo
./hypermark examples/full-demo.md -o demo.html

# Open demo.html in your browser to see the results
```

---

## 📖 Syntax Examples

### 1. Enhanced Tables

Support cell color markers to make data more intuitive:

```markdown
| Task | Status | Assignee | Progress |
|------|--------|----------|----------|
| Project Design | {green}Completed | Zhang San | 100% |
| Development | {yellow}In Progress | Li Si | 75% |
| Testing | {orange}Pending | Wang Wu | 0% |
| Deployment | {gray}Not Started | Zhao Liu | 0% |
```

**Supported Colors**: `{red}` `{orange}` `{yellow}` `{green}` `{blue}` `{purple}` `{gray}`

### 2. Built-in Charts

Generate professional charts with simple configuration, no coding required:

#### Bar Chart

```markdown
```chart
type: bar
title: Monthly Sales
x-axis: Jan, Feb, Mar, Apr, May, Jun
data: 120, 200, 150, 180, 220, 250
```
```

#### Multi-Series Comparison

```markdown
```chart
type: bar
title: Quarterly Performance by Department
x-axis: Q1, Q2, Q3, Q4
series:
  Sales: 300, 450, 400, 500
  Engineering: 200, 350, 380, 420
  Marketing: 150, 280, 320, 380
```
```

#### Line Chart

```markdown
```chart
type: line
title: Website Traffic Trend
x-axis: Mon, Tue, Wed, Thu, Fri, Sat, Sun
data: 1200, 1500, 1800, 1600, 2000, 2500, 2200
```
```

#### Pie Chart

```markdown
```chart
type: pie
title: Traffic Source Distribution
data:
  Direct: 35
  Search Engine: 40
  Social Media: 15
  Referral: 10
```
```

### 3. Math Formulas

Supports LaTeX-style math formula syntax:

```markdown
Inline formula: $a^2 + b^2 = c^2$

Block formula:
$$
\sum_{i=1}^{n} i = \frac{n(n+1)}{2}
$$

Integral formula:
$$
\int_{0}^{\infty} e^{-x^2} dx = \frac{\sqrt{\pi}}{2}
$$

Binomial theorem:
$$
(a+b)^n = \sum_{k=0}^{n} \binom{n}{k} a^{n-k} b^k
$$
```

**Supported Features**:
- Superscript `^` and subscript `_`
- Fractions `\frac{a}{b}`
- Square roots `\sqrt{x}`, `\sqrt[n]{x}`
- Summation `\sum`, product `\prod`, integral `\int`
- Limits `\lim_{x \to \infty}`
- Greek letters `\alpha` ~ `\omega`
- Common symbols `\leq` `\geq` `\neq` `\approx` `\pm` `\times` `\div` etc.

### 4. Custom Components

#### Card Component

```markdown
:::card Welcome to HyperMark
This is a powerful Markdown enhancement tool.

- ✅ Enhanced Tables
- ✅ Built-in Charts
- ✅ Math Formulas
- ✅ Custom Components
:::
```

#### Callout Components

```markdown
:::tip
This is a tip callout for displaying hint information.
:::

:::note
This is a note callout for displaying important information.
:::

:::warning
This is a warning callout for displaying warning information.
:::

:::danger
This is a danger callout for displaying danger warnings.
:::

:::success
This is a success callout for indicating successful operations.
:::
```

#### Tabs Component

```markdown
:::tabs
:::tab Introduction
This is the content of tab 1.
:::
:::tab Installation
This is the content of tab 2.
:::
:::tab Usage
This is the content of tab 3.
:::
:::
```

#### Collapsible Panel

```markdown
:::collapse Click to expand more content
Here is the collapsed content, which can be used for detailed descriptions or secondary information.
:::
```

### 5. Variables & Templates

Define variables and reuse them to make documents more maintainable:

```markdown
@var product = HyperMark
@var version = v1.0
@var author = Ai Zhe Teng Lab

# {{ product }} {{ version }}

Welcome to {{ product }}! This project is developed by {{ author }}.

## Product Features

- Product Name: {{ product }}
- Current Version: {{ version }}
- Development Team: {{ author }}
```

**Built-in Variables**:
- `{{ date }}` - Current date
- `{{ time }}` - Current time
- `{{ datetime }}` - Current date and time
- `{{ year }}` - Current year

---

## 📁 Project Structure

```
HyperMark/
├── src/                    # Source code directory
│   ├── hypermark.h         # Header file (data structures and function declarations)
│   ├── hypermark.c         # Core implementation (parser and renderer)
│   └── main.c              # Main entry point (command-line argument parsing)
├── docs/                   # Documentation directory
│   └── SYNTAX.md           # Complete syntax specification document
├── examples/               # Example files
│   ├── basic.md            # Basic syntax examples
│   ├── table.md            # Enhanced table examples
│   ├── chart.md            # Chart examples (bar, line, pie)
│   ├── math.md             # Math formula examples
│   ├── components.md       # Custom component examples
│   ├── variables.md        # Variables and templates examples
│   └── full-demo.md        # Full feature demo
├── build.bat               # Windows compilation script (MinGW)
├── Makefile                # Linux/Mac compilation script
├── .gitignore              # Git ignore file
├── README.md               # Chinese documentation
└── README.en.md            # English documentation
```

---

## 📚 Documentation

- [Syntax Specification](docs/SYNTAX.md) - Complete HyperMark syntax documentation
- [Example Files](examples/) - Example files for various features
- [Full Demo](examples/full-demo.md) - Complete demo showcasing all features

---

## 🛠️ Technical Implementation

### Tech Stack

- **Language**: C99 standard
- **Dependencies**: Zero third-party libraries, only standard C library
- **Charts**: Pure SVG implementation, no JavaScript or external libraries required
- **Math Formulas**: Unicode + HTML/CSS hybrid implementation, no MathJax needed
- **Output**: Single-file HTML with all inline styles and scripts

### Architecture Design

```
Input Text → Preprocessing (variable substitution) → Block Parsing → Inline Parsing → HTML Rendering → Output
```

### Performance Characteristics

- **Low Memory Usage**: Dynamic output buffer allocation, on-demand usage
- **Fast Parsing**: Single-pass scanning, linear time complexity
- **Zero Dependencies**: No external libraries required, highly portable

---

## 📋 Roadmap

### v1.1 Planned

- [ ] More chart types (scatter, radar, area)
- [ ] Real colspan/rowspan implementation for tables
- [ ] Nested list support
- [ ] Code syntax highlighting
- [ ] Automatic table of contents (TOC)

### v1.2 Planned

- [ ] More custom components
- [ ] Theme system (support theme switching)
- [ ] Template feature improvement
- [ ] More math formula support

### v2.0 Planned

- [ ] Plugin system
- [ ] Custom extension syntax
- [ ] Multi-format output support (PDF, EPUB, etc.)
- [ ] Editor integration

---

## 🤝 Contributing

Issues and Pull Requests are welcome!

### How to Contribute

1. Fork this repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Reporting Issues

If you find bugs or have feature suggestions, please submit them in [Issues](https://github.com/4uYS/HyperMark/issues).

---

## ❓ FAQ

### Q: What's the difference between HyperMark and standard Markdown?

A: HyperMark is fully compatible with standard Markdown, and adds features like enhanced tables, built-in charts, math formulas, custom components, and variable templates on top. You can parse existing Markdown files directly with HyperMark without any modifications.

### Q: Do I need additional CSS or JS files for the generated HTML?

A: No. HyperMark generates HTML that includes all inline styles and necessary scripts. It's a complete single file that can be opened directly in a browser.

### Q: What chart types are supported?

A: Currently supports bar charts (single/multi-series), line charts (single/multi-series), and pie charts. More chart types will be added in the future.

### Q: Does the math formula support full LaTeX syntax?

A: Currently supports common math formula syntax, including superscripts/subscripts, fractions, roots, summations, integrals, Greek letters, common symbols, etc. Complex formulas may have limitations, but it meets most daily use cases.

### Q: On which platforms can it run?

A: HyperMark is written in standard C and can be compiled and run on Windows, Linux, macOS, and other platforms.

---

## 📄 License

MIT License

---

<div align="center">

**Made with ❤️ by Ai Zhe Teng Lab**

*Focused on creating interesting and practical tech projects*

</div>
