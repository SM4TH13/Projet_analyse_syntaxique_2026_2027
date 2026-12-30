/* tree.c */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
extern int yylineno;       

static const char *StringFromLabel[] = {
  "Prog", "GlobalVars", "Functions", "Function", "Params", "Body", "LocalVars", "Block",
  "Type", "Id", "Num", "Character",
  "Assign", "If", "While", "Return", "Call", "Args", "Nop",
  "Or", "And", "Eq", "Order", "Addsub", "Divstar", "Unary", "Not"
};

Node *makeNode(label_t label) {
  Node *node = malloc(sizeof(Node));
  if (!node) {
    printf("Run out of memory\n");
    exit(1);
  }
  node->label = label;
  node-> firstChild = node->nextSibling = NULL;
  node->lineno = yylineno;
  return node;
}

void addSibling(Node *node, Node *sibling) {
  Node *curr = node;
  while (curr->nextSibling != NULL) {
    curr = curr->nextSibling;
  }
  curr->nextSibling = sibling;
}

void addChild(Node *parent, Node *child) {
  if (parent->firstChild == NULL) {
    parent->firstChild = child;
  }
  else {
    addSibling(parent->firstChild, child);
  }
}

void deleteTree(Node *node) {
  if (node->firstChild) {
    deleteTree(node->firstChild);
  }
  if (node->nextSibling) {
    deleteTree(node->nextSibling);
  }
  free(node);
}


static void printLabel(const Node *n) {
  printf("%s", StringFromLabel[n->label]);
  switch (n->label) {
    case Type: case Id:
      printf(": %s", n->u.ident); break;
    case Num:
      printf(": %d", n->u.num); break;
    case Character:
      if (n->u.byte == '\n')      printf(": '\\n'");
      else if (n->u.byte == '\t') printf(": '\\t'");
      else                        printf(": '%c'", n->u.byte);
      break;
    case Eq: case Order: case Addsub: case Divstar: case Unary:
      printf(": %s", n->u.comp); break;
    default: break;
  }
}

void printTree(Node *node) {
  static bool rightmost[128]; // tells if node is rightmost sibling
  static int depth = 0;       // depth of current node
  for (int i = 1; i < depth; i++) { // 2502 = vertical line
    printf(rightmost[i] ? "    " : "\u2502   ");
  }
  if (depth > 0) { // 2514 = L form; 2500 = horizontal line; 251c = vertical line and right horiz 
    printf(rightmost[depth] ? "\u2514\u2500\u2500 " : "\u251c\u2500\u2500 ");
  }
  printLabel(node);
  printf("\n");
  depth++;
  for (Node *child = node->firstChild; child != NULL; child = child->nextSibling) {
    rightmost[depth] = (child->nextSibling) ? false : true;
    printTree(child);
  }
  depth--;
}
