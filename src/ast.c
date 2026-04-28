#include <stdlib.h>

typedef enum NodeType {
    N_INT,
    N_VAR,
    N_ARR,
    N_CHR,
    N_STR,
    N_PRINT,
    N_WHILE,
    N_HALT,
    N_ADD,
    N_SUB,
    N_SEQ,
} NodeType;

typedef struct Node {
    NodeType type;
    int value;
    struct Node *child;
    struct Node *child2;
} Node;

Node* mk_node(NodeType type) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    return node;
}

Node* mk_nodev(NodeType type, int value) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->value = value;
    return node;
}

Node* mk_unary(NodeType type, Node* child) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->child = child;
    return node;
}

Node* mk_unaryv(NodeType type, Node* child, int value) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->child = child;
    node->value = value;
    return node;
}

Node* mk_binary(NodeType type, Node* child, Node* child2) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->child = child;
    node->child2 = child2;
    return node;
}