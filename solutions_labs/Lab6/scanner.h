#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include "symtab.h"
#include "pif.h"

// things shared between main.c and the scanner (miniwall.l)

extern SymTable *symbols;   // identifiers and constants
extern SymTable *tokens;    // the token list from tokens.txt
extern Pif pif;             // program internal form
extern FILE *errors_out;    // errors are also written here
extern int error_count;

// codes of the 4 classes, read from tokens.txt
extern int code_identifier, code_number, code_string, code_address;

// the number of a token for the parser is its code in tokens.txt plus this.
// the same numbers are in the %token lines of miniwall.y
#define TOKEN_BASE 300

// loads the automata of lab 4 from the folder automata/
void load_automata(void);

// the scanner: gives the next token to the parser, 0 at the end of the program
int scan_token(void);

extern char *yytext;
extern int yylineno;
extern FILE *yyin;

#endif
