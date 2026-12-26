#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "backend/asm_generator.h"
#include "frontend/ast_nodes.h"

void generate_asm(node *ast, int len, FILE *file) {
    bool matched_out = false;

    fprintf(file, "format ELF64 executable 3\n\n");
    fprintf(file, "segment readable writeable\n");

    printf("asm init done\n");
    
    for (int i = 0; i < len; i++) {
        if (ast[i].out != NULL) {
            matched_out = true;
            printf("asm: matched func out, editing data section\n");
            printf("\t%s db \"%s\",10\n", ast[i].out->string.value, ast[i].out->string.value);
            fprintf(file, "\t%s db \"%s\",10\n", ast[i].out->string.value, ast[i].out->string.value);
        }

        else if (ast[i].data != NULL) {
            printf("asm: matched attr data\n");
            fprintf(file, "\t%s\n", ast[i].data->string.value);
            printf("\t%s\n", ast[i].data->string.value);
        }
    }

    printf("asm data init done\n");

    fprintf(file, "\nsegment readable executable\n");
    fprintf(file, "\tentry $\n");

    for (int i = 0; i < len; i++) {
        if (ast[i].out != NULL) {
            printf("asm: matched func out, editing code section\n");
            fprintf(file, "\t\tmov rsi, %s\n", ast[i].out->string.value);
            fprintf(file, "\t\tmov rdx, %zu\n", strlen(ast[i].out->string.value) + 1);
            fprintf(file, "\t\tcall mk_out\n");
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

    if (matched_out) {
        fprintf(file, "\tmk_out:\n");
        fprintf(file, "\t\tmov rax, 1\n");
        fprintf(file, "\t\tmov rdi, 1\n");
        fprintf(file, "\t\tsyscall\n");
        fprintf(file, "\t\tret");
    }

    printf("asm done\n");
}