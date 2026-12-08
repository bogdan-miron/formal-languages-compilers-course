#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stdio.h>

#define MAX_SYMBOLS 256
#define MAX_PRODUCTIONS 300
#define MAX_RIGHT 24
#define NAME_LEN 48

// one production: lhs -> rhs[0] rhs[1] ... , symbols are numbers
typedef struct {
    int lhs;
    int rhs[MAX_RIGHT];
    int length;               // 0 means epsilon
} Production;

typedef struct {
    int a, b;                 // the two productions
    int nonterminal, terminal;
} Conflict;

typedef struct {
    char name[MAX_SYMBOLS][NAME_LEN];
    char is_nonterminal[MAX_SYMBOLS];
    int nsymbols;
    int start;
    int end_marker;           // the symbol $, it is a terminal

    Production prods[MAX_PRODUCTIONS + 1];   // numbered from 1, like in the file
    int nprods;

    char nullable[MAX_SYMBOLS];
    char first[MAX_SYMBOLS][MAX_SYMBOLS];    // first[A][t] is 1 if t is in FIRST(A)
    char follow[MAX_SYMBOLS][MAX_SYMBOLS];   // follow[A][t] is 1 if t is in FOLLOW(A)
    int table[MAX_SYMBOLS][MAX_SYMBOLS];     // table[A][t] is the production to use, 0 if none

    Conflict conflicts[MAX_PRODUCTIONS];
    int nconflicts;
} Grammar;

// reads the grammar file, exits with code 2 if it has a problem
void grammar_load(Grammar *g, const char *path);

// computes FIRST, FOLLOW and the table, fills the conflicts if it is not LL(1)
void grammar_build(Grammar *g);

// the symbol with this name, or -1
int grammar_find(const Grammar *g, const char *name);

// prints the productions with their numbers, then FIRST, FOLLOW and the production chosen for each terminal
void grammar_print(const Grammar *g, FILE *out);

void production_text(const Grammar *g, int n, char *buf, size_t size);

#endif
