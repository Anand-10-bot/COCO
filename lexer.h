/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#ifndef LEXER_H
#define LEXER_H

#include "lexerDef.h"

void   initLexer      (FILE *file);
Token  getNextToken   (void);
char  *tokenToString  (TokenType t);

#endif 