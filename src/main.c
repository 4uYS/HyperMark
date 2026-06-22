/*
 * HyperMark - 主程序入口
 * 用法：hypermark [选项] 输入文件 [输出文件]
 */

#include "hypermark.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void print_usage(const char* prog) {
    printf("HyperMark v1.0 - 比 Markdown 更强大的标记语言\n");
    printf("\n");
    printf("用法：%s [选项] 输入文件 [输出文件]\n", prog);
    printf("\n");
    printf("选项：\n");
    printf("  -h, --help     显示帮助信息\n");
    printf("  -v, --version  显示版本信息\n");
    printf("  -o <文件>      指定输出文件（默认：输入文件名.html）\n");
    printf("\n");
    printf("示例：\n");
    printf("  %s input.md\n", prog);
    printf("  %s input.md output.html\n", prog);
    printf("  %s -o output.html input.md\n", prog);
}

static void print_version() {
    printf("HyperMark v1.0\n");
    printf("纯 C 语言实现，零第三方库依赖\n");
}

int main(int argc, char* argv[]) {
    const char* input_file = NULL;
    const char* output_file = NULL;
    
    /* 解析命令行参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                output_file = argv[++i];
            } else {
                fprintf(stderr, "错误：-o 选项需要指定输出文件\n");
                return 1;
            }
        } else if (argv[i][0] != '-') {
            if (!input_file) {
                input_file = argv[i];
            } else if (!output_file) {
                output_file = argv[i];
            }
        }
    }
    
    if (!input_file) {
        print_usage(argv[0]);
        return 1;
    }
    
    /* 读取输入文件 */
    FILE* fp = fopen(input_file, "r");
    if (!fp) {
        fprintf(stderr, "错误：无法打开输入文件 %s\n", input_file);
        return 1;
    }
    
    char* input = (char*)malloc(HM_MAX_LEN);
    if (!input) {
        fprintf(stderr, "错误：内存分配失败\n");
        fclose(fp);
        return 1;
    }
    
    size_t input_len = fread(input, 1, HM_MAX_LEN - 1, fp);
    input[input_len] = '\0';
    fclose(fp);
    
    /* 生成输出文件名 */
    char default_output[512];
    if (!output_file) {
        strncpy(default_output, input_file, 511);
        default_output[511] = '\0';
        
        /* 替换扩展名为 .html */
        char* dot = strrchr(default_output, '.');
        if (dot) {
            strcpy(dot, ".html");
        } else {
            strcat(default_output, ".html");
        }
        output_file = default_output;
    }
    
    /* 分配解析器上下文（堆分配，避免栈溢出） */
    HM_Context* ctx = (HM_Context*)malloc(sizeof(HM_Context));
    if (!ctx) {
        fprintf(stderr, "错误：内存分配失败\n");
        free(input);
        return 1;
    }
    hm_init(ctx);
    
    /* 分配输出缓冲区 */
    char* output = (char*)malloc(HM_MAX_LEN * 4);
    if (!output) {
        fprintf(stderr, "错误：内存分配失败\n");
        free(ctx);
        free(input);
        return 1;
    }
    
    int output_len = hm_parse(ctx, input, output, HM_MAX_LEN * 4);
    
    if (output_len < 0) {
        fprintf(stderr, "错误：解析失败\n");
        free(output);
        free(ctx);
        free(input);
        return 1;
    }
    
    /* 写入输出文件 */
    fp = fopen(output_file, "w");
    if (!fp) {
        fprintf(stderr, "错误：无法写入输出文件 %s\n", output_file);
        free(output);
        free(ctx);
        free(input);
        return 1;
    }
    
    fwrite(output, 1, output_len, fp);
    fclose(fp);
    
    printf("✓ 成功生成：%s\n", output_file);
    printf("  输入大小：%zu 字节\n", input_len);
    printf("  输出大小：%d 字节\n", output_len);
    
    /* 清理内存 */
    free(output);
    free(ctx);
    free(input);
    
    return 0;
}
