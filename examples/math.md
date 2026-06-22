# HyperMark 数学公式示例

HyperMark 内置数学公式渲染功能，支持 LaTeX 风格的语法。

所有公式都是纯 Unicode + HTML/CSS 实现，零依赖，不需要 MathJax 或其他 JavaScript 库。

## 行内公式

行内公式使用单个美元符号包裹：`$公式$`

### 示例

- 勾股定理：$a^2 + b^2 = c^2$
- 二次方程求根公式：$x = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a}$
- 欧拉公式：$e^{i\pi} + 1 = 0$
- 质能方程：$E = mc^2$

## 块级公式

块级公式使用双美元符号包裹：

$$
\sum_{i=1}^{n} i = \frac{n(n+1)}{2}
$$

## 常用语法

### 上标和下标

- 上标：`x^2` → $x^2$
- 下标：`x_i` → $x_i$
- 组合：`x_i^2` → $x_i^2$
- 多字符上标：`x^{2n}` → $x^{2n}$
- 多字符下标：`x_{max}` → $x_{max}$

### 分数

- `\frac{a}{b}` → $\frac{a}{b}$
- `\frac{x+y}{x-y}` → $\frac{x+y}{x-y}$
- 嵌套分数：`\frac{1}{\frac{1}{a} + \frac{1}{b}}` → $\frac{1}{\frac{1}{a} + \frac{1}{b}}$

### 根号

- `\sqrt{x}` → $\sqrt{x}$
- `\sqrt{x^2 + y^2}` → $\sqrt{x^2 + y^2}$
- n 次方根：`\sqrt[3]{x}` → $\sqrt[3]{x}$
- n 次方根：`\sqrt[n]{a}` → $\sqrt[n]{a}$

### 希腊字母

| 小写 | 代码 | 大写 | 代码 |
|------|------|------|------|
| α | `\alpha` | Α | `\Alpha` |
| β | `\beta` | Β | `\Beta` |
| γ | `\gamma` | Γ | `\Gamma` |
| δ | `\delta` | Δ | `\Delta` |
| ε | `\epsilon` | Ε | `\Epsilon` |
| ζ | `\zeta` | Ζ | `\Zeta` |
| η | `\eta` | Η | `\Eta` |
| θ | `\theta` | Θ | `\Theta` |
| λ | `\lambda` | Λ | `\Lambda` |
| μ | `\mu` | Μ | `\Mu` |
| π | `\pi` | Π | `\Pi` |
| σ | `\sigma` | Σ | `\Sigma` |
| φ | `\phi` | Φ | `\Phi` |
| ψ | `\psi` | Ψ | `\Psi` |
| ω | `\omega` | Ω | `\Omega` |

### 常用符号

| 符号 | 代码 | 说明 |
|------|------|------|
| ± | `\pm` | 正负号 |
| × | `\times` | 乘号 |
| ÷ | `\div` | 除号 |
| · | `\cdot` | 点乘 |
| ≤ | `\leq` | 小于等于 |
| ≥ | `\geq` | 大于等于 |
| ≠ | `\neq` | 不等于 |
| ≈ | `\approx` | 约等于 |
| ∑ | `\sum` | 求和 |
| ∏ | `\prod` | 乘积 |
| ∫ | `\int` | 积分 |
| → | `\to` | 箭头 |
| ∞ | `\infty` | 无穷大 |
| … | `\dots` | 省略号（下） |
| ⋯ | `\cdots` | 省略号（中） |

## 综合示例

### 示例：等差数列求和

$$
S_n = \sum_{i=1}^{n} a_i = \frac{n(a_1 + a_n)}{2}
$$

### 示例：定积分

$$
\int_{a}^{b} f(x) dx = F(b) - F(a)
$$

### 示例：极限

$$
\lim_{x \to \infty} (1 + \frac{1}{x})^x = e
$$

### 示例：二项式定理

$$
(a + b)^n = \sum_{k=0}^{n} \binom{n}{k} a^{n-k} b^k
$$

### 示例：正态分布

$$
f(x) = \frac{1}{\sigma \sqrt{2\pi}} e^{-\frac{(x-\mu)^2}{2\sigma^2}}
$$

### 示例：矩阵（简化版）

$$
A = \begin{bmatrix}
a_{11} & a_{12} & a_{13} \\
a_{21} & a_{22} & a_{23} \\
a_{31} & a_{32} & a_{33}
\end{bmatrix}
$$

---

**提示**：HyperMark 的数学公式采用轻量级实现，满足日常文档和教学场景的需求。如果需要更复杂的数学公式，可以考虑使用 MathJax 或 KaTeX。
