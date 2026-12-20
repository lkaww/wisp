#pragma once

#include "frontend/token.h"

token *analyze_file(FILE *file);
token_source *build_sources(char *str);
token *analyze_sources(token_source *tokens_in);