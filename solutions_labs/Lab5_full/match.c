#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fa.h"
#include "scanner.h"

// the automata that find identifiers and constants.
// rules.txt lists them in order of priority. all of them run on the text at
// the same time, the one that matches the longest text wins, and when two
// match the same text the one listed first wins (like the rules of flex)

#define MAX_RULES 16

enum { ACT_IDENTIFIER, ACT_NUMBER, ACT_STRING, ACT_ADDRESS, ACT_BAD_STRING, ACT_ERROR };

typedef struct {
    FA fa;
    int action;
    char message[160];   // for ACT_ERROR, %s is the text that matched
} Rule;

static Rule rules[MAX_RULES];
static int nrules;
static int string_rule = -1;   // its alphabet says which characters a string can have
static int chosen = -1;        // the rule that won the last match
static int open_at_end;        // 1 if an automaton could still go on at the end of the text

static void bad_rules(const char *path, int line, const char *what)
{
    fprintf(stderr, "%s, line %d: %s\n", path, line, what);
    exit(2);
}

// the message of an error rule must have exactly one %s and no other %
static int good_message(const char *m)
{
    int count = 0;
    for (; *m; m++) {
        if (*m != '%') continue;
        if (m[1] != 's') return 0;
        count++;
        m++;
    }
    return count == 1;
}

// each line is "<automaton file> <action> [message]", the file is relative to the rules file
void rules_load(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open rules file '%s'\n", path);
        exit(2);
    }

    char dir[512];
    snprintf(dir, sizeof dir, "%s", path);
    char *slash = strrchr(dir, '/');
    char *back = strrchr(dir, '\\');
    if (back && (!slash || back > slash)) slash = back;
    if (slash) slash[1] = '\0';
    else dir[0] = '\0';

    char line[512];
    int line_no = 0;
    while (fgets(line, sizeof line, f)) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        char *file = strtok(line, " \t");
        if (!file || file[0] == '#') continue;
        char *action = strtok(NULL, " \t");
        if (!action) bad_rules(path, line_no, "expected: <automaton file> <what it does>");
        char *message = strtok(NULL, "");
        while (message && (*message == ' ' || *message == '\t')) message++;

        if (nrules == MAX_RULES) bad_rules(path, line_no, "too many automata");
        Rule *r = &rules[nrules];
        if (strcmp(action, "identifier") == 0) r->action = ACT_IDENTIFIER;
        else if (strcmp(action, "number") == 0) r->action = ACT_NUMBER;
        else if (strcmp(action, "string") == 0) r->action = ACT_STRING;
        else if (strcmp(action, "address") == 0) r->action = ACT_ADDRESS;
        else if (strcmp(action, "bad_string") == 0) r->action = ACT_BAD_STRING;
        else if (strcmp(action, "error") == 0) {
            r->action = ACT_ERROR;
            if (!message || !good_message(message) || strlen(message) >= sizeof r->message)
                bad_rules(path, line_no, "an error needs a message with one %s");
            strcpy(r->message, message);
        } else {
            bad_rules(path, line_no, "unknown action (identifier, number, string, address, bad_string or error)");
        }

        char fa_path[1024];
        snprintf(fa_path, sizeof fa_path, "%s%s", dir, file);
        if (fa_load(&r->fa, fa_path)) exit(2);
        if (r->action == ACT_STRING && string_rule < 0) string_rule = nrules;
        nrules++;
    }
    fclose(f);

    if (nrules == 0) bad_rules(path, line_no, "the file has no automata");
    for (int k = 0; k < nrules; k++)
        if (rules[k].action == ACT_BAD_STRING && string_rule < 0)
            bad_rules(path, line_no, "bad_string needs a string automaton in the list");
}

// runs every automaton on the text, returns how many characters the winner took.
// the rule that won is kept for match_use. if nothing matches it takes one character
int match_start(const char *text, int len)
{
    int state[MAX_RULES], live[MAX_RULES], best[MAX_RULES];
    int alive = nrules;

    for (int k = 0; k < nrules; k++) {
        state[k] = rules[k].fa.start;
        live[k] = 1;
        best[k] = 0;
    }

    for (int i = 0; i < len && alive > 0; i++) {
        for (int k = 0; k < nrules; k++) {
            if (!live[k]) continue;
            int next = fa_step(&rules[k].fa, state[k], (unsigned char)text[i]);
            if (next < 0) {
                live[k] = 0;
                alive--;
                continue;
            }
            state[k] = next;
            if (rules[k].fa.final[next]) best[k] = i + 1;
        }
    }

    open_at_end = alive > 0;
    int taken = 0;
    chosen = -1;
    for (int k = 0; k < nrules; k++) {
        if (best[k] > taken) {
            taken = best[k];
            chosen = k;
        }
    }
    return chosen < 0 ? 1 : taken;
}

// tells if the last text given to match_start ended while an automaton was still going
int match_open(void)
{
    return open_at_end;
}

// a lexeme that matched an identifier automaton is a keyword if it is in the token list
static void identifier_or_keyword(const char *text)
{
    Entry *e = st_lookup(tokens, text, NULL);
    int is_class = e && (e->value == code_identifier || e->value == code_number ||
                         e->value == code_string || e->value == code_address);
    if (e && !is_class) emit_token(text);
    else emit_symbol(code_identifier, text);
}

// a string with the right quotes but a character the string automaton does not know
static void bad_string(const char *text)
{
    const FA *s = &rules[string_rule].fa;
    for (const char *p = text + 1; p[1]; p++) {
        if (s->sym_of[(unsigned char)*p] < 0) {
            lex_error("invalid character %s in string %s", show((unsigned char)*p), text);
            return;
        }
    }
    lex_error("invalid string %s", text);
}

// does what the rule that won says, lexeme is the text it matched
void match_use(const char *lexeme)
{
    if (chosen < 0) {
        lex_error("unexpected character %s", show((unsigned char)lexeme[0]));
        return;
    }
    switch (rules[chosen].action) {
    case ACT_IDENTIFIER: identifier_or_keyword(lexeme); break;
    case ACT_NUMBER:     emit_symbol(code_number, lexeme); break;
    case ACT_STRING:     emit_symbol(code_string, lexeme); break;
    case ACT_ADDRESS:    emit_symbol(code_address, lexeme); break;
    case ACT_BAD_STRING: bad_string(lexeme); break;
    case ACT_ERROR:      lex_error(rules[chosen].message, lexeme); break;
    }
}
