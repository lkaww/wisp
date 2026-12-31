#pragma once

typedef struct {
    char *value;
} node_string;


typedef struct {
    node_string string;
} node_println;

typedef struct {
    node_string string;
} node_data;

typedef struct {
    node_string string;
} node_code;


typedef struct {
    node_string name;

    node_string string;
} node_var_string;


typedef struct {
    node_println *println;

    node_var_string *var_string;

    node_data *data;
    node_code *code;
} node;