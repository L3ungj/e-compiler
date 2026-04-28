#include "ast.h"
#include <stdio.h>

typedef enum InstructionType {
    I_PUSHI, // of int
    I_LOADV, // of int
    I_LOADA, // of int
    I_STOREV, // of int
    I_STOREA, // of int
    I_PLUS,
    I_MINUS,
    I_BZ, // of int (first pass: label, second pass: line number)
    I_JMP, // of int (first pass: label, second pass: line number)
    I_PRINTI, // of int
    I_PRINT, 
    I_HALT,
    I_LABEL, // of int 
} InstructionType;

typedef struct Instruction {
    InstructionType type;
    int value;
    struct Instruction *next;
} Instruction;

typedef struct {
    Instruction *head;
    Instruction **tailptr; // Pointer to tail's next for O(1) appends
} InstructionLL;

InstructionLL _compile(Node* node);
InstructionLL _compile_lval(Node* node);
InstructionLL _compile_str(Node* node);
void _remove_labels(InstructionLL* ll);

Instruction* compile(Node* node);
void print_instrs(FILE* f, Instruction *instr);
