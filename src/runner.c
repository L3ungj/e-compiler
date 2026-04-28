#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **split(const char *str, char delim, int *count) {
    // Disclaimer: this is written by AI
    int capacity = 10;
    char **result = malloc(capacity * sizeof(char*));
    *count = 0;

    const char *start = str;
    for (const char *p = str; ; ++p) {
        if (*p == delim || *p == '\0') {
            int len = p - start;
            result[*count] = malloc(len + 1);
            strncpy(result[*count], start, len);
            result[*count][len] = '\0';
            (*count)++;

            if (*p == '\0') break;
            start = p + 1;

            if (*count >= capacity) {
                capacity *= 2;
                result = realloc(result, capacity * sizeof(char*));
            }
        }
    }
    return result;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <e.ee>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("Error opening file");
        return 1;
    }

    int var[256];
    int arr[256][256];
    int stack[1024];
    int sp = 0;

    char code[65536];
    fread(code, 1, sizeof(code), f);

    int num_lines;
    char **lines = split(code, '\n', &num_lines);

    for(int line = 0; line < num_lines; ++line) {
        int nargs;
        char **arg = split(lines[line], ' ', &nargs);
        if(strcmp(arg[0], "PUSHI") == 0) {
            stack[sp++] = atoi(arg[1]);
        } else if(strcmp(arg[0], "LOADV") == 0) {
            stack[sp++] = var[atoi(arg[1])];
        } else if(strcmp(arg[0], "LOADA") == 0) {
            int idx = stack[--sp];
            stack[sp++] = arr[atoi(arg[1])][idx];
        } else if(strcmp(arg[0], "STOREV") == 0) {
            var[atoi(arg[1])] = stack[--sp];
        } else if(strcmp(arg[0], "STOREA") == 0) {
            int idx = stack[--sp];
            arr[atoi(arg[1])][idx] = stack[--sp];
        } else if(strcmp(arg[0], "PLUS") == 0) {
            int b = stack[--sp];
            int a = stack[--sp];
            stack[sp++] = a + b > 255 ? 255 : a + b;
        } else if(strcmp(arg[0], "MINUS") == 0) {
            int b = stack[--sp];
            int a = stack[--sp];
            stack[sp++] = a - b < 0 ? 0 : a - b;
        } else if(strcmp(arg[0], "BZ") == 0) {
            int cond = stack[--sp];
            if (cond == 0) line = atoi(arg[1]) - 1; // compensate for loop increment
        } else if(strcmp(arg[0], "JMP") == 0) {
            line = atoi(arg[1]) - 1; // compensate for loop increment
        } else if(strcmp(arg[0], "PRINTI") == 0) {
            printf("%c", atoi(arg[1]));
        } else if(strcmp(arg[0], "PRINT") == 0) {
            printf("%c", stack[--sp]);
        } else if(strcmp(arg[0], "HALT") == 0) {
            break;
        } else {
            fprintf(stderr, "Unknown instruction: %s\n", arg[0]);
            return 1;
        }
    }

    fclose(f);
    return 0;

}