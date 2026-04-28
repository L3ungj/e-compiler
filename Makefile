all: ec ee

ec: src/lex.yy.c src/e.tab.c src/ast.c src/main.c src/compiler.c src/compiler.h src/ast.h
	gcc src/lex.yy.c src/e.tab.c src/ast.c src/main.c src/compiler.c -o ec

ee: src/runner.c
	gcc src/runner.c -o ee

src/e.tab.c src/e.tab.h: src/e.y src/ast.h
	bison -d src/e.y

src/lex.yy.c: src/e.l src/e.tab.h
	flex src/e.l
