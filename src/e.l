%{
#include "e.tab.h"
#include <stdbool.h>

bool printing = 0;

int count_e(char *s);
char* get_string(char *s);
%}

%option noyywrap

%%
e[ ]([ ]|e*)[ ]		{ yylval.T_INT = count_e(yytext)-1; return T_INT; }
ee[ ]([ ]|e*)[ ]      { yylval.T_VAR = count_e(yytext)-2; return T_VAR; }
eee[ ]          { return '='; }
eeee[ ]         { printing = 0; return ';'; }
e{5}[ ]		    { return '+'; }
e{6}[ ]		    { return '-'; }
e{7}[ ]		    { return '('; }
e{8}[ ]		    { return ')'; }
e{9}[ ]		    { return T_WHILE; }
e{11}[ ]   { printing = 1; return T_PRINT; }
e{12}[ ]([ ]|e*)[ ] { yylval.T_ARR = count_e(yytext)-12; return T_ARR; }
e{256}[ ]?		    { return T_HALT; }
(e{10}|e{13,255})[ ] { 
    if(printing) {
        yylval.T_CHR = count_e(yytext); return T_CHR;
    } else {
        fprintf(stderr, "%c", count_e(yytext));
    }
}
.			    { printf("Lex error: %s\n", yytext); }
%%

int count_e(char *s) {
    int count = 0;
    while (*s) {
        if (*s == 'e') count++;
        s++;
    }
    return count;
}
