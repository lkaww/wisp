%{
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <stdbool.h>

    #include "nodes.h"

    int yyerror(const char *msg);
    int yylex();

    node_string node_add_string(const char *value);

    void node_add_out(const node_string string);

    node *nodes = NULL;
    int curnode = 0;

    void write_nodes();

    extern FILE *yyin;
    FILE *outfile;
%}

%union {
    char *string;
}

%token <string> STRING
%token OUT
%token ARROW_LEFT
%token SEMICOLON

%type <string> exp_string

%%

input:
    %empty
|   input ln;

ln:
    out;

out:
    OUT ARROW_LEFT exp_string SEMICOLON {
        node_add_out(node_add_string($3));
    };

exp_string:
    STRING {
        $$ = $1;
    };

%%

node_string node_add_string(const char *value) {
    node_string newnode;
    newnode.value = value;
    return newnode;
}

void node_add_out(const node_string string) {
    node_out* newnode = malloc(sizeof(node_out));
    newnode->string = string;

    node* temp = realloc(nodes, (curnode+1) * sizeof(*nodes));

    if (!temp) {
        yyerror("can't alloc memory\n");
        return;
    }

    nodes = temp;
    nodes[curnode] = (node){0};
    nodes[curnode].out = newnode;
    curnode++;
}

void write_nodes() {
    fprintf(outfile, "global _start\n\n");
    fprintf(outfile, "section .data\n");

    bool is_out = false;

    for (int i = 0; i < curnode; i++) {
        if (nodes[i].out) {
            is_out = true;
            printf("\t%s: db \"%s\",10\n", nodes[i].out->string.value, nodes[i].out->string.value);
            fprintf(outfile, "\t%s: db \"%s\",10\n", nodes[i].out->string.value, nodes[i].out->string.value);
        }
    }

    fprintf(outfile, "\nsection .text\n");
    fprintf(outfile, "\t_start:\n");

    for (int i = 0; i < curnode; i++) {
        if (nodes[i].out) {
            fprintf(outfile, "\t\tmov rsi, %s\n", nodes[i].out->string.value);
            fprintf(outfile, "\t\tmov rdx, %zu\n", strlen(nodes[i].out->string.value) + 1);
            fprintf(outfile, "\t\tcall out\n\n");
        }
    }

    fprintf(outfile, "\t\tmov rax, 60\n");
    fprintf(outfile, "\t\tmov rdi, 0\n");
    fprintf(outfile, "\t\tsyscall\n\n");

    fprintf(outfile, "\tout:\n");
    fprintf(outfile, "\t\tmov rax, 1\n");
    fprintf(outfile, "\t\tmov rdi, 1\n");
    fprintf(outfile, "\t\tsyscall\n");
    fprintf(outfile, "\t\tret");
}

int yyerror(const char *msg) {
    fprintf(stderr, "error: %s", msg);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        yyerror("bad usage\n");
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (!yyin) {
        fprintf(stderr, "error: no such file: %s\n", argv[1]);
        return 1;
    }

    printf("opened\n");

    char outfilename[256];
    snprintf(outfilename, sizeof(outfilename), "%s.asm", argv[2]);

    outfile = fopen(outfilename, "w");

    int parse = yyparse();

    printf("parsed\n");

    write_nodes();
    free(nodes);
    fclose(yyin);
    fclose(outfile);

    char cmd[256];
    snprintf(cmd, sizeof(cmd), "nasm -f elf64 %s -o %s.o", outfilename, argv[2]);
    
    if (system(cmd) != 0) {
        fprintf(stderr, "nasm failed\n");
        return 1;
    }

    snprintf(cmd, sizeof(cmd), "ld -o %s %s.o", argv[2], argv[2]);
    
    if (system(cmd) != 0) {
        fprintf(stderr, "ld failed\n");
        return 1;
    }

    //remove(outfilename);

    return parse;
}