#include <stdlib.h>
#include <stdio.h>

#include "frontend/ast_builder.h"
#include "frontend/ast_nodes.h"

node_string node_add_string(char* _value) {
    node_string newnode;
    newnode.value = _value;
    return newnode;
}

node node_add_out(node_string _string) {
    printf("adding node_out to ast\n");
    node newnode;

    node_out *newnodeout = malloc(sizeof(node_out));
    newnodeout->string = _string;

    newnode.out = newnodeout;
    newnode.data = NULL;
    newnode.code = NULL;

    return newnode;
}

node node_add_data(node_string _string) {
    printf("adding node_data to ast\n");
    node newnode;

    node_data *newnodedata = malloc(sizeof(node_data));
    newnodedata->string = _string;

    newnode.out = NULL;
    newnode.data = newnodedata;
    newnode.code = NULL;

    return newnode;
}

node node_add_code(node_string _string) {
    printf("adding node_code to ast\n");
    node newnode;

    node_code *newnodecode = malloc(sizeof(node_code));
    newnodecode->string = _string;

    newnode.out = NULL;
    newnode.data = NULL;
    newnode.code = newnodecode;

    return newnode;
}