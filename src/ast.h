#pragma once

typedef enum NodeType {
    N_INT, // Node of int
    N_VAR, // Node of int
    N_ARR, // Unary of int
    N_CHR, // Node of int
    N_STR, // Binary
    N_PRINT, // Unary
    N_WHILE, // Binary
    N_HALT, // Node
    N_ADD, // Binary
    N_SUB, // Binary
    N_SEQ, // Binary
    N_ASSIGN, // Binary
} NodeType;

typedef struct Node {
    NodeType type;
    int value;
    struct Node *child;
    struct Node *child2;
} Node;

Node* mk_node(NodeType type);

Node* mk_nodev(NodeType type, int value);

Node* mk_unary(NodeType type, Node* child);

Node* mk_unaryv(NodeType type, Node* child, int value);

Node* mk_binary(NodeType type, Node* child, Node* child2);