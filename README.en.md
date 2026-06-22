# HyperMark

> A more powerful markup language than Markdown

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Zero Dependencies](https://img.shields.io/badge/Dependencies-0-green.svg)]()
[![Version](https://img.shields.io/badge/Version-v1.0-blue.svg)]()

English | [中文](README.md)

---

## 📖 About

HyperMark is an **enhanced Markdown parser** implemented in pure C with zero third-party dependencies. Building on standard Markdown, it adds practical features like enhanced tables, built-in charts, math formulas, custom components, and variable templates — making your documents richer and more expressive.

Whether it's technical documentation, reports, blogs, or presentations, HyperMark helps you create beautiful HTML pages with simple syntax.

### ✨ Key Highlights

- 🚀 **Blazing Fast**: Pure C implementation, single-file compilation, millisecond parsing speed
- 📦 **Zero Dependencies**: No third-party libraries, only standard C library
- 🎨 **Ready to Use**: Generated HTML includes all styles, open directly in browser
- 🌐 **Cross-Platform**: Supports Windows, Linux, macOS and other major OS
- 🔧 **Highly Compatible**: 100% compatible with standard Markdown syntax, smooth migration

---

## 🎯 Features

### 📊 Built-in Charts

Generate professional charts with simple configuration, no coding required. Pure SVG implementation, no JavaScript needed, output files can be opened directly.

- **Bar Charts**: Single series, multi-series comparison
- **Line Charts**: Trend display, data comparison
- **Pie Charts**: Proportion analysis, data distribution

```chart
type: bar
title: Monthly Sales
x-axis: Jan, Feb, Mar, Apr, May, Jun
data: 120, 200, 150, 180, 220, 250
```

### 🎨 Enhanced Tables

Make tables less boring with cell color markers and merge markers.

- **Cell Colors**: 7 preset colors (red, orange, yellow, green, blue, purple, gray)
- **Merge Markers**: Horizontal merge, vertical merge markers

| Task | Status | Owner | Progress |
|------|--------|-------|----------|
| Project Design | {green}Completed | Alice | 100% |
| Development | {yellow}In Progress | Bob | 75% |
| Testing | {orange}Pending | Charlie | 0% |
| Deployment | {red}Blocked | David | - |

### 📐 Math Formulas

LaTeX-style math formula syntax with complex formula rendering. Pure Unicode + HTML/CSS implementation, no MathJax required.

- **Inline Formulas**: $a^2 + b^2 = c^2$
- **Block Formulas**: Independent centered display
- **Supported Symbols**: Greek letters, operators, fractions, square roots, sums, integrals, etc.

$$
\sum_{i=1}^{n} i = \frac{n(n+1)}{2}
$$

### 🎯 Custom Components

Rich component system for more interactive and readable documents.

- **Card Component**: Highlight important content
- **Alert Boxes**: 5 types (tip, note, warning, danger, success)
- **Tabs**: Switchable content display
- **Collapse Panel**: Expandable/collapsible content blocks

:::tip 💡 Tip
This is a tip box component for displaying important提示 information.
:::

### 🔧 Variables and Templates

Improve document maintainability with variable definitions and template reuse.

- **Variable Definition**: Define once, reference everywhere
- **Built-in Variables**: Date, time, year, etc.
- **Template System**: Reusable content blocks

```markdown
@var product = HyperMark
@var version = v1.0

# {{ product }} {{ version }}

Welcome to {{ product }}!
```

---

## 🚀 Quick Start

### Compilation

#### Windows (MinGW)

Using build script:
```bash
build.bat
```

Manual compilation:
```bash
gcc -O2 -Wall -std=c99 -o hypermark.exe src\main.c src\hypermark.c -lm
```

#### Linux / macOS

Using Makefile:
```bash
make
```

Manual compilation:
```bash
gcc -O2 -Wall -std=c99 -o hypermark src/main.c src/hypermark.c -lm
```

Install to system:
```bash
sudo make install
```

### Usage

#### Basic Usage

```bash
# Parse file, output to same-name HTML
hypermark input.md

# Specify output file
hypermark input.md output.html

# Use -o option to specify output
hypermark -o output.html input.md
```

#### Command Line Options

| Option | Description |
|--------|-------------|
| `-o <file>` | Specify output file |
| `-h`, `--help` | Display help information |
| `-v`, `--version` | Display version information |

#### Examples

```bash
# Parse example file
hypermark examples/full-demo.md -o demo.html

# Check version
hypermark --version

# View help
hypermark --help
```

---

## 📁 Project Structure

```
HyperMark/
├── src/                    # Source code directory
│   ├── hypermark.h         # Header file, data structures and function declarations
│   ├── hypermark.c         # Core implementation, parser main body
│   └── main.c              # Main program entry, command line handling
├── docs/                   # Documentation directory
│   └── SYNTAX.md           # Complete syntax specification
├── examples/               # Examples directory
│   ├── basic.md            # Basic syntax examples
│   ├── table.md            # Table enhancement examples
│   ├── chart.md            # Chart examples
│   ├── math.md             # Math formula examples
│   ├── components.md       # Component examples
│   ├── variables.md        # Variable and template examples
│   └── full-demo.md        # Complete feature demo
├── build.bat               # Windows build script
├── Makefile                # Linux/Mac build script
├── .gitignore              # Git ignore file
├── README.md               # Chinese documentation
└── README.en.md            # English documentation
```

---

## 📚 Documentation

- [Syntax Specification](docs/SYNTAX.md) - Complete HyperMark syntax guide
- [Example Files](examples/) - Example files for various features
- [FAQ](#❓-faq) - Frequently asked questions

---

## 🛠️ Technical Implementation

### Tech Stack

- **Language**: C99 standard
- **Dependencies**: Zero third-party libraries, only standard C library
- **Charts**: Pure SVG implementation, no JavaScript required
- **Math Formulas**: Unicode + HTML/CSS hybrid implementation
- **Output**: Single-file HTML with all inline styles

### Architecture Design

```
Input HyperMark text
        ↓
   Preprocessing phase
   - Extract variable definitions
   - Variable substitution
        ↓
   Block-level parsing
   - Headings, paragraphs, lists
   - Tables, code blocks, charts
   - Components, math formulas
        ↓
   Inline parsing
   - Bold, italic, links
   - Inline code, inline formulas
        ↓
Output complete HTML
```

### Performance Features

- **Low Memory Usage**: Optimized memory management, minimal memory allocation
- **Fast Parsing**: Single-pass scanning, linear time complexity
- **Small Output Size**: Streamlined HTML and CSS, no redundant code

---

## 🗺️ Roadmap

### v1.1 Planned
- [ ] Real table colspan/rowspan implementation
- [ ] Nested list support
- [ ] More chart types (scatter, radar)
- [ ] Code syntax highlighting support

### v1.2 Planned
- [ ] Automatic table of contents (TOC) generation
- [ ] Theme system
- [ ] More custom components
- [ ] Template feature improvement

### Future Plans
- [ ] Plugin system
- [ ] More export formats (PDF, EPUB)
- [ ] Live preview tool
- [ ] GUI editor

---

## ❓ FAQ

### Q: What's the difference between HyperMark and standard Markdown?
A: HyperMark is fully compatible with standard Markdown, and adds features like enhanced tables, built-in charts, math formulas, custom components, and variable templates. You can use HyperMark to parse your existing Markdown files without any issues.

### Q: Why implement in C?
A: C language has advantages like cross-platform, high performance, small size, and no dependencies. HyperMark compiles to a single executable file, doesn't require any runtime environment, and can run directly on any system.

### Q: Can the generated HTML be used directly?
A: Yes! HyperMark generates HTML with all inline styles and chart SVGs, which can be opened directly in a browser without any additional resource files.

### Q: What chart types are supported?
A: Currently supports bar charts (single series, multi-series), line charts (single series, multi-series), and pie charts. More chart types will be added in the future.

### Q: Does math formula support complete LaTeX syntax?
A: Currently supports common math formula syntax, including superscripts/subscripts, fractions, square roots, sums, integrals, Greek letters, common symbols, etc. There may be limitations for complex formulas, but it meets most daily usage needs.

---

## 🤝 Contributing

Welcome to contribute code, report issues, or suggest improvements!

### How to Contribute

1. **Submit Issues**: Report bugs, suggest new features
2. **Submit Pull Requests**: Fix bugs, implement new features
3. **Improve Documentation**: Improve docs, add examples
4. **Share & Promote**: Share with more people

### Development Environment

- C compiler (GCC, Clang, MinGW, etc.)
- Make (optional)
- Git

### Code Standards

- Follow C99 standard
- Use 4-space indentation
- Clear comments, easy to understand
- Keep code clean and efficient

---

## 📄 License

MIT License

---

## 👥 About

**AI Agent Lab (AAL) / 爱折腾AI实验室**

We are a group of developers who love technology and enjoy tinkering, dedicated to creating interesting and practical tools and projects with AI technology.

- 🌐 Explore cutting-edge technology
- 🛠️ Build practical tools
- 📚 Share technical experience

---

**Made with ❤️ by AI Agent Lab (AAL) / 爱折腾AI实验室**
