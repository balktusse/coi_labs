%{
#include "global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

extern YYSTYPE yylval;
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
                           return NUM;
                        }
"div"                   { return DIV; }
"done"			{ return DONE; }
"if"                    { return IF; }
"else"			{ return ELSE; }
"while" 		{ return WHILE; }
"read"			{ return READ; }
"print"			{ return PRINT; }

[A-Za-z][A-Za-z0-9]*    {
                           if (strlen(yytext) > MAX_ID_LENGTH)
                               error("identifier too long");
                           strcpy(lexeme, yytext);
                           id_number = lookup(lexeme);
                           if (id_number == -1)
                               id_number = insert(lexeme, ID);
                           token_value = id_number;
                           return ID;
                        }

.                       { return yytext[0]; }   /* any single char operator */

<<EOF>>                 { return DONE; }

%%

int yywrap(void){ 
    return 1;
}
