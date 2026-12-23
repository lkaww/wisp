#include <stdlib.h>
#include <stdio.h>

#include "frontend/parser.h"
#include "frontend/token.h"
#include "frontend/ast_nodes.h"
#include "frontend/ast_builder.h"

token_type seq_out[] = {
    OUT, ARROW_LEFT, STRING
};

node *analyze_tokens(token *tokens, int len, int *count) {
    node *nodes = NULL;
    int curnode = 0;
    int parsed = 0;
    int parsed_nodes = 0;

    for (int i = 0; i < len; i++) {
        if (i == parsed) {
            if (tokens[i].type == seq_out[0] && i + 2 <= len) {
                if (tokens[i+1].type == seq_out[1] && tokens[i+2].type == seq_out[2]) {
                    nodes = realloc(nodes, (curnode+1) * sizeof(*nodes));
                    nodes[curnode] = (node){0};
                    nodes[curnode] = node_add_out(node_add_string(tokens[i+2].string_value));
                    curnode++;
                    parsed += 3;
                    parsed_nodes += 1;
                    printf("parsed tokens for func out\n");
                    printf("parsed before token %d\n", parsed);
                    *count = parsed_nodes;
                }
            }

            else {
                printf("parsing error\n");
            }
        }
    }

    return nodes;
}