#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grammar.h"
#include "parse.h"

static Grammar grammar;

static void usage(void) {
    fprintf(stderr,
            "usage:\n"
            "  ll1 grammar.txt sequence.txt [output-prefix]     parse a sequence of terminals\n"
            "  ll1 grammar.txt -pif program_PIF.out [output-prefix]   parse a PIF file\n");
}

static void add_token(Input *in, int *capacity, const char *text, int symbol) {
    if (in->count == *capacity) {
        *capacity = *capacity ? *capacity * 2 : 256;
        in->symbol = realloc(in->symbol, (size_t)*capacity * sizeof(int));
        in->text = realloc(in->text, (size_t)*capacity * sizeof(char *));
        if (!in->symbol || !in->text) {
            fprintf(stderr, "out of memory\n");
            exit(2);
        }
    }
    char *copy = malloc(strlen(text) + 1);
    if (!copy) exit(2);
    strcpy(copy, text);
    in->symbol[in->count] = symbol;
    in->text[in->count++] = copy;
}

// the symbol of a token, or -1 if the grammar has no terminal with this name
static int terminal_of(const char *name) {
    int s = grammar_find(&grammar, name);
    return s >= 0 && !grammar.is_nonterminal[s] ? s : -1;
}

// a sequence is terminals separated by spaces or new lines
static void read_sequence(Input *in, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open '%s'\n", path);
        exit(2);
    }
    int capacity = 0;
    char word[256];
    while (fscanf(f, "%255s", word) == 1) add_token(in, &capacity, word, terminal_of(word));
    fclose(f);
}

// a line of the PIF is: token, code, ST position. the token can have spaces (a string),
// so the line is read from the right. codes 0 to 3 are the classes, the other tokens are
// terminals with their own text
static void read_pif(Input *in, const char *path) {
    static const char *classes[] = { "identifier", "number", "string", "address" };
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open PIF file '%s'\n", path);
        exit(2);
    }
    char line[1024];
    if (!fgets(line, sizeof line, f)) {
        fprintf(stderr, "PIF file '%s' is empty\n", path);
        exit(2);
    }
    int capacity = 0, line_no = 1;
    while (fgets(line, sizeof line, f)) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        char *p = line + strlen(line);
        char *field[2];                    // the position, then the code
        for (int i = 0; i < 2; i++) {
            while (p > line && p[-1] == ' ') p--;
            char *stop = p;
            while (p > line && p[-1] != ' ') p--;
            field[i] = p;
            *stop = '\0';
        }
        while (p > line && p[-1] == ' ') p--;
        *p = '\0';

        char *end;
        long code = strtol(field[1], &end, 10);
        if (end == field[1] || *end != '\0' || code < 0) {
            fprintf(stderr, "%s, line %d: cannot read the code\n", path, line_no);
            exit(2);
        }
        const char *name = code < 4 ? classes[code] : line;
        add_token(in, &capacity, line, terminal_of(name));
    }
    fclose(f);
}

// output files are <prefix>_ll1.out, <prefix>_productions.out, <prefix>_derivation.out,
// <prefix>_tree.out and <prefix>_errors.out. the default prefix is the name of the input
// without its extension (and without _PIF)
static void make_prefix(char *buf, size_t size, const char *input, const char *given) {
    if (given) {
        snprintf(buf, size, "%s", given);
        return;
    }
    const char *base = strrchr(input, '/');
    const char *back = strrchr(input, '\\');
    if (back && (!base || back > base)) base = back;
    base = base ? base + 1 : input;
    snprintf(buf, size, "%s", base);
    char *dot = strrchr(buf, '.');
    if (dot) *dot = '\0';
    size_t len = strlen(buf);
    if (len > 4 && strcmp(buf + len - 4, "_PIF") == 0) buf[len - 4] = '\0';
}

static FILE *open_out(const char *prefix, const char *suffix) {
    char path[512];
    snprintf(path, sizeof path, "%s_%s.out", prefix, suffix);
    FILE *f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "cannot write '%s'\n", path);
        exit(2);
    }
    return f;
}

int main(int argc, char **argv) {
    int pif_mode = argc >= 3 && strcmp(argv[2], "-pif") == 0;
    int next = pif_mode ? 3 : 2;
    if (argc - next < 1 || argc - next > 2) {
        usage();
        return 2;
    }
    const char *grammar_path = argv[1];
    const char *input_path = argv[next];
    const char *given_prefix = next + 1 < argc ? argv[next + 1] : NULL;

    grammar_load(&grammar, grammar_path);
    grammar_build(&grammar);

    char prefix[512];
    make_prefix(prefix, sizeof prefix, input_path, given_prefix);

    FILE *f = open_out(prefix, "ll1");
    grammar_print(&grammar, f);
    fclose(f);
    if (grammar.nconflicts > 0) {
        fprintf(stderr, "%s: the grammar is not LL(1), %d conflicts (see %s_ll1.out)\n", grammar_path,
                grammar.nconflicts, prefix);
        return 2;
    }

    Input input = {0};
    if (pif_mode) read_pif(&input, input_path);
    else read_sequence(&input, input_path);

    Parse parse;
    int ok = parse_run(&grammar, &input, &parse);

    int status;
    if (ok) {
        f = open_out(prefix, "productions");
        write_productions(&grammar, &parse, f);
        fclose(f);
        f = open_out(prefix, "derivation");
        write_derivation(&grammar, &parse, f);
        fclose(f);
        f = open_out(prefix, "tree");
        write_tree(&grammar, &input, &parse, f);
        fclose(f);
        f = open_out(prefix, "errors");
        fprintf(f, "no errors\n");
        fclose(f);

        printf("%s: correct, %d productions, %d tree nodes (files %s_*.out)\n", input_path, parse.nused,
               parse.nnodes, prefix);
        if (parse.nused <= 40) {
            printf("string of productions:");
            for (int i = 0; i < parse.nused; i++) printf(" %d", parse.used[i]);
            printf("\n");
        }
        status = 0;
    } else {
        fprintf(stderr, "%s\n", parse.error);
        f = open_out(prefix, "errors");
        fprintf(f, "%s\n", parse.error);
        fclose(f);
        printf("%s: not accepted\n", input_path);
        status = 1;
    }

    parse_free(&parse);
    for (int i = 0; i < input.count; i++) free(input.text[i]);
    free(input.symbol);
    free(input.text);
    return status;
}
