%{
#include <stdio.h>
#include <stdlib.h>

extern int yylex();
extern int yyparse();
extern FILE *yyin;

void yyerror(char *s);
%}

%union {
    int ival;
    char *sval;
}

%token<ival> T_INT T_VAR T_ARR
%token<sval> T_PRINT
%token T_ASSIGN T_SEQ T_PLUS T_MINUS T_LPAREN T_RPAREN T_WHILE

%%
s:
    | T_PRINT
;
%%

void yyerror(char *s) {
    fprintf(stderr, "Error: %s\n", s);
    exit(1);
}

int main() {
	yyin = stdin;
	do {
		yyparse();
	} while(!feof(yyin));
	return 0;
}