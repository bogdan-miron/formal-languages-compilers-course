# Prompts for the extra parser of lab 8 (rdparser.c)

These are the prompts of the extra generated recursive descent parser. The prompts for the lab 7 parser,
which is the main part of the lab, are in the documentation (section R1).

Both prompts were sent to Claude (Anthropic), one after the other, in the same conversation.
The answer to prompt 1 is `rdparser_v1.c`, the answer to prompt 2 is `rdparser.c`.

## Prompt 1: translate the grammar to C

Attached: `productions.txt` (the 100 productions of the MiniWall grammar, the number is the
line), `tokens.txt` (the 53 tokens with their codes), `small_PIF.out` and
`small_productions.out` (an example of the input and of the output).

```
I have a small language called MiniWall. Its syntax is in the attached
productions.txt: one production on each line, the number is the number of the
production, nonterminals are names, terminals are in quotes, identifier, number,
string and address are token classes, epsilon is the empty string. The grammar is
LL(1). The tokens and their codes are in the attached tokens.txt.

A scanner writes a PIF file for a program. The first line is a header. After it
there is one line for each token: the text of the token, its code from
tokens.txt, and its place in the symbol table (or -). The text can have spaces
inside (a string), so read each line from the right. See small_PIF.out.

Write a parser for this grammar in C (C99, one file, no flex and no bison, no
other libraries). Use recursive descent: one function for each nonterminal, one
case for each production. The program is called like this:

  rdparser program_PIF.out [output-prefix]

and reads productions.txt from the current folder. It must write
<prefix>_productions.out in the same format as small_productions.out, and
<prefix>_errors.out with "no errors" or the syntax error. The exit code is 0 for a
correct program, 1 for a syntax error, 2 for a problem with a file.

The numbers of the productions must come in the same order as the reductions of
a bison parser for the same grammar. That means the number of a production is
written down when all the symbols on its right side are done, not when it is
chosen. A production for epsilon is written when it is chosen.

Stop at the first syntax error and write: Syntax error, PIF token N: unexpected X,
expecting Y. N is the number of the token (the first token after the header is
1). Comments in lowercase with // only. Keep it simple and easy to read.
```

## Prompt 2: fix the bug from the bug report

Written after the tests in the documentation (section "Bug report"). The test results
were pasted in the chat.

```
Your parser crashes with a segmentation fault on very long programs. The PIF
files I tried: 1,000,000 statements one after the other, an expression with
1,000,000 "or", and 100,000 nested parentheses. The bison parser gives the same
output as yours on every program that yours can read, so the numbers in the output
must not change.

Fix it in two ways. First, the rules that repeat (statement_list, print_tail,
or_tail, and_tail, not_expr, arith_tail, term_tail, postfix_tail, argument_tail,
element_tail) must be loops and not recursion. The productions of such a rule must
still be written in the same order as before. Second, blocks and expressions inside
each other are limited to 10000 levels. At more than that, stop with a syntax error
that says so and does not crash. Do not change anything else.
```
