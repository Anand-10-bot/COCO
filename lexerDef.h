/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#ifndef LEXER_DEF_H
#define LEXER_DEF_H

#include <stdio.h>

#define LEXEME_MAX 200

typedef enum {

    TK_ID,
    TK_FIELDID,
    TK_FUNID,
    TK_RUID,

    TK_NUM,
    TK_RNUM,
    TK_COMMENT,

    TK_ASSIGNOP,
    TK_LT, TK_LE, TK_GT, TK_GE, TK_EQ, TK_NE,

    TK_PLUS, TK_MINUS, TK_MUL, TK_DIV,

    TK_AND, TK_OR, TK_NOT,

    TK_SQL, TK_SQR,
    TK_OP, TK_CL,
    TK_COMMA, TK_SEM, TK_COLON, TK_DOT,

    TK_WITH, TK_PARAMETERS, TK_END, TK_WHILE,
    TK_UNION, TK_ENDUNION, TK_DEFINETYPE, TK_AS,
    TK_TYPE, TK_MAIN, TK_GLOBAL, TK_PARAMETER,
    TK_LIST, TK_INPUT, TK_OUTPUT, TK_INT,
    TK_REAL, TK_ENDWHILE, TK_IF, TK_THEN,
    TK_ENDIF, TK_READ, TK_WRITE, TK_RETURN,
    TK_CALL, TK_RECORD, TK_ENDRECORD, TK_ELSE,

    TK_ERROR,
    TK_EOF

} TokenType;

#define NUM_TERMINALS (TK_EOF + 1)

typedef struct {
    TokenType type;
    char lexeme[LEXEME_MAX];
    int line_no;
} Token;

#endif 