%option noyywrap yylineno nounput noinput
%x LONG

%{
#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "scanner.h"

static void check_comment(const char *text);
%}

%%

[ \t\r\n]+                  {
                              // skip spaces
                            }
"#"[^\n\r]*                 { check_comment(yytext); }

[A-Za-z0-9_\"].{0,255}      {
                              // identifiers, numbers, strings and addresses are found by the automata.
                              // flex gives the next 256 characters of the line, the automata take what
                              // they need and yyless puts the rest back. if an automaton could still go
                              // on at the end of the 256 characters, the token is read again with the
                              // rest of the line
                              int n = match_start(yytext, yyleng);
                              if (yyleng == 256 && match_open()) {
                                  yyless(0);
                                  BEGIN(LONG);
                              } else {
                                  yyless(n);
                                  match_use(yytext);
                              }
                            }
<LONG>[A-Za-z0-9_\"].*      {
                              int n = match_start(yytext, yyleng);
                              BEGIN(INITIAL);
                              yyless(n);
                              match_use(yytext);
                            }

\.\.|==|!=|<=|>=            { emit_token(yytext); }
[=<>+*%/.,:()\[\]{}-]       { emit_token(yytext); }

.                           { lex_error("unexpected character %s", show((unsigned char)yytext[0])); }

%%

// keywords, operators and separators go only in the pif
void emit_token(const char *text) {
    Entry *e = st_lookup(tokens, text, NULL);
    if (!e) {
        fprintf(stderr, "internal error: token '%s' is not in the token list\n", text);
        exit(2);
    }
    pif_add(&pif, text, e->value, NULL);
}

// identifiers and constants go in the st (if new) and in the pif
void emit_symbol(int code, const char *text) {
    StPos pos = st_insert(symbols, text, code, NULL);
    pif_add(&pif, text, code, &pos);
}

void lex_error(const char *fmt, ...) {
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
const char *show(unsigned char c) {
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
