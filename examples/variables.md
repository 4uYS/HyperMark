# HyperMark 变量和模板示例

HyperMark 支持变量和模板功能，让你的文档更加灵活和可复用。

## 变量

### 定义变量

使用 `@var 变量名 = 值` 定义变量：

```
@var product = HyperMark
@var version = v1.0
@var author = 4uYS
```

### 引用变量

使用 `{{ 变量名 }}` 引用变量：

@var product = HyperMark
@var version = v1.0
@var author = 4uYS

- 产品名称：{{ product }}
- 当前版本：{{ version }}
- 开发者：{{ author }}

### 变量的应用场景

变量非常适合以下场景：

1. **重复出现的内容**：如产品名、版本号、联系方式等
2. **需要统一修改的内容**：如活动日期、价格等
3. **模板化文档**：如合同、报告等

### 示例：产品介绍

@var productName = HyperMark
@var productVersion = v1.0
@var releaseDate = 2026-03-29
@var price = 免费开源

# {{ productName }} {{ productVersion }} 发布说明

发布日期：{{ releaseDate }}
价格：{{ price }}

{{ productName }} 是一个比 Markdown 更强大的标记语言。

## 新特性

- ✅ 表格增强
- ✅ 内置图表
- ✅ 数学公式
- ✅ 自定义组件
- ✅ 变量和模板

## 下载

立即下载 {{ productName }} {{ productVersion }}，体验全新的文档写作方式！

---

## 内置变量

HyperMark 提供了一些内置变量：

| 变量 | 说明 | 示例 |
|------|------|------|
| `{{ date }}` | 当前日期 | {{ date }} |
| `{{ time }}` | 当前时间 | {{ time }} |
| `{{ datetime }}` | 当前日期时间 | {{ datetime }} |
| `{{ year }}` | 当前年份 | {{ year }} |

### 示例：版权声明

```
© {{ year }} {{ author }}. All rights reserved.
```

效果：

© {{ year }} {{ author }}. All rights reserved.

---

## 模板

模板可以让你定义可复用的内容片段。

### 定义模板

使用 `@template 模板名` 和 `@end` 定义模板：

```
@template info-card
:::card {{title}}
{{content}}
:::
@end
```

### 使用模板

使用 `{{> 模板名 参数="值"}}` 引用模板。

### 示例：信息卡片模板

@template info-card
:::card {{title}}
{{content}}
:::
@end

{{> info-card title="产品介绍" content="HyperMark 是一个增强版 Markdown 解析器。" }}

{{> info-card title="技术特点" content="纯 C 实现，零第三方依赖，单文件编译。" }}

---

## 综合示例

### 示例：产品定价页

@var basicPrice = 免费
@var proPrice = ¥99/月
@var enterprisePrice = ¥999/月

@var basicUsers = 5人
@var proUsers = 50人
@var enterpriseUsers = 无限

# 产品定价

选择适合你的方案：

:::tabs

:::tab 免费版

**价格：{{ basicPrice }}**

- 用户数：{{ basicUsers }}
- 存储空间：1GB
- 社区支持
- 基础功能

:::

:::tab 专业版

**价格：{{ proPrice }}**

- 用户数：{{ proUsers }}
- 存储空间：100GB
- 邮件支持
- 高级功能
- API 访问

:::

:::tab 企业版

**价格：{{ enterprisePrice }}**

- 用户数：{{ enterpriseUsers }}
- 存储空间：1TB
- 24/7 专属支持
- 全部功能
- 定制开发
- SLA 保障

:::

:::

---

**提示**：变量和模板功能可以大大提高文档的可维护性。当需要修改产品名、版本号、价格等信息时，只需要修改变量定义，所有引用的地方都会自动更新。
