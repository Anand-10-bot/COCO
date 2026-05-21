/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#ifndef PARSER_DEF_H
#define PARSER_DEF_H

#include "lexerDef.h"


typedef enum {
    NT_PROGRAM = 0,
    NT_MAIN_FUNCTION,
    NT_OTHER_FUNCTIONS,
    NT_FUNCTION,
    NT_INPUT_PAR,
    NT_OUTPUT_PAR,
    NT_PARAMETER_LIST,
    NT_DATA_TYPE,
    NT_PRIMITIVE_DATATYPE,
    NT_CONSTRUCTED_DATATYPE,
    NT_REMAINING_LIST,
    NT_STMTS,
    NT_TYPE_DEFINITIONS,
    NT_ACTUAL_OR_REDEFINED,       /* rule 13-b */
    NT_TYPE_DEFINITION,
    NT_FIELD_DEFINITIONS,
    NT_FIELD_DEFINITION,
    NT_FIELD_TYPE,                /* rule 17-a */
    NT_MORE_FIELDS,
    NT_DECLARATIONS,
    NT_DECLARATION,
    NT_GLOBAL_OR_NOT,
    NT_OTHER_STMTS,
    NT_STMT,
    NT_ASSIGNMENT_STMT,
    NT_SINGLE_OR_REC_ID,          /* rule 25-e */
    NT_OPTION_SINGLE_CONSTRUCTED, /* rule 25-f */
    NT_ONE_EXPANSION,             /* rule 25-c */
    NT_MORE_EXPANSIONS,           /* rule 25-d */
    NT_FUN_CALL_STMT,
    NT_OUTPUT_PARAMETERS,
    NT_INPUT_PARAMETERS,
    NT_ITERATIVE_STMT,
    NT_CONDITIONAL_STMT,          /* rule 30-a */
    NT_ELSE_PART,                 /* rule 31-a */
    NT_IO_STMT,
    NT_ARITHMETIC_EXPR,           /* B1 */
    NT_EXP_PRIME,                 /* B2 */
    NT_TERM,                      /* B3 */
    NT_TERM_PRIME,                /* B4 */
    NT_FACTOR,                    /* B5 */
    NT_HIGH_PREC_OP,              /* B6 */
    NT_LOW_PREC_OP,               /* B7 */
    NT_BOOLEAN_EXPR,
    NT_VAR,                       /* rule 39-a */
    NT_LOGICAL_OP,
    NT_RELATIONAL_OP,
    NT_RETURN_STMT,
    NT_OPTIONAL_RETURN,
    NT_ID_LIST,
    NT_MORE_IDS,
    NT_DEFINETYPE_STMT,
    NT_A,
    NUM_NON_TERMINALS
} NTIndex;


#define NT_BASE       ((int)TK_EOF + 1)
#define NT_SYM(i)     (NT_BASE + (int)(i))
#define T(tok)        ((int)(tok))
#define IS_TERM(s)    ((s) >= 0 && (s) <= (int)TK_EOF)
#define IS_NT_SYM(s)  ((s) > (int)TK_EOF)
#define GET_NT_IDX(s) ((s) - NT_BASE)


#define MAX_RULES  100
#define MAX_RHS    12

typedef struct {
    int lhs;           /* NT_SYM(NTIndex)            */
    int rhs[MAX_RHS];
    int len;           /* 0 means epsilon production */
} Rule;

extern Rule        grammar[MAX_RULES];
extern int         numRules;
extern const char *ntNames[NUM_NON_TERMINALS];


typedef struct {
    int first   [NUM_NON_TERMINALS][NUM_TERMINALS];
    int follow  [NUM_NON_TERMINALS][NUM_TERMINALS];
    int nullable[NUM_NON_TERMINALS];
} FirstAndFollow;


typedef struct {
    int table[NUM_NON_TERMINALS][NUM_TERMINALS];
} ParseTable;


#define MAX_CHILDREN 12

typedef struct ParseTreeNode {
    int     isLeaf;
    int     isEps;
    /* Non-terminal */
    NTIndex nt;
    char    ntName[64];
    int     ruleIdx;
    /* Terminal (leaf) */
    Token   token;
    /* Children */
    struct ParseTreeNode *children[MAX_CHILDREN];
    int     numChildren;
} ParseTreeNode;

#endif 