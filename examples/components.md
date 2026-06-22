# HyperMark 自定义组件示例

HyperMark 提供了多种自定义组件，让你的文档更加丰富和美观。

所有组件都使用 `:::` 标记作为开始和结束。

## 卡片组件

使用 `:::card 标题` 创建一个卡片组件。

:::card 欢迎使用 HyperMark

HyperMark 是一个比 Markdown 更强大的标记语言。

- ✅ 表格增强
- ✅ 内置图表
- ✅ 数学公式
- ✅ 自定义组件
- ✅ 变量和模板

快来体验吧！

:::

## 提示框组件

HyperMark 提供了 5 种提示框组件：

### 💡 Tip 提示

:::tip
这是一个提示框，用于给出建议或小技巧。
:::

### 📝 Note 说明

:::note
这是一个说明框，用于补充说明或注意事项。
:::

### ⚠️ Warning 警告

:::warning
这是一个警告框，用于提醒用户注意。
:::

### ❌ Danger 危险

:::danger
这是一个危险框，用于警示严重问题。
:::

### ✅ Success 成功

:::success
这是一个成功框，用于表示操作成功。
:::

## 标签页组件

使用 `:::tabs` 和 `:::tab` 创建标签页。

:::tabs

:::tab 简介

HyperMark 是一个增强版的 Markdown 解析器，用纯 C 语言实现，零第三方库依赖。

它在标准 Markdown 的基础上，增加了表格增强、内置图表、数学公式、自定义组件、变量模板等功能。

:::

:::tab 特性

- **纯 C 实现**：零依赖，单文件编译
- **表格增强**：合并单元格、颜色标记
- **内置图表**：柱状图、折线图、饼图
- **数学公式**：LaTeX 风格语法
- **自定义组件**：卡片、提示框、标签页
- **变量模板**：可复用的内容片段

:::

:::tab 快速开始

1. 下载源码
2. 编译：`gcc -o hypermark main.c hypermark.c -lm`
3. 使用：`./hypermark input.md output.html`

就这么简单！

:::

:::

## 折叠面板

使用 `:::collapse 标题` 创建可折叠的内容。

:::collapse 点击展开查看详情

这里是折叠的内容，可以放一些次要信息或详细说明。

- 支持列表
- 支持 **粗体** 和 *斜体*
- 支持 `代码`
- 支持表格

| 项目 | 说明 |
|------|------|
| 功能1 | 说明1 |
| 功能2 | 说明2 |

:::

## 组件嵌套

组件支持嵌套使用：

:::card 项目概览

:::tabs

:::tab 基本信息

| 项目 | 详情 |
|------|------|
| 名称 | HyperMark |
| 语言 | C |
| 版本 | v1.0 |
| 协议 | MIT |

:::

:::tab 功能特性

:::success
✅ 完全兼容标准 Markdown
:::

:::tip
💡 新增 5 大增强功能
:::

:::warning
⚠️ 部分高级功能仍在开发中
:::

:::

:::

## 实际应用示例

### 示例：API 文档

:::card GET /api/users

获取用户列表。

:::tabs

:::tab 请求参数

| 参数 | 类型 | 必填 | 说明 |
|------|------|------|------|
| page | int | 否 | 页码，默认 1 |
| size | int | 否 | 每页数量，默认 20 |

:::

:::tab 响应示例

```json
{
  "code": 200,
  "data": {
    "total": 100,
    "list": [
      {"id": 1, "name": "张三"},
      {"id": 2, "name": "李四"}
    ]
  }
}
```

:::

:::tab 错误码

| 错误码 | 说明 |
|--------|------|
| 400 | 请求参数错误 |
| 401 | 未授权 |
| 403 | 禁止访问 |
| 404 | 资源不存在 |
| 500 | 服务器内部错误 |

:::

:::

:::

### 示例：安装指南

:::tip 提示
推荐使用最新稳定版本。
:::

:::tabs

:::tab Windows

1. 下载 `hypermark-windows.zip`
2. 解压到任意目录
3. 将目录添加到环境变量 PATH
4. 打开命令行，输入 `hypermark --version` 验证

:::

:::tab macOS

使用 Homebrew 安装：

```bash
brew install hypermark
```

或者手动编译：

```bash
git clone https://github.com/4uYS/HyperMark.git
cd HyperMark
make
sudo make install
```

:::

:::tab Linux

```bash
git clone https://github.com/4uYS/HyperMark.git
cd HyperMark
make
sudo make install
```

:::

:::

---

**提示**：所有组件的样式都是内联的，输出的 HTML 可以直接在浏览器中打开，不需要额外的 CSS 文件。
