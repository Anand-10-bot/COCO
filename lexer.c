/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#include "lexerDef.h"
#include <string.h>
#include <ctype.h>

FILE *fp;
int line_no = 1;

/* KEYWORD TABLE  */

typedef struct {
    char *str;
    TokenType type;
} Keyword;

Keyword keywords[] = {
    {"with", TK_WITH}, {"parameters", TK_PARAMETERS},
    {"end", TK_END}, {"while", TK_WHILE},
    {"union", TK_UNION}, {"endunion", TK_ENDUNION},
    {"definetype", TK_DEFINETYPE}, {"as", TK_AS},
    {"type", TK_TYPE}, {"_main", TK_MAIN},
    {"global", TK_GLOBAL}, {"parameter", TK_PARAMETER},
    {"list", TK_LIST}, {"input", TK_INPUT},
    {"output", TK_OUTPUT}, {"int", TK_INT},
    {"real", TK_REAL}, {"endwhile", TK_ENDWHILE},
    {"if", TK_IF}, {"then", TK_THEN},
    {"endif", TK_ENDIF}, {"read", TK_READ},
    {"write", TK_WRITE}, {"return", TK_RETURN},
    {"call", TK_CALL}, {"record", TK_RECORD},
    {"endrecord", TK_ENDRECORD}, {"else", TK_ELSE}
};

int keywordCount = sizeof(keywords)/sizeof(Keyword);

/* UTILITY  */

void initLexer(FILE *file) {
    fp = file;
    line_no = 1;
}

Token makeToken(TokenType t, char *lex) {
    Token tk;
    tk.type = t;
    strcpy(tk.lexeme, lex);
    tk.line_no = line_no;
    return tk;
}

int checkKeyword(char *lex) {
    for(int i=0;i<keywordCount;i++)
        if(strcmp(lex, keywords[i].str)==0)
            return keywords[i].type;
    return -1;
}

void errorPrint(char *msg, char *lex) {
    printf("Line %d\tError: %s <%s>\n", line_no, msg, lex);
}

/*CORE LEXER*/

Token getNextToken() {

    char lexeme[LEXEME_MAX];
    int len = 0;

    char c = fgetc(fp);

    while(isspace(c)) {
        if(c=='\n') line_no++;
        c = fgetc(fp);
    }

    if(c == EOF)
        return makeToken(TK_EOF, "EOF");

    /* COMMENT */
    if(c=='%') {
        while(c!='\n' && c!=EOF)
            c=fgetc(fp);
        Token tok = makeToken(TK_COMMENT, "%");  
        if(c=='\n') line_no++;                   
        return tok;
    }

    /* FUNID */
    if(c=='_') {
        lexeme[len++] = c;
        c=fgetc(fp);

        while(isalpha(c) || isdigit(c)) {
            lexeme[len++] = c;
            c=fgetc(fp);
        }

        lexeme[len]='\0';
        ungetc(c,fp);

        int kw = checkKeyword(lexeme);
        if(kw!=-1)
            return makeToken(kw,lexeme);

        return makeToken(TK_FUNID,lexeme);
    }

    /* RUID */
    if(c=='#') {
        lexeme[len++] = c;
        c=fgetc(fp);

        while(islower(c)) {
            lexeme[len++] = c;
            c=fgetc(fp);
        }

        lexeme[len]='\0';
        ungetc(c,fp);
        return makeToken(TK_RUID,lexeme);
    }

    /* IDENTIFIERS */
    if(islower(c)) {

        char next = fgetc(fp);

        if(c>='b' && c<='d' && next>='2' && next<='7') {

            lexeme[len++] = c;
            lexeme[len++] = next;

            char temp = fgetc(fp);

            while((temp>='b' && temp<='d') || (temp>='2' && temp<='7')) {
                lexeme[len++] = temp;
                temp=fgetc(fp);
            }

            lexeme[len]='\0';
            ungetc(temp,fp);

            if(len>20) {
                printf("Line %d\tError: Variable Identifier is longer than the prescribed length of 20 characters.\n", line_no);
                return makeToken(TK_ERROR,lexeme);
            }

            return makeToken(TK_ID,lexeme);
        }

        ungetc(next,fp);

        lexeme[len++] = c;
        char temp=fgetc(fp);

        while(islower(temp)) {
            lexeme[len++] = temp;
            temp=fgetc(fp);
        }

        lexeme[len]='\0';
        ungetc(temp,fp);

        int kw=checkKeyword(lexeme);
        if(kw!=-1)
            return makeToken(kw,lexeme);

        return makeToken(TK_FIELDID,lexeme);
    }

    /* NUMBERS */
    if(isdigit(c)) {

        lexeme[len++] = c;
        char temp=fgetc(fp);

        while(isdigit(temp)) {
            lexeme[len++] = temp;
            temp=fgetc(fp);
        }

        if(temp=='.') {

    lexeme[len++]='.';
    
    char d1 = fgetc(fp);
    char d2 = fgetc(fp);

    if(isdigit(d1) && isdigit(d2)) {

        lexeme[len++] = d1;
        lexeme[len++] = d2;

        char e = fgetc(fp);

        /* EXPONENT  */
        if(e=='E') {

            lexeme[len++]='E';

            char sign = fgetc(fp);
            if(sign=='+' || sign=='-') {
                lexeme[len++] = sign;
            }
            else {
                ungetc(sign,fp);
            }

            char d = fgetc(fp);

            if(!isdigit(d)) {
                errorPrint("Unknown pattern",lexeme);
                return makeToken(TK_ERROR,lexeme);
            }
            lexeme[len++] = d;   /* first exponent digit */

            char d2e = fgetc(fp);
            if(isdigit(d2e)) {
                lexeme[len++] = d2e;  /* second exponent digit */
            } else {
                ungetc(d2e, fp);      /* only one digit — put it back */
            }

            lexeme[len]='\0';
            return makeToken(TK_RNUM,lexeme);
        }

        ungetc(e,fp);
        lexeme[len]='\0';
        return makeToken(TK_RNUM,lexeme);
    }

    /* ===== INVALID REAL (less than 2 digits after .) ===== */

    if(isdigit(d1)) {
        lexeme[len++] = d1;
        lexeme[len] = '\0';
        ungetc(d2,fp);
    }
    else {
        ungetc(d2,fp);
        ungetc(d1,fp);
        lexeme[len]='\0';
    }

    errorPrint("Unknown pattern",lexeme);
    return makeToken(TK_ERROR,lexeme);
}

        ungetc(temp,fp);
        lexeme[len]='\0';
        return makeToken(TK_NUM,lexeme);
    }

    /* RELATIONAL + ASSIGN */
    /* RELATIONAL + ASSIGN */
if(c=='<') {

    char c1 = fgetc(fp);

    /* <--- */
    if(c1=='-') {
        char c2 = fgetc(fp);
        char c3 = fgetc(fp);

        if(c2=='-' && c3=='-')
            return makeToken(TK_ASSIGNOP,"<---");

        /* <-- or <- is error; distinguish them for accurate error message */
        if(c2=='-') {
            /* consumed <-- , put back the char after */
            ungetc(c3,fp);
            errorPrint("Unknown pattern","<--");
            return makeToken(TK_ERROR,"<--");
        } else {
            /* consumed <-  , put back both following chars */
            ungetc(c3,fp);
            ungetc(c2,fp);
            errorPrint("Unknown pattern","<-");
            return makeToken(TK_ERROR,"<-");
        }
    }

    /* <= */
    if(c1=='=') {
        char c2 = fgetc(fp);

        /* if next is '>' then it's <=> → error */
        if(c2=='>') {
            errorPrint("Unknown Symbol","<=>");
            return makeToken(TK_ERROR,"<=>");
        }

        ungetc(c2,fp);
        return makeToken(TK_LE,"<=");
    }

    /* just < */
    ungetc(c1,fp);
    return makeToken(TK_LT,"<");
}
    if(c=='>') {
        char c1=fgetc(fp);
        if(c1=='=')
            return makeToken(TK_GE,">=");
        ungetc(c1,fp);
        return makeToken(TK_GT,">");
    }

    if(c=='=') {
        char c1=fgetc(fp);
        if(c1=='=')
            return makeToken(TK_EQ,"==");
        ungetc(c1,fp);
    }

    if(c=='!') {
        char c1=fgetc(fp);
        if(c1=='=')
            return makeToken(TK_NE,"!=");
        errorPrint("Unknown Symbol","!");
        return makeToken(TK_ERROR,"!");
    }

    if(c=='&') {
        char c1=fgetc(fp);
        char c2=fgetc(fp);
        if(c1=='&'&&c2=='&')
            return makeToken(TK_AND,"&&&");
        errorPrint("Unknown pattern","&&");
        return makeToken(TK_ERROR,"&&");
    }

    if(c=='@') {
        char c1=fgetc(fp);
        char c2=fgetc(fp);
        if(c1=='@'&&c2=='@')
            return makeToken(TK_OR,"@@@");
        errorPrint("Unknown pattern","@@");
        return makeToken(TK_ERROR,"@@");
    }

    /* SINGLE */
    switch(c) {
        case '+': return makeToken(TK_PLUS,"+");
        case '-': return makeToken(TK_MINUS,"-");
        case '*': return makeToken(TK_MUL,"*");
        case '/': return makeToken(TK_DIV,"/");
        case '[': return makeToken(TK_SQL,"[");
        case ']': return makeToken(TK_SQR,"]");
        case '(': return makeToken(TK_OP,"(");
        case ')': return makeToken(TK_CL,")");
        case ',': return makeToken(TK_COMMA,",");
        case ';': return makeToken(TK_SEM,";");
        case ':': return makeToken(TK_COLON,":");
        case '.': return makeToken(TK_DOT,".");
        case '~': return makeToken(TK_NOT,"~");
    }

    lexeme[0]=c;
    lexeme[1]='\0';
    errorPrint("Unknown Symbol",lexeme);
    return makeToken(TK_ERROR,lexeme);
}
char* tokenToString(TokenType t) {

    switch(t) {

        case TK_ID: return "TK_ID";
        case TK_FIELDID: return "TK_FIELDID";
        case TK_FUNID: return "TK_FUNID";
        case TK_RUID: return "TK_RUID";

        case TK_NUM: return "TK_NUM";
        case TK_RNUM: return "TK_RNUM";
        case TK_COMMENT: return "TK_COMMENT";

        case TK_ASSIGNOP: return "TK_ASSIGNOP";
        case TK_LT: return "TK_LT";
        case TK_LE: return "TK_LE";
        case TK_GT: return "TK_GT";
        case TK_GE: return "TK_GE";
        case TK_EQ: return "TK_EQ";
        case TK_NE: return "TK_NE";

        case TK_PLUS: return "TK_PLUS";
        case TK_MINUS: return "TK_MINUS";
        case TK_MUL: return "TK_MUL";
        case TK_DIV: return "TK_DIV";

        case TK_AND: return "TK_AND";
        case TK_OR: return "TK_OR";
        case TK_NOT: return "TK_NOT";

        case TK_SQL: return "TK_SQL";
        case TK_SQR: return "TK_SQR";
        case TK_OP: return "TK_OP";
        case TK_CL: return "TK_CL";
        case TK_COMMA: return "TK_COMMA";
        case TK_SEM: return "TK_SEM";
        case TK_COLON: return "TK_COLON";
        case TK_DOT: return "TK_DOT";

        case TK_WITH: return "TK_WITH";
        case TK_PARAMETERS: return "TK_PARAMETERS";
        case TK_END: return "TK_END";
        case TK_WHILE: return "TK_WHILE";
        case TK_UNION: return "TK_UNION";
        case TK_ENDUNION: return "TK_ENDUNION";
        case TK_DEFINETYPE: return "TK_DEFINETYPE";
        case TK_AS: return "TK_AS";
        case TK_TYPE: return "TK_TYPE";
        case TK_MAIN: return "TK_MAIN";
        case TK_GLOBAL: return "TK_GLOBAL";
        case TK_PARAMETER: return "TK_PARAMETER";
        case TK_LIST: return "TK_LIST";
        case TK_INPUT: return "TK_INPUT";
        case TK_OUTPUT: return "TK_OUTPUT";
        case TK_INT: return "TK_INT";
        case TK_REAL: return "TK_REAL";
        case TK_ENDWHILE: return "TK_ENDWHILE";
        case TK_IF: return "TK_IF";
        case TK_THEN: return "TK_THEN";
        case TK_ENDIF: return "TK_ENDIF";
        case TK_READ: return "TK_READ";
        case TK_WRITE: return "TK_WRITE";
        case TK_RETURN: return "TK_RETURN";
        case TK_CALL: return "TK_CALL";
        case TK_RECORD: return "TK_RECORD";
        case TK_ENDRECORD: return "TK_ENDRECORD";
        case TK_ELSE: return "TK_ELSE";

        case TK_ERROR: return "TK_ERROR";
        case TK_EOF: return "TK_EOF";

        default: return "UNKNOWN";
    }
}