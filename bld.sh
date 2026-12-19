flex lexer.l
bison -d parser.y
clang -march=x86-64 -O2 parser.tab.c lex.yy.c -o wisp -I./include