# HyperMark 语法规范 v1.0

HyperMark —— 比 Markdown 更强大的标记语言

---

## 一、基础语法（兼容标准 Markdown）

### 1.1 标题
```markdown
# 一级标题
## 二级标题
### 三级标题
#### 四级标题
##### 五级标题
###### 六级标题
```

### 1.2 文本格式
```markdown
**粗体**
*斜体*
~~删除线~~
`行内代码`
==高亮==
```

### 1.3 列表
```markdown
- 无序列表项 1
- 无序列表项 2
  - 嵌套列表

1. 有序列表项 1
2. 有序列表项 2
```

### 1.4 引用
```markdown
> 这是一段引用
> 
> 可以有多行
```

### 1.5 代码块
```markdown
```c
#include <stdio.h>
int main() {
    printf("Hello, World!\n");
    return 0;
}
```
```

### 1.6 链接和图片
```markdown
[链接文字](https://example.com)
![图片描述](image.jpg)
```

### 1.7 分割线
```markdown
---
***
___
```

---

## 二、增强功能

### 2.1 表格增强

#### 基础表格
```markdown
| 列1 | 列2 | 列3 |
|-----|-----|-----|
| A   | B   | C   |
| D   | E   | F   |
```

#### 对齐方式
```markdown
| 左对齐 | 居中对齐 | 右对齐 |
|:-------|:--------:|-------:|
| 内容   |   内容   |   内容 |
```

#### 单元格合并
- `>` 合并到右侧单元格
- `v` 合并到下方单元格

```markdown
| 标题1 | 标题2 | 标题3 |
|-------|-------|-------|
| A     | >     | C     |
| D     | E     | F     |
| v     | G     | H     |
```

效果：A 单元格向右合并 1 格，D 单元格向下合并 1 格。

#### 单元格颜色
使用 `{颜色名}` 标记单元格背景色：

```markdown
| 项目 | 状态 | 说明 |
|------|------|------|
| 功能1 | {green} 完成 | 已上线 |
| 功能2 | {yellow} 进行中 | 开发中 |
| 功能3 | {red} 延期 | 有风险 |
```

支持的颜色：
- `{red}` - 红色
- `{orange}` - 橙色
- `{yellow}` - 黄色
- `{green}` - 绿色
- `{blue}` - 蓝色
- `{purple}` - 紫色
- `{gray}` - 灰色

---

### 2.2 内置图表

使用 ` ```chart ` 代码块定义图表：

#### 柱状图
```markdown
```chart
type: bar
title: 月度销售额
x-axis: 一月,二月,三月,四月,五月
data: 120,200,150,180,220
```
```

#### 折线图
```markdown
```chart
type: line
title: 用户增长趋势
x-axis: 1月,2月,3月,4月,5月,6月
data: 100,250,400,650,900,1200
```
```

#### 饼图
```markdown
```chart
type: pie
title: 流量来源
data: 搜索引擎:40,直接访问:30,外链:20,其他:10
```
```

#### 多数据系列
```markdown
```chart
type: bar
title: 产品销量对比
x-axis: Q1,Q2,Q3,Q4
series:
  产品A: 100,150,200,180
  产品B: 80,120,160,200
  产品C: 60,90,120,150
```
```

---

### 2.3 数学公式

#### 行内公式
```markdown
勾股定理：$a^2 + b^2 = c^2$
```

#### 块级公式
```markdown
$$
E = mc^2
$$
```

#### 支持的语法

| 语法 | 说明 | 示例 |
|------|------|------|
| `^` | 上标 | `x^2` |
| `_` | 下标 | `x_1` |
| `\frac{a}{b}` | 分数 | `\frac{1}{2}` |
| `\sqrt{x}` | 平方根 | `\sqrt{2}` |
| `\sqrt[n]{x}` | n次方根 | `\sqrt[3]{8}` |
| `\sum` | 求和 | `\sum_{i=1}^{n} i` |
| `\prod` | 乘积 | `\prod_{i=1}^{n} i` |
| `\int` | 积分 | `\int_{a}^{b} f(x)dx` |
| `\lim` | 极限 | `\lim_{x \to \infty}` |
| `\alpha`...`\omega` | 希腊字母 | `\alpha`, `\beta`, `\pi` |
| `\leq`, `\geq` | 不等号 | `a \leq b` |
| `\neq` | 不等于 | `a \neq b` |
| `\approx` | 约等于 | `a \approx b` |
| `\pm` | 正负号 | `\pm 1` |
| `\times` | 乘号 | `a \times b` |
| `\div` | 除号 | `a \div b` |
| `\cdot` | 点乘 | `a \cdot b` |
| `\dots` | 省略号 | `1, 2, \dots, n` |
| `\cdots` | 居中省略号 | `a_1 + a_2 + \cdots + a_n` |

---

### 2.4 自定义组件

#### 卡片组件
```markdown
:::card 卡片标题
这是卡片内容。

可以包含**任意** Markdown 语法。
:::
```

#### 提示框组件
```markdown
:::tip
这是一条提示信息。
:::

:::note
这是一条备注信息。
:::

:::warning
这是一条警告信息。
:::

:::danger
这是一条危险信息。
:::

:::success
这是一条成功信息。
:::
```

#### 标签页组件
```markdown
:::tabs
:::tab 标签1
这是标签1的内容。
:::

:::tab 标签2
这是标签2的内容。
:::

:::tab 标签3
这是标签3的内容。
:::
:::
```

#### 折叠面板
```markdown
:::collapse 点击展开
这里是折叠的内容。

可以包含多行。
:::
```

---

### 2.5 变量和模板

#### 变量定义
```markdown
@var appName = HyperMark
@var version = 1.0
@var author = 你的名字
```

#### 变量引用
```markdown
欢迎使用 {{ appName }} v{{ version }}！

作者：{{ author }}
```

#### 变量作用域
- 全局变量：在文件顶部定义，整个文档可用
- 局部变量：在任意位置定义，从定义处开始可用
- 后定义的变量会覆盖前面的同名变量

#### 模板定义
```markdown
@template card
:::card {{ title }}
{{ content }}
:::
@end
```

#### 模板引用
```markdown
{{> card title="我的卡片" content="这是卡片内容" }}
```

#### 内置变量
- `{{ date }}` - 当前日期
- `{{ time }}` - 当前时间
- `{{ datetime }}` - 当前日期时间
- `{{ year }}` - 当前年份

---

## 三、输出格式

HyperMark 可以输出为：
- HTML（带完整样式）
- 标准 Markdown（降级输出）
- 纯文本

---

## 四、与标准 Markdown 的兼容性

HyperMark 完全兼容标准 Markdown 语法，所有标准 Markdown 文档都可以直接用 HyperMark 解析。

新增的增强语法都使用了特殊的标记，不会与标准 Markdown 冲突。

---

**文档版本**：v1.0  
**最后更新**：2026-06-23
