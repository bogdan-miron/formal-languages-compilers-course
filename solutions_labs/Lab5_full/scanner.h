#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include "symtab.h"
#include "pif.h"

// things shared between main.c, match.c and the scanner (miniwall.l)

extern SymTable *symbols;   // identifiers and constants
extern SymTable *tokens;    // the token list from tokens.txt
extern Pif pif;             // program internal form
extern FILE *errors_out;    // errors are also written here
extern int error_count;

// codes of the 4 classes, read from tokens.txt
extern int code_identifier, code_number, code_string, code_address;

// from miniwall.l, used by match.c
void emit_token(const char *text);
void emit_symbol(int code, const char *text);
void lex_error(const char *fmt, ...);
const char *show(unsigned char c);

// from match.c, the automata that find identifiers and constants
void rules_load(const char *path);
int match_start(const char *text, int len);
int match_open(void);
void match_use(const char *lexeme);

int yylex(void);
extern FILE *yyin;

#endif
