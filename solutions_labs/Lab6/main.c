#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scanner.h"
#include "parser.h"

SymTable *symbols;
SymTable *tokens;
Pif pif;
FILE *errors_out;
int error_count;
int code_identifier, code_number, code_string, code_address;

// where the parser gets its tokens: the scanner, or a PIF file
static FILE *pif_file;
static char last_text[1024];  // the last token the parser asked for
static int last_line;         // its line in the program, or its place in the PIF
static int syntax_failed;

// productions.txt: line n holds production n
#define MAX_PRODUCTIONS 200
static char *production_text[MAX_PRODUCTIONS + 1];
static int production_count;

// the productions the parser used, in the order it used them
static int *used;
static int used_count, used_capacity;

static void fatal(const char *fmt, const char *arg) {
    fprintf(stderr, fmt, arg);
    fprintf(stderr, "\n");
    exit(2);
}

// reads the token list, each line is "<code> <token>"
static void load_tokens(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) fatal("cannot open token list '%s'", path);

    char line[256];
    int line_no = 0;
    while (fgets(line, sizeof line, f)) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        char *end;
        long code = strtol(line, &end, 10);
        if (end == line || *end != ' ' || end[1] == '\0') {
            fprintf(stderr, "%s, line %d: expected '<code> <token>'\n", path, line_no);
            exit(2);
        }
        const char *text = end + 1;
        int added;
        st_insert(tokens, text, (int)code, &added);
        if (!added) {
            fprintf(stderr, "%s, line %d: token '%s' is listed twice\n", path, line_no, text);
            exit(2);
        }
    }
    fclose(f);

    struct { const char *name; int *code; } classes[] = {
        { "identifier", &code_identifier }, { "number", &code_number },
        { "string", &code_string },         { "address", &code_address },
    };
    for (int i = 0; i < 4; i++) {
        Entry *e = st_lookup(tokens, classes[i].name, NULL);
        if (!e) fatal("token list has no entry for '%s'", classes[i].name);
        *classes[i].code = e->value;
    }
}

// reads productions.txt, each line is "<number>  <production>" and the numbers go 1, 2, 3 ...
static void load_productions(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) fatal("cannot open '%s' (run the program from the lab folder)", path);

    char line[512];
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        char *end;
        long n = strtol(line, &end, 10);
        if (n != production_count + 1 || n > MAX_PRODUCTIONS || end == line)
            fatal("productions.txt: unexpected line '%s'", line);
        while (*end == ' ') end++;
        production_text[n] = malloc(strlen(end) + 1);
        strcpy(production_text[n], end);
        production_count = (int)n;
    }
    fclose(f);
}

// reads the next token from the PIF file. a line is: token, code, ST position.
// the token itself can have spaces (a string), so the line is read from the right
static int read_pif_token(void) {
    char line[1024];
    if (!fgets(line, sizeof line, pif_file)) {
        last_text[0] = '\0';
        return 0;
    }
    last_line++;
    line[strcspn(line, "\r\n")] = '\0';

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
    if (end == field[1] || *end != '\0') {
        fprintf(stderr, "PIF token %d: cannot read the code\n", last_line);
        exit(2);
    }
    snprintf(last_text, sizeof last_text, "%s", line);
    return TOKEN_BASE + (int)code;
}

// the parser calls this to get the next token
int yylex(void) {
    if (pif_file) return read_pif_token();

    int token = scan_token();
    snprintf(last_text, sizeof last_text, "%s", token ? yytext : "");
    last_line = yylineno;
    return token;
}

void production(int n) {
    if (used_count == used_capacity) {
        used_capacity = used_capacity ? used_capacity * 2 : 256;
        used = realloc(used, used_capacity * sizeof *used);
        if (!used) fatal("%s", "out of memory");
    }
    used[used_count++] = n;
}

void syntax_error(const char *msg) {
    // after a lexical error a token was skipped, so this error is most likely caused by it
    if (error_count > 0) return;
    if (strncmp(msg, "syntax error, ", 14) == 0) msg += 14;
    char where[64];
    if (pif_file) snprintf(where, sizeof where, "PIF token %d", last_line);
    else snprintf(where, sizeof where, "line %d", last_line);
    char found[1100] = "";
    if (last_text[0]) snprintf(found, sizeof found, " (found '%s')", last_text);

    fprintf(stderr, "Syntax error, %s: %s%s\n", where, msg, found);
    if (errors_out) fprintf(errors_out, "Syntax error, %s: %s%s\n", where, msg, found);
    syntax_failed = 1;
}

// output files are <prefix>_productions.out, <prefix>_errors.out and, when the
// scanner runs too, <prefix>_PIF.out and <prefix>_ST.out.
// the default prefix is the name of the input without its extension (and without _PIF)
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
    if (!f) fatal("cannot write '%s'", path);
    return f;
}

// first the string of productions (numbers), then the same productions one per line
static void write_productions(FILE *f) {
    fprintf(f, "string of productions, in the order the parser used them:\n");
    fprintf(f, "(read from the end to the start it is the rightmost derivation)\n\n");
    int column = 0;
    for (int i = 0; i < used_count; i++) {
        column += fprintf(f, "%d ", used[i]);
        if (column > 90) {
            fprintf(f, "\n");
            column = 0;
        }
    }
    fprintf(f, "\n\n%d productions:\n", used_count);
    for (int i = 0; i < used_count; i++) {
        int n = used[i];
        fprintf(f, "%4d  %s\n", n, n <= production_count ? production_text[n] : "?");
    }
}

static void usage(void) {
    fprintf(stderr,
            "usage:\n"
            "  parser tokens.txt program.txt [output-prefix]    scan and parse a program\n"
            "  parser -pif program_PIF.out [output-prefix]      parse a PIF file\n"
            "run it from the lab folder (it reads automata/ and productions.txt)\n");
}

int main(int argc, char **argv) {
    int pif_mode = argc >= 2 && strcmp(argv[1], "-pif") == 0;
    int next = pif_mode ? 2 : 1;               // the first argument after the mode
    int needed = pif_mode ? 1 : 2;             // the PIF file, or tokens.txt and the program
    if (argc - next < needed || argc - next > needed + 1) {
        usage();
        return 2;
    }
    const char *token_path = pif_mode ? NULL : argv[next++];
    const char *input = argv[next++];
    const char *given_prefix = next < argc ? argv[next] : NULL;

    load_productions("productions.txt");

    if (pif_mode) {
        pif_file = fopen(input, "r");
        if (!pif_file) fatal("cannot open PIF file '%s'", input);
        char header[1024];
        if (!fgets(header, sizeof header, pif_file)) fatal("PIF file '%s' is empty", input);
    } else {
        tokens = st_create();
        symbols = st_create();
        pif_init(&pif);
        load_tokens(token_path);
        load_automata();
        yyin = fopen(input, "r");
        if (!yyin) fatal("cannot open program '%s'", input);
    }

    char prefix[512];
    make_prefix(prefix, sizeof prefix, input, given_prefix);
    errors_out = open_out(prefix, "errors");

    yyparse();

    if (pif_mode) {
        fclose(pif_file);
    } else {
        fclose(yyin);
        FILE *f = open_out(prefix, "PIF");
        pif_write(&pif, f);
        fclose(f);
        f = open_out(prefix, "ST");
        st_dump(symbols, f);
        fclose(f);
    }

    int ok = !syntax_failed && error_count == 0;
    FILE *f = open_out(prefix, "productions");
    if (ok) write_productions(f);
    else fprintf(f, "not parsed, see %s_errors.out\n", prefix);
    fclose(f);

    if (ok) {
        fprintf(errors_out, "no errors\n");
        printf("%s: correct, %d productions (in %s_productions.out)\n", input, used_count, prefix);
    } else {
        printf("%s: not accepted (%d lexical error(s)%s)\n", input, error_count,
               syntax_failed ? ", syntax error" : "");
    }
    fclose(errors_out);

    if (!pif_mode) {
        pif_free(&pif);
        st_free(symbols);
        st_free(tokens);
    }
    for (int i = 1; i <= production_count; i++) free(production_text[i]);
    free(used);
    return ok ? 0 : 1;
}
