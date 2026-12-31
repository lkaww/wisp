#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "frontend/lexer.h"
#include "frontend/token.h"

char *token_list[] = {
    "println",
    
    "[data]",
    "[code]",

    "const",

    "str",

    "=",

    ";"
};

const short empty_tokens = 7;
int sources_count = 0;

token *analyze_file(FILE *file, int *count) {
    token *tokens = NULL;
    int total = 0;
    char words[256];

    while (fgets(words, sizeof(words), file) != NULL) {
        token_source *src = build_sources(words);
        token *line = analyze_sources(src);
        tokens = realloc(tokens, (total + sources_count) * sizeof(token));
        memcpy(tokens + total, line, sources_count * sizeof(token));
        total += sources_count;
        free(line);
        free(src);
    }

    *count = total;

    return tokens;
}

token_source *build_sources(char* str) {
    printf("BUILDING TOKENS\n");

    char *token_out = calloc(256, sizeof(char));

    token_source *sources = malloc(sizeof(token_source));
    int cursource = 0;

    size_t len = strlen(str);

    bool is_token_ended = false;
    bool is_string = false;

    for (size_t i = 0; i < len; i++) {
        if (str[i] != ' ' && str[i] != '\t') {
            if (str[i] == ';' && !is_string) {
                sources = realloc(sources, (cursource+1) * sizeof(*sources));
                sources[cursource] = (token_source){0};
                sources[cursource].value = token_out;
                cursource++;

                printf("token out: %s\n", token_out);

                token_out = calloc(256, sizeof(char));

                sources = realloc(sources, (cursource+1) * sizeof(*sources));
                sources[cursource] = (token_source){0};
                sources[cursource].value = ";";
                cursource++;

                printf("end of line\n");
                is_token_ended = true;
            }

            else if (str[i] == '"') {
                if (is_string)
                    is_string = false;

                else
                    is_string = true;

                strncat(token_out, &str[i], 1);
                is_token_ended = false;
            }

            else {
                strncat(token_out, &str[i], 1);
                is_token_ended = false;
            }
        }

        else {
            if (!is_token_ended && !is_string) {
                sources = realloc(sources, (cursource+1) * sizeof(*sources));
                sources[cursource] = (token_source){0};
                sources[cursource].value = token_out;
                cursource++;

                printf("token out: %s\n", token_out);

                token_out = calloc(256, sizeof(char));
            }

            if (is_string) {
                strncat(token_out, &str[i], 1);
                is_token_ended = false;
            }
        }
    }

    sources_count = cursource;
    printf("sources: %d\n", sources_count);
    return sources;
}

token *analyze_sources(token_source *tokens_in) {
    printf("ANALYZING TOKENS\n");

    token *tokens_out = malloc(sizeof(token));

    for (int i = 0; i < sources_count; i++) {
        //printf("analyze cycle upper start\n");

        tokens_out = realloc(tokens_out, (i+1) * sizeof(*tokens_out));
        tokens_out[i] = (token){0};

        bool matched = false;

        //printf("analyze cycle upper init done\n");

        for (short j = 0; j < empty_tokens; j++) {
            //printf("analyze cycle down start\n");
            //printf("token src: %s\n", tokens_in[i].value);
            //printf("empty token: %s\n", token_list[j]);

            if (strcmp(tokens_in[i].value, token_list[j]) == 0) {
                //printf("analyze cycle down comparation done\n");
                tokens_out[i].type = j;
                printf("token: %s\n",token_list[j]);
                matched = true;
                break;
            }
        }

        //printf("analyze cycle down done\n");

        if (!matched) {
            //printf("haven't matches with empty tokens\n");
            printf("token[0]: %c\n", tokens_in[i].value[0]);
            
            if (tokens_in[i].value[0] == '"') {
                tokens_out[i].type = STRING;
                size_t len = strlen(tokens_in[i].value);
                tokens_in[i].value[len - 1] = '\0';
                tokens_in[i].value++;

                tokens_out[i].string_value = strdup(tokens_in[i].value);
                printf("token string: %s\n", tokens_out[i].string_value);
            }

            else {
                tokens_out[i].type = CODE;
                tokens_out[i].string_value = strdup(tokens_in[i].value);
                printf("token code: %s\n", tokens_out[i].string_value);
            }
        }
    }
    
    return tokens_out;
}