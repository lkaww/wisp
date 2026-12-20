#include <stdio.h>
#include <stdlib.h>

#include "frontend/lexer.h"
#include "frontend/parser.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "bad usage\n");
        return 1;
    }

    FILE* input = fopen(argv[1], "r");

    if (input == NULL) {
        fprintf(stderr, "no such file: %s\n", argv[1]);
        return 2;
    }

    token *tokens = malloc(9 * sizeof(token));
    tokens = analyze_file(input);
    node *nodes = malloc(3 * sizeof(node));
    nodes = analyze_tokens(tokens, 9);
    free(tokens);
    free(nodes);
    
    fclose(input);
    return 0;
}