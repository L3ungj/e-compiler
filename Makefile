gee: lex.yy.c e.tab.c
	gcc lex.yy.c e.tab.c -o gee

e.tab.c e.tab.h: e.y
	bison -d e.y

lex.yy.c: e.l e.tab.h
	flex e.l
