%{
#include "e.tab.h"

int count_e(char *s);
char* get_string(char *s);
%}

%option noyywrap

%%
e[ ]([ ]|e*)[ ]		{ yylval.ival = count_e(yytext)-1; return T_INT; }
ee[ ]e*[ ]      { yylval.ival = count_e(yytext)-2; return T_VAR; }
eee[ ]          { return T_ASSIGN; }
eeee[ ]         { return T_SEQ; }
e{5}[ ]		    { return T_PLUS; }
e{6}[ ]		    { return T_MINUS; }
e{7}[ ]		    { return T_LPAREN; }
e{8}[ ]		    { return T_RPAREN; }
e{9}[ ]		    { return T_WHILE; }
e{11}[ ](([ ]|e{1,3}|e{5,255})[ ])*   { yylval.sval = get_string(yytext); return T_PRINT; }
e{12}[ ]([ ]|e*)[ ] { yylval.ival = count_e(yytext)-12; return T_ARR; }
e{256}[ ]		    { return T_HALT; }
.			    { printf("rm /: %s\n", yytext); }
%%

int count_e(char *s) {
    int count = 0;
    while (*s) {
        if (*s == 'e') count++;
        s++;
    }
    return count;
}

char* get_string(char *s) {
    char *start = s;
    while (*s && *s != ' ') s++;
    int len = s - start;
    char *result = (char*)malloc(len + 1);
    strncpy(result, start, len);
    result[len] = '\0';
    return result;
}

