/* main.c */

#include "global.h"
StackMachine sm;

int main(void)
{
    
    try{
      yyparse();
      sm.showstate();
      sm.list_program();
      sm.set_trace(1);
      sm.run();
      printf("jek");
      sm.showstate();
    }
    catch(Exception& e){
      std::cout << "*** Exception caught: " << e.message() << std::endl;
      sm.showstate();
      sm.list_program();
    }
    exit(0);    /*  successful termination  */
}
