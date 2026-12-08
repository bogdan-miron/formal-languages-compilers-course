#ifndef PARSE_H
#define PARSE_H

#include <stdio.h>
#include "grammar.h"

// the program to parse: a list of terminals. symbol is -1 if the token is not a terminal of the grammar
typedef struct {
    int count;
    int *symbol;
    char **text;      // what the token looked like in the input
} Input;

// the result of a parse: the productions used and the parse tree.
// the tree is a table, nodes are numbered from 1 in the order they are made.
// symbol -1 is epsilon, token is the place of a terminal in the input (-1 for the others)
typedef struct {
    int nnodes;
    int *symbol, *father, *sibling, *token;
    int nused;
    int *used;
    int capacity_nodes, capacity_used;
    char error[600];
} Parse;

// 1 if the input is a correct program, 0 if not (the message is in p->error)
int parse_run(const Grammar *g, const Input *in, Parse *p);
void parse_free(Parse *p);

// the three ways to show the result of lab 7
void write_productions(const Grammar *g, const Parse *p, FILE *out);   // 2.a
void write_derivation(const Grammar *g, const Parse *p, FILE *out);    // 2.b
void write_tree(const Grammar *g, const Input *in, const Parse *p, FILE *out);   // 2.c

#endif
