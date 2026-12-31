#include <stdio.h>
#include <stdlib.h>

#include "frontend/token.h"
#include "frontend/ast_nodes.h"

#include "frontend/parser.h"
#include "frontend/lexer.h"
#include "backend/asm_generator.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "bad usage\n");
        printf("usage: \n");
        printf("./wisp <input> <output>\n");
        return 1;
    }

    FILE* input = fopen(argv[1], "r");

    if (input == NULL) {
        fprintf(stderr, "no such file: %s\n", argv[1]);
        fclose(input);
        return 2;
    }

    int tokens_count = 0;
    token *tokens = analyze_file(input, &tokens_count);
    fclose(input);

    int nodes_count = 0;
    node *ast = analyze_tokens(tokens, tokens_count, &nodes_count);
    free(tokens);

    if (ast == NULL) {
        free(ast);
        return 4;
    }

    printf("nodes count: %d\n", nodes_count);

    char outasm[256];
    snprintf(outasm, sizeof(outasm), "%s.s", argv[2]);

    FILE *outputasm = fopen(outasm, "w");
    generate_asm(ast, nodes_count, outputasm);
    free(ast);
    fclose(outputasm);

    char cmd[256];
    snprintf(cmd, sizeof(cmd), "./fasm/fasm %s %s", outasm, argv[2]);

    if (system(cmd) != 0) {
        fprintf(stderr, "fasm failed\n");
        return 3;
    }

    //else
        //remove(outasm);

    printf("compiled succesfully\n");

    return 0;
}