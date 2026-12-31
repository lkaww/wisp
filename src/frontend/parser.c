#include <stdlib.h>
#include <stdio.h>

#include "frontend/parser.h"
#include "frontend/token.h"
#include "frontend/ast_nodes.h"
#include "frontend/ast_builder.h"

token_type seq_println[] = {
    PRINTLN, STRING, SEMICOLON
};

token_type seq_data[] = {
    ATTR_DATA, STRING, SEMICOLON
};

token_type seq_code[] = {
    ATTR_CODE, STRING, SEMICOLON
};

token_type seq_const_string[] = {
    CONST, TYPE_STRING, CODE, EQUAL, STRING, SEMICOLON
};

node *analyze_tokens(token *tokens, int len, int *count) {
    printf("PARSING TOKENS\n");

    node *nodes = NULL;
    int curnode = 0;
    int parsed = 0;
    int parsed_nodes = 0;

    for (int i = 0; i < len; i++) {
        if (i == parsed) {
            if (tokens[i].type == seq_println[0] && i + 2 <= len) {
                if (tokens[i+1].type == seq_println[1] && tokens[i+2].type == seq_println[2]) {
                    nodes = realloc(nodes, (curnode+1) * sizeof(*nodes));
                    nodes[curnode] = (node){0};
                    nodes[curnode] = node_add_println(node_add_string(tokens[i+1].string_value));
                    curnode++;
                    parsed += 3;
                    parsed_nodes += 1;
                    printf("parsed tokens for func println\n");
                    printf("parsed before token %d\n", parsed);
                    *count = parsed_nodes;
                }

                else {
                    fprintf(stderr, "error: incorrect use of function println\n");
                    return NULL;
                }
            }

            else if (tokens[i].type == seq_data[0] && i + 2 <= len) {
                if (tokens[i+1].type == seq_data[1] && tokens[i+2].type == seq_data[2]) {
                    nodes = realloc(nodes, (curnode+1) * sizeof(*nodes));
                    nodes[curnode] = (node){0};
                    nodes[curnode] = node_add_data(node_add_string(tokens[i+1].string_value));
                    curnode++;
                    parsed += 3;
                    parsed_nodes += 1;
                    printf("parsed tokens for attribute data\n");
                    printf("parsed before token %d\n", parsed);
                    *count = parsed_nodes;
                }

                else {
                    fprintf(stderr, "error: incorrect use of attribute data\n");
                    return NULL;
                }
            }

            else if (tokens[i].type == seq_code[0] && i + 2 <= len) {
                if (tokens[i+1].type == seq_code[1] && tokens[i+2].type == seq_code[2]) {
                    nodes = realloc(nodes, (curnode+1) * sizeof(*nodes));
                    nodes[curnode] = (node){0};
                    nodes[curnode] = node_add_code(node_add_string(tokens[i+1].string_value));
                    curnode++;
                    parsed += 3;
                    parsed_nodes += 1;
                    printf("parsed tokens for attribute code\n");
                    printf("parsed before token %d\n", parsed);
                    *count = parsed_nodes;
                }

                else {
                    fprintf(stderr, "error: incorrect use of attribute code\n");
                    return NULL;
                }
            }

            else if (tokens[i].type == seq_const_string[0] && i + 5 <= len) {
                if (tokens[i+1].type == seq_const_string[1] && tokens[i+2].type == seq_const_string[2] && tokens[i+3].type == seq_const_string[3] && tokens[i+4].type == seq_const_string[4] && tokens[i+5].type == seq_const_string[5]) {
                    nodes = realloc(nodes, (curnode+1) * sizeof(*nodes));
                    nodes[curnode] = (node){0};
                    nodes[curnode] = node_add_var_string(node_add_string(tokens[i+2].string_value), node_add_string(tokens[i+4].string_value));
                    curnode++;
                    parsed += 6;
                    parsed_nodes += 1;
                    printf("parsed tokens for variable declaration\n");
                    printf("parsed before token %d\n", parsed);
                    *count = parsed_nodes;
                }

                else {
                    fprintf(stderr, "error: incorrect variable declaration\n");
                    return NULL;
                }
            }

            else {
                fprintf(stderr, "parsing error\n");
                return NULL;
            }
        }
    }

    return nodes;
}