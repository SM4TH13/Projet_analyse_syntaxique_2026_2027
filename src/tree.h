#ifndef TREE_H
#define TREE_H

typedef enum {
  Prog, GlobalVars, Functions, Function, Params, Body, LocalVars, Block,
  Type, Id, Num, Character,
  Assign, If, While, Return, Call, Args, Nop,
  Or, And, Eq, Order, Addsub, Divstar, Unary, Not
} label_t;

typedef struct Node {
  label_t label;
  union {                 
    int  num;             
    char byte;            
    char ident[64];       
    char comp[3];        
  } u;
  struct Node *firstChild, *nextSibling;
  int lineno;
} Node;

Node *makeNode(label_t label);
void addSibling(Node *node, Node *sibling);
void addChild(Node *parent, Node *child);
void deleteTree(Node *node);
void printTree(Node *node);

#define FIRSTCHILD(node) node->firstChild
#define SECONDCHILD(node) node->firstChild->nextSibling
#define THIRDCHILD(node) node->firstChild->nextSibling->nextSibling

#endif