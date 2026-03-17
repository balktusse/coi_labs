/* emitter.c */

#include "global.h"

void emit (int token_type, int token_value)  /*  generates output  */
{
    switch(token_type) {
    case '+' :
        printf("%c\n", token_type);
        push(pop()+pop()); break;
    case '-' : 
        printf("%c\n", token_type);
        int term2 = pop();
        int term1 = pop();
        push(term1-term2); break;
    case '*' : 
        printf("%c\n", token_type);
        push(pop()*pop()); break;
    case '/': 
        printf("%c\n", token_type);
        int denominator = pop();
        int numerator = pop();
        push(numerator/denominator); break;
    case '^' :
        printf("%c\n", token_type);
        int exp = pop();
        int base = pop();
        int result = base;
        for(int i=0; i < exp-1; i++)
        {
            result = result*base;
        }
        push(result); break;
    case '=' :
        printf("%c\n", token_type);
        int number = pop();
        int id = pop();
        symtable[id].data = number; 
        printf("%s = %d\n", symtable[id].lexeme, symtable[id].data); 
        break;
    case DIV:
        printf("DIV\n"); break; 
    case MOD:
        printf("MOD\n"); break;
    case NUM:
        printf("%d\n", token_value);
        push(token_value); break;
    case ID:
        printf("%s\n", symtable[token_value].lexeme);
        if(isEmpty() == 1)
        {
            push(token_value); 
        }
        else
        {
            push(symtable[token_value].data);
        }
        break;
         
    default:     
        printf("[Unknown token %d, with value %d]\n", token_type, token_value);
    }
}
