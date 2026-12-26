#pragma once

typedef enum {
    PRINTLN,

    ATTR_DATA,
    ATTR_CODE,

    SEMICOLON,

    STRING
} token_type;

typedef struct {
    token_type type;

    char *string_value;
} token;

typedef struct {
    char *value;
} token_source;