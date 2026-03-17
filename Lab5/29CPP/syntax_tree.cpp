/* stack.c */

#include "global.h"

TreeNode* root = NULL;

TreeNode* mkleaf(int type, int value) {
  TreeNode* t =  new TreeNode();
  if(!t)
    error("Error tree!");
  t->type = type;
  t->leaf_value = value;
  return t;
}

TreeNode* mknode(int type, TreeNode* a0, TreeNode* a1, TreeNode* a2) {
  TreeNode* t =  new TreeNode();
  if(!t)
    error("Error tree!");
  t->type = type;
  t->args[0] = a0;
  t->args[1] = a1;
  t->args[2] = a2;
  return t;
}



void printtree(TreeNode* p) {
  printf("Syntax tree:\n");
  printtree1(p, 0);
}


void printtree1(TreeNode* p, int level) {
  if (p == 0)
    ;
  else if (p->type == ID) {
    printf("%*s", 2*level, "");
    printf("%s\n", symtable[p->leaf_value].lexeme);
  }
  else if (p->type == NUM) {
    printf("%*s", 2*level, "");
    printf("%d\n", p->leaf_value);
  }
  else if (p->type == '+') {
    printf("%*s", 2*level, "");
    printf("+\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '-') {
    printf("%*s", 2*level, "");
    printf("-\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '*') {
    printf("%*s", 2*level, "");
    printf("*\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '/') {
    printf("%*s", 2*level, "");
    printf("/\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '?') {
    printf("%*s", 2*level, "");
    printf("?\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
    printtree1(p->args[2], level + 1);
  }
  else if (p->type == '|') {
    printf("%*s", 2*level, "");
    printf("|\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '&') {
    printf("%*s", 2*level, "");
    printf("&\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '%') {
    printf("%*s", 2*level, "");
    printf("%c\n", 37);
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '<') {
    printf("%*s", 2*level, "");
    printf("<\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '>') {
    printf("%*s", 2*level, "");
    printf(">\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '^') {
    printf("%*s", 2*level, "");
    printf("^\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == '=') {
    printf("%*s", 2*level, "");
    printf("=\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
  else if (p->type == ';') {
    printf("%*s", 2*level, "");
    printtree1(p->args[0], level + 1);
    printf("%*s", 2*level, "");
    printf(";\n");
    printtree1(p->args[1], level);
  }
  else if (p->type == WHILE) {
  printf("%*s", 2*level, "");
  printf("WHILE\n");
  printtree1(p->args[0], level + 1);
  printtree1(p->args[1], level + 1); 
  }
  else if (p->type == IF) {
    printf("%*s", 2*level, "");
    printf("IF\n");
    printtree1(p->args[0], level + 1); 
    printtree1(p->args[1], level + 1);
    printtree1(p->args[2], level + 1);
  }
  else if (p->type == ELSE) {
    printf("%*s", 2*level, "");
    printf("ELSE\n");
    printtree1(p->args[0], level + 1); 
  }
  else if (p->type == BLOCK) {
    printf("%*s", 2*level, "");
    printf("BLOCK\n");
    printtree1(p->args[0], level + 1);
  }
  else if (p->type == PRINT) {
    printf("%*s", 2*level, "");
    printf("PRINT\n");
    printtree1(p->args[0], level + 1);
  }
  else if (p->type == READ) {
    printf("%*s", 2*level, "");
    printf("READ\n");
    printtree1(p->args[0], level + 1);
  }
  else if (p->type == DIV) {
    printf("%*s", 2*level, "");
    printf("DIV\n");
    printtree1(p->args[0], level + 1);
    printtree1(p->args[1], level + 1);
  }
}


