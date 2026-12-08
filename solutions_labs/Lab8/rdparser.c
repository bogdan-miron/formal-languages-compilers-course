// rdparser.c: recursive descent parser for the MiniWall language.
// there is one function for each nonterminal of productions.txt and one case for
// each production. the number of a production is written down when its function
// is finished, so the numbers come in the same order as the reductions of the
// bison parser from lab 6.
//
// the rules that repeat (statement_list, or_tail, and so on) are loops, so a long
// program does not use the stack. a loop writes the number of the closing production
// once for each repeat, after the last one, as the recursive rule would do.
// blocks and expressions inside each other are counted, and more than MAX_DEPTH
// levels is a syntax error (the recursion would use all the stack).
//
// usage: rdparser program_PIF.out [output-prefix]
// run it from the folder that has productions.txt

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// the codes are the ones from tokens.txt
enum {
    IDENTIFIER, NUMBER, STRING, ADDRESS, ALLOW, AND, ANY, DENY, DO, DST, ELSE, END,
    FOR, FROM, ICMP, IF, IN, INPUT, NOT, OR, PACKET, PORT, PRINT, PROTO, RULE, SRC,
    TCP, THEN, TO, UDP, WITHIN, ASSIGN, EQ, NE, LT, GT, LE, GE, PLUS, MINUS, STAR,
    SLASH, PERCENT, DOT, DOTDOT, COMMA, COLON, LPAREN, RPAREN, LBRACKET, RBRACKET,
    LBRACE, RBRACE,
    END_OF_INPUT,   // there are no more tokens
    UNKNOWN         // a code that is not in tokens.txt
};

static const char *token_name[] = {
    "identifier", "number", "string", "address", "allow", "and", "any", "deny", "do",
    "dst", "else", "end", "for", "from", "icmp", "if", "in", "input", "not", "or",
    "packet", "port", "print", "proto", "rule", "src", "tcp", "then", "to", "udp",
    "within", "=", "==", "!=", "<", ">", "<=", ">=", "+", "-", "*", "/", "%", ".", "..",
    ",", ":", "(", ")", "[", "]", "{", "}", "end of input", "unknown token"
};

#define MAX_PRODUCTIONS 200
static char *production_text[MAX_PRODUCTIONS + 1];
static int production_count;

// the productions that were used, in order
static int *used;
static int used_count, used_capacity;

static FILE *pif_file;
static int lookahead;          // the next token that was not used yet
static char look_text[1024];   // its text
static int token_number;       // how many tokens were read
static char message[1300];     // the syntax error
static jmp_buf failure;

#define MAX_DEPTH 10000
static int depth;              // how many blocks and expressions are open now

// the closing productions of the loops that are running, the last one comes out first
static int *chain;
static int chain_count, chain_capacity;

static void fatal(const char *fmt, const char *arg) {
    fprintf(stderr, fmt, arg);
    fprintf(stderr, "\n");
    exit(2);
}

// a line of the PIF is: token, code, ST position. the token can have spaces (a string),
// so the line is read from the right
static void next_token(void) {
    char line[1024];
    if (!fgets(line, sizeof line, pif_file)) {
        lookahead = END_OF_INPUT;
        look_text[0] = '\0';
        return;
    }
    token_number++;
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
        fprintf(stderr, "PIF token %d: cannot read the code\n", token_number);
        exit(2);
    }
    lookahead = (code >= 0 && code < END_OF_INPUT) ? (int)code : UNKNOWN;
    snprintf(look_text, sizeof look_text, "%s", line);
}

static void emit(int n) {
    if (used_count == used_capacity) {
        used_capacity = used_capacity ? used_capacity * 2 : 256;
        used = realloc(used, used_capacity * sizeof *used);
        if (!used) fatal("%s", "out of memory");
    }
    used[used_count++] = n;
}

static void chain_push(int n) {
    if (chain_count == chain_capacity) {
        chain_capacity = chain_capacity ? chain_capacity * 2 : 256;
        chain = realloc(chain, chain_capacity * sizeof *chain);
        if (!chain) fatal("%s", "out of memory");
    }
    chain[chain_count++] = n;
}

// writes down the closing productions from the last to the first one, down to base
static void chain_emit(int base) {
    while (chain_count > base) emit(chain[--chain_count]);
}

static void syntax_error(const char *expected) {
    char found[1100] = "";
    if (look_text[0]) snprintf(found, sizeof found, " (found '%s')", look_text);
    snprintf(message, sizeof message, "Syntax error, PIF token %d: unexpected %s, expecting %s%s",
             token_number, token_name[lookahead], expected, found);
    longjmp(failure, 1);
}

// a block or an expression is opened
static void enter(void) {
    if (++depth > MAX_DEPTH) {
        snprintf(message, sizeof message,
                 "Syntax error, PIF token %d: more than %d blocks or expressions inside each other",
                 token_number, MAX_DEPTH);
        longjmp(failure, 1);
    }
}

// the next token must be this one
static void expect(int token) {
    if (lookahead != token) syntax_error(token_name[token]);
    next_token();
}

static int starts_expression(int token) {
    switch (token) {
    case NUMBER: case STRING: case ADDRESS: case TCP: case UDP: case ICMP:
    case ALLOW: case DENY: case IDENTIFIER: case LPAREN: case LBRACKET:
    case PACKET: case NOT:
        return 1;
    default:
        return 0;
    }
}

static int starts_statement(int token) {
    switch (token) {
    case RULE: case IDENTIFIER: case IF: case FOR: case INPUT: case PRINT:
        return 1;
    default:
        return 0;
    }
}

static void statement_list(void);
static void expression(void);

// 27: if_stmt, 28 and 29: else_part
static void else_part(void) {
    if (lookahead == ELSE) {
        next_token();
        statement_list();
        emit(28);
    } else {
        emit(29);
    }
}

static void if_stmt(void) {
    expect(IF);
    expression();
    expect(THEN);
    statement_list();
    else_part();
    expect(END);
    emit(27);
}

static void range_opt(void) {
    if (lookahead == DOTDOT) {
        next_token();
        expression();
        emit(31);
    } else {
        emit(32);
    }
}

static void for_stmt(void) {
    expect(FOR);
    expect(IDENTIFIER);
    expect(IN);
    expression();
    range_opt();
    expect(DO);
    statement_list();
    expect(END);
    emit(30);
}

static void input_stmt(void) {
    expect(INPUT);
    expect(IDENTIFIER);
    emit(33);
}

static void print_tail(void) {
    int base = chain_count;
    while (lookahead == COMMA) {
        next_token();
        expression();
        chain_push(35);
    }
    emit(36);
    chain_emit(base);
}

static void print_stmt(void) {
    expect(PRINT);
    expression();
    print_tail();
    emit(34);
}

static void assign_stmt(void) {
    expect(IDENTIFIER);
    expect(ASSIGN);
    expression();
    emit(26);
}

static void action(void) {
    switch (lookahead) {
    case ALLOW: next_token(); emit(11); break;
    case DENY: next_token(); emit(12); break;
    default: syntax_error("allow or deny");
    }
}

static void protocol_spec(void) {
    switch (lookahead) {
    case TCP: next_token(); emit(13); break;
    case UDP: next_token(); emit(14); break;
    case ICMP: next_token(); emit(15); break;
    case ANY: next_token(); emit(16); break;
    default: syntax_error("tcp, udp, icmp or any");
    }
}

static void addr_spec(void) {
    switch (lookahead) {
    case ADDRESS: next_token(); emit(17); break;
    case IDENTIFIER: next_token(); emit(18); break;
    case ANY: next_token(); emit(19); break;
    default: syntax_error("an address, an identifier or any");
    }
}

static void port_value(void) {
    switch (lookahead) {
    case NUMBER: next_token(); emit(22); break;
    case IDENTIFIER: next_token(); emit(23); break;
    default: syntax_error("a number or an identifier");
    }
}

static void port_range_opt(void) {
    if (lookahead == DOTDOT) {
        next_token();
        port_value();
        emit(24);
    } else {
        emit(25);
    }
}

static void port_opt(void) {
    if (lookahead == PORT) {
        next_token();
        port_value();
        port_range_opt();
        emit(20);
    } else {
        emit(21);
    }
}

static void rule_stmt(void) {
    expect(RULE);
    expect(IDENTIFIER);
    expect(ASSIGN);
    action();
    protocol_spec();
    expect(FROM);
    addr_spec();
    expect(TO);
    addr_spec();
    port_opt();
    emit(10);
}

static void statement(void) {
    switch (lookahead) {
    case RULE: rule_stmt(); emit(4); break;
    case IDENTIFIER: assign_stmt(); emit(5); break;
    case IF: if_stmt(); emit(6); break;
    case FOR: for_stmt(); emit(7); break;
    case INPUT: input_stmt(); emit(8); break;
    case PRINT: print_stmt(); emit(9); break;
    default: syntax_error("a statement");
    }
}

static void statement_list(void) {
    enter();
    int base = chain_count;
    while (starts_statement(lookahead)) {
        statement();
        chain_push(2);
    }
    emit(3);
    chain_emit(base);
    depth--;
}

// expressions

static void comp_op(void) {
    switch (lookahead) {
    case EQ: next_token(); emit(49); break;
    case NE: next_token(); emit(50); break;
    case LT: next_token(); emit(51); break;
    case GT: next_token(); emit(52); break;
    case LE: next_token(); emit(53); break;
    case GE: next_token(); emit(54); break;
    case WITHIN: next_token(); emit(55); break;
    default: syntax_error("a comparison operator");
    }
}

static void add_op(void) {
    switch (lookahead) {
    case PLUS: next_token(); emit(59); break;
    case MINUS: next_token(); emit(60); break;
    default: syntax_error("+ or -");
    }
}

static void mul_op(void) {
    switch (lookahead) {
    case STAR: next_token(); emit(64); break;
    case SLASH: next_token(); emit(65); break;
    case PERCENT: next_token(); emit(66); break;
    default: syntax_error("*, / or %");
    }
}

static void field_name(void) {
    switch (lookahead) {
    case SRC: next_token(); emit(71); break;
    case DST: next_token(); emit(72); break;
    case PROTO: next_token(); emit(73); break;
    case PORT: next_token(); emit(74); break;
    default: syntax_error("src, dst, proto or port");
    }
}

static void protocol_name(void) {
    switch (lookahead) {
    case TCP: next_token(); emit(90); break;
    case UDP: next_token(); emit(91); break;
    case ICMP: next_token(); emit(92); break;
    default: syntax_error("tcp, udp or icmp");
    }
}

static void verdict(void) {
    switch (lookahead) {
    case ALLOW: next_token(); emit(93); break;
    case DENY: next_token(); emit(94); break;
    default: syntax_error("allow or deny");
    }
}

static void argument_tail(void) {
    int base = chain_count;
    while (lookahead == COMMA) {
        next_token();
        expression();
        chain_push(88);
    }
    emit(89);
    chain_emit(base);
}

static void argument_list(void) {
    if (starts_expression(lookahead)) {
        expression();
        argument_tail();
        emit(86);
    } else {
        emit(87);
    }
}

static void call_opt(void) {
    if (lookahead == LPAREN) {
        next_token();
        argument_list();
        expect(RPAREN);
        emit(84);
    } else {
        emit(85);
    }
}

static void element_tail(void) {
    int base = chain_count;
    while (lookahead == COMMA) {
        next_token();
        expression();
        chain_push(98);
    }
    emit(99);
    chain_emit(base);
}

static void element_list(void) {
    if (starts_expression(lookahead)) {
        expression();
        element_tail();
        emit(96);
    } else {
        emit(97);
    }
}

static void list_literal(void) {
    expect(LBRACKET);
    element_list();
    expect(RBRACKET);
    emit(95);
}

static void packet_literal(void) {
    expect(PACKET);
    expect(LBRACE);
    expect(SRC);
    expect(COLON);
    expression();
    expect(COMMA);
    expect(DST);
    expect(COLON);
    expression();
    expect(COMMA);
    expect(PROTO);
    expect(COLON);
    expression();
    expect(COMMA);
    expect(PORT);
    expect(COLON);
    expression();
    expect(RBRACE);
    emit(100);
}

static void primary(void) {
    switch (lookahead) {
    case NUMBER: next_token(); emit(75); break;
    case STRING: next_token(); emit(76); break;
    case ADDRESS: next_token(); emit(77); break;
    case TCP: case UDP: case ICMP: protocol_name(); emit(78); break;
    case ALLOW: case DENY: verdict(); emit(79); break;
    case IDENTIFIER: next_token(); call_opt(); emit(80); break;
    case LPAREN:
        next_token();
        expression();
        expect(RPAREN);
        emit(81);
        break;
    case LBRACKET: list_literal(); emit(82); break;
    case PACKET: packet_literal(); emit(83); break;
    default: syntax_error("an expression");
    }
}

static void postfix_tail(void) {
    int base = chain_count;
    for (;;) {
        if (lookahead == DOT) {
            next_token();
            field_name();
            chain_push(68);
        } else if (lookahead == LBRACKET) {
            next_token();
            expression();
            expect(RBRACKET);
            chain_push(69);
        } else {
            break;
        }
    }
    emit(70);
    chain_emit(base);
}

static void factor(void) {
    primary();
    postfix_tail();
    emit(67);
}

static void term_tail(void) {
    int base = chain_count;
    while (lookahead == STAR || lookahead == SLASH || lookahead == PERCENT) {
        mul_op();
        factor();
        chain_push(62);
    }
    emit(63);
    chain_emit(base);
}

static void term(void) {
    factor();
    term_tail();
    emit(61);
}

static void arith_tail(void) {
    int base = chain_count;
    while (lookahead == PLUS || lookahead == MINUS) {
        add_op();
        term();
        chain_push(57);
    }
    emit(58);
    chain_emit(base);
}

static void arith_expr(void) {
    term();
    arith_tail();
    emit(56);
}

static void comparison_tail(void) {
    switch (lookahead) {
    case EQ: case NE: case LT: case GT: case LE: case GE: case WITHIN:
        comp_op();
        arith_expr();
        emit(47);
        break;
    default:
        emit(48);
    }
}

static void comparison(void) {
    arith_expr();
    comparison_tail();
    emit(46);
}

static void not_expr(void) {
    int base = chain_count;
    while (lookahead == NOT) {
        next_token();
        chain_push(44);
    }
    comparison();
    emit(45);
    chain_emit(base);
}

static void and_tail(void) {
    int base = chain_count;
    while (lookahead == AND) {
        next_token();
        not_expr();
        chain_push(42);
    }
    emit(43);
    chain_emit(base);
}

static void and_expr(void) {
    not_expr();
    and_tail();
    emit(41);
}

static void or_tail(void) {
    int base = chain_count;
    while (lookahead == OR) {
        next_token();
        and_expr();
        chain_push(39);
    }
    emit(40);
    chain_emit(base);
}

static void or_expr(void) {
    and_expr();
    or_tail();
    emit(38);
}

static void expression(void) {
    enter();
    or_expr();
    emit(37);
    depth--;
}

static void program(void) {
    statement_list();
    if (lookahead != END_OF_INPUT) syntax_error("end of input");
    emit(1);
}

// productions.txt: line n holds production n
static void load_productions(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) fatal("cannot open '%s' (run the program from the folder that has it)", path);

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

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "usage: rdparser program_PIF.out [output-prefix]\n"
                        "run it from the folder that has productions.txt\n");
        return 2;
    }
    const char *input = argv[1];

    load_productions("productions.txt");
    pif_file = fopen(input, "r");
    if (!pif_file) fatal("cannot open PIF file '%s'", input);
    char header[1024];
    if (!fgets(header, sizeof header, pif_file)) fatal("PIF file '%s' is empty", input);

    char prefix[512];
    make_prefix(prefix, sizeof prefix, input, argc == 3 ? argv[2] : NULL);
    FILE *errors_out = open_out(prefix, "errors");

    int ok = 0;
    if (setjmp(failure) == 0) {
        next_token();
        program();
        ok = 1;
    } else {
        fprintf(stderr, "%s\n", message);
        fprintf(errors_out, "%s\n", message);
    }
    fclose(pif_file);

    FILE *f = open_out(prefix, "productions");
    if (ok) write_productions(f);
    else fprintf(f, "not parsed, see %s_errors.out\n", prefix);
    fclose(f);

    if (ok) {
        fprintf(errors_out, "no errors\n");
        printf("%s: correct, %d productions (in %s_productions.out)\n", input, used_count, prefix);
    } else {
        printf("%s: not accepted (0 lexical error(s), syntax error)\n", input);
    }
    fclose(errors_out);

    for (int i = 1; i <= production_count; i++) free(production_text[i]);
    free(used);
    free(chain);
    return ok ? 0 : 1;
}
