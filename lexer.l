%{
    #include "parser.tab.h"
    #include <stdlib.h>

    int yyerror(const char* msg);
    int yywrap();
%}

%%

"out" {
    return OUT;
}

"<" {
    return ARROW_LEFT;
}

";" {
    return SEMICOLON;
}

\"[^\"\n]*\" {
    yytext[yyleng -1] = '\0';
    yytext++;

    yylval.string = strdup(yytext);
    return STRING;
}

"//"[^\n]* {}

[ \t\n]+ {}

.   {
    yyerror(yytext);
}

%%

int yywrap() {
    return 1;
}