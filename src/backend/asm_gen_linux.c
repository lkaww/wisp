#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "backend/asm_generator.h"
#include "frontend/ast_nodes.h"

void generate_asm(node *ast, int len, FILE *file) {
    printf("GENERATING ASM\n");

    bool matched_println = false;
    bool same_data = false;

    fprintf(file, "format ELF64 executable 3\n\n");
    fprintf(file, "segment readable writeable\n");

    char **datas = malloc(256 * sizeof(char*));
    
    for (int i = 0; i < len; i++) {
        if (ast[i].println != NULL) {
            matched_println = true;
            same_data = false;

            for (int j = 0; j < 256; j++) {
                if (datas[j] == NULL)
                    break;

                else if (strcmp(ast[i].println->string.value, datas[j]) == 0) {
                    printf("asm: find same data with %s, skipping\n", ast[i].println->string.value);
                    same_data = true;
                    break;
                }
            }

            if (!same_data) {
                printf("asm: matched func println, editing data section\n");
                printf("\t%s db \"%s\",10\n", ast[i].println->string.value, ast[i].println->string.value);
                fprintf(file, "\t%s db \"%s\",10\n", ast[i].println->string.value, ast[i].println->string.value);
                
                if (datas[i] == NULL)
                    datas[i] = strdup(ast[i].println->string.value);
            }
        }

        else if (ast[i].data != NULL) {
            printf("asm: matched attr data, ignoring same data skipping\n");
            fprintf(file, "\t%s\n", ast[i].data->string.value);
            printf("\t%s\n", ast[i].data->string.value);
        }

        else if (ast[i].var_string != NULL) {
            same_data = false;

            for (int j = 0; j < 256; j++) {
                if (datas[j] == NULL)
                    break;

                else if (strcmp(ast[i].var_string->name.value, datas[j]) == 0 || strcmp(ast[i].var_string->string.value, datas[j]) == 0) {
                    printf("asm: find same data with variable %s, skipping\n", ast[i].var_string->name.value);
                    same_data = true;
                    break;
                }
            }

            if (!same_data) {
                printf("asm: matched variable declaration, editing data section\n");
                printf("\t%s db \"%s\"\n", ast[i].var_string->name.value, ast[i].var_string->string.value);
                fprintf(file, "\t%s db \"%s\"\n", ast[i].var_string->name.value, ast[i].var_string->string.value);
                
                if (datas[i] == NULL) {
                    datas[i] = strdup(ast[i].var_string->name.value);
                    datas[i+1] = strdup(ast[i].var_string->string.value);
                }
            }
        }
    }

    free(datas);

    printf("asm data init done\n");

    fprintf(file, "\nsegment readable executable\n");
    fprintf(file, "\tentry $\n");

    for (int i = 0; i < len; i++) {
        if (ast[i].println != NULL) {
            printf("asm: matched func println, editing code section\n");
            fprintf(file, "\t\tmov rsi, %s\n", ast[i].println->string.value);
            fprintf(file, "\t\tmov rdx, %zu\n", strlen(ast[i].println->string.value) + 1);
            fprintf(file, "\t\tcall println\n");
        }

        else if (ast[i].code != NULL) {
            printf("asm: matched attr code, editing code section\n");
            fprintf(file, "\t\t%s\n", ast[i].code->string.value);
            printf("\t\t%s\n", ast[i].code->string.value);
        }
    }

    fprintf(file, "\n\t\tmov rax, 60\n");
    fprintf(file, "\t\txor rdi, rdi\n");
    fprintf(file, "\t\tsyscall\n\n");

    if (matched_println) {
        fprintf(file, "\tprintln:\n");
        fprintf(file, "\t\tmov rax, 1\n");
        fprintf(file, "\t\tmov rdi, 1\n");
        fprintf(file, "\t\tsyscall\n");
        fprintf(file, "\t\tret");
    }

    printf("asm done\n");
}