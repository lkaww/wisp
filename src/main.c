#include <stdio.h>
#include <stdlib.h>

#include "front/lexer.h"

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

    token *tokens = malloc(sizeof(token));
    tokens = analyze_file(input);
    free(tokens);
    
    fclose(input);
    return 0;
}