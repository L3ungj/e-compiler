#include "ast.h"
#include "compiler.h"
#include <stdlib.h>
#include <stdio.h>


Instruction* compile(Node* node) {
    InstructionLL ll = _compile(node);
    _remove_labels(&ll);
    return ll.head;
}

InstructionLL _compile(Node* node) {
    static int label_cnt = 0;
    if (node->type == N_HALT) {
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = I_HALT;
        instr->next = NULL;
        return (InstructionLL){instr, &instr->next};
    } else if (node->type == N_INT) {
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = I_PUSHI;
        instr->value = node->value;
        instr->next = NULL;
        return (InstructionLL){instr, &instr->next};
    } else if (node->type == N_VAR) {
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = I_LOADV;
        instr->value = node->value;
        instr->next = NULL;
        return (InstructionLL){instr, &instr->next};
    } else if (node->type == N_ARR) {
        Instruction* instr = malloc(sizeof(Instruction));
        InstructionLL index = _compile(node->child);
        instr->type = I_LOADA;
        instr->value = node->value;
        instr->next = NULL;
        *(index.tailptr) = instr;
        return (InstructionLL){index.head, &instr->next};
    } else if (node->type == N_PRINT) {
        return _compile_str(node->child);
    } else if (node->type == N_ADD || node->type == N_SUB) {
        InstructionLL left = _compile(node->child);
        InstructionLL right = _compile(node->child2);
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = (node->type == N_ADD) ? I_PLUS : I_MINUS;
        instr->next = NULL;
        *(left.tailptr) = right.head;
        *(right.tailptr) = instr;
        return (InstructionLL){left.head, &instr->next};
    } else if (node->type == N_ASSIGN) {
        InstructionLL right = _compile(node->child2);
        InstructionLL left = _compile_lval(node->child);
        *(right.tailptr) = left.head;
        return (InstructionLL){right.head, left.tailptr};
    } else if (node->type == N_SEQ) {
        InstructionLL left = _compile(node->child);
        InstructionLL right = _compile(node->child2);
        *(left.tailptr) = right.head;
        return (InstructionLL){left.head, right.tailptr};
    } else if (node->type == N_WHILE) {
        // lab1 cond BZ(lab2) body JMP(lab1) lab2
        InstructionLL cond = _compile(node->child);
        InstructionLL body = _compile(node->child2);
        Instruction* label1 = malloc(sizeof(Instruction));
        Instruction* bz = malloc(sizeof(Instruction));
        Instruction* label2 = malloc(sizeof(Instruction));
        Instruction* jmp = malloc(sizeof(Instruction));
        int lab1 = ++label_cnt, lab2 = ++label_cnt;
        label1->type = I_LABEL;
        label1->value = lab1; 
        label1->next = cond.head;
        *(cond.tailptr) = bz;
        bz->type = I_BZ;
        bz->value = lab2;
        bz->next = body.head;
        *(body.tailptr) = jmp;
        jmp->type = I_JMP;
        jmp->value = lab1;
        jmp->next = label2;
        label2->type = I_LABEL;
        label2->value = lab2;
        label2->next = NULL;
        return (InstructionLL){label1, &label2->next};
    } else {
        fprintf(stderr, "PANIC: invalid node type %d\n", node->type);
        exit(1);
    }
}

InstructionLL _compile_lval(Node* node) {
    if (node->type == N_VAR) {
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = I_STOREV;
        instr->value = node->value;
        instr->next = NULL;
        return (InstructionLL){instr, &instr->next};
    } else if (node->type == N_ARR) {
        // index -> STOREA
        Instruction* instr = malloc(sizeof(Instruction));
        InstructionLL index = _compile(node->child);
        *(index.tailptr) = instr;
        instr->type = I_STOREA;
        instr->value = node->value;
        instr->next = NULL;
        return (InstructionLL){index.head, &instr->next};
    } else {
        fprintf(stderr, "PANIC: invalid lvalue type %d\n", node->type);
        exit(1);
    }
}

InstructionLL _compile_str(Node* node) {
    if (node->type == N_CHR) {
        Instruction* instr = malloc(sizeof(Instruction));
        instr->type = I_PRINTI;
        instr->value = node->value;
        instr->next = NULL;
        return (InstructionLL){instr, &instr->next};
    } else if (node->type == N_VAR || node->type == N_ARR) {
        Instruction* instr = malloc(sizeof(Instruction));
        InstructionLL val = _compile(node);
        instr->type = I_PRINT;
        instr->next = NULL;
        *(val.tailptr) = instr;
        return (InstructionLL){val.head, &instr->next};
    } else if (node->type == N_STR) {
        InstructionLL left = _compile_str(node->child);
        InstructionLL right = _compile_str(node->child2);
        *(left.tailptr) = right.head;
        return (InstructionLL){left.head, right.tailptr};
    } else {
        fprintf(stderr, "PANIC: invalid string type %d\n", node->type);
        exit(1);
    }
}

void _remove_labels(InstructionLL* ll) {
    int line_num = 0;
    int label2line[256]; // assume max 255 labels
    Instruction* cur = ll->head;
    Instruction** prev_ptr = &ll->head;
    while (cur) {
        Instruction *nxt = cur->next;
        if (cur->type == I_LABEL) {
            *prev_ptr = cur->next;
            label2line[cur->value] = line_num;
            free(cur);
        } else {
            ++line_num;
            prev_ptr = &cur->next;
        }
        cur = nxt;
    }
    cur = ll->head;
    while (cur) {
        if (cur->type == I_BZ || cur->type == I_JMP) {
            cur->value = label2line[cur->value];
        }
        cur = cur->next;
    }
}

void print_instrs(FILE *f, Instruction *instr) {
    Instruction* cur = instr;
    while (cur) {
        switch (cur->type) {
            case I_PUSHI:
                fprintf(f, "PUSHI %d\n", cur->value);
                break;
            case I_LOADV:
                fprintf(f, "LOADV %d\n", cur->value);
                break;
            case I_LOADA:
                fprintf(f, "LOADA %d\n", cur->value);
                break;
            case I_STOREV:
                fprintf(f, "STOREV %d\n", cur->value);
                break;
            case I_STOREA:
                fprintf(f, "STOREA %d\n", cur->value);
                break;
            case I_PLUS:
                fprintf(f, "PLUS\n");
                break;
            case I_MINUS:
                fprintf(f, "MINUS\n");
                break;
            case I_BZ:
                fprintf(f, "BZ %d\n", cur->value);
                break;
            case I_JMP:
                fprintf(f, "JMP %d\n", cur->value);
                break;
            case I_PRINTI:
                fprintf(f, "PRINTI %d\n", cur->value);
                break;
            case I_PRINT:
                fprintf(f, "PRINT\n");
                break;
            case I_HALT:
                fprintf(f, "HALT\n");
                break;
            case I_LABEL:
                fprintf(f, "LABEL %d\n", cur->value);
                break;
            default:
                fprintf(f, "UNKNOWN INSTRUCTION %d\n", cur->type);
                break;
        }
        cur = cur->next;
    }
}