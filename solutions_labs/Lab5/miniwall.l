%option noyywrap yylineno nounput noinput

%{
#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "fa.h"
#include "scanner.h"

static void emit_token(const char *text);
static void emit_symbol(int code, const char *text);
static void lex_error(const char *fmt, ...);
static void check_comment(const char *text);
static const char *show(unsigned char c);

// the automata of lab 4, one for each kind of token that is not a plain symbol
enum { IDENTIFIER, NUMBER, STRING, ADDRESS, HOW_MANY };
static FA automata[HOW_MANY];
static const char *automaton_names[HOW_MANY] = { "identifier", "number", "string", "address" };

static int longest_match(const char *text, int *which);
static void use_token(int which, const char *text);
static int word_char(int c);
%}

%%

[ \t\r\n]+                  {
                              // skip spaces
                            }
"#"[^\n\r]*                 { check_comment(yytext); }

[A-Za-z0-9_\"].*            {
                              // a word, a number, a string or an address: the automata decide.
                              // yytext is the rest of the line, yyless gives back what is not used
                              int which;
                              int n = longest_match(yytext, &which);
                              if (which < 0 || (which != STRING && word_char(yytext[n]))) {
                                  // no automaton accepts it, or it goes on with letters or digits
                                  if (yytext[0] == '"') n = strcspn(yytext, "\r\n");
                                  else while (word_char(yytext[n])) n++;
                                  yyless(n);
                                  lex_error("invalid token %s", yytext);
                              } else {
                                  yyless(n);
                                  use_token(which, yytext);
                              }
                            }

\.\.|==|!=|<=|>=            { emit_token(yytext); }
[=<>+*%/.,:()\[\]{}-]       { emit_token(yytext); }

.                           { lex_error("unexpected character %s", show((unsigned char)yytext[0])); }

%%

// loads the four automata from the folder automata/
void load_automata(void) {
    for (int k = 0; k < HOW_MANY; k++) {
        char path[128];
        snprintf(path, sizeof path, "automata/%s.fa", automaton_names[k]);
        if (fa_load(&automata[k], path)) exit(2);
    }
}

// runs every automaton on the text, returns the length of the longest match
// and puts the automaton that found it in which (-1 if none did)
static int longest_match(const char *text, int *which) {
    int best = 0;
    *which = -1;
    for (int k = 0; k < HOW_MANY; k++) {
        int n = fa_longest(&automata[k], text);
        if (n > best) {
            best = n;
            *which = k;
        }
    }
    return best;
}

static int word_char(int c) {
    return isalnum(c) || c == '_';
}

// puts the token in the pif, and in the symbol table if it is not a keyword
static void use_token(int which, const char *text) {
    switch (which) {
    case IDENTIFIER: {
        // the first four entries of tokens.txt are the classes, any other word in it is a keyword
        Entry *e = st_lookup(tokens, text, NULL);
        if (e && e->value != code_identifier && e->value != code_number &&
            e->value != code_string && e->value != code_address)
            emit_token(text);
        else
            emit_symbol(code_identifier, text);
        break;
    }
    case NUMBER:  emit_symbol(code_number, text); break;
    case STRING:  emit_symbol(code_string, text); break;
    case ADDRESS: emit_symbol(code_address, text); break;
    }
}

// keywords, operators and separators go only in the pif
static void emit_token(const char *text) {
    Entry *e = st_lookup(tokens, text, NULL);
    if (!e) {
        fprintf(stderr, "internal error: token '%s' is not in the token list\n", text);
        exit(2);
    }
    pif_add(&pif, text, e->value, NULL);
}

// identifiers and constants go in the st (if new) and in the pif
static void emit_symbol(int code, const char *text) {
    StPos pos = st_insert(symbols, text, code, NULL);
    pif_add(&pif, text, code, &pos);
}

static void lex_error(const char *fmt, ...) {
    va_list ap;
    char msg[512];
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    fprintf(stderr, "Lexical error, line %d: %s\n", yylineno, msg);
    if (errors_out) fprintf(errors_out, "Lexical error, line %d: %s\n", yylineno, msg);
    error_count++;
}

// turns a character into text for the error message
static const char *show(unsigned char c) {
    static char buf[8];
    if (isprint(c)) snprintf(buf, sizeof buf, "'%c'", c);
    else snprintf(buf, sizeof buf, "0x%02X", c);
    return buf;
}

// characters allowed in a comment: same as in a string, plus " and tab
static int comment_char_ok(unsigned char c) {
    return isalnum(c) || strchr(" .,:;_/!?(){}[]=<>+*%@#&|$^~'-\"\t", c) != NULL;
}

static void check_comment(const char *text) {
    for (const char *p = text + 1; *p; p++) {
        if (!comment_char_ok((unsigned char)*p)) {
            lex_error("invalid character %s in comment", show((unsigned char)*p));
            return;
        }
    }
}
