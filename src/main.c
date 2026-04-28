#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "compiler.h"

extern int yylex();
extern int yyparse();
extern FILE *yyin;

int main(int argc, char *argv[]) {
    const char *out_filename = NULL;
    const char *in_filename = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                out_filename = argv[++i];
            } else {
                fprintf(stderr, "Missing output filename after -o\n");
                return 1;
            }
        } else {
            if (!in_filename) in_filename = argv[i];
            else {
                fprintf(stderr, "Multiple input files provided\n");
                return 1;
            }
        }
    }

    if (!in_filename) {
        fprintf(stderr, "Usage: %s [-o out] <source_file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(in_filename, "r");
    if (!yyin) {
        perror("Error opening file");
        return 1;
    }

    if (!out_filename) {
        out_filename = "e.ee";
    }

    Node* root = NULL;
    if (yyparse(&root) != 0) {
        fprintf(stderr, "Parsing failed. Deleting all system files.\n");
        fclose(yyin);
        return 1;
    }

    Instruction* instructions = compile(root);

    FILE *fout = fopen(out_filename, "w");
    if (!fout) {
        perror("Error opening output file");
        fclose(yyin);
        return 1;
    }

    print_instrs(fout, instructions);

    fclose(yyin);
    fclose(fout);
    return 0;
}

