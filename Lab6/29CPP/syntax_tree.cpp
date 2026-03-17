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


int execute(TreeNode* p){
  if (p == 0)
    return 0;
  else if (p->type == ID) {
    return symtable[p->leaf_value].data;
  }
  else if (p->type == NUM) {
    return p->leaf_value;
  }
  else if (p->type == '+') {
    int sum = execute(p->args[0]) + execute(p->args[1]);
    return sum;
  }
  else if (p->type == '-') {
    return execute(p->args[0]) - execute(p->args[1]);
  }
  else if (p->type == '*') {
    return execute(p->args[0]) * execute(p->args[1]);
  }
  else if (p->type == '/') {
    return execute(p->args[0]) / execute(p->args[1]);
  }
  else if (p->type == '?') {
    if(execute(p->args[0]))
      return execute(p->args[1]);
    else
      return execute(p->args[2]);
  }
  else if (p->type == '|') {
    return execute(p->args[0]) | execute(p->args[1]);
  }
  else if (p->type == '&') {
    return execute(p->args[0]) & execute(p->args[1]);
  }
  else if (p->type == '%') {
    return execute(p->args[0]) % execute(p->args[1]);
  }
  else if (p->type == '<') {
    return execute(p->args[0]) < execute(p->args[1]);
  }
  else if (p->type == '>') {
    return execute(p->args[0]) > execute(p->args[1]);
  }
  else if (p->type == '^') {
    int arg = execute(p->args[0]);
    int n = execute(p->args[1]);
    for(int i=1; i < n; i++){
      arg = arg*execute(p->args[0]);
    }
    return arg;
  }
  else if (p->type == '=') {
    int value = execute(p->args[1]);
    int id_index = p->args[0]->leaf_value; // left child is ID node
    symtable[id_index].data = value;
  return value;
}
  else if (p->type == ';') {
    execute(p->args[0]);
    if (p->args[1])
      execute(p->args[1]);
    return 0;
  }
  else if (p->type == WHILE) { 
    int value = 0;
    while(execute(p->args[0])){
      execute(p->args[1]);
    }
    return 0;
  }
  else if (p->type == IF) {
    if(execute(p->args[0])){
      return execute(p->args[1]);
    }
    else
      return execute(p->args[2]);
  }
  else if (p->type == ELSE) {
    return execute(p->args[0]); 
  }
  else if (p->type == BLOCK) {
    return execute(p->args[0]); 
  }
  else if (p->type == PRINT) {
    printf("%d\n", execute(p->args[0]));
    return execute(p->args[0]); 
  }
  else if (p->type == READ) {
    printf("Value for %s: ", symtable[p->args[0]->leaf_value].lexeme); 
    int value; 
    scanf("%d", &value); 
    symtable[p->args[0]->leaf_value].data = value;
    return value;
  }
  else if (p->type == DIV) {
    return execute(p->args[0]) / execute(p->args[1]);
  }
  else{
    printf("else");
    return 0;
  }
  
}



