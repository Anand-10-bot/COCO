/*
Group 31
1. Anand Bajaj Gupta 2023A7PS0485P
2. Devam Shah 2023A7PS0595P
3. Vaibhav Garg 2023A7PS0579P
4. Rudra Tiwari 2023A7PS0558P
5. Harshit Bhardwaj 2023A7PS0616P
6. Raghav Sharma 2023A7PS0539P
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lexer.h"
#include "parser.h"

/* ================================================================
   FUNCTION PROTOTYPES
   ================================================================ */
void removeComments(char *filename);
void printTokens(char *filename);
void runLexerAndParser(char *filename);
void parseSourceWithArgs(char *testcase, char *outfile);

/* ================================================================
   MAIN DRIVER
   ================================================================ */
int main(int argc, char *argv[]) {
    // Check for exactly 3 arguments: ./stage1exe, input, output
    if(argc != 3) {
        printf("Usage: ./stage1exe <testcase.txt> <parsetree.txt>\n");
        return 0;
    }

    char *inputFile = argv[1];
    char *outputFile = argv[2]; 
    int opt;
    
    clock_t start_time, end_time;
    double total_CPU_time, total_CPU_time_in_seconds;

    while(1) {
        printf("\n0 Exit\n");
        printf("1 Remove Comments (Print to console)\n");
        printf("2 Print Tokens (Print to console)\n");
        printf("3 Parse and Print Parse Tree (Inorder)\n");
        printf("4 Total time taken by Lexer and Parser\n");

        printf("\nEnter your option: ");
        if (scanf("%d", &opt) != 1) break;

        if(opt == 0) break;

        switch(opt) {
            case 1:
                removeComments(inputFile);
                break;
            case 2:
                printTokens(inputFile);
                break;
            case 3:
                parseSourceWithArgs(inputFile, outputFile); 
                break;
            case 4:
                start_time = clock();
                runLexerAndParser(inputFile);
                end_time = clock();

                total_CPU_time = (double)(end_time - start_time);
                total_CPU_time_in_seconds = total_CPU_time / CLOCKS_PER_SEC;

                printf("\nTotal CPU time: %f\n", total_CPU_time);
                printf("Total CPU time in seconds: %f\n", total_CPU_time_in_seconds);
                break;
            default:
                printf("Invalid option.\n");
                break;
        }
    }
    return 0;
}

/* ================================================================
   FUNCTION DEFINITIONS
   ================================================================ */

void removeComments(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Cannot open file %s\n", filename);
        return;
    }
    char c = fgetc(f);
    while(c != EOF) {
        if(c == '%') {
            while(c != '\n' && c != EOF)
                c = fgetc(f);
        }
        if(c != EOF) putchar(c);
        c = fgetc(f);
    }
    fclose(f);
}

void printTokens(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Cannot open file %s\n", filename);
        return;
    }
    initLexer(f);
    Token t = getNextToken();
    while(t.type != TK_EOF) {
        if(t.type != TK_ERROR) {
            printf("Line no. %-4d\t Lexeme %-20s\tToken %s\n",
                   t.line_no, t.lexeme, tokenToString(t.type));
        }
        t = getNextToken();
    }
    fclose(f);
}

void runLexerAndParser(char *filename) {
    FirstAndFollow F;
    ParseTable T;
    initializeGrammar();
    initializeFirstAndFollow(&F);
    createParseTable(&F, &T);

    ParseTreeNode *root = parseInputSourceCode(filename, &T);
    if(root != NULL) {
        // Just report success for Option 4 without writing to file
        printf("\nInput source code is syntactically correct...........\n");
        freeParseTree(root);
    }
}

void parseSourceWithArgs(char *testcase, char *outfile) {
    FirstAndFollow F;
    ParseTable T;
    initializeGrammar();
    initializeFirstAndFollow(&F);
    createParseTable(&F, &T);

    ParseTreeNode *root = parseInputSourceCode(testcase, &T);

    if(root != NULL) {
        FILE *out = fopen(outfile, "w");
        if(!out) {
            printf("Error: Could not open %s for writing\n", outfile);
            return;
        }
        printParseTree(root, out);
        fclose(out);
        printf("\nInput source code is syntactically correct...........\n");
        printf("Parse tree written to %s\n", outfile);
        freeParseTree(root);
    }
}