/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#include "parser.h"
#include "lexer.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* 
   GLOBALS
    */
Rule        grammar[MAX_RULES];
int         numRules = 0;

/* Stored by initializeFirstAndFollow so the parser can use FOLLOW for recovery */
static FirstAndFollow g_FF;

const char *ntNames[NUM_NON_TERMINALS] = {
    "program",                  /* 0  */
    "mainFunction",             /* 1  */
    "otherFunctions",           /* 2  */
    "function",                 /* 3  */
    "input_par",                /* 4  */
    "output_par",               /* 5  */
    "parameter_list",           /* 6  */
    "dataType",                 /* 7  */
    "primitiveDatatype",        /* 8  */
    "constructedDatatype",      /* 9  */
    "remaining_list",           /* 10 */
    "stmts",                    /* 11 */
    "typeDefinitions",          /* 12 */
    "actualOrRedefined",        /* 13 */
    "typeDefinition",           /* 14 */
    "fieldDefinitions",         /* 15 */
    "fieldDefinition",          /* 16 */
    "fieldType",                /* 17 */
    "moreFields",               /* 18 */
    "declarations",             /* 19 */
    "declaration",              /* 20 */
    "global_or_not",            /* 21 */
    "otherStmts",               /* 22 */
    "stmt",                     /* 23 */
    "assignmentStmt",           /* 24 */
    "singleOrRecId",            /* 25 */
    "option_single_constructed",/* 26 */
    "oneExpansion",             /* 27 */
    "moreExpansions",           /* 28 */
    "funCallStmt",              /* 29 */
    "outputParameters",         /* 30 */
    "inputParameters",          /* 31 */
    "iterativeStmt",            /* 32 */
    "conditionalStmt",          /* 33 */
    "elsePart",                 /* 34 */
    "ioStmt",                   /* 35 */
    "arithmeticExpression",     /* 36 */
    "expPrime",                 /* 37 */
    "term",                     /* 38 */
    "termPrime",                /* 39 */
    "factor",                   /* 40 */
    "highPrecedenceOperator",   /* 41 */
    "lowPrecedenceOperators",   /* 42 */
    "booleanExpression",        /* 43 */
    "var",                      /* 44 */
    "logicalOp",                /* 45 */
    "relationalOp",             /* 46 */
    "returnStmt",               /* 47 */
    "optionalReturn",           /* 48 */
    "idList",                   /* 49 */
    "more_ids",                 /* 50 */
    "definetypestmt",           /* 51 */
    "A"                         /* 52 */
};

/* 
   GRAMMAR HELPERS
    */
static void addRule(int lhs, int len, int *rhs) {
    if(numRules >= MAX_RULES) { fprintf(stderr,"Grammar overflow!\n"); return; }
    grammar[numRules].lhs = lhs;
    grammar[numRules].len = len;
    for(int i = 0; i < len; i++) grammar[numRules].rhs[i] = rhs[i];
    numRules++;
}

static void addEps(int lhs) {
    if(numRules >= MAX_RULES) { fprintf(stderr,"Grammar overflow!\n"); return; }
    grammar[numRules].lhs = lhs;
    grammar[numRules].len = 0;
    numRules++;
}

/* Convenience macro to add a rule with an inline array literal */
#define RULE(lhs, ...) do { \
    int _r[] = {__VA_ARGS__}; \
    addRule(NT_SYM(lhs), (int)(sizeof(_r)/sizeof(_r[0])), _r); \
} while(0)
#define EPS(lhs) addEps(NT_SYM(lhs))

/* 
   initializeGrammar
   95 rules (indices 0-94) derived from the modified LL(1) grammar.
   */
void initializeGrammar(void) {
    numRules = 0;

    /* ---- Rule 0: program → otherFunctions mainFunction ---- */
    RULE(NT_PROGRAM,           NT_SYM(NT_OTHER_FUNCTIONS), NT_SYM(NT_MAIN_FUNCTION));

    /* ---- Rule 1: mainFunction → TK_MAIN stmts TK_END ---- */
    RULE(NT_MAIN_FUNCTION,     T(TK_MAIN), NT_SYM(NT_STMTS), T(TK_END));

    /* ---- Rule 2-3: otherFunctions ---- */
    RULE(NT_OTHER_FUNCTIONS,   NT_SYM(NT_FUNCTION), NT_SYM(NT_OTHER_FUNCTIONS));
    EPS (NT_OTHER_FUNCTIONS);                                                    /* rule 3 */

    /* ---- Rule 4: function ---- */
    RULE(NT_FUNCTION, T(TK_FUNID), NT_SYM(NT_INPUT_PAR), NT_SYM(NT_OUTPUT_PAR),
         T(TK_SEM), NT_SYM(NT_STMTS), T(TK_END));

    /* ---- Rule 5: input_par ---- */
    RULE(NT_INPUT_PAR, T(TK_INPUT), T(TK_PARAMETER), T(TK_LIST),
         T(TK_SQL), NT_SYM(NT_PARAMETER_LIST), T(TK_SQR));

    /* ---- Rule 6-7: output_par ---- */
    RULE(NT_OUTPUT_PAR, T(TK_OUTPUT), T(TK_PARAMETER), T(TK_LIST),
         T(TK_SQL), NT_SYM(NT_PARAMETER_LIST), T(TK_SQR));
    EPS (NT_OUTPUT_PAR);                                                         /* rule 7 */

    /* ---- Rule 8: parameter_list ---- */
    RULE(NT_PARAMETER_LIST, NT_SYM(NT_DATA_TYPE), T(TK_ID), NT_SYM(NT_REMAINING_LIST));

    /* ---- Rule 9-10: dataType ---- */
    RULE(NT_DATA_TYPE, NT_SYM(NT_PRIMITIVE_DATATYPE));
    RULE(NT_DATA_TYPE, NT_SYM(NT_CONSTRUCTED_DATATYPE));

    /* ---- Rule 11-12: primitiveDatatype ---- */
    RULE(NT_PRIMITIVE_DATATYPE, T(TK_INT));
    RULE(NT_PRIMITIVE_DATATYPE, T(TK_REAL));

    /* ---- Rule 13-15: constructedDatatype  (rule 10-a: add TK_RUID alone) ---- */
    RULE(NT_CONSTRUCTED_DATATYPE, T(TK_RECORD), T(TK_RUID));
    RULE(NT_CONSTRUCTED_DATATYPE, T(TK_UNION),  T(TK_RUID));
    RULE(NT_CONSTRUCTED_DATATYPE, T(TK_RUID));

    /* ---- Rule 16-17: remaining_list ---- */
    RULE(NT_REMAINING_LIST, T(TK_COMMA), NT_SYM(NT_PARAMETER_LIST));
    EPS (NT_REMAINING_LIST);                                                     /* rule 17 */

    /* ---- Rule 18: stmts ---- */
    RULE(NT_STMTS, NT_SYM(NT_TYPE_DEFINITIONS), NT_SYM(NT_DECLARATIONS),
         NT_SYM(NT_OTHER_STMTS), NT_SYM(NT_RETURN_STMT));

    /* ---- Rule 19-20: typeDefinitions  (rule 13-a) ---- */
    RULE(NT_TYPE_DEFINITIONS, NT_SYM(NT_ACTUAL_OR_REDEFINED), NT_SYM(NT_TYPE_DEFINITIONS));
    EPS (NT_TYPE_DEFINITIONS);                                                   /* rule 20 */

    /* ---- Rule 21-22: actualOrRedefined  (rule 13-b) ---- */
    RULE(NT_ACTUAL_OR_REDEFINED, NT_SYM(NT_TYPE_DEFINITION));
    RULE(NT_ACTUAL_OR_REDEFINED, NT_SYM(NT_DEFINETYPE_STMT));

    /* ---- Rule 23-24: typeDefinition ---- */
    RULE(NT_TYPE_DEFINITION,
         T(TK_RECORD), T(TK_RUID), NT_SYM(NT_FIELD_DEFINITIONS), T(TK_ENDRECORD));
    RULE(NT_TYPE_DEFINITION,
         T(TK_UNION),  T(TK_RUID), NT_SYM(NT_FIELD_DEFINITIONS), T(TK_ENDUNION));

    /* ---- Rule 25: fieldDefinitions ---- */
    RULE(NT_FIELD_DEFINITIONS,
         NT_SYM(NT_FIELD_DEFINITION), NT_SYM(NT_FIELD_DEFINITION), NT_SYM(NT_MORE_FIELDS));

    /* ---- Rule 26: fieldDefinition  (rule 17, modified with fieldType) ---- */
    RULE(NT_FIELD_DEFINITION,
         T(TK_TYPE), NT_SYM(NT_FIELD_TYPE), T(TK_COLON), T(TK_FIELDID), T(TK_SEM));

    /* ---- Rule 27-28: fieldType  (rule 17-a: primitiveDatatype | TK_RUID) ---- */
    RULE(NT_FIELD_TYPE, NT_SYM(NT_PRIMITIVE_DATATYPE));
    RULE(NT_FIELD_TYPE, T(TK_RUID));

    /* ---- Rule 29-30: moreFields ---- */
    RULE(NT_MORE_FIELDS, NT_SYM(NT_FIELD_DEFINITION), NT_SYM(NT_MORE_FIELDS));
    EPS (NT_MORE_FIELDS);                                                        /* rule 30 */

    /* ---- Rule 31-32: declarations ---- */
    RULE(NT_DECLARATIONS, NT_SYM(NT_DECLARATION), NT_SYM(NT_DECLARATIONS));
    EPS (NT_DECLARATIONS);                                                       /* rule 32 */

    /* ---- Rule 33: declaration  (modified: no double TK_COLON before TK_ID) ---- */
    RULE(NT_DECLARATION,
         T(TK_TYPE), NT_SYM(NT_DATA_TYPE), T(TK_COLON), T(TK_ID),
         NT_SYM(NT_GLOBAL_OR_NOT), T(TK_SEM));

    /* ---- Rule 34-35: global_or_not  (modified rule 21) ---- */
    RULE(NT_GLOBAL_OR_NOT, T(TK_COLON), T(TK_GLOBAL));
    EPS (NT_GLOBAL_OR_NOT);                                                      /* rule 35 */

    /* ---- Rule 36-37: otherStmts ---- */
    RULE(NT_OTHER_STMTS, NT_SYM(NT_STMT), NT_SYM(NT_OTHER_STMTS));
    EPS (NT_OTHER_STMTS);                                                        /* rule 37 */

    /* ---- Rule 38-42: stmt ---- */
    RULE(NT_STMT, NT_SYM(NT_ASSIGNMENT_STMT));
    RULE(NT_STMT, NT_SYM(NT_ITERATIVE_STMT));
    RULE(NT_STMT, NT_SYM(NT_CONDITIONAL_STMT));
    RULE(NT_STMT, NT_SYM(NT_IO_STMT));
    RULE(NT_STMT, NT_SYM(NT_FUN_CALL_STMT));

    /* ---- Rule 43: assignmentStmt ---- */
    RULE(NT_ASSIGNMENT_STMT,
         NT_SYM(NT_SINGLE_OR_REC_ID), T(TK_ASSIGNOP),
         NT_SYM(NT_ARITHMETIC_EXPR), T(TK_SEM));

    /* ---- Rule 44: singleOrRecId  (rule 25-e) ---- */
    RULE(NT_SINGLE_OR_REC_ID, T(TK_ID), NT_SYM(NT_OPTION_SINGLE_CONSTRUCTED));

    /* ---- Rule 45-46: option_single_constructed  (rule 25-f) ---- */
    EPS (NT_OPTION_SINGLE_CONSTRUCTED);                                          /* rule 45 */
    RULE(NT_OPTION_SINGLE_CONSTRUCTED,
         NT_SYM(NT_ONE_EXPANSION), NT_SYM(NT_MORE_EXPANSIONS));

    /* ---- Rule 47: oneExpansion  (rule 25-c) ---- */
    RULE(NT_ONE_EXPANSION, T(TK_DOT), T(TK_FIELDID));

    /* ---- Rule 48-49: moreExpansions  (rule 25-d) ---- */
    RULE(NT_MORE_EXPANSIONS, NT_SYM(NT_ONE_EXPANSION), NT_SYM(NT_MORE_EXPANSIONS));
    EPS (NT_MORE_EXPANSIONS);                                                    /* rule 49 */

    /* ---- Rule 50: funCallStmt  (rule 26, with TK_SEM added) ---- */
    RULE(NT_FUN_CALL_STMT,
         NT_SYM(NT_OUTPUT_PARAMETERS), T(TK_CALL), T(TK_FUNID),
         T(TK_WITH), T(TK_PARAMETERS), NT_SYM(NT_INPUT_PARAMETERS), T(TK_SEM));

    /* ---- Rule 51-52: outputParameters ---- */
    RULE(NT_OUTPUT_PARAMETERS, T(TK_SQL), NT_SYM(NT_ID_LIST), T(TK_SQR), T(TK_ASSIGNOP));
    EPS (NT_OUTPUT_PARAMETERS);                                                  /* rule 52 */

    /* ---- Rule 53: inputParameters ---- */
    RULE(NT_INPUT_PARAMETERS, T(TK_SQL), NT_SYM(NT_ID_LIST), T(TK_SQR));

    /* ---- Rule 54: iterativeStmt ---- */
    RULE(NT_ITERATIVE_STMT,
         T(TK_WHILE), T(TK_OP), NT_SYM(NT_BOOLEAN_EXPR), T(TK_CL),
         NT_SYM(NT_STMT), NT_SYM(NT_OTHER_STMTS), T(TK_ENDWHILE));

    /* ---- Rule 55: conditionalStmt  (rule 30-a, with TK_OP/TK_CL around boolExpr) ---- */
    RULE(NT_CONDITIONAL_STMT,
         T(TK_IF), T(TK_OP), NT_SYM(NT_BOOLEAN_EXPR), T(TK_CL), T(TK_THEN),
         NT_SYM(NT_STMT), NT_SYM(NT_OTHER_STMTS), NT_SYM(NT_ELSE_PART));

    /* ---- Rule 56-57: elsePart  (rule 31-a) ---- */
    RULE(NT_ELSE_PART, T(TK_ELSE), NT_SYM(NT_STMT), NT_SYM(NT_OTHER_STMTS), T(TK_ENDIF));
    RULE(NT_ELSE_PART, T(TK_ENDIF));

    /* ---- Rule 58-59: ioStmt ---- */
    RULE(NT_IO_STMT, T(TK_READ),  T(TK_OP), NT_SYM(NT_VAR), T(TK_CL), T(TK_SEM));
    RULE(NT_IO_STMT, T(TK_WRITE), T(TK_OP), NT_SYM(NT_VAR), T(TK_CL), T(TK_SEM));

    /* ---- Rule 60: arithmeticExpression  (B1) ---- */
    RULE(NT_ARITHMETIC_EXPR, NT_SYM(NT_TERM), NT_SYM(NT_EXP_PRIME));

    /* ---- Rule 61-62: expPrime  (B2) ---- */
    RULE(NT_EXP_PRIME, NT_SYM(NT_LOW_PREC_OP), NT_SYM(NT_TERM), NT_SYM(NT_EXP_PRIME));
    EPS (NT_EXP_PRIME);                                                          /* rule 62 */

    /* ---- Rule 63: term  (B3) ---- */
    RULE(NT_TERM, NT_SYM(NT_FACTOR), NT_SYM(NT_TERM_PRIME));

    /* ---- Rule 64-65: termPrime  (B4) ---- */
    RULE(NT_TERM_PRIME, NT_SYM(NT_HIGH_PREC_OP), NT_SYM(NT_FACTOR), NT_SYM(NT_TERM_PRIME));
    EPS (NT_TERM_PRIME);                                                         /* rule 65 */

    /* ---- Rule 66-67: factor  (B5) ---- */
    RULE(NT_FACTOR, T(TK_OP), NT_SYM(NT_ARITHMETIC_EXPR), T(TK_CL));
    RULE(NT_FACTOR, NT_SYM(NT_VAR));

    /* ---- Rule 68-69: highPrecedenceOperator  (B6) ---- */
    RULE(NT_HIGH_PREC_OP, T(TK_MUL));
    RULE(NT_HIGH_PREC_OP, T(TK_DIV));

    /* ---- Rule 70-71: lowPrecedenceOperators  (B7) ---- */
    RULE(NT_LOW_PREC_OP, T(TK_PLUS));
    RULE(NT_LOW_PREC_OP, T(TK_MINUS));

    /* ---- Rule 72-74: booleanExpression ---- */
    /* rule 72: (boolExpr) logicalOp (boolExpr) */
    RULE(NT_BOOLEAN_EXPR,
         T(TK_OP), NT_SYM(NT_BOOLEAN_EXPR), T(TK_CL),
         NT_SYM(NT_LOGICAL_OP),
         T(TK_OP), NT_SYM(NT_BOOLEAN_EXPR), T(TK_CL));
    /* rule 73: var relationalOp var */
    RULE(NT_BOOLEAN_EXPR, NT_SYM(NT_VAR), NT_SYM(NT_RELATIONAL_OP), NT_SYM(NT_VAR));
    /* rule 74: ~ (boolExpr)  (rule 38-a) */
    RULE(NT_BOOLEAN_EXPR, T(TK_NOT), T(TK_OP), NT_SYM(NT_BOOLEAN_EXPR), T(TK_CL));

    /* ---- Rule 75-77: var  (rule 39-a) ---- */
    RULE(NT_VAR, NT_SYM(NT_SINGLE_OR_REC_ID));
    RULE(NT_VAR, T(TK_NUM));
    RULE(NT_VAR, T(TK_RNUM));

    /* ---- Rule 78-79: logicalOp ---- */
    RULE(NT_LOGICAL_OP, T(TK_AND));
    RULE(NT_LOGICAL_OP, T(TK_OR));

    /* ---- Rule 80-85: relationalOp ---- */
    RULE(NT_RELATIONAL_OP, T(TK_LT));
    RULE(NT_RELATIONAL_OP, T(TK_LE));
    RULE(NT_RELATIONAL_OP, T(TK_EQ));
    RULE(NT_RELATIONAL_OP, T(TK_GT));
    RULE(NT_RELATIONAL_OP, T(TK_GE));
    RULE(NT_RELATIONAL_OP, T(TK_NE));

    /* ---- Rule 86: returnStmt ---- */
    RULE(NT_RETURN_STMT, T(TK_RETURN), NT_SYM(NT_OPTIONAL_RETURN), T(TK_SEM));

    /* ---- Rule 87-88: optionalReturn ---- */
    RULE(NT_OPTIONAL_RETURN, T(TK_SQL), NT_SYM(NT_ID_LIST), T(TK_SQR));
    EPS (NT_OPTIONAL_RETURN);                                                    /* rule 88 */

    /* ---- Rule 89: idList ---- */
    RULE(NT_ID_LIST, T(TK_ID), NT_SYM(NT_MORE_IDS));

    /* ---- Rule 90-91: more_ids ---- */
    RULE(NT_MORE_IDS, T(TK_COMMA), NT_SYM(NT_ID_LIST));
    EPS (NT_MORE_IDS);                                                           /* rule 91 */

    /* ---- Rule 92: definetypestmt ---- */
    RULE(NT_DEFINETYPE_STMT, T(TK_DEFINETYPE), NT_SYM(NT_A), T(TK_RUID), T(TK_AS), T(TK_RUID));

    /* ---- Rule 93-94: A ---- */
    RULE(NT_A, T(TK_RECORD));
    RULE(NT_A, T(TK_UNION));

    /* total: 95 rules (0-94) */
}

/* 
   initializeFirstAndFollow
   Iterative fixed-point computation for nullable, FIRST, and FOLLOW.
    */
void initializeFirstAndFollow(FirstAndFollow *F) {
    memset(F, 0, sizeof(FirstAndFollow));

    /* ---------- FIRST / nullable ---------- */
    int changed = 1;
    while(changed) {
        changed = 0;
        for(int r = 0; r < numRules; r++) {
            int lhsNT = GET_NT_IDX(grammar[r].lhs);

            if(grammar[r].len == 0) {           /* epsilon rule */
                if(!F->nullable[lhsNT]) {
                    F->nullable[lhsNT] = 1;
                    changed = 1;
                }
                continue;
            }

            int allNull = 1;
            for(int i = 0; i < grammar[r].len && allNull; i++) {
                int s = grammar[r].rhs[i];
                if(IS_TERM(s)) {
                    if(!F->first[lhsNT][s]) { F->first[lhsNT][s] = 1; changed = 1; }
                    allNull = 0;
                } else {
                    int ni = GET_NT_IDX(s);
                    for(int t = 0; t < NUM_TERMINALS; t++) {
                        if(F->first[ni][t] && !F->first[lhsNT][t]) {
                            F->first[lhsNT][t] = 1; changed = 1;
                        }
                    }
                    if(!F->nullable[ni]) allNull = 0;
                }
            }
            if(allNull && !F->nullable[lhsNT]) {
                F->nullable[lhsNT] = 1; changed = 1;
            }
        }
    }

    /* ---------- FOLLOW ---------- */
    F->follow[NT_PROGRAM][T(TK_EOF)] = 1;      /* FOLLOW(start) = {$} */

    changed = 1;
    while(changed) {
        changed = 0;
        for(int r = 0; r < numRules; r++) {
            int lhsNT = GET_NT_IDX(grammar[r].lhs);
            for(int i = 0; i < grammar[r].len; i++) {
                int s = grammar[r].rhs[i];
                if(!IS_NT_SYM(s)) continue;
                int curNT = GET_NT_IDX(s);

                /* Add FIRST(beta) - {eps}  where beta = rhs[i+1..] */
                int restNull = 1;
                for(int j = i + 1; j < grammar[r].len && restNull; j++) {
                    int sj = grammar[r].rhs[j];
                    if(IS_TERM(sj)) {
                        if(!F->follow[curNT][sj]) { F->follow[curNT][sj] = 1; changed = 1; }
                        restNull = 0;
                    } else {
                        int nj = GET_NT_IDX(sj);
                        for(int t = 0; t < NUM_TERMINALS; t++) {
                            if(F->first[nj][t] && !F->follow[curNT][t]) {
                                F->follow[curNT][t] = 1; changed = 1;
                            }
                        }
                        if(!F->nullable[nj]) restNull = 0;
                    }
                }
                /* If beta =>* eps, add FOLLOW(lhs) */
                if(restNull) {
                    for(int t = 0; t < NUM_TERMINALS; t++) {
                        if(F->follow[lhsNT][t] && !F->follow[curNT][t]) {
                            F->follow[curNT][t] = 1; changed = 1;
                        }
                    }
                }
            }
        }
    }

    /* Save globally for error-recovery use inside the parser */
    memcpy(&g_FF, F, sizeof(FirstAndFollow));
}

/*
   createParseTable
   For each rule X → α:
     For each t in FIRST(α) : M[X][t] = rule
     If α =>* ε             : For each t in FOLLOW(X): M[X][t] = rule
   = */
void createParseTable(FirstAndFollow *F, ParseTable *T) {
    for(int i = 0; i < NUM_NON_TERMINALS; i++)
        for(int j = 0; j < NUM_TERMINALS; j++)
            T->table[i][j] = -1;

    for(int r = 0; r < numRules; r++) {
        int lhsNT = GET_NT_IDX(grammar[r].lhs);

        if(grammar[r].len == 0) {
            /* Epsilon rule: add to FOLLOW entries */
            for(int t = 0; t < NUM_TERMINALS; t++) {
                if(F->follow[lhsNT][t]) {
                    if(T->table[lhsNT][t] != -1)
                        fprintf(stderr, "WARNING: Parse table conflict at <%s>, token %s\n",
                                ntNames[lhsNT], tokenToString((TokenType)t));
                    else
                        T->table[lhsNT][t] = r;
                }
            }
        } else {
            /* Compute FIRST(RHS) */
            int firstSet[NUM_TERMINALS];
            memset(firstSet, 0, sizeof(firstSet));
            int allNull = 1;

            for(int i = 0; i < grammar[r].len && allNull; i++) {
                int s = grammar[r].rhs[i];
                if(IS_TERM(s)) {
                    firstSet[s] = 1;
                    allNull = 0;
                } else {
                    int ni = GET_NT_IDX(s);
                    for(int t = 0; t < NUM_TERMINALS; t++)
                        if(F->first[ni][t]) firstSet[t] = 1;
                    if(!F->nullable[ni]) allNull = 0;
                }
            }

            for(int t = 0; t < NUM_TERMINALS; t++) {
                if(firstSet[t]) {
                    if(T->table[lhsNT][t] != -1)
                        fprintf(stderr, "WARNING: Parse table conflict at <%s>, token %s\n",
                                ntNames[lhsNT], tokenToString((TokenType)t));
                    else
                        T->table[lhsNT][t] = r;
                }
            }

            /* If RHS can derive epsilon, also fill FOLLOW entries */
            if(allNull) {
                for(int t = 0; t < NUM_TERMINALS; t++) {
                    if(F->follow[lhsNT][t]) {
                        if(T->table[lhsNT][t] != -1)
                            fprintf(stderr, "WARNING: Parse table conflict at <%s>, token %s\n",
                                    ntNames[lhsNT], tokenToString((TokenType)t));
                        else
                            T->table[lhsNT][t] = r;
                    }
                }
            }
        }
    }
}

/* 
   PARSE TREE NODE HELPERS
    */
static ParseTreeNode *newNTNode(NTIndex nt) {
    ParseTreeNode *n = (ParseTreeNode*)calloc(1, sizeof(ParseTreeNode));
    n->isLeaf  = 0;
    n->isEps   = 0;
    n->nt      = nt;
    n->ruleIdx = -1;
    strncpy(n->ntName, ntNames[nt], 63);
    return n;
}

static ParseTreeNode *newLeafNode(void) {
    ParseTreeNode *n = (ParseTreeNode*)calloc(1, sizeof(ParseTreeNode));
    n->isLeaf = 1;
    n->isEps  = 0;
    return n;
}

static ParseTreeNode *newEpsNode(void) {
    ParseTreeNode *n = (ParseTreeNode*)calloc(1, sizeof(ParseTreeNode));
    n->isLeaf = 1;
    n->isEps  = 1;
    strcpy(n->token.lexeme, "eps");
    return n;
}

/* Helper: advance lexer, skipping comments and recording lexical errors */
static Token nextToken(void) {
    Token t = getNextToken();
    /* Skip comments and error tokens.
       The lexer already printed the error message for TK_ERROR tokens,
       so we do NOT print again here — that would cause duplicates. */
    while(t.type == TK_COMMENT || t.type == TK_ERROR)
        t = getNextToken();
    return t;
}

/* 
   parseInputSourceCode
   Stack-based LL(1) parser with panic-mode error recovery.
   Builds a parse tree simultaneously and prints errors immediately.

   Error message formats (matching reference implementation):
   ---------------------------------------------------------------
   Terminal mismatch:
     "Line N\tError: The token TK_X for lexeme Y  does not match with the expected token TK_Z"
   No parse-table entry (invalid token for NT):
     "Line N\tError: Invalid token TK_X encountered with value Y stack top ntName"
   Non-nullable NT skipped via FOLLOW:
     "Line N\tError: Invalid token TK_X encountered with value Y stack top ntName"

   Recovery strategy:
   ---------------------------------------------------------------
   Case A – Terminal mismatch (stack top = terminal T, input ≠ T):
     • If input is a sync token or T is TK_SEM → T was omitted.
       Pop T without consuming input (keep lookahead for next rule).
     • Otherwise → T is consumed/skipped, lookahead discarded.

   Case B – No parse-table entry (M[NT][lookahead] = -1):
     • If lookahead ∈ FOLLOW(NT) and NT is non-nullable → report error,
       pop NT (treat as epsilon).
     • If lookahead ∈ FOLLOW(NT) and NT is nullable → pop silently
       (legitimate epsilon — no error).
     • Otherwise → panic: print error, skip tokens until
       FIRST(NT) ∪ FOLLOW(NT) ∪ sync-set is reached. Then either
       re-push NT (if FIRST hit) or abandon it (if FOLLOW/sync hit).
    */

/* Synchronisation tokens: statement-level anchors for panic recovery */
static int isSyncToken(TokenType t) {
    switch(t) {
        case TK_SEM: case TK_END: case TK_ENDWHILE: case TK_ENDIF:
        case TK_ELSE: case TK_RETURN: case TK_EOF:
            return 1;
        default: return 0;
    }
}

ParseTreeNode *parseInputSourceCode(const char *filename, ParseTable *T) {
    FILE *fp = fopen(filename, "r");
    if(!fp) {
        printf("Error: Cannot open source file '%s'\n", filename);
        return NULL;
    }
    initLexer(fp);

    Token lookahead = nextToken();

    ParseTreeNode *root = newNTNode(NT_PROGRAM);

#define STACK_SZ 2048
    typedef struct { int sym; ParseTreeNode *node; } StackEntry;
    StackEntry stk[STACK_SZ];
    int top = 0;

    stk[top].sym = T(TK_EOF); stk[top].node = NULL; top++;
    stk[top].sym = NT_SYM(NT_PROGRAM); stk[top].node = root; top++;

    int parseErrors = 0;

    while(top > 0) {
        StackEntry cur = stk[--top];
        int sym = cur.sym;
        ParseTreeNode *nd = cur.node;

        /* 
           CASE: Terminal on stack
         */
        if(IS_TERM(sym)) {
            if(sym == T(TK_EOF)) {
                if(lookahead.type != TK_EOF) {
                    printf("Line %d\tError: The token %s for lexeme %s  does not match with the expected token TK_EOF\n",
                           lookahead.line_no,
                           tokenToString(lookahead.type),
                           lookahead.lexeme);
                    parseErrors++;
                }
                break;
            }

            if((int)lookahead.type == sym) {
                /* Successful match */
                if(nd) nd->token = lookahead;
                lookahead = nextToken();
            } else {
                if(lookahead.type == TK_EOF) {
                    printf("Line %d\tError: The token TK_EOF for lexeme EOF  does not match with the expected token %s\n",
                           lookahead.line_no,
                           tokenToString((TokenType)sym));
                    parseErrors++;
                    break;
                }
                /* Terminal mismatch.
                   Strategy: ALWAYS treat as "expected terminal was omitted" —
                   report the error and pop the expected terminal WITHOUT
                   consuming the lookahead.  The lookahead then gets a chance
                   to match the next symbol on the stack.  This prevents
                   cascading errors when a single token (e.g. 'list') is
                   missing from a multi-token sequence. */
                printf("Line %d\tError: The token %s for lexeme %s  does not match with the expected token %s\n",
                       lookahead.line_no,
                       tokenToString(lookahead.type),
                       lookahead.lexeme,
                       tokenToString((TokenType)sym));
                parseErrors++;
                /* Leave lookahead unconsumed — it will be matched (or cause
                   another error) against the next symbol on the stack. */
            }
            continue;
        }

        /* 
           CASE: Non-terminal on stack
         */
        int ntIdx = GET_NT_IDX(sym);
        int rIdx  = T->table[ntIdx][(int)lookahead.type];

        if(rIdx == -1) {
            if(lookahead.type == TK_EOF) break;

            /* For NULLABLE non-terminals: silently derive epsilon.
               The lookahead belongs to some outer construct; don't panic. */
            if(g_FF.nullable[ntIdx]) {
                if(nd) {
                    ParseTreeNode *e = newEpsNode();
                    if(nd->numChildren < MAX_CHILDREN)
                        nd->children[nd->numChildren++] = e;
                }
                continue;
            }

            if(g_FF.follow[ntIdx][(int)lookahead.type]) {
                /* Non-nullable NT, lookahead ∈ FOLLOW → required construct
                   is missing. Report one error and pop the NT. */
                printf("Line %d\tError: Invalid token %s encountered with value %s stack top %s\n",
                       lookahead.line_no,
                       tokenToString(lookahead.type),
                       lookahead.lexeme,
                       ntNames[ntIdx]);
                parseErrors++;
                if(nd) {
                    ParseTreeNode *e = newEpsNode();
                    if(nd->numChildren < MAX_CHILDREN)
                        nd->children[nd->numChildren++] = e;
                }
            } else {
                /* Non-nullable NT, lookahead ∉ FIRST ∪ FOLLOW.
                   Panic: report ONE error, skip tokens until we reach
                   FIRST(NT) ∪ FOLLOW(NT) ∪ sync-set. */
                printf("Line %d\tError: Invalid token %s encountered with value %s stack top %s\n",
                       lookahead.line_no,
                       tokenToString(lookahead.type),
                       lookahead.lexeme,
                       ntNames[ntIdx]);
                parseErrors++;

                while(lookahead.type != TK_EOF) {
                    if(isSyncToken(lookahead.type)) {
                        if(lookahead.type == TK_SEM)
                            lookahead = nextToken();
                        break;
                    }
                    if(g_FF.first[ntIdx][(int)lookahead.type]) break;
                    if(g_FF.follow[ntIdx][(int)lookahead.type]) break;
                    lookahead = nextToken();
                }

                /* Re-push NT only if we landed on FIRST(NT) */
                if(lookahead.type != TK_EOF &&
                   T->table[ntIdx][(int)lookahead.type] != -1) {
                    if(top < STACK_SZ) stk[top++] = cur;
                } else if(nd) {
                    ParseTreeNode *e = newEpsNode();
                    if(nd->numChildren < MAX_CHILDREN)
                        nd->children[nd->numChildren++] = e;
                }
            }
            continue;
        }

        /* ---------- Apply rule rIdx ---------- */
        if(nd) nd->ruleIdx = rIdx;
        Rule *rule = &grammar[rIdx];

        if(rule->len == 0) {
            if(nd) {
                ParseTreeNode *e = newEpsNode();
                if(nd->numChildren < MAX_CHILDREN)
                    nd->children[nd->numChildren++] = e;
            }
        } else {
            ParseTreeNode *childs[MAX_RHS];
            for(int i = 0; i < rule->len; i++) {
                int s = rule->rhs[i];
                if(IS_NT_SYM(s))
                    childs[i] = newNTNode((NTIndex)GET_NT_IDX(s));
                else
                    childs[i] = newLeafNode();
                if(nd && nd->numChildren < MAX_CHILDREN)
                    nd->children[nd->numChildren++] = childs[i];
            }
            for(int i = rule->len - 1; i >= 0; i--) {
                if(top < STACK_SZ) {
                    stk[top].sym  = rule->rhs[i];
                    stk[top].node = childs[i];
                    top++;
                }
            }
        }
    }

    fclose(fp);

    if(parseErrors == 0)
        printf("Parsing successful - no syntax errors.\n");
    else
        printf("Parsing completed with %d syntax error(s).\n", parseErrors);

    return root;
}


static void printNodeFlat(ParseTreeNode *node, const char *parentSymbol, FILE *out) {
    if(!node) return;

    char col1[32], col2[16], col3[32], col4[32], col5[64], col6[8], col7[64];

    /* Prepare the data for the current node */
    strncpy(col5, parentSymbol, sizeof(col5)-1); 
    col5[sizeof(col5)-1] = '\0';

    if(node->isLeaf) {
        if(node->isEps) {
            strncpy(col1, "----", 31);
            strncpy(col2, "----", 15);
            strncpy(col3, "eps", 31);
            strncpy(col4, "----", 31);
            strncpy(col6, "yes", 7);
            strncpy(col7, "----", 63);
        } else {
            strncpy(col1, node->token.lexeme, 31);
            snprintf(col2, sizeof(col2), "%d", node->token.line_no);
            strncpy(col3, tokenToString(node->token.type), 31);
            if(node->token.type == TK_NUM)
                snprintf(col4, sizeof(col4), "%d", atoi(node->token.lexeme));
            else if(node->token.type == TK_RNUM)
                snprintf(col4, sizeof(col4), "%g", atof(node->token.lexeme));
            else
                strncpy(col4, "----", 31);
            strncpy(col6, "yes", 7);
            strncpy(col7, "----", 63);
        }
    } else {
        strncpy(col1, "----", 31);
        strncpy(col2, "----", 15);
        strncpy(col3, "----", 31);
        strncpy(col4, "----", 31);
        strncpy(col6, "no", 7);
        strncpy(col7, node->ntName, 63);
    }

    /* --- INORDER TRAVERSAL LOGIC FOR N-ARY TREE --- */
    
    if (node->isLeaf) {
        /* Leaf nodes (terminals/eps) are printed directly */
        fprintf(out, "%-20s  %-6s  %-22s  %-12s  %-30s  %-6s  %s\n",
                col1, col2, col3, col4, col5, col6, col7);
    } else {
        /* 1. Visit the leftmost child (index 0) if it exists */
        if (node->numChildren > 0) {
            printNodeFlat(node->children[0], node->ntName, out);
        }

        /* 2. Visit the parent node (Current Node) */
        fprintf(out, "%-20s  %-6s  %-22s  %-12s  %-30s  %-6s  %s\n",
                col1, col2, col3, col4, col5, col6, col7);

        /* 3. Visit the remaining siblings (index 1 to n-1) */
        for (int i = 1; i < node->numChildren; i++) {
            printNodeFlat(node->children[i], node->ntName, out);
        }
    }
}

void printParseTree(ParseTreeNode *root, FILE *out) {
    if(!root) { fprintf(out, "(empty parse tree)\n"); return; }

    /* Header */
    fprintf(out, "%-20s  %-6s  %-22s  %-12s  %-30s  %-6s  %s\n",
            "lexeme", "lineno", "tokenName",
            "valueIfNum", "parentSymbol", "isLeaf", "nodeSymbol");
    fprintf(out, "%-20s  %-6s  %-22s  %-12s  %-30s  %-6s  %s\n",
            "--------------------", "------", "----------------------",
            "------------", "------------------------------", "------", "----------");

    printNodeFlat(root, "ROOT", out);
}


void freeParseTree(ParseTreeNode *root) {
    if(!root) return;
    for(int i = 0; i < root->numChildren; i++)
        freeParseTree(root->children[i]);
    free(root);
}