/* emitter.cpp */

#include "global.h"
#include <cstdio>

void emit (int token_type, int token_value)  /* generates output */
{
    int a;
    int b;
    int c;

    switch (token_type) {
        case '+': {
            printf("%c\n", token_type);
            push(pop() + pop());
            break;
        }

        case '-': {
            printf("%c\n", token_type);
            int term2 = pop();
            int term1 = pop();
            push(term1 - term2);
            break;
        }

        case '*': {
            printf("%c\n", token_type);
            push(pop() * pop());
            break;
        }

        case '/': {
            printf("%c\n", token_type);
            int denominator = pop();
            int numerator = pop();
            push(numerator / denominator);
            break;
        }

        case '^': {
            printf("%c\n", token_type);
            int exp = pop();
            int base = pop();
            int result = base;
            for (int i = 0; i < exp - 1; i++) {
                result = result * base;
            }
            push(result);
            break;
        }

        case '=': {
            printf("%c\n", token_type);
            int number = pop();
            int id = pop();
            symtable[id].data = number;
            printf("%s = %d\n", symtable[id].lexeme, symtable[id].data);
            break;
        }

        case DIV: {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a / b);
            break;
        }

        case '%': {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a % b);
            break;
        }

        case '&': {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a & b);
            break;
        }

        case '|': {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a | b);
            break;
        }

        case '<': {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a < b);
            break;
        }

        case '>': {
            printf("%c\n", token_type);
            b = pop();
            a = pop();
            push(a > b);
            break;
        }

        case '?': {
            c = pop();
            b = pop();
            a = pop();
            printf("%c\n", token_type);
            push(a ? b : c);
            break;
        }

        case ':': {
            printf("%c\n", token_type);
            break;
        }
        
        case ';': {
            printf("result: %d\n", pop());
            break;
        }
        
        case NUM: {
            printf("%d\n", token_value);
            push(token_value);
            break;
        }

        case ID: {
            printf("%s\n", symtable[token_value].lexeme);
            if (isEmpty() == 1) {
                push(token_value);
            } else {
                push(symtable[token_value].data);
            }
            break;
        }

        default: {
            printf("[Unknown token %d, with value %d]\n", token_type, token_value);
            break;
        }
    }
}
