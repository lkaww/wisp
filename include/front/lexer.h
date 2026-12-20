#pragma once

#include "front/token.h"

token *analyze_file(FILE *file);
token_source *build_tokens(char *str);
token *analyze_tokens(token_source *tokens_in);