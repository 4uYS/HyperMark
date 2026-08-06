/*
 * HyperMark - 核心实现
 * 纯 C 语言实现，零第三方库依赖
 */

#include "hypermark.h"
#include <stdarg.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* ============================================
 * 工具函数
 * ============================================ */

char* hm_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* dup = (char*)malloc(len);
    if (dup) memcpy(dup, s, len);
    return dup;
}

char* hm_strndup(const char* s, int n) {
    if (!s || n <= 0) return NULL;
    char* dup = (char*)malloc(n + 1);
    if (dup) {
        memcpy(dup, s, n);
        dup[n] = '\0';
    }
    return dup;
}

void hm_trim(char* s) {
    if (!s) return;
    char* start = s;
    while (*start && isspace(*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
    
    int len = strlen(s);
    while (len > 0 && isspace(s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

void hm_append(HM_Context* ctx, const char* text) {
    if (!ctx || !text) return;
    int len = strlen(text);
    if (ctx->output_pos + len >= ctx->output_size - 1) return;
    memcpy(ctx->output + ctx->output_pos, text, len);
    ctx->output_pos += len;
    ctx->output[ctx->output_pos] = '\0';
}

void hm_appendf(HM_Context* ctx, const char* format, ...) {
    char buf[4096];
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    hm_append(ctx, buf);
}

void hm_escape_html(HM_Context* ctx, const char* text) {
    if (!text) return;
    
    while (*text) {
        const char* safe_start = text;
        
        /* 批量处理连续的安全字符 */
        while (*text && *text != '<' && *text != '>' && *text != '&' && 
               *text != '"' && *text != '\'') {
            text++;
        }
        
        /* 输出安全字符块 */
        if (text > safe_start) {
            int len = text - safe_start;
            if (ctx->output_pos + len < ctx->output_size - 1) {
                memcpy(ctx->output + ctx->output_pos, safe_start, len);
                ctx->output_pos += len;
                ctx->output[ctx->output_pos] = '\0';
            }
        }
        
        /* 处理需要转义的字符 */
        if (*text) {
            switch (*text) {
                case '<': hm_append(ctx, "&lt;"); break;
                case '>': hm_append(ctx, "&gt;"); break;
                case '&': hm_append(ctx, "&amp;"); break;
                case '"': hm_append(ctx, "&quot;"); break;
                case '\'': hm_append(ctx, "&#39;"); break;
            }
            text++;
        }
    }
}

/* ============================================
 * 变量和模板
 * ============================================ */

void hm_init(HM_Context* ctx) {
    memset(ctx, 0, sizeof(HM_Context));
    
    /* 设置内置变量 */
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char buf[256];
    
    strftime(buf, sizeof(buf), "%Y-%m-%d", tm);
    hm_set_var(ctx, "date", buf);
    
    strftime(buf, sizeof(buf), "%H:%M:%S", tm);
    hm_set_var(ctx, "time", buf);
    
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    hm_set_var(ctx, "datetime", buf);
    
    strftime(buf, sizeof(buf), "%Y", tm);
    hm_set_var(ctx, "year", buf);
}

void hm_set_var(HM_Context* ctx, const char* name, const char* value) {
    if (!ctx || !name || !value) return;
    
    /* 查找已存在的变量 */
    for (int i = 0; i < ctx->var_count; i++) {
        if (strcmp(ctx->vars[i].name, name) == 0) {
            strncpy(ctx->vars[i].value, value, HM_MAX_LEN - 1);
            ctx->vars[i].value[HM_MAX_LEN - 1] = '\0';
            return;
        }
    }
    
    /* 添加新变量 */
    if (ctx->var_count < HM_MAX_VARS) {
        strncpy(ctx->vars[ctx->var_count].name, name, 127);
        ctx->vars[ctx->var_count].name[127] = '\0';
        strncpy(ctx->vars[ctx->var_count].value, value, HM_MAX_LEN - 1);
        ctx->vars[ctx->var_count].value[HM_MAX_LEN - 1] = '\0';
        ctx->var_count++;
    }
}

const char* hm_get_var(HM_Context* ctx, const char* name) {
    if (!ctx || !name) return "";
    for (int i = 0; i < ctx->var_count; i++) {
        if (strcmp(ctx->vars[i].name, name) == 0) {
            return ctx->vars[i].value;
        }
    }
    return "";
}

void hm_add_template(HM_Context* ctx, const char* name, const char* content) {
    if (!ctx || !name || !content) return;
    if (ctx->template_count < HM_MAX_TEMPLATES) {
        strncpy(ctx->templates[ctx->template_count].name, name, 127);
        ctx->templates[ctx->template_count].name[127] = '\0';
        strncpy(ctx->templates[ctx->template_count].content, content, HM_MAX_LEN - 1);
        ctx->templates[ctx->template_count].content[HM_MAX_LEN - 1] = '\0';
        ctx->template_count++;
    }
}

/* 预处理：变量替换 */
static void hm_preprocess_vars(HM_Context* ctx, char* text, int max_len) {
    char* result = (char*)malloc(max_len * 2);
    if (!result) return;
    
    int result_pos = 0;
    int len = strlen(text);
    int i = 0;
    int max_result = max_len * 2 - 1;
    
    while (i < len && result_pos < max_result) {
        if (text[i] == '{' && i + 1 < len && text[i + 1] == '{' && text[i + 2] != '>') {
            /* 变量引用 {{ var }} */
            i += 2;
            while (i < len && isspace(text[i])) i++;
            
            char var_name[128];
            int var_len = 0;
            while (i < len && text[i] != '}' && var_len < 127) {
                if (!isspace(text[i])) {
                    var_name[var_len++] = text[i];
                }
                i++;
            }
            var_name[var_len] = '\0';
            
            /* 跳过结尾 }} */
            while (i < len && text[i] != '}') i++;
            if (i + 1 < len && text[i] == '}' && text[i + 1] == '}') i += 2;
            
            /* 替换变量 */
            const char* value = hm_get_var(ctx, var_name);
            int vlen = strlen(value);
            if (result_pos + vlen < max_result) {
                memcpy(result + result_pos, value, vlen);
                result_pos += vlen;
            }
        } else {
            result[result_pos++] = text[i];
            i++;
        }
    }
    
    result[result_pos] = '\0';
    strncpy(text, result, max_len - 1);
    text[max_len - 1] = '\0';
    
    free(result);
}

/* 预处理：提取变量定义 */
static void hm_extract_vars(HM_Context* ctx, const char* lines[], int count) {
    for (int i = 0; i < count; i++) {
        const char* line = lines[i];
        if (strncmp(line, "@var ", 5) == 0) {
            const char* p = line + 5;
            while (*p && isspace(*p)) p++;
            
            char name[128];
            int nlen = 0;
            while (*p && *p != '=' && !isspace(*p) && nlen < 127) {
                name[nlen++] = *p;
                p++;
            }
            name[nlen] = '\0';
            
            while (*p && (isspace(*p) || *p == '=')) p++;
            
            char value[HM_MAX_LEN];
            strncpy(value, p, HM_MAX_LEN - 1);
            value[HM_MAX_LEN - 1] = '\0';
            hm_trim(value);
            
            hm_set_var(ctx, name, value);
        }
    }
}

/* ============================================
 * 行内解析
 * ============================================ */

void hm_parse_inline(HM_Context* ctx, const char* text) {
    if (!text || !*text) return;
    
    const char* p = text;
    
    while (*p) {
        /* 行内代码 */
        if (*p == '`') {
            const char* start = ++p;
            while (*p && *p != '`') p++;
            if (*p) {
                hm_append(ctx, "<code>");
                hm_escape_html(ctx, start);
                hm_append(ctx, "</code>");
                p++;
                continue;
            }
        }
        
        /* 行内数学公式 $...$ */
        if (*p == '$' && (p == text || *(p - 1) != '\\')) {
            const char* start = ++p;
            while (*p && *p != '$') p++;
            if (*p && p > start) {
                char math[4096];
                int len = p - start;
                if (len < 4096) {
                    memcpy(math, start, len);
                    math[len] = '\0';
                    hm_render_math(ctx, math, 1);
                }
                p++;
                continue;
            }
        }
        
        /* 粗体 **text** */
        if (*p == '*' && *(p + 1) == '*') {
            const char* start = p + 2;
            const char* end = start;
            while (*end && !(*end == '*' && *(end + 1) == '*')) end++;
            if (*end) {
                hm_append(ctx, "<strong>");
                /* 直接递归处理内容，避免分配 */
                char content[4096];
                int len = end - start;
                if (len < 4096) {
                    memcpy(content, start, len);
                    content[len] = '\0';
                    hm_parse_inline(ctx, content);
                }
                hm_append(ctx, "</strong>");
                p = end + 2;
                continue;
            }
        }
        
        /* 斜体 *text* */
        if (*p == '*' && *(p + 1) != '*') {
            const char* start = p + 1;
            const char* end = start;
            while (*end && *end != '*') end++;
            if (*end && end > start) {
                hm_append(ctx, "<em>");
                char content[4096];
                int len = end - start;
                if (len < 4096) {
                    memcpy(content, start, len);
                    content[len] = '\0';
                    hm_parse_inline(ctx, content);
                }
                hm_append(ctx, "</em>");
                p = end + 1;
                continue;
            }
        }
        
        /* 删除线 ~~text~~ */
        if (*p == '~' && *(p + 1) == '~') {
            const char* start = p + 2;
            const char* end = start;
            while (*end && !(*end == '~' && *(end + 1) == '~')) end++;
            if (*end) {
                hm_append(ctx, "<del>");
                char content[4096];
                int len = end - start;
                if (len < 4096) {
                    memcpy(content, start, len);
                    content[len] = '\0';
                    hm_parse_inline(ctx, content);
                }
                hm_append(ctx, "</del>");
                p = end + 2;
                continue;
            }
        }
        
        /* 高亮 ==text== */
        if (*p == '=' && *(p + 1) == '=') {
            const char* start = p + 2;
            const char* end = start;
            while (*end && !(*end == '=' && *(end + 1) == '=')) end++;
            if (*end) {
                hm_append(ctx, "<mark>");
                char content[4096];
                int len = end - start;
                if (len < 4096) {
                    memcpy(content, start, len);
                    content[len] = '\0';
                    hm_parse_inline(ctx, content);
                }
                hm_append(ctx, "</mark>");
                p = end + 2;
                continue;
            }
        }
        
        /* 图片 ![alt](url) */
        if (*p == '!' && *(p + 1) == '[') {
            const char* alt_start = p + 2;
            const char* alt_end = alt_start;
            while (*alt_end && *alt_end != ']') alt_end++;
            if (*alt_end && *(alt_end + 1) == '(') {
                const char* url_start = alt_end + 2;
                const char* url_end = url_start;
                while (*url_end && *url_end != ')') url_end++;
                
                char alt[1024], url[1024];
                int alt_len = alt_end - alt_start;
                int url_len = url_end - url_start;
                
                if (alt_len < 1024 && url_len < 1024) {
                    memcpy(alt, alt_start, alt_len);
                    alt[alt_len] = '\0';
                    memcpy(url, url_start, url_len);
                    url[url_len] = '\0';
                    
                    hm_appendf(ctx, "<img src=\"%s\" alt=\"%s\" />", url, alt);
                }
                
                p = url_end + 1;
                continue;
            }
        }
        
        /* 链接 [text](url) */
        if (*p == '[') {
            const char* text_start = p + 1;
            const char* text_end = text_start;
            while (*text_end && *text_end != ']') text_end++;
            if (*text_end && *(text_end + 1) == '(') {
                const char* url_start = text_end + 2;
                const char* url_end = url_start;
                while (*url_end && *url_end != ')') url_end++;
                
                char link_text[1024], url[1024];
                int text_len = text_end - text_start;
                int url_len = url_end - url_start;
                
                if (text_len < 1024 && url_len < 1024) {
                    memcpy(link_text, text_start, text_len);
                    link_text[text_len] = '\0';
                    memcpy(url, url_start, url_len);
                    url[url_len] = '\0';
                    
                    hm_appendf(ctx, "<a href=\"%s\">", url);
                    hm_parse_inline(ctx, link_text);
                    hm_append(ctx, "</a>");
                }
                
                p = url_end + 1;
                continue;
            }
        }
        
        /* 普通字符 - 批量处理 */
        {
            const char* safe_start = p;
            while (*p && *p != '`' && *p != '$' && *p != '*' && 
                   *p != '~' && *p != '=' && *p != '!' && *p != '[') {
                p++;
            }
            
            if (p > safe_start) {
                char buf[4096];
                int len = p - safe_start;
                if (len < 4096) {
                    memcpy(buf, safe_start, len);
                    buf[len] = '\0';
                    hm_escape_html(ctx, buf);
                }
            }
            
            /* 如果没移动，处理单个字符 */
            if (p == safe_start) {
                char c[2] = {*p, '\0'};
                hm_escape_html(ctx, c);
                p++;
            }
        }
    }
}

/* ============================================
 * 块级解析
 * ============================================ */

void hm_parse_heading(HM_Context* ctx, const char* line) {
    int level = 0;
    while (line[level] == '#') level++;
    if (level > 6) level = 6;
    
    const char* content = line + level;
    while (*content && isspace(*content)) content++;
    
    hm_appendf(ctx, "<h%d>", level);
    hm_parse_inline(ctx, content);
    hm_appendf(ctx, "</h%d>\n", level);
}

void hm_parse_paragraph(HM_Context* ctx, const char* lines[], int start, int end) {
    hm_append(ctx, "<p>");
    for (int i = start; i <= end; i++) {
        if (i > start) hm_append(ctx, " ");
        hm_parse_inline(ctx, lines[i]);
    }
    hm_append(ctx, "</p>\n");
}

void hm_parse_hr(HM_Context* ctx) {
    hm_append(ctx, "<hr />\n");
}

void hm_parse_blockquote(HM_Context* ctx, const char* lines[], int start, int end) {
    hm_append(ctx, "<blockquote>\n");
    for (int i = start; i <= end; i++) {
        const char* line = lines[i];
        if (*line == '>') {
            line++;
            if (*line == ' ') line++;
        }
        hm_parse_inline(ctx, line);
        if (i < end) hm_append(ctx, "<br />\n");
    }
    hm_append(ctx, "\n</blockquote>\n");
}

void hm_parse_code_block(HM_Context* ctx, const char* lines[], int start, int end) {
    /* 第一行是 ``` 或 ```lang */
    const char* first = lines[start];
    const char* lang = "";
    if (strlen(first) > 3) {
        lang = first + 3;
    }
    
    hm_appendf(ctx, "<pre><code class=\"language-%s\">", lang);
    
    for (int i = start + 1; i < end; i++) {
        hm_escape_html(ctx, lines[i]);
        hm_append(ctx, "\n");
    }
    
    hm_append(ctx, "</code></pre>\n");
}

/* ============================================
 * 表格解析
 * ============================================ */

static int hm_is_table_separator(const char* line) {
    if (!line || *line != '|') return 0;
    int dashes = 0;
    int pipes = 0;
    for (const char* p = line; *p; p++) {
        if (*p == '-') dashes++;
        if (*p == '|') pipes++;
    }
    return dashes > 0 && pipes > 1;
}

static void hm_split_table_row(const char* line, char*** cells_out, int* count) {
    *count = 0;
    *cells_out = NULL;
    const char* p = line;
    
    /* 跳过开头的 | */
    if (*p == '|') p++;
    
    while (*p) {
        const char* cell_start = p;
        while (*p && *p != '|') p++;
        
        int ci = p - cell_start;
        char* cell = (char*)malloc(ci + 1);
        if (!cell) break;
        memcpy(cell, cell_start, ci);
        cell[ci] = '\0';
        hm_trim(cell);
        
        char** new_cells = (char**)realloc(*cells_out, ((*count) + 1) * sizeof(char*));
        if (!new_cells) { free(cell); break; }
        *cells_out = new_cells;
        (*cells_out)[*count] = cell;
        (*count)++;
        
        if (*p == '|') p++;
    }
}

static void hm_free_cells(char** cells, int count) {
    for (int i = 0; i < count; i++) free(cells[i]);
    free(cells);
}

void hm_parse_table(HM_Context* ctx, const char* lines[], int start, int end) {
    char** header_cells = NULL;
    char** align_cells = NULL;
    int header_count = 0;
    int align_count = 0;
    
    /* 解析表头 */
    hm_split_table_row(lines[start], &header_cells, &header_count);
    
    /* 解析对齐行 */
    hm_split_table_row(lines[start + 1], &align_cells, &align_count);
    
    /* 解析对齐方式 */
    char align[256][16];
    for (int i = 0; i < align_count && i < header_count; i++) {
        int alen = strlen(align_cells[i]);
        int left = (align_cells[i][0] == ':');
        int right = (alen > 0 && align_cells[i][alen - 1] == ':');
        if (left && right) strcpy(align[i], "center");
        else if (right) strcpy(align[i], "right");
        else strcpy(align[i], "left");
    }
    
    hm_append(ctx, "<table>\n");
    
    /* 表头 */
    hm_append(ctx, "<thead><tr>\n");
    for (int i = 0; i < header_count; i++) {
        hm_appendf(ctx, "<th style=\"text-align:%s\">", align[i]);
        hm_parse_inline(ctx, header_cells[i]);
        hm_append(ctx, "</th>\n");
    }
    hm_append(ctx, "</tr></thead>\n");
    
    /* 表体 */
    hm_append(ctx, "<tbody>\n");
    for (int i = start + 2; i <= end; i++) {
        char** cells = NULL;
        int cell_count = 0;
        hm_split_table_row(lines[i], &cells, &cell_count);
        
        hm_append(ctx, "<tr>\n");
        for (int j = 0; j < cell_count && j < header_count; j++) {
            char cell_content[1024];
            strncpy(cell_content, cells[j], 1023);
            cell_content[1023] = '\0';
            
            /* 检查颜色标记 {color} */
            char color[32] = "";
            char* color_start = strstr(cell_content, "{");
            if (color_start) {
                char* color_end = strstr(color_start, "}");
                if (color_end) {
                    int color_len = color_end - color_start - 1;
                    if (color_len > 0 && color_len < 31) {
                        strncpy(color, color_start + 1, color_len);
                        color[color_len] = '\0';
                        
                        /* 移除颜色标记 */
                        memmove(color_start, color_end + 1, strlen(color_end + 1) + 1);
                        hm_trim(cell_content);
                    }
                }
            }
            
            /* 检查合并标记 */
            int col_span = 1;
            int row_span = 1;
            if (strcmp(cell_content, ">") == 0) {
                col_span = 0; /* 标记为被合并 */
            }
            if (strcmp(cell_content, "v") == 0) {
                row_span = 0; /* 标记为被合并 */
            }
            
            if (col_span == 0 || row_span == 0) {
                continue; /* 跳过被合并的单元格 */
            }
            
            /* 构建样式 */
            char style[512] = "";
            if (align[j][0] != '\0') {
                snprintf(style, sizeof(style), "text-align:%.20s", align[j]);
            }
            
            /* 颜色映射 */
            char bg_color[64] = "";
            if (strcmp(color, "red") == 0) strcpy(bg_color, "#ffebee");
            else if (strcmp(color, "orange") == 0) strcpy(bg_color, "#fff3e0");
            else if (strcmp(color, "yellow") == 0) strcpy(bg_color, "#fffde7");
            else if (strcmp(color, "green") == 0) strcpy(bg_color, "#e8f5e9");
            else if (strcmp(color, "blue") == 0) strcpy(bg_color, "#e3f2fd");
            else if (strcmp(color, "purple") == 0) strcpy(bg_color, "#f3e5f5");
            else if (strcmp(color, "gray") == 0) strcpy(bg_color, "#f5f5f5");
            
            if (bg_color[0] != '\0') {
                int slen = strlen(style);
                if (slen > 0) {
                    snprintf(style + slen, sizeof(style) - slen, "; background-color:%s", bg_color);
                } else {
                    snprintf(style, sizeof(style), "background-color:%s", bg_color);
                }
            }

            if (style[0] != '\0') {
                hm_appendf(ctx, "<td style=\"%s\">", style);
            } else {
                hm_append(ctx, "<td>");
            }
            
            hm_parse_inline(ctx, cell_content);
            hm_append(ctx, "</td>\n");
        }
        hm_append(ctx, "</tr>\n");
        hm_free_cells(cells, cell_count);
    }
    hm_append(ctx, "</tbody>\n");
    
    hm_append(ctx, "</table>\n");
    
    /* 释放内存 */
    hm_free_cells(header_cells, header_count);
    hm_free_cells(align_cells, align_count);
}

/* ============================================
 * 图表渲染
 * ============================================ */

static void hm_parse_chart_config(const char* code, char type[32], char title[256],
                                   char x_axis[1024], char data[1024],
                                   char series_names[16][64], char series_data[16][1024],
                                   int* series_count) {
    strcpy(type, "bar");
    strcpy(title, "");
    strcpy(x_axis, "");
    strcpy(data, "");
    *series_count = 0;
    
    char lines[64][1024];
    int line_indent[64];
    int line_count = 0;
    
    const char* p = code;
    while (*p && line_count < 64) {
        char* line = lines[line_count];
        int li = 0;
        while (*p && *p != '\n' && li < 1023) {
            line[li++] = *p;
            p++;
        }
        line[li] = '\0';
        
        /* 计算缩进级别 */
        int indent = 0;
        while (line[indent] == ' ' || line[indent] == '\t') indent++;
        line_indent[line_count] = indent;
        
        hm_trim(line);
        if (strlen(line) > 0) {
            line_count++;
        }
        if (*p == '\n') p++;
    }
    
    int in_series = 0;
    int series_indent = 0;
    
    for (int i = 0; i < line_count; i++) {
        char* line = lines[i];
        int indent = line_indent[i];
        
        if (strncmp(line, "type:", 5) == 0) {
            strcpy(type, line + 5);
            hm_trim(type);
        } else if (strncmp(line, "title:", 6) == 0) {
            strcpy(title, line + 6);
            hm_trim(title);
        } else if (strncmp(line, "x-axis:", 7) == 0) {
            strcpy(x_axis, line + 7);
            hm_trim(x_axis);
        } else if (strncmp(line, "data:", 5) == 0) {
            strcpy(data, line + 5);
            hm_trim(data);
        } else if (strncmp(line, "series:", 7) == 0) {
            in_series = 1;
            series_indent = indent;
        } else if (in_series && indent <= series_indent) {
            in_series = 0;
        } else if (in_series && *series_count < 16) {
            /* 系列数据 */
            char* colon = strchr(line, ':');
            if (colon) {
                int name_len = colon - line;
                if (name_len > 63) name_len = 63;
                strncpy(series_names[*series_count], line, name_len);
                series_names[*series_count][name_len] = '\0';
                hm_trim(series_names[*series_count]);
                
                strcpy(series_data[*series_count], colon + 1);
                hm_trim(series_data[*series_count]);
                
                (*series_count)++;
            }
        }
    }
}

static int hm_split_csv(const char* csv, char values[64][128]) {
    int count = 0;
    const char* p = csv;
    
    while (*p && count < 64) {
        char* val = values[count];
        int vi = 0;
        
        while (*p && *p != ',' && vi < 127) {
            val[vi++] = *p;
            p++;
        }
        val[vi] = '\0';
        hm_trim(val);
        
        count++;
        
        if (*p == ',') p++;
    }
    
    return count;
}

static double hm_parse_number(const char* s) {
    return atof(s);
}

void hm_render_chart(HM_Context* ctx, const char* chart_code) {
    char type[32], title[256];
    char* x_axis = (char*)malloc(4096);
    char* data_str = (char*)malloc(4096);
    char (*series_names)[64] = (char (*)[64])malloc(16 * 64);
    char (*series_data)[1024] = (char (*)[1024])malloc(16 * 1024);
    int series_count = 0;
    
    if (!x_axis || !data_str || !series_names || !series_data) {
        free(x_axis); free(data_str); free(series_names); free(series_data);
        return;
    }
    x_axis[0] = '\0';
    data_str[0] = '\0';
    
    hm_parse_chart_config(chart_code, type, title, x_axis, data_str,
                          series_names, series_data, &series_count);
    
    
    /* 解析 X 轴标签 */
    char labels[64][128];
    int label_count = hm_split_csv(x_axis, labels);
    
    /* 解析数据 */
    double values[64];
    int value_count = 0;
    
    if (series_count == 0 && strlen(data_str) > 0) {
        char data_arr[64][128];
        value_count = hm_split_csv(data_str, data_arr);
        for (int i = 0; i < value_count; i++) {
            values[i] = hm_parse_number(data_arr[i]);
        }
    }
    
    /* 颜色列表 */
    const char* colors[] = {
        "#4285f4", "#ea4335", "#fbbc05", "#34a853",
        "#ff6d01", "#46bdc6", "#7baaf7", "#f07b72"
    };
    
    int width = 600;
    int height = 400;
    int padding = 60;
    
    hm_appendf(ctx, "<div class=\"chart-container\" style=\"max-width:%dpx;margin:20px auto;\">", width);
    
    if (strlen(title) > 0) {
        hm_appendf(ctx, "<h3 style=\"text-align:center;margin-bottom:10px;\">%s</h3>", title);
    }
    
    /* 预解析所有系列数据（避免重复解析） */
    double parsed_series[16][64];
    int parsed_series_count[16];
    for (int s = 0; s < series_count; s++) {
        char sdata[64][128];
        int scount = hm_split_csv(series_data[s], sdata);
        parsed_series_count[s] = scount;
        for (int i = 0; i < scount; i++) {
            parsed_series[s][i] = hm_parse_number(sdata[i]);
        }
    }
    
    if (strcmp(type, "bar") == 0) {
        /* 柱状图 */
        double max_val = 0;
        if (series_count == 0) {
            for (int i = 0; i < value_count; i++) {
                if (values[i] > max_val) max_val = values[i];
            }
        } else {
            for (int s = 0; s < series_count; s++) {
                for (int i = 0; i < parsed_series_count[s]; i++) {
                    if (parsed_series[s][i] > max_val) max_val = parsed_series[s][i];
                }
            }
        }
        if (max_val == 0) max_val = 1;
        
        int chart_w = width - padding * 2;
        int chart_h = height - padding * 2;
        
        hm_appendf(ctx, "<svg width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">", width, height, width, height);
        
        /* Y 轴网格线 */
        for (int i = 0; i <= 5; i++) {
            int y = padding + chart_h - (chart_h * i / 5);
            hm_appendf(ctx, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#eee\" stroke-width=\"1\"/>",
                       padding, y, width - padding, y);
            hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"end\" dominant-baseline=\"middle\">%.0f</text>",
                       padding - 5, y, max_val * i / 5);
        }
        
        /* X 轴 */
        hm_appendf(ctx, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#333\" stroke-width=\"1\"/>",
                   padding, height - padding, width - padding, height - padding);
        
        if (series_count == 0) {
            /* 单数据系列 */
            if (value_count == 0) value_count = 1;
            int bar_w = chart_w / value_count * 0.6;
            int gap = chart_w / value_count;
            
            for (int i = 0; i < value_count && i < label_count; i++) {
                int bar_h = (int)(values[i] / max_val * chart_h);
                int x = padding + gap * i + (gap - bar_w) / 2;
                int y = height - padding - bar_h;
                
                hm_appendf(ctx, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\" rx=\"2\"/>",
                           x, y, bar_w, bar_h, colors[0]);
                
                /* 数值标签 */
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#333\" text-anchor=\"middle\" dominant-baseline=\"auto\">%.0f</text>",
                           x + bar_w / 2, y - 5, values[i]);
                
                /* X 轴标签 */
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"middle\">%s</text>",
                           x + bar_w / 2, height - padding + 20, labels[i]);
            }
        } else {
            /* 多数据系列 */
            int group_gap = chart_w / label_count;
            int bar_w = group_gap / (series_count + 1);
            
            for (int i = 0; i < label_count; i++) {
                int group_x = padding + group_gap * i;
                
                for (int s = 0; s < series_count; s++) {
                    if (i >= parsed_series_count[s]) continue;
                    
                    double v = parsed_series[s][i];
                    int bar_h = (int)(v / max_val * chart_h);
                    int x = group_x + bar_w * s + bar_w / 2;
                    int y = height - padding - bar_h;
                    
                    hm_appendf(ctx, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\" rx=\"2\"/>",
                               x, y, bar_w - 2, bar_h, colors[s % 8]);
                }
                
                /* X 轴标签 */
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"middle\">%s</text>",
                           group_x + group_gap / 2, height - padding + 20, labels[i]);
            }
            
            /* 图例 */
            int legend_x = padding;
            int legend_y = 10;
            for (int s = 0; s < series_count; s++) {
                hm_appendf(ctx, "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" fill=\"%s\" rx=\"2\"/>",
                           legend_x, legend_y, colors[s % 8]);
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#333\" dominant-baseline=\"middle\">%s</text>",
                           legend_x + 18, legend_y + 6, series_names[s]);
                legend_x += strlen(series_names[s]) * 12 + 40;
            }
        }
        
        hm_append(ctx, "</svg>");
        
    } else if (strcmp(type, "line") == 0) {
        /* 折线图 */
        double max_val = 0;
        if (series_count == 0) {
            for (int i = 0; i < value_count; i++) {
                if (values[i] > max_val) max_val = values[i];
            }
        } else {
            for (int s = 0; s < series_count; s++) {
                for (int i = 0; i < parsed_series_count[s]; i++) {
                    if (parsed_series[s][i] > max_val) max_val = parsed_series[s][i];
                }
            }
        }
        if (max_val == 0) max_val = 1;
        
        int chart_w = width - padding * 2;
        int chart_h = height - padding * 2;
        
        hm_appendf(ctx, "<svg width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">", width, height, width, height);
        
        /* Y 轴网格线 */
        for (int i = 0; i <= 5; i++) {
            int y = padding + chart_h - (chart_h * i / 5);
            hm_appendf(ctx, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#eee\" stroke-width=\"1\"/>",
                       padding, y, width - padding, y);
            hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"end\" dominant-baseline=\"middle\">%.0f</text>",
                       padding - 5, y, max_val * i / 5);
        }
        
        /* X 轴 */
        hm_appendf(ctx, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#333\" stroke-width=\"1\"/>",
                   padding, height - padding, width - padding, height - padding);
        
        if (series_count == 0) {
            /* 单数据系列 */
            char path[4096] = "";
            int step = chart_w / (value_count - 1 > 0 ? value_count - 1 : 1);
            
            for (int i = 0; i < value_count; i++) {
                int x = padding + step * i;
                int y = height - padding - (int)(values[i] / max_val * chart_h);
                
                if (i == 0) {
                    sprintf(path + strlen(path), "M%d,%d", x, y);
                } else {
                    sprintf(path + strlen(path), " L%d,%d", x, y);
                }
                
                /* 数据点 */
                hm_appendf(ctx, "<circle cx=\"%d\" cy=\"%d\" r=\"4\" fill=\"%s\"/>", x, y, colors[0]);
                
                /* 数值标签 */
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#333\" text-anchor=\"middle\" dominant-baseline=\"auto\">%.0f</text>",
                           x, y - 10, values[i]);
                
                /* X 轴标签 */
                if (i < label_count) {
                    hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"middle\">%s</text>",
                               x, height - padding + 20, labels[i]);
                }
            }
            
            hm_appendf(ctx, "<path d=\"%s\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>", path, colors[0]);
        } else {
            /* 多数据系列 */
            int step = chart_w / (label_count - 1 > 0 ? label_count - 1 : 1);
            
            for (int s = 0; s < series_count; s++) {
                char path[4096] = "";
                
                for (int i = 0; i < parsed_series_count[s] && i < label_count; i++) {
                    double v = parsed_series[s][i];
                    int x = padding + step * i;
                    int y = height - padding - (int)(v / max_val * chart_h);
                    
                    if (i == 0) {
                        sprintf(path + strlen(path), "M%d,%d", x, y);
                    } else {
                        sprintf(path + strlen(path), " L%d,%d", x, y);
                    }
                    
                    hm_appendf(ctx, "<circle cx=\"%d\" cy=\"%d\" r=\"3\" fill=\"%s\"/>", x, y, colors[s % 8]);
                }
                
                hm_appendf(ctx, "<path d=\"%s\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>", path, colors[s % 8]);
            }
            
            /* X 轴标签 */
            for (int i = 0; i < label_count; i++) {
                int x = padding + step * i;
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#666\" text-anchor=\"middle\">%s</text>",
                           x, height - padding + 20, labels[i]);
            }
            
            /* 图例 */
            int legend_x = padding;
            int legend_y = 10;
            for (int s = 0; s < series_count; s++) {
                hm_appendf(ctx, "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" fill=\"%s\" rx=\"2\"/>",
                           legend_x, legend_y, colors[s % 8]);
                hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#333\" dominant-baseline=\"middle\">%s</text>",
                           legend_x + 18, legend_y + 6, series_names[s]);
                legend_x += strlen(series_names[s]) * 12 + 40;
            }
        }
        
        hm_append(ctx, "</svg>");
        
    } else if (strcmp(type, "pie") == 0) {
        /* 饼图 */
        char names[64][128];
        double vals[64];
        int count = 0;
        double total = 0;
        
        /* 解析 data: 名称:数值,名称:数值 */
        const char* p = data_str;
        while (*p && count < 64) {
            char name[128];
            int ni = 0;
            while (*p && *p != ':' && ni < 127) {
                name[ni++] = *p;
                p++;
            }
            name[ni] = '\0';
            hm_trim(name);
            strcpy(names[count], name);
            
            if (*p == ':') p++;
            
            char val_str[128];
            int vi = 0;
            while (*p && *p != ',' && vi < 127) {
                val_str[vi++] = *p;
                p++;
            }
            val_str[vi] = '\0';
            hm_trim(val_str);
            vals[count] = hm_parse_number(val_str);
            total += vals[count];
            
            count++;
            if (*p == ',') p++;
        }
        
        if (total == 0) total = 1;
        
        int cx = width / 2;
        int cy = height / 2;
        int r = 120;
        
        hm_appendf(ctx, "<svg width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">", width, height, width, height);
        
        double start_angle = -M_PI / 2;
        for (int i = 0; i < count; i++) {
            double angle = vals[i] / total * 2 * M_PI;
            double end_angle = start_angle + angle;
            
            int x1 = cx + (int)(r * cos(start_angle));
            int y1 = cy + (int)(r * sin(start_angle));
            int x2 = cx + (int)(r * cos(end_angle));
            int y2 = cy + (int)(r * sin(end_angle));
            
            int large_arc = (angle > M_PI) ? 1 : 0;
            
            hm_appendf(ctx, "<path d=\"M%d,%d L%d,%d A%d,%d 0 %d 1 %d,%d Z\" fill=\"%s\" stroke=\"#fff\" stroke-width=\"2\"/>",
                       cx, cy, x1, y1, r, r, large_arc, x2, y2, colors[i % 8]);
            
            /* 标签 */
            double mid_angle = start_angle + angle / 2;
            int label_x = cx + (int)((r + 20) * cos(mid_angle));
            int label_y = cy + (int)((r + 20) * sin(mid_angle));
            
            hm_appendf(ctx, "<text x=\"%d\" y=\"%d\" font-size=\"12\" fill=\"#333\" text-anchor=\"%s\" dominant-baseline=\"middle\">%s (%.0f%%)</text>",
                       label_x, label_y,
                       cos(mid_angle) > 0 ? "start" : "end",
                       names[i], vals[i] / total * 100);
            
            start_angle = end_angle;
        }
        
        hm_append(ctx, "</svg>");
    }
    
    hm_append(ctx, "</div>\n");
    
    
    free(x_axis);
    free(data_str);
    free(series_names);
    free(series_data);
}

void hm_parse_chart(HM_Context* ctx, const char* lines[], int start, int end) {
    /* 收集图表代码（堆分配） */
    char* chart_code = (char*)malloc(HM_MAX_LEN);
    if (!chart_code) return;
    chart_code[0] = '\0';
    
    for (int i = start + 1; i < end; i++) {
        strncat(chart_code, lines[i], HM_MAX_LEN - strlen(chart_code) - 1);
        strncat(chart_code, "\n", HM_MAX_LEN - strlen(chart_code) - 1);
    }
    
    hm_render_chart(ctx, chart_code);
    
    free(chart_code);
}

/* ============================================
 * 数学公式渲染
 * ============================================ */

/* 符号查找表（按字母序排列，用于二分查找） */
typedef struct { const char* name; const char* symbol; } hm_symbol_entry;
static const hm_symbol_entry hm_symbol_table[] = {
    {"Delta", "Δ"}, {"Gamma", "Γ"}, {"Lambda", "Λ"}, {"Omega", "Ω"},
    {"Phi", "Φ"}, {"Pi", "Π"}, {"Psi", "Ψ"}, {"Sigma", "Σ"},
    {"Theta", "Θ"}, {"Xi", "Ξ"}, {"alpha", "α"}, {"approx", "≈"},
    {"beta", "β"}, {"cdot", "·"}, {"cdots", "⋯"}, {"chi", "χ"},
    {"delta", "δ"}, {"div", "÷"}, {"dots", "…"}, {"epsilon", "ε"},
    {"eta", "η"}, {"gamma", "γ"}, {"geq", "≥"}, {"infty", "∞"},
    {"int", "∫"}, {"iota", "ι"}, {"kappa", "κ"}, {"lambda", "λ"},
    {"leq", "≤"}, {"lim", "lim"}, {"mu", "μ"}, {"neq", "≠"},
    {"nu", "ν"}, {"omega", "ω"}, {"phi", "φ"}, {"pi", "π"},
    {"pm", "±"}, {"prod", "∏"}, {"rho", "ρ"}, {"sigma", "σ"},
    {"sum", "∑"}, {"tau", "τ"}, {"theta", "θ"}, {"times", "×"},
    {"to", "→"}, {"upsilon", "υ"}, {"xi", "ξ"}, {"zeta", "ζ"},
};
#define HM_SYMBOL_COUNT (sizeof(hm_symbol_table) / sizeof(hm_symbol_table[0]))

static const char* hm_lookup_symbol(const char* cmd) {
    int lo = 0, hi = (int)HM_SYMBOL_COUNT - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        int cmp = strcmp(cmd, hm_symbol_table[mid].name);
        if (cmp == 0) return hm_symbol_table[mid].symbol;
        if (cmp < 0) hi = mid - 1; else lo = mid + 1;
    }
    return NULL;
}

static void hm_replace_symbols(HM_Context* ctx, const char* math) {
    int len = strlen(math);
    int i = 0;

    while (i < len) {
        /* 希腊字母和符号 */
        if (math[i] == '\\') {
            i++;
            char cmd[32];
            int ci = 0;
            while (i < len && isalpha(math[i]) && ci < 31) {
                cmd[ci++] = math[i++];
            }
            cmd[ci] = '\0';

            const char* symbol = hm_lookup_symbol(cmd);

            /* 分数 */
            if (strcmp(cmd, "frac") == 0) {
                /* 解析 \frac{a}{b} */
                /* 跳过第一个 { */
                while (i < len && math[i] != '{') i++;
                if (math[i] == '{') i++;
                
                char num[256];
                int ni = 0;
                while (i < len && math[i] != '}' && ni < 255) {
                    num[ni++] = math[i++];
                }
                num[ni] = '\0';
                if (math[i] == '}') i++;
                
                /* 跳过第二个 { */
                while (i < len && math[i] != '{') i++;
                if (math[i] == '{') i++;
                
                char den[256];
                int di = 0;
                while (i < len && math[i] != '}' && di < 255) {
                    den[di++] = math[i++];
                }
                den[di] = '\0';
                if (math[i] == '}') i++;
                
                hm_appendf(ctx, "<span style=\"display:inline-block;text-align:center;vertical-align:middle;\">"
                                "<span style=\"display:block;border-bottom:1px solid;padding:0 4px;\">%s</span>"
                                "<span style=\"display:block;padding:0 4px;\">%s</span>"
                                "</span>", num, den);
                continue;
            }
            
            /* 根号 */
            else if (strcmp(cmd, "sqrt") == 0) {
                char radicand[256];
                int ri = 0;
                
                /* 检查是否有 [n] */
                char root[32] = "";
                if (math[i] == '[') {
                    i++;
                    int rti = 0;
                    while (i < len && math[i] != ']' && rti < 31) {
                        root[rti++] = math[i++];
                    }
                    root[rti] = '\0';
                    if (math[i] == ']') i++;
                }
                
                /* 解析 {content} */
                if (math[i] == '{') {
                    i++;
                    while (i < len && math[i] != '}' && ri < 255) {
                        radicand[ri++] = math[i++];
                    }
                    radicand[ri] = '\0';
                    if (math[i] == '}') i++;
                } else {
                    /* 单字符 */
                    radicand[0] = math[i++];
                    radicand[1] = '\0';
                }
                
                if (strlen(root) > 0) {
                    hm_appendf(ctx, "<span style=\"position:relative;display:inline-block;\">"
                                    "<sup style=\"position:absolute;left:0;top:-0.5em;font-size:0.7em;\">%s</sup>"
                                    "<span style=\"border-top:1px solid;padding:0 4px;margin-left:0.5em;\">%s</span>"
                                    "</span>", root, radicand);
                } else {
                    hm_appendf(ctx, "<span style=\"border-top:1px solid;padding:0 4px;\">√%s</span>", radicand);
                }
                continue;
            }
            
            if (symbol) {
                hm_append(ctx, symbol);
            } else {
                hm_append(ctx, "\\");
                hm_append(ctx, cmd);
            }
        }
        /* 上标 */
        else if (math[i] == '^') {
            i++;
            char sup[256];
            int si = 0;
            if (math[i] == '{') {
                i++;
                while (i < len && math[i] != '}' && si < 255) {
                    sup[si++] = math[i++];
                }
                if (math[i] == '}') i++;
            } else {
                sup[si++] = math[i++];
            }
            sup[si] = '\0';
            hm_appendf(ctx, "<sup>%s</sup>", sup);
        }
        /* 下标 */
        else if (math[i] == '_') {
            i++;
            char sub[256];
            int si = 0;
            if (math[i] == '{') {
                i++;
                while (i < len && math[i] != '}' && si < 255) {
                    sub[si++] = math[i++];
                }
                if (math[i] == '}') i++;
            } else {
                sub[si++] = math[i++];
            }
            sub[si] = '\0';
            hm_appendf(ctx, "<sub>%s</sub>", sub);
        }
        /* 空格 */
        else if (math[i] == ' ') {
            hm_append(ctx, "&nbsp;");
            i++;
        }
        /* 普通字符 */
        else {
            char c[2] = {math[i], '\0'};
            hm_append(ctx, c);
            i++;
        }
    }
}

void hm_render_math(HM_Context* ctx, const char* math, int inline_mode) {
    if (inline_mode) {
        hm_append(ctx, "<span class=\"math math-inline\" style=\"font-family:'Times New Roman',serif;font-style:italic;\">");
        hm_replace_symbols(ctx, math);
        hm_append(ctx, "</span>");
    } else {
        hm_append(ctx, "<div class=\"math math-block\" style=\"text-align:center;margin:1em 0;font-family:'Times New Roman',serif;font-style:italic;font-size:1.2em;\">");
        hm_replace_symbols(ctx, math);
        hm_append(ctx, "</div>\n");
    }
}

void hm_parse_math_block(HM_Context* ctx, const char* lines[], int start, int end) {
    char math[HM_MAX_LEN];
    int math_len = 0;
    math[0] = '\0';
    
    for (int i = start + 1; i < end; i++) {
        if (math_len > 0 && math_len < HM_MAX_LEN - 1) {
            math[math_len++] = ' ';
            math[math_len] = '\0';
        }
        int line_len = strlen(lines[i]);
        if (math_len + line_len < HM_MAX_LEN - 1) {
            memcpy(math + math_len, lines[i], line_len);
            math_len += line_len;
            math[math_len] = '\0';
        }
    }
    
    hm_render_math(ctx, math, 0);
}

/* ============================================
 * 自定义组件
 * ============================================ */

static int hm_is_component_start(const char* line, char type[64], char title[256]) {
    if (strncmp(line, ":::", 3) != 0) return 0;
    
    const char* p = line + 3;
    while (*p && isspace(*p)) p++;
    
    /* 提取类型 */
    char* t = type;
    while (*p && !isspace(*p) && t - type < 63) {
        *t++ = *p++;
    }
    *t = '\0';
    
    /* 提取标题 */
    while (*p && isspace(*p)) p++;
    strncpy(title, p, 255);
    title[255] = '\0';
    hm_trim(title);
    
    return 1;
}

static int hm_is_component_end(const char* line) {
    return strcmp(line, ":::") == 0;
}

void hm_parse_component(HM_Context* ctx, const char* lines[], int start, int end) {
    char type[64], title[256];
    hm_is_component_start(lines[start], type, title);
    
    if (strcmp(type, "card") == 0) {
        hm_append(ctx, "<div class=\"card\" style=\"border:1px solid #e0e0e0;border-radius:8px;padding:16px;margin:16px 0;background:#fff;box-shadow:0 2px 4px rgba(0,0,0,0.1);\">\n");
        if (strlen(title) > 0) {
            hm_appendf(ctx, "<div class=\"card-title\" style=\"font-weight:bold;font-size:1.1em;margin-bottom:12px;padding-bottom:8px;border-bottom:1px solid #eee;\">%s</div>\n", title);
        }
        hm_append(ctx, "<div class=\"card-body\">\n");
        
        /* 解析内容 */
        const char* content_lines[HM_MAX_LINES];
        int content_start = start + 1;
        int content_end = end - 1;
        for (int i = content_start; i <= content_end; i++) {
            content_lines[i - content_start] = lines[i];
        }
        hm_parse_block(ctx, content_lines, 0, content_end - content_start);
        
        hm_append(ctx, "</div>\n</div>\n");
        
    } else if (strcmp(type, "tip") == 0 || strcmp(type, "note") == 0 ||
               strcmp(type, "warning") == 0 || strcmp(type, "danger") == 0 ||
               strcmp(type, "success") == 0) {
        
        const char* bg_color = "#e3f2fd";
        const char* border_color = "#2196f3";
        const char* text_color = "#1565c0";
        const char* icon = "💡";
        
        if (strcmp(type, "tip") == 0) {
            bg_color = "#e3f2fd"; border_color = "#2196f3"; text_color = "#1565c0"; icon = "💡";
        } else if (strcmp(type, "note") == 0) {
            bg_color = "#f5f5f5"; border_color = "#9e9e9e"; text_color = "#424242"; icon = "📝";
        } else if (strcmp(type, "warning") == 0) {
            bg_color = "#fff3e0"; border_color = "#ff9800"; text_color = "#e65100"; icon = "⚠️";
        } else if (strcmp(type, "danger") == 0) {
            bg_color = "#ffebee"; border_color = "#f44336"; text_color = "#c62828"; icon = "❌";
        } else if (strcmp(type, "success") == 0) {
            bg_color = "#e8f5e9"; border_color = "#4caf50"; text_color = "#2e7d32"; icon = "✅";
        }
        
        hm_appendf(ctx, "<div class=\"alert alert-%s\" style=\"padding:12px 16px;margin:16px 0;border-radius:4px;border-left:4px solid %s;background:%s;color:%s;\">\n",
                   type, border_color, bg_color, text_color);
        
        hm_appendf(ctx, "<span style=\"margin-right:8px;\">%s</span>", icon);
        
        /* 解析内容 */
        const char* content_lines[HM_MAX_LINES];
        int content_start = start + 1;
        int content_end = end - 1;
        for (int i = content_start; i <= content_end; i++) {
            content_lines[i - content_start] = lines[i];
        }
        hm_parse_block(ctx, content_lines, 0, content_end - content_start);
        
        hm_append(ctx, "</div>\n");
        
    } else if (strcmp(type, "tabs") == 0) {
        /* 标签页 */
        hm_append(ctx, "<div class=\"tabs\" style=\"margin:16px 0;\">\n");
        
        /* 收集所有标签 */
        char tab_names[32][128];
        int tab_starts[32];
        int tab_ends[32];
        int tab_count = 0;
        
        for (int i = start + 1; i < end; i++) {
            char t[64], title[256];
            if (hm_is_component_start(lines[i], t, title) && strcmp(t, "tab") == 0) {
                if (tab_count > 0) {
                    tab_ends[tab_count - 1] = i - 1;
                }
                strcpy(tab_names[tab_count], title);
                tab_starts[tab_count] = i + 1;
                tab_count++;
            }
        }
        if (tab_count > 0) {
            tab_ends[tab_count - 1] = end - 1;
        }
        
        /* 标签按钮 */
        hm_append(ctx, "<div class=\"tab-buttons\" style=\"display:flex;border-bottom:2px solid #e0e0e0;margin-bottom:0;\">\n");
        for (int i = 0; i < tab_count; i++) {
            const char* active = (i == 0) ? "border-color:#2196f3;color:#2196f3;background:#f5f5f5;" : "";
            hm_appendf(ctx, "<button class=\"tab-button\" style=\"padding:8px 16px;border:none;background:transparent;cursor:pointer;border-bottom:2px solid transparent;margin-bottom:-2px;font-size:14px;%s\" onclick=\"this.parentElement.parentElement.querySelectorAll('.tab-content').forEach(c=>c.style.display='none');this.parentElement.parentElement.querySelector('.tab-content-%d').style.display='block';this.parentElement.querySelectorAll('.tab-button').forEach(b=>{b.style.borderColor='transparent';b.style.color='inherit';b.style.background='transparent';});this.style.borderColor='#2196f3';this.style.color='#2196f3';this.style.background='#f5f5f5';\">%s</button>\n",
                       active, i, tab_names[i]);
        }
        hm_append(ctx, "</div>\n");
        
        /* 标签内容 */
        for (int i = 0; i < tab_count; i++) {
            const char* display = (i == 0) ? "block" : "none";
            hm_appendf(ctx, "<div class=\"tab-content tab-content-%d\" style=\"display:%s;padding:16px;border:1px solid #e0e0e0;border-top:none;background:#fff;\">\n", i, display);
            
            const char* content_lines[HM_MAX_LINES];
            for (int j = tab_starts[i]; j <= tab_ends[i]; j++) {
                content_lines[j - tab_starts[i]] = lines[j];
            }
            hm_parse_block(ctx, content_lines, 0, tab_ends[i] - tab_starts[i]);
            
            hm_append(ctx, "</div>\n");
        }
        
        hm_append(ctx, "</div>\n");
        
    } else if (strcmp(type, "collapse") == 0) {
        /* 折叠面板 */
        hm_append(ctx, "<details class=\"collapse\" style=\"margin:16px 0;border:1px solid #e0e0e0;border-radius:4px;overflow:hidden;\">\n");
        hm_appendf(ctx, "<summary style=\"padding:12px 16px;background:#f5f5f5;cursor:pointer;font-weight:bold;\">%s</summary>\n", title);
        hm_append(ctx, "<div style=\"padding:16px;\">\n");
        
        const char* content_lines[HM_MAX_LINES];
        int content_start = start + 1;
        int content_end = end - 1;
        for (int i = content_start; i <= content_end; i++) {
            content_lines[i - content_start] = lines[i];
        }
        hm_parse_block(ctx, content_lines, 0, content_end - content_start);
        
        hm_append(ctx, "</div>\n</details>\n");
    }
}

/* ============================================
 * 列表解析
 * ============================================ */

static int hm_is_list_item(const char* line) {
    if (!line || !*line) return 0;
    
    /* 跳过缩进 */
    const char* p = line;
    while (*p == ' ' || *p == '\t') p++;
    
    /* 无序列表 */
    if (*p == '-' || *p == '*' || *p == '+') {
        if (p[1] == ' ') return 1;
    }
    
    /* 有序列表 */
    if (isdigit(*p)) {
        while (isdigit(*p)) p++;
        if (*p == '.' && p[1] == ' ') return 1;
    }
    
    return 0;
}

static int hm_get_list_depth(const char* line) {
    int depth = 0;
    const char* p = line;
    while (*p == ' ' || *p == '\t') {
        if (*p == ' ') depth++;
        else depth += 4; /* tab = 4 spaces */
        p++;
    }
    return depth / 4 + 1;
}

void hm_parse_list(HM_Context* ctx, const char* lines[], int start, int end) {
    /* 判断是有序还是无序列表 */
    const char* first = lines[start];
    while (*first == ' ' || *first == '\t') first++;
    int ordered = isdigit(*first);
    
    if (ordered) {
        hm_append(ctx, "<ol>\n");
    } else {
        hm_append(ctx, "<ul>\n");
    }
    
    for (int i = start; i <= end; i++) {
        const char* line = lines[i];
        
        /* 跳过缩进和列表标记 */
        const char* p = line;
        while (*p == ' ' || *p == '\t') p++;
        
        /* 跳过列表标记 */
        if (isdigit(*p)) {
            while (isdigit(*p)) p++;
            if (*p == '.') p++;
            if (*p == ' ') p++;
        } else if (*p == '-' || *p == '*' || *p == '+') {
            p++;
            if (*p == ' ') p++;
        }
        
        hm_append(ctx, "<li>");
        hm_parse_inline(ctx, p);
        hm_append(ctx, "</li>\n");
    }
    
    if (ordered) {
        hm_append(ctx, "</ol>\n");
    } else {
        hm_append(ctx, "</ul>\n");
    }
}

/* ============================================
 * 主解析函数
 * ============================================ */

void hm_parse_block(HM_Context* ctx, const char* lines[], int start, int end) {
    int i = start;
    
    while (i <= end) {
        const char* line = lines[i];
        
        /* 空行 */
        if (strlen(line) == 0) {
            i++;
            continue;
        }
        
        /* 标题 */
        if (line[0] == '#') {
            hm_parse_heading(ctx, line);
            i++;
            continue;
        }
        
        /* 分割线 */
        if ((strncmp(line, "---", 3) == 0 && strlen(line) == 3) ||
            (strncmp(line, "***", 3) == 0 && strlen(line) == 3) ||
            (strncmp(line, "___", 3) == 0 && strlen(line) == 3)) {
            hm_parse_hr(ctx);
            i++;
            continue;
        }
        
        /* 代码块 */
        if (strncmp(line, "```", 3) == 0) {
            int j = i + 1;
            while (j <= end && strncmp(lines[j], "```", 3) != 0) j++;
            
            /* 检查是否是图表代码块 */
            char lang[32] = "";
            if (strlen(line) > 3) {
                strncpy(lang, line + 3, 31);
                lang[31] = '\0';
                hm_trim(lang);
            }
            
            if (strcmp(lang, "chart") == 0) {
                hm_parse_chart(ctx, lines, i, j);
            } else {
                hm_parse_code_block(ctx, lines, i, j);
            }
            
            i = j + 1;
            continue;
        }
        
        /* 数学公式块 */
        if (strcmp(line, "$$") == 0) {
            int j = i + 1;
            while (j <= end && strcmp(lines[j], "$$") != 0) j++;
            hm_parse_math_block(ctx, lines, i, j);
            i = j + 1;
            continue;
        }
        
        /* 自定义组件 */
        char comp_type[64], comp_title[256];
        if (hm_is_component_start(line, comp_type, comp_title)) {
            /* 找到对应的结束标记 */
            int depth = 1;
            int j = i + 1;
            while (j <= end && depth > 0) {
                char t[64], title[256];
                if (hm_is_component_start(lines[j], t, title)) {
                    depth++;
                } else if (hm_is_component_end(lines[j])) {
                    depth--;
                }
                if (depth > 0) j++;
            }
            
            hm_parse_component(ctx, lines, i, j);
            i = j + 1;
            continue;
        }
        
        /* 表格 */
        if (line[0] == '|' && i + 1 <= end && hm_is_table_separator(lines[i + 1])) {
            int j = i + 2;
            while (j <= end && lines[j][0] == '|') j++;
            j--;
            
            hm_parse_table(ctx, lines, i, j);
            i = j + 1;
            continue;
        }
        
        /* 引用 */
        if (line[0] == '>') {
            int j = i + 1;
            while (j <= end && lines[j][0] == '>') j++;
            j--;
            
            hm_parse_blockquote(ctx, lines, i, j);
            i = j + 1;
            continue;
        }
        
        /* 列表 */
        if (hm_is_list_item(line)) {
            int j = i + 1;
            while (j <= end && (hm_is_list_item(lines[j]) || strlen(lines[j]) == 0)) {
                if (strlen(lines[j]) == 0 && j + 1 <= end && !hm_is_list_item(lines[j + 1])) {
                    break;
                }
                j++;
            }
            while (j > i && strlen(lines[j - 1]) == 0) j--;
            j--;
            
            hm_parse_list(ctx, lines, i, j);
            i = j + 1;
            continue;
        }
        
        /* 变量定义（跳过，已预处理） */
        if (strncmp(line, "@var ", 5) == 0) {
            i++;
            continue;
        }
        
        /* 段落 */
        int j = i;
        while (j <= end && strlen(lines[j]) > 0 &&
               lines[j][0] != '#' &&
               strncmp(lines[j], "```", 3) != 0 &&
               strcmp(lines[j], "$$") != 0 &&
               lines[j][0] != '>' &&
               lines[j][0] != '|' &&
               !hm_is_list_item(lines[j]) &&
               !hm_is_component_start(lines[j], comp_type, comp_title) &&
               strncmp(lines[j], "---", 3) != 0 &&
               strncmp(lines[j], "***", 3) != 0 &&
               strncmp(lines[j], "___", 3) != 0) {
            j++;
        }
        j--;
        
        hm_parse_paragraph(ctx, lines, i, j);
        i = j + 1;
    }
}

int hm_parse(HM_Context* ctx, const char* input, char* output, int output_size) {
    if (!ctx || !input || !output || output_size <= 0) return -1;
    
    ctx->output = output;
    ctx->output_size = output_size;
    ctx->output_pos = 0;
    output[0] = '\0';
    
    /* 复制输入以便修改（堆分配，避免栈溢出） */
    char* input_copy = (char*)malloc(HM_MAX_LEN);
    if (!input_copy) return -1;
    strncpy(input_copy, input, HM_MAX_LEN - 1);
    input_copy[HM_MAX_LEN - 1] = '\0';
    
    /* 拆分为行（堆分配） */
    const char** lines = (const char**)malloc(HM_MAX_LINES * sizeof(char*));
    if (!lines) {
        free(input_copy);
        return -1;
    }
    int line_count = 0;
    
    char* p = input_copy;
    while (*p && line_count < HM_MAX_LINES) {
        lines[line_count++] = p;
        while (*p && *p != '\n') p++;
        if (*p == '\n') {
            *p = '\0';
            p++;
        }
    }
    
    /* 去除每行末尾的 \r */
    for (int i = 0; i < line_count; i++) {
        char* line = (char*)lines[i];
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\r') {
            line[len - 1] = '\0';
        }
    }
    
    /* 预处理：提取变量定义 */
    hm_extract_vars(ctx, lines, line_count);
    
    /* 调试：打印所有行 */
    for (int d = 0; d < line_count; d++) {
    }
    
    /* 预处理：变量替换（对每一行） */
    for (int i = 0; i < line_count; i++) {
        char line_copy[4096];
        strncpy(line_copy, lines[i], 4095);
        line_copy[4095] = '\0';
        hm_preprocess_vars(ctx, line_copy, 4096);
        memcpy((char*)lines[i], line_copy, strlen(line_copy) + 1);
    }
    
    /* HTML 头部 */
    hm_append(ctx, "<!DOCTYPE html>\n<html lang=\"zh-CN\">\n<head>\n");
    hm_append(ctx, "<meta charset=\"UTF-8\">\n");
    hm_append(ctx, "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n");
    hm_append(ctx, "<title>HyperMark Document</title>\n");
    hm_append(ctx, "<style>\n");
    hm_append(ctx, "body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, 'Helvetica Neue', Arial, sans-serif; line-height: 1.6; color: #333; max-width: 900px; margin: 0 auto; padding: 20px; }\n");
    hm_append(ctx, "h1, h2, h3, h4, h5, h6 { margin-top: 1.5em; margin-bottom: 0.5em; font-weight: 600; }\n");
    hm_append(ctx, "h1 { font-size: 2em; border-bottom: 2px solid #eee; padding-bottom: 0.3em; }\n");
    hm_append(ctx, "h2 { font-size: 1.5em; border-bottom: 1px solid #eee; padding-bottom: 0.3em; }\n");
    hm_append(ctx, "h3 { font-size: 1.25em; }\n");
    hm_append(ctx, "p { margin: 1em 0; }\n");
    hm_append(ctx, "code { background: #f5f5f5; padding: 2px 6px; border-radius: 3px; font-family: 'Consolas', 'Monaco', monospace; font-size: 0.9em; }\n");
    hm_append(ctx, "pre { background: #f5f5f5; padding: 16px; border-radius: 6px; overflow-x: auto; }\n");
    hm_append(ctx, "pre code { background: none; padding: 0; }\n");
    hm_append(ctx, "blockquote { margin: 1em 0; padding: 10px 20px; border-left: 4px solid #ddd; background: #f9f9f9; color: #666; }\n");
    hm_append(ctx, "table { border-collapse: collapse; width: 100%; margin: 1em 0; }\n");
    hm_append(ctx, "th, td { border: 1px solid #ddd; padding: 8px 12px; text-align: left; }\n");
    hm_append(ctx, "th { background: #f5f5f5; font-weight: 600; }\n");
    hm_append(ctx, "tr:nth-child(even) { background: #fafafa; }\n");
    hm_append(ctx, "hr { border: none; border-top: 1px solid #eee; margin: 2em 0; }\n");
    hm_append(ctx, "img { max-width: 100%; height: auto; }\n");
    hm_append(ctx, "a { color: #2196f3; text-decoration: none; }\n");
    hm_append(ctx, "a:hover { text-decoration: underline; }\n");
    hm_append(ctx, "mark { background: #fff59d; padding: 2px 4px; border-radius: 2px; }\n");
    hm_append(ctx, "del { color: #999; }\n");
    hm_append(ctx, "ul, ol { padding-left: 2em; }\n");
    hm_append(ctx, "li { margin: 0.3em 0; }\n");
    hm_append(ctx, "</style>\n");
    hm_append(ctx, "</head>\n<body>\n");
    
    /* 解析内容 */
    hm_parse_block(ctx, lines, 0, line_count - 1);
    
    /* HTML 尾部 */
    hm_append(ctx, "</body>\n</html>\n");
    
    /* 清理内存 */
    free((void*)lines);
    free(input_copy);
    
    return ctx->output_pos;
}
