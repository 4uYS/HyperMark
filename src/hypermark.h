/*
 * HyperMark - 比 Markdown 更强大的标记语言
 * 版本：v1.0
 * 纯 C 语言实现，零第三方库依赖
 * 
 * 功能：
 *   - 完整 Markdown 解析
 *   - 表格增强（合并单元格、颜色）
 *   - 内置图表（柱状图、折线图、饼图）
 *   - 数学公式
 *   - 自定义组件（卡片、提示框、标签页）
 *   - 变量和模板
 */

#ifndef HYPERMARK_H
#define HYPERMARK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* 最大字符串长度 */
#define HM_MAX_LEN 65536
#define HM_MAX_LINES 4096
#define HM_MAX_VARS 256
#define HM_MAX_TEMPLATES 64

/* 变量结构 */
typedef struct {
    char name[128];
    char value[HM_MAX_LEN];
} HM_Variable;

/* 模板结构 */
typedef struct {
    char name[128];
    char content[HM_MAX_LEN];
} HM_Template;

/* 解析器上下文 */
typedef struct {
    char* input;
    char* output;
    int output_size;
    int output_pos;
    
    /* 变量 */
    HM_Variable vars[HM_MAX_VARS];
    int var_count;
    
    /* 模板 */
    HM_Template templates[HM_MAX_TEMPLATES];
    int template_count;
    
    /* 状态 */
    int in_code_block;
    int in_math_block;
    int in_table;
    int in_list;
    int list_depth;
    
    /* 表格状态 */
    int table_rows;
    int table_cols;
    int table_col_span[256][256];
    int table_row_span[256][256];
    char table_cell_color[256][256][32];
    
} HM_Context;

/* 初始化解析器 */
void hm_init(HM_Context* ctx);

/* 解析 HyperMark 文本，输出 HTML */
int hm_parse(HM_Context* ctx, const char* input, char* output, int output_size);

/* 变量操作 */
void hm_set_var(HM_Context* ctx, const char* name, const char* value);
const char* hm_get_var(HM_Context* ctx, const char* name);

/* 模板操作 */
void hm_add_template(HM_Context* ctx, const char* name, const char* content);

/* 内部函数 */
void hm_append(HM_Context* ctx, const char* text);
void hm_appendf(HM_Context* ctx, const char* format, ...);

void hm_parse_block(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_inline(HM_Context* ctx, const char* text);

void hm_parse_heading(HM_Context* ctx, const char* line);
void hm_parse_paragraph(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_list(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_blockquote(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_code_block(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_table(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_chart(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_math_block(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_component(HM_Context* ctx, const char* lines[], int start, int end);
void hm_parse_hr(HM_Context* ctx);

void hm_parse_variables(HM_Context* ctx, char* text);
void hm_process_templates(HM_Context* ctx, char* text);

/* 数学公式渲染 */
void hm_render_math(HM_Context* ctx, const char* math, int inline_mode);

/* 图表渲染 */
void hm_render_chart(HM_Context* ctx, const char* chart_code);

/* 工具函数 */
char* hm_strdup(const char* s);
char* hm_strndup(const char* s, int n);
void hm_trim(char* s);
void hm_escape_html(HM_Context* ctx, const char* text);

#endif /* HYPERMARK_H */
