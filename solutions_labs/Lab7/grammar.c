#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grammar.h"

static void fail(const char *path, int line, const char *message) {
    fprintf(stderr, "%s, line %d: %s\n", path, line, message);
    exit(2);
}

int grammar_find(const Grammar *g, const char *name) {
    for (int i = 0; i < g->nsymbols; i++)
        if (strcmp(g->name[i], name) == 0) return i;
    return -1;
}

static int add_symbol(Grammar *g, const char *name, const char *path, int line) {
    int s = grammar_find(g, name);
    if (s >= 0) return s;
    if (g->nsymbols == MAX_SYMBOLS) fail(path, line, "too many symbols");
    if (strlen(name) >= NAME_LEN) fail(path, line, "symbol name too long");
    strcpy(g->name[g->nsymbols], name);
    return g->nsymbols++;
}

// splits a line into words, returns how many
static int split(char *line, char *words[], int max) {
    int n = 0;
    for (char *p = strtok(line, " \t\r\n"); p; p = strtok(NULL, " \t\r\n")) {
        if (n == max) return -1;
        words[n++] = p;
    }
    return n;
}

// a line is "A -> x y | z" and a line that starts with | goes on with the rules of the line before.
// epsilon (alone) is the empty right side. the first left side is the start symbol.
// a symbol is a nonterminal if it is on a left side somewhere, otherwise it is a terminal
void grammar_load(Grammar *g, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open grammar '%s'\n", path);
        exit(2);
    }
    memset(g, 0, sizeof *g);
    g->start = -1;

    char line[2048];
    int line_no = 0, lhs = -1;
    while (fgets(line, sizeof line, f)) {
        line_no++;
        char *words[256];
        int n = split(line, words, 256);
        if (n < 0) fail(path, line_no, "line too long");
        if (n == 0 || words[0][0] == '#') continue;

        int i = 0;
        if (strcmp(words[0], "|") == 0) {
            if (lhs < 0) fail(path, line_no, "a line cannot start with | here");
            i = 1;
        } else {
            if (n < 3 || strcmp(words[1], "->") != 0) fail(path, line_no, "expected: A -> symbols");
            if (strcmp(words[0], "epsilon") == 0 || strcmp(words[0], "$") == 0 || strcmp(words[0], "|") == 0)
                fail(path, line_no, "this name cannot be a left side");
            lhs = add_symbol(g, words[0], path, line_no);
            g->is_nonterminal[lhs] = 1;
            if (g->start < 0) g->start = lhs;
            i = 2;
        }

        // the alternatives of this line
        while (i <= n) {
            if (g->nprods == MAX_PRODUCTIONS) fail(path, line_no, "too many productions");
            Production *p = &g->prods[++g->nprods];
            p->lhs = lhs;
            int epsilon = 0;
            for (; i < n && strcmp(words[i], "|") != 0; i++) {
                if (strcmp(words[i], "epsilon") == 0) {
                    epsilon = 1;
                    continue;
                }
                if (p->length == MAX_RIGHT) fail(path, line_no, "right side too long");
                p->rhs[p->length++] = add_symbol(g, words[i], path, line_no);
            }
            if (p->length == 0 && !epsilon) fail(path, line_no, "empty alternative, write epsilon");
            if (p->length > 0 && epsilon) fail(path, line_no, "epsilon must be alone");
            i++;    // skip the |
        }
    }
    fclose(f);

    if (g->nprods == 0) {
        fprintf(stderr, "%s: no productions\n", path);
        exit(2);
    }
    g->end_marker = add_symbol(g, "$", path, line_no);
}

// FIRST of a list of symbols, put in out. returns 1 if all of them can be empty
static int first_of(const Grammar *g, const int *symbols, int length, char *out) {
    for (int i = 0; i < length; i++) {
        int s = symbols[i];
        if (!g->is_nonterminal[s]) {
            out[s] = 1;
            return 0;
        }
        for (int t = 0; t < g->nsymbols; t++)
            if (g->first[s][t]) out[t] = 1;
        if (!g->nullable[s]) return 0;
    }
    return 1;
}

static void add_conflict(Grammar *g, int a, int b, int nonterminal, int terminal) {
    if (g->nconflicts < MAX_PRODUCTIONS) {
        Conflict *c = &g->conflicts[g->nconflicts];
        c->a = a;
        c->b = b;
        c->nonterminal = nonterminal;
        c->terminal = terminal;
    }
    g->nconflicts++;
}

void grammar_build(Grammar *g) {
    // nullable: a nonterminal that can become empty
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 1; p <= g->nprods; p++) {
            const Production *pr = &g->prods[p];
            if (g->nullable[pr->lhs]) continue;
            int all = 1;
            for (int i = 0; i < pr->length; i++)
                if (!g->is_nonterminal[pr->rhs[i]] || !g->nullable[pr->rhs[i]]) all = 0;
            if (all) {
                g->nullable[pr->lhs] = 1;
                changed = 1;
            }
        }
    }

    // FIRST: repeat until nothing is added
    changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 1; p <= g->nprods; p++) {
            const Production *pr = &g->prods[p];
            char found[MAX_SYMBOLS] = {0};
            first_of(g, pr->rhs, pr->length, found);
            for (int t = 0; t < g->nsymbols; t++)
                if (found[t] && !g->first[pr->lhs][t]) {
                    g->first[pr->lhs][t] = 1;
                    changed = 1;
                }
        }
    }

    // FOLLOW: for A -> x B y, FIRST(y) is in FOLLOW(B), and if y can be empty FOLLOW(A) is in FOLLOW(B)
    g->follow[g->start][g->end_marker] = 1;
    changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 1; p <= g->nprods; p++) {
            const Production *pr = &g->prods[p];
            for (int i = 0; i < pr->length; i++) {
                int b = pr->rhs[i];
                if (!g->is_nonterminal[b]) continue;
                char found[MAX_SYMBOLS] = {0};
                if (first_of(g, pr->rhs + i + 1, pr->length - i - 1, found))
                    for (int t = 0; t < g->nsymbols; t++)
                        if (g->follow[pr->lhs][t]) found[t] = 1;
                for (int t = 0; t < g->nsymbols; t++)
                    if (found[t] && !g->follow[b][t]) {
                        g->follow[b][t] = 1;
                        changed = 1;
                    }
            }
        }
    }

    // table: A -> x goes under every terminal of FIRST(x), and under FOLLOW(A) if x can be empty.
    // two productions in the same place means the grammar is not LL(1)
    for (int p = 1; p <= g->nprods; p++) {
        const Production *pr = &g->prods[p];
        char select[MAX_SYMBOLS] = {0};
        if (first_of(g, pr->rhs, pr->length, select))
            for (int t = 0; t < g->nsymbols; t++)
                if (g->follow[pr->lhs][t]) select[t] = 1;
        for (int t = 0; t < g->nsymbols; t++) {
            if (!select[t]) continue;
            int old = g->table[pr->lhs][t];
            if (old && old != p) add_conflict(g, old, p, pr->lhs, t);
            else g->table[pr->lhs][t] = p;
        }
    }
}

void production_text(const Grammar *g, int n, char *buf, size_t size) {
    const Production *p = &g->prods[n];
    snprintf(buf, size, "%s ->", g->name[p->lhs]);
    if (p->length == 0) strncat(buf, " epsilon", size - strlen(buf) - 1);
    for (int i = 0; i < p->length; i++) {
        strncat(buf, " ", size - strlen(buf) - 1);
        strncat(buf, g->name[p->rhs[i]], size - strlen(buf) - 1);
    }
}

static void print_set(const Grammar *g, const char *set, const char *label, const char *name, FILE *out) {
    fprintf(out, "  %s(%s) = {", label, name);
    int first = 1;
    for (int t = 0; t < g->nsymbols; t++)
        if (set[t]) {
            fprintf(out, "%s %s", first ? "" : ",", g->name[t]);
            first = 0;
        }
    fprintf(out, " }\n");
}

void grammar_print(const Grammar *g, FILE *out) {
    char text[1024];
    fprintf(out, "productions, numbered in the order of the grammar file:\n");
    for (int p = 1; p <= g->nprods; p++) {
        production_text(g, p, text, sizeof text);
        fprintf(out, "%4d  %s\n", p, text);
    }

    fprintf(out, "\nFIRST and FOLLOW of the nonterminals:\n");
    for (int s = 0; s < g->nsymbols; s++) {
        if (!g->is_nonterminal[s]) continue;
        fprintf(out, "%s%s\n", g->name[s], g->nullable[s] ? "  (can be empty)" : "");
        print_set(g, g->first[s], "FIRST", g->name[s], out);
        print_set(g, g->follow[s], "FOLLOW", g->name[s], out);
    }

    fprintf(out, "\nthe LL(1) table: each production and the next terminals for which it is chosen:\n");
    for (int p = 1; p <= g->nprods; p++) {
        production_text(g, p, text, sizeof text);
        fprintf(out, "%4d  %s   on {", p, text);
        int first = 1;
        for (int t = 0; t < g->nsymbols; t++)
            if (!g->is_nonterminal[t] && g->table[g->prods[p].lhs][t] == p) {
                fprintf(out, "%s %s", first ? "" : ",", g->name[t]);
                first = 0;
            }
        fprintf(out, " }\n");
    }

    if (g->nconflicts == 0) {
        fprintf(out, "\nno conflicts, the grammar is LL(1)\n");
    } else {
        fprintf(out, "\n%d conflicts, the grammar is not LL(1):\n", g->nconflicts);
        for (int i = 0; i < g->nconflicts && i < MAX_PRODUCTIONS; i++) {
            const Conflict *c = &g->conflicts[i];
            fprintf(out, "  %s, on %s: productions %d and %d\n",
                    g->name[c->nonterminal], g->name[c->terminal], c->a, c->b);
        }
    }
}
