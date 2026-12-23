#pragma once

#include "frontend/token.h"
#include "frontend/ast_nodes.h"

node *analyze_tokens(token *tokens, int len, int *count);