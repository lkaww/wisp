#include <stdlib.h>

#include "frontend/ast_builder.h"
#include "frontend/ast_nodes.h"

node_string node_add_string(char* _value) {
    node_string newnode;
    newnode.value = _value;
    return newnode;
}

node node_add_out(node_string _string) {
    node newnode;

    node_out *newnodeout = malloc(sizeof(node_out));
    newnodeout->string = _string;
    newnode.out = newnodeout;
    return newnode;
}