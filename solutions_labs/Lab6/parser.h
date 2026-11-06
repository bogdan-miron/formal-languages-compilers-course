#ifndef PARSER_H
#define PARSER_H

// used by the rules of miniwall.y

// a rule was used: n is the number of the production
void production(int n);

// the parser found a syntax error
void syntax_error(const char *msg);

int yyparse(void);
int yylex(void);
void yyerror(const char *msg);

#endif
