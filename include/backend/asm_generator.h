#pragma once

#include <stdio.h>

#include "frontend/ast_nodes.h"

void generate_asm(node *ast, int len, FILE *file);