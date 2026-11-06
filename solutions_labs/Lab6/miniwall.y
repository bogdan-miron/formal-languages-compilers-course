// MiniWall parser, lab 6.
// the rules are the syntax part of the BNF from lab 2, one rule for each alternative,
// same names, same order. the number in P is the line of the rule in productions.txt.
// each time a rule is used the parser calls P, and the numbers in the order of the
// calls are the string of productions.

%{
#include <stdio.h>
#include "parser.h"

#define P(n) production(n)
%}

%define parse.error verbose
%start program

// tokens: the number is the code from tokens.txt plus 300, so the scanner
// (or the PIF) gives the parser the same numbers
%token IDENTIFIER   300
%token NUMBER       301
%token STRING       302
%token ADDRESS      303
%token KW_ALLOW     304 "allow"
%token KW_AND       305 "and"
%token KW_ANY       306 "any"
%token KW_DENY      307 "deny"
%token KW_DO        308 "do"
%token KW_DST       309 "dst"
%token KW_ELSE      310 "else"
%token KW_END       311 "end"
%token KW_FOR       312 "for"
%token KW_FROM      313 "from"
%token KW_ICMP      314 "icmp"
%token KW_IF        315 "if"
%token KW_IN        316 "in"
%token KW_INPUT     317 "input"
%token KW_NOT       318 "not"
%token KW_OR        319 "or"
%token KW_PACKET    320 "packet"
%token KW_PORT      321 "port"
%token KW_PRINT     322 "print"
%token KW_PROTO     323 "proto"
%token KW_RULE      324 "rule"
%token KW_SRC       325 "src"
%token KW_TCP       326 "tcp"
%token KW_THEN      327 "then"
%token KW_TO        328 "to"
%token KW_UDP       329 "udp"
%token KW_WITHIN    330 "within"
%token ASSIGN       331 "="
%token EQ           332 "=="
%token NE           333 "!="
%token LT           334 "<"
%token GT           335 ">"
%token LE           336 "<="
%token GE           337 ">="
%token PLUS         338 "+"
%token MINUS        339 "-"
%token STAR         340 "*"
%token SLASH        341 "/"
%token PERCENT      342 "%"
%token DOT          343 "."
%token DOTDOT       344 ".."
%token COMMA        345 ","
%token COLON        346 ":"
%token LPAREN       347 "("
%token RPAREN       348 ")"
%token LBRACKET     349 "["
%token RBRACKET     350 "]"
%token LBRACE       351 "{"
%token RBRACE       352 "}"

%%

program
    : statement_list                                               { P(1); }
    ;

statement_list
    : statement statement_list                                     { P(2); }
    | %empty                                                       { P(3); }
    ;

statement
    : rule_stmt                                                    { P(4); }
    | assign_stmt                                                  { P(5); }
    | if_stmt                                                      { P(6); }
    | for_stmt                                                     { P(7); }
    | input_stmt                                                   { P(8); }
    | print_stmt                                                   { P(9); }
    ;

rule_stmt
    : "rule" IDENTIFIER "=" action protocol_spec "from" addr_spec "to" addr_spec port_opt { P(10); }
    ;

action
    : "allow"                                                      { P(11); }
    | "deny"                                                       { P(12); }
    ;

protocol_spec
    : "tcp"                                                        { P(13); }
    | "udp"                                                        { P(14); }
    | "icmp"                                                       { P(15); }
    | "any"                                                        { P(16); }
    ;

addr_spec
    : ADDRESS                                                      { P(17); }
    | IDENTIFIER                                                   { P(18); }
    | "any"                                                        { P(19); }
    ;

port_opt
    : "port" port_value port_range_opt                             { P(20); }
    | %empty                                                       { P(21); }
    ;

port_value
    : NUMBER                                                       { P(22); }
    | IDENTIFIER                                                   { P(23); }
    ;

port_range_opt
    : ".." port_value                                              { P(24); }
    | %empty                                                       { P(25); }
    ;

assign_stmt
    : IDENTIFIER "=" expression                                    { P(26); }
    ;

if_stmt
    : "if" expression "then" statement_list else_part "end"        { P(27); }
    ;

else_part
    : "else" statement_list                                        { P(28); }
    | %empty                                                       { P(29); }
    ;

for_stmt
    : "for" IDENTIFIER "in" expression range_opt "do" statement_list "end" { P(30); }
    ;

range_opt
    : ".." expression                                              { P(31); }
    | %empty                                                       { P(32); }
    ;

input_stmt
    : "input" IDENTIFIER                                           { P(33); }
    ;

print_stmt
    : "print" expression print_tail                                { P(34); }
    ;

print_tail
    : "," expression print_tail                                    { P(35); }
    | %empty                                                       { P(36); }
    ;

expression
    : or_expr                                                      { P(37); }
    ;

or_expr
    : and_expr or_tail                                             { P(38); }
    ;

or_tail
    : "or" and_expr or_tail                                        { P(39); }
    | %empty                                                       { P(40); }
    ;

and_expr
    : not_expr and_tail                                            { P(41); }
    ;

and_tail
    : "and" not_expr and_tail                                      { P(42); }
    | %empty                                                       { P(43); }
    ;

not_expr
    : "not" not_expr                                               { P(44); }
    | comparison                                                   { P(45); }
    ;

comparison
    : arith_expr comparison_tail                                   { P(46); }
    ;

comparison_tail
    : comp_op arith_expr                                           { P(47); }
    | %empty                                                       { P(48); }
    ;

comp_op
    : "=="                                                         { P(49); }
    | "!="                                                         { P(50); }
    | "<"                                                          { P(51); }
    | ">"                                                          { P(52); }
    | "<="                                                         { P(53); }
    | ">="                                                         { P(54); }
    | "within"                                                     { P(55); }
    ;

arith_expr
    : term arith_tail                                              { P(56); }
    ;

arith_tail
    : add_op term arith_tail                                       { P(57); }
    | %empty                                                       { P(58); }
    ;

add_op
    : "+"                                                          { P(59); }
    | "-"                                                          { P(60); }
    ;

term
    : factor term_tail                                             { P(61); }
    ;

term_tail
    : mul_op factor term_tail                                      { P(62); }
    | %empty                                                       { P(63); }
    ;

mul_op
    : "*"                                                          { P(64); }
    | "/"                                                          { P(65); }
    | "%"                                                          { P(66); }
    ;

factor
    : primary postfix_tail                                         { P(67); }
    ;

postfix_tail
    : "." field_name postfix_tail                                  { P(68); }
    | "[" expression "]" postfix_tail                              { P(69); }
    | %empty                                                       { P(70); }
    ;

field_name
    : "src"                                                        { P(71); }
    | "dst"                                                        { P(72); }
    | "proto"                                                      { P(73); }
    | "port"                                                       { P(74); }
    ;

primary
    : NUMBER                                                       { P(75); }
    | STRING                                                       { P(76); }
    | ADDRESS                                                      { P(77); }
    | protocol_name                                                { P(78); }
    | verdict                                                      { P(79); }
    | IDENTIFIER call_opt                                          { P(80); }
    | "(" expression ")"                                           { P(81); }
    | list_literal                                                 { P(82); }
    | packet_literal                                               { P(83); }
    ;

call_opt
    : "(" argument_list ")"                                        { P(84); }
    | %empty                                                       { P(85); }
    ;

argument_list
    : expression argument_tail                                     { P(86); }
    | %empty                                                       { P(87); }
    ;

argument_tail
    : "," expression argument_tail                                 { P(88); }
    | %empty                                                       { P(89); }
    ;

protocol_name
    : "tcp"                                                        { P(90); }
    | "udp"                                                        { P(91); }
    | "icmp"                                                       { P(92); }
    ;

verdict
    : "allow"                                                      { P(93); }
    | "deny"                                                       { P(94); }
    ;

list_literal
    : "[" element_list "]"                                         { P(95); }
    ;

element_list
    : expression element_tail                                      { P(96); }
    | %empty                                                       { P(97); }
    ;

element_tail
    : "," expression element_tail                                  { P(98); }
    | %empty                                                       { P(99); }
    ;

packet_literal
    : "packet" "{" "src" ":" expression "," "dst" ":" expression "," "proto" ":" expression "," "port" ":" expression "}" { P(100); }
    ;
%%

// called by the parser when it cannot go on
void yyerror(const char *msg) {
    syntax_error(msg);
}
