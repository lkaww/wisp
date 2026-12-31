#include "frontend/ast_nodes.h"

node_string node_add_string(char* _value);

node node_add_var_string(node_string _name, node_string _string);

node node_add_println(node_string _string);

node node_add_data(node_string _string);
node node_add_code(node_string _string);