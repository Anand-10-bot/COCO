/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#ifndef PARSER_H
#define PARSER_H

#include "parserDef.h"
#include <stdio.h>


void           initializeGrammar        (void);
void           initializeFirstAndFollow (FirstAndFollow *F);
void           createParseTable         (FirstAndFollow *F, ParseTable *T);
ParseTreeNode *parseInputSourceCode     (const char *filename, ParseTable *T);
void           printParseTree           (ParseTreeNode *root, FILE *out);
void           freeParseTree            (ParseTreeNode *root);

#endif 