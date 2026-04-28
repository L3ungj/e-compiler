%{
#include <stdio.h>
#include <stdlib.h>

#include "ast.h"

extern int yylex();
extern int yyparse();
extern FILE *yyin;

void yyerror(Node ** root, const char *s);
%}

%code requires {
#include "ast.h"
}

%parse-param { Node** root }

%define parse.error detailed
%define api.value.type union

%type<Node *> stmts stmt expr val loc chr str prog
%token<int> T_INT T_VAR T_ARR T_CHR
%token T_WHILE T_HALT T_PRINT

%left '+' '-'

%%

prog
    : stmts             { *root = $1; }

stmts
    : stmt              { $$ = $1; }
    | stmt ';' stmts    { $$ = mk_binary(N_SEQ, $1, $3); }
    ;

stmt
    : loc '=' expr      { $$ = mk_binary(N_ASSIGN, $1, $3); }
    | expr              { $$ = $1; }
    | '(' stmts ')'     { $$ = $2; }
    | T_WHILE '(' expr ')' stmt { $$ = mk_binary(N_WHILE, $3, $5); }
    | T_PRINT str       { $$ = mk_unary(N_PRINT, $2); }
    | T_HALT        { $$ = mk_node(N_HALT); }
    ;

expr
    : val               { $$ = $1; }
    | expr '+' expr     { $$ = mk_binary(N_ADD, $1, $3); }
    | expr '-' expr     { $$ = mk_binary(N_SUB, $1, $3); }
    ;

val
    : T_INT                 { $$ = mk_nodev(N_INT, $1); }
    | T_VAR                 { $$ = mk_nodev(N_VAR, $1); }
    | T_ARR '(' expr ')'    { $$ = mk_unaryv(N_ARR, $3, $1); }
    ;

loc
    : T_VAR                 { $$ = mk_nodev(N_VAR, $1); }
    | T_ARR '(' expr ')'    { $$ = mk_unaryv(N_ARR, $3, $1); }
    ;

chr
    : T_CHR                { $$ = mk_nodev(N_CHR, $1); }
    | T_VAR                 { $$ = mk_nodev(N_VAR, $1); }
    | T_ARR '(' expr ')'    { $$ = mk_unaryv(N_ARR, $3, $1); }
    ;

str
    : chr          { $$ = $1; }
    | chr str      { $$ = mk_binary(N_STR, $1, $2); }
    ;
%%

void yyerror(Node ** root, const char *s) {
    fprintf(stderr, "Parse error: %s\n", s);
}