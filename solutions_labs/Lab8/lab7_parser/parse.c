#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parse.h"

// an item of the stack: a symbol that still has to be matched or expanded, and its node in the tree
typedef struct {
    int symbol, node;
} Item;

static void *grow(void *array, int *capacity, size_t item_size) {
    *capacity = *capacity ? *capacity * 2 : 256;
    array = realloc(array, (size_t)*capacity * item_size);
    if (!array) {
        fprintf(stderr, "out of memory\n");
        exit(2);
    }
    return array;
}

static int new_node(Parse *p, int symbol, int father) {
    if (p->nnodes + 1 >= p->capacity_nodes) {
        p->symbol = grow(p->symbol, &p->capacity_nodes, sizeof(int));
        int cap = p->capacity_nodes;      // the other arrays get the same size
        p->father = realloc(p->father, (size_t)cap * sizeof(int));
        p->sibling = realloc(p->sibling, (size_t)cap * sizeof(int));
        p->token = realloc(p->token, (size_t)cap * sizeof(int));
        if (!p->father || !p->sibling || !p->token) {
            fprintf(stderr, "out of memory\n");
            exit(2);
        }
    }
    int n = ++p->nnodes;
    p->symbol[n] = symbol;
    p->father[n] = father;
    p->sibling[n] = 0;
    p->token[n] = -1;
    return n;
}

static void use_production(Parse *p, int n) {
    if (p->nused == p->capacity_used) p->used = grow(p->used, &p->capacity_used, sizeof(int));
    p->used[p->nused++] = n;
}

static const char *symbol_name(const Grammar *g, int s) {
    return s < 0 ? "epsilon" : g->name[s];
}

static void describe_token(const Input *in, int pos, char *buf, size_t size) {
    if (pos < in->count) snprintf(buf, size, "token %d ('%s')", pos + 1, in->text[pos]);
    else snprintf(buf, size, "the end of the input");
}

// the LL(1) algorithm: a stack with the start symbol. a terminal on top has to be the next token,
// a nonterminal on top is replaced by the right side of the production the table gives for the next token
int parse_run(const Grammar *g, const Input *in, Parse *p) {
    memset(p, 0, sizeof *p);
    Item *stack = NULL;
    int sp = 0, capacity = 0, pos = 0;

    if (capacity == 0) stack = grow(stack, &capacity, sizeof(Item));
    stack[sp].symbol = g->start;
    stack[sp++].node = new_node(p, g->start, 0);

    while (sp > 0) {
        Item top = stack[--sp];
        int look = pos < in->count ? in->symbol[pos] : g->end_marker;
        char where[400];

        if (look < 0) {
            describe_token(in, pos, where, sizeof where);
            snprintf(p->error, sizeof p->error, "Syntax error at %s: it is not a terminal of the grammar", where);
            free(stack);
            return 0;
        }

        if (!g->is_nonterminal[top.symbol]) {
            if (top.symbol != look) {
                describe_token(in, pos, where, sizeof where);
                snprintf(p->error, sizeof p->error, "Syntax error at %s: expected '%s'", where, g->name[top.symbol]);
                free(stack);
                return 0;
            }
            p->token[top.node] = pos;
            pos++;
            continue;
        }

        int number = g->table[top.symbol][look];
        if (number == 0) {
            describe_token(in, pos, where, sizeof where);
            int len = snprintf(p->error, sizeof p->error, "Syntax error at %s: expected one of:", where);
            for (int t = 0; t < g->nsymbols && len < (int)sizeof p->error - 60; t++)
                if (g->table[top.symbol][t])
                    len += snprintf(p->error + len, sizeof p->error - (size_t)len, " %s",
                                    t == g->end_marker ? "(end of input)" : g->name[t]);
            free(stack);
            return 0;
        }

        use_production(p, number);
        const Production *pr = &g->prods[number];
        int first_child = p->nnodes + 1;
        if (pr->length == 0) new_node(p, -1, top.node);
        for (int i = 0; i < pr->length; i++) new_node(p, pr->rhs[i], top.node);
        for (int i = 0; i + 1 < pr->length; i++) p->sibling[first_child + i] = first_child + i + 1;

        // the first symbol of the right side must be on top, so they go on the stack backwards
        for (int i = pr->length - 1; i >= 0; i--) {
            if (sp == capacity) stack = grow(stack, &capacity, sizeof(Item));
            stack[sp].symbol = pr->rhs[i];
            stack[sp++].node = first_child + i;
        }
    }
    free(stack);

    if (pos < in->count) {
        char where[400];
        describe_token(in, pos, where, sizeof where);
        snprintf(p->error, sizeof p->error, "Syntax error at %s: the program is complete before it", where);
        return 0;
    }
    return 1;
}

void parse_free(Parse *p) {
    free(p->symbol);
    free(p->father);
    free(p->sibling);
    free(p->token);
    free(p->used);
    memset(p, 0, sizeof *p);
}

// 2.a: the numbers of the productions in the order they were used (a leftmost derivation), then the same as text
void write_productions(const Grammar *g, const Parse *p, FILE *out) {
    fprintf(out, "string of productions, in the order they were used (it is a leftmost derivation):\n\n");
    int column = 0;
    for (int i = 0; i < p->nused; i++) {
        column += fprintf(out, "%d ", p->used[i]);
        if (column > 90) {
            fprintf(out, "\n");
            column = 0;
        }
    }
    fprintf(out, "\n\n%d productions:\n", p->nused);
    char text[1024];
    for (int i = 0; i < p->nused; i++) {
        production_text(g, p->used[i], text, sizeof text);
        fprintf(out, "%4d  %s\n", p->used[i], text);
    }
}

// 2.b: the derivation: start with the start symbol, and each step replaces the leftmost nonterminal.
// each line is the whole sentential form, so the file grows with the square of the program.
// above DERIVATION_LIMIT steps only a note is written
#define DERIVATION_LIMIT 5000
#define INDENTED_TREE_LIMIT 5000
void write_derivation(const Grammar *g, const Parse *p, FILE *out) {
    if (p->nused > DERIVATION_LIMIT) {
        fprintf(out, "derivation not written: it has %d steps and the limit is %d (the file would be too big)\n",
                p->nused, DERIVATION_LIMIT);
        return;
    }
    int *form = malloc(sizeof(int) * (size_t)(p->nnodes + 2));
    if (!form) exit(2);
    int length = 1;
    form[0] = g->start;

    fprintf(out, "derivation: the number is the production used in that step\n\n");
    fprintf(out, "      %s\n", g->name[g->start]);
    for (int step = 0; step < p->nused; step++) {
        const Production *pr = &g->prods[p->used[step]];
        int at = 0;
        while (!g->is_nonterminal[form[at]]) at++;     // the leftmost nonterminal
        memmove(form + at + pr->length, form + at + 1, sizeof(int) * (size_t)(length - at - 1));
        for (int i = 0; i < pr->length; i++) form[at + i] = pr->rhs[i];
        length += pr->length - 1;

        fprintf(out, "%4d =>", p->used[step]);
        for (int i = 0; i < length; i++) fprintf(out, " %s", g->name[form[i]]);
        fprintf(out, "\n");
    }
    free(form);
}

// 2.c: the tree as a table with the father and the right sibling of each node (0 means none),
// then the same tree written with indentation, made only from the father and sibling columns
void write_tree(const Grammar *g, const Input *in, const Parse *p, FILE *out) {
    fprintf(out, "parse tree as a table. sibling is the next node with the same father, 0 if there is none\n\n");
    fprintf(out, "%6s  %-26s %7s %8s  %s\n", "index", "symbol", "father", "sibling", "lexeme");
    for (int n = 1; n <= p->nnodes; n++) {
        const char *name = symbol_name(g, p->symbol[n]);
        const char *lexeme = "";
        if (p->token[n] >= 0 && strcmp(in->text[p->token[n]], name) != 0) lexeme = in->text[p->token[n]];
        fprintf(out, "%6d  %-26s %7d %8d", n, name, p->father[n], p->sibling[n]);
        if (lexeme[0]) fprintf(out, "  %s", lexeme);
        fprintf(out, "\n");
    }

    // the indented tree has a line for each node and the indentation is the depth, so it also grows with the square
    if (p->nnodes > INDENTED_TREE_LIMIT) {
        fprintf(out, "\nthe tree with indentation is not written: %d nodes, the limit is %d (the table above is the whole tree)\n",
                p->nnodes, INDENTED_TREE_LIMIT);
        return;
    }
    int *first_child = calloc((size_t)p->nnodes + 1, sizeof(int));
    if (!first_child) exit(2);
    for (int n = 1; n <= p->nnodes; n++)
        if (p->father[n] && !first_child[p->father[n]]) first_child[p->father[n]] = n;

    fprintf(out, "\nthe same tree, one node on each line:\n\n");
    int n = 1, depth = 0;
    while (n) {
        const char *name = symbol_name(g, p->symbol[n]);
        fprintf(out, "%*s%s", depth * 2, "", name);
        if (p->token[n] >= 0 && strcmp(in->text[p->token[n]], name) != 0) fprintf(out, "  %s", in->text[p->token[n]]);
        fprintf(out, "\n");

        if (first_child[n]) {
            n = first_child[n];
            depth++;
        } else {
            while (n && !p->sibling[n]) {
                n = p->father[n];
                depth--;
            }
            if (n) n = p->sibling[n];
        }
    }
    free(first_child);
}
