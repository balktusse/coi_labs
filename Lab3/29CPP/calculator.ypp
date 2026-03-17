/* calculator.y */

%{
#include <stdio.h>
#include "global.h"

extern int yyerror(char const *msg);
extern int yylex();
extern int lexan();
extern int token_value;
%}

%token NUM ID DIV DONE
%right '?' ':'
%left '|'
%left '&'
%left '<' '>'
%left '+' '-'
%left '*' '/' DIV MOD '%'
%left '^'

%%
start: list DONE;
list : /* empty */
     | assignment ';' list { }
assignment : expr '=' expr	{ $1 = $3; emit('=', $2); }
     | expr 	 		{ emit(';', ';'); }
expr : expr '+' expr		{ $$ = $1 + $3; emit('+', $2); }
     | expr '-' expr		{ $$ = $1 - $3; emit('-', $2); }
     | expr '*' expr		{ $$ = $1 * $3; emit('*', $2); }
     | expr '/' expr		{ $$ = $1 / $3; emit('/', $2); }
     | expr '%' expr		{ $$ = $1 % $3; emit('%', $2); }
     | expr DIV expr		{ $$ = $1 / $3; emit(DIV, $2); }
     | expr '&' expr		{ $$ = $1 & $3; emit('&', $2); }
     | expr '|' expr		{ $$ = $1 | $3; emit('|', $2); }
     | expr '<' expr		{ $$ = $1 < $3; emit('<', $2); }
     | expr '>' expr		{ $$ = $1 > $3; emit('>', $2); }
     | expr '?' expr ':' expr	{ $$ = $1 ? $3 : $5; emit('?', $2); emit(':', $2); }
     | '(' expr ')'		     { $$ = $2; }
     | expr '^' expr		{ $$ = $1 ^ $3; emit('^', $2); }
     | NUM			     { $$ = $1; emit(NUM, token_value); }
     | ID			          { $$ = $1; emit(ID, token_value); }
     ;
%%

int yylex() {
	return lexan();
}

int yyerror(char const *msg) {
    printf("Error: %s\n", msg);
    return 0;
}
