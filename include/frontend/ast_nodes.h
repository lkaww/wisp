#pragma once

typedef struct {
    char* value;
} node_string;


typedef struct {
    node_string string;
} node_out;

typedef struct {
    node_string string;
} node_data;

typedef struct {
    node_string string;
} node_code;


typedef struct {
    node_out* out;

    node_data* data;
    node_code* code;
} node;