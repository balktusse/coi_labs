/* stack.c */

#include "global.h"

int labelNumber = 0;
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

void treeToStack(TreeNode* p){
  if (p == 0)
  ;
  else if (p->type == ID) {
    sm.append(Instruction(rvalue, p->leaf_value));
  }
  else if (p->type == NUM) {
    sm.append(Instruction(push, p->leaf_value));
  }
  else if (p->type == '+') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(plus));
  }
  else if (p->type == '-') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(minus));
  }
  else if (p->type == '*') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(times));
  }
  else if (p->type == '/') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(divide));
  }
  else if (p->type == '?') {
    p->label1 = ++labelNumber;
    p->label2 = ++labelNumber;
    treeToStack(p->args[0]);
    printf("?\n");
    printf("gofalse %d\n", p->label1);
    treeToStack(p->args[1]);
    printf("jump %d\n", p->label2);
    printf("label %d\n", p->label1);
    treeToStack(p->args[2]);
    printf("label %d\n", p->label2);
  }
  else if (p->type == '|') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(stackop_or));
  }
  else if (p->type == '&') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(stackop_and));
  }
  else if (p->type == '%') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(modulo));
  }
  else if (p->type == '<') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(lt));
  }
  else if (p->type == '>') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    sm.append(Instruction(gt));
  }
  else if (p->type == '^') {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    printf("^\n");
  }
  else if (p->type == '=') {
    sm.append(Instruction(lvalue, p->args[0]->leaf_value)); 
    treeToStack(p->args[1]);
    sm.append(Instruction(assign));
}
  else if (p->type == ';') {
    treeToStack(p->args[0]);
    if (p->args[1])
      treeToStack(p->args[1]);
  }
  else if (p->type == WHILE) { 
    p->label1 = ++labelNumber;
    p->label2 = ++labelNumber;
    sm.append(Instruction(label, p->label1));
    treeToStack(p->args[0]);
    sm.append(Instruction(gotrue, p->label1));
  }
  else if (p->type == IF) {
    p->label1 = ++labelNumber;
    p->label2 = ++labelNumber;
    treeToStack(p->args[0]);
    sm.append(Instruction(gofalse, p->label1));
    treeToStack(p->args[1]);
    sm.append(Instruction(jump, p->label2));
    sm.append(Instruction(label, p->label1));
    if(p->args[2])
      treeToStack(p->args[2]);
    sm.append(Instruction(label, p->label2));
  }
  else if (p->type == ELSE) {
     treeToStack(p->args[0]);
  }
  else if (p->type == BLOCK) {
      treeToStack(p->args[0]);
  }
  else if (p->type == PRINT) {
    sm.append(Instruction(stackop_write));
  }
  else if (p->type == READ) {
    sm.append(Instruction(stackop_read));
  }
  else if (p->type == DIV) {
    treeToStack(p->args[0]);
    treeToStack(p->args[1]);
    printf("DIV\n");
  }
}



