%{
#include "global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

extern int yylval;
int lineno = 1;
char lexeme[MAX_ID_LENGTH + 1];
int token_value = NONE;
int id_number;
%}     

%%

[ \t]+                  ;   /* skip spaces and tabs */

\n                      { lineno++; }

[0-9]+                  {
                           token_value = atoi(yytext);
                           yylval = token_value;
                           return NUM;
                        }
                        
"DIV"                   { return DIV; }

[A-Za-z][A-Za-z0-9]*    {
                           if (strlen(yytext) > MAX_ID_LENGTH)
                               error("identifier too long");
                           strcpy(lexeme, yytext);
                           id_number = lookup(lexeme);
                           if (id_number == -1)
                               id_number = insert(lexeme, ID);
                           token_value = id_number;
                           yylval = token_value;
                           return ID;
                        }

.                       { return yytext[0]; }   /* any single char operator */

<<EOF>>                 { return DONE; }

%%

int yywrap(void){ 
    return 1;
}
