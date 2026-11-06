/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 7 "miniwall.y"

#include <stdio.h>
#include "parser.h"

#define P(n) production(n)

#line 78 "miniwall.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 353,                 /* "invalid token"  */
    IDENTIFIER = 300,              /* IDENTIFIER  */
    NUMBER = 301,                  /* NUMBER  */
    STRING = 302,                  /* STRING  */
    ADDRESS = 303,                 /* ADDRESS  */
    KW_ALLOW = 304,                /* "allow"  */
    KW_AND = 305,                  /* "and"  */
    KW_ANY = 306,                  /* "any"  */
    KW_DENY = 307,                 /* "deny"  */
    KW_DO = 308,                   /* "do"  */
    KW_DST = 309,                  /* "dst"  */
    KW_ELSE = 310,                 /* "else"  */
    KW_END = 311,                  /* "end"  */
    KW_FOR = 312,                  /* "for"  */
    KW_FROM = 313,                 /* "from"  */
    KW_ICMP = 314,                 /* "icmp"  */
    KW_IF = 315,                   /* "if"  */
    KW_IN = 316,                   /* "in"  */
    KW_INPUT = 317,                /* "input"  */
    KW_NOT = 318,                  /* "not"  */
    KW_OR = 319,                   /* "or"  */
    KW_PACKET = 320,               /* "packet"  */
    KW_PORT = 321,                 /* "port"  */
    KW_PRINT = 322,                /* "print"  */
    KW_PROTO = 323,                /* "proto"  */
    KW_RULE = 324,                 /* "rule"  */
    KW_SRC = 325,                  /* "src"  */
    KW_TCP = 326,                  /* "tcp"  */
    KW_THEN = 327,                 /* "then"  */
    KW_TO = 328,                   /* "to"  */
    KW_UDP = 329,                  /* "udp"  */
    KW_WITHIN = 330,               /* "within"  */
    ASSIGN = 331,                  /* "="  */
    EQ = 332,                      /* "=="  */
    NE = 333,                      /* "!="  */
    LT = 334,                      /* "<"  */
    GT = 335,                      /* ">"  */
    LE = 336,                      /* "<="  */
    GE = 337,                      /* ">="  */
    PLUS = 338,                    /* "+"  */
    MINUS = 339,                   /* "-"  */
    STAR = 340,                    /* "*"  */
    SLASH = 341,                   /* "/"  */
    PERCENT = 342,                 /* "%"  */
    DOT = 343,                     /* "."  */
    DOTDOT = 344,                  /* ".."  */
    COMMA = 345,                   /* ","  */
    COLON = 346,                   /* ":"  */
    LPAREN = 347,                  /* "("  */
    RPAREN = 348,                  /* ")"  */
    LBRACKET = 349,                /* "["  */
    RBRACKET = 350,                /* "]"  */
    LBRACE = 351,                  /* "{"  */
    RBRACE = 352                   /* "}"  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);



/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_NUMBER = 4,                     /* NUMBER  */
  YYSYMBOL_STRING = 5,                     /* STRING  */
  YYSYMBOL_ADDRESS = 6,                    /* ADDRESS  */
  YYSYMBOL_KW_ALLOW = 7,                   /* "allow"  */
  YYSYMBOL_KW_AND = 8,                     /* "and"  */
  YYSYMBOL_KW_ANY = 9,                     /* "any"  */
  YYSYMBOL_KW_DENY = 10,                   /* "deny"  */
  YYSYMBOL_KW_DO = 11,                     /* "do"  */
  YYSYMBOL_KW_DST = 12,                    /* "dst"  */
  YYSYMBOL_KW_ELSE = 13,                   /* "else"  */
  YYSYMBOL_KW_END = 14,                    /* "end"  */
  YYSYMBOL_KW_FOR = 15,                    /* "for"  */
  YYSYMBOL_KW_FROM = 16,                   /* "from"  */
  YYSYMBOL_KW_ICMP = 17,                   /* "icmp"  */
  YYSYMBOL_KW_IF = 18,                     /* "if"  */
  YYSYMBOL_KW_IN = 19,                     /* "in"  */
  YYSYMBOL_KW_INPUT = 20,                  /* "input"  */
  YYSYMBOL_KW_NOT = 21,                    /* "not"  */
  YYSYMBOL_KW_OR = 22,                     /* "or"  */
  YYSYMBOL_KW_PACKET = 23,                 /* "packet"  */
  YYSYMBOL_KW_PORT = 24,                   /* "port"  */
  YYSYMBOL_KW_PRINT = 25,                  /* "print"  */
  YYSYMBOL_KW_PROTO = 26,                  /* "proto"  */
  YYSYMBOL_KW_RULE = 27,                   /* "rule"  */
  YYSYMBOL_KW_SRC = 28,                    /* "src"  */
  YYSYMBOL_KW_TCP = 29,                    /* "tcp"  */
  YYSYMBOL_KW_THEN = 30,                   /* "then"  */
  YYSYMBOL_KW_TO = 31,                     /* "to"  */
  YYSYMBOL_KW_UDP = 32,                    /* "udp"  */
  YYSYMBOL_KW_WITHIN = 33,                 /* "within"  */
  YYSYMBOL_ASSIGN = 34,                    /* "="  */
  YYSYMBOL_EQ = 35,                        /* "=="  */
  YYSYMBOL_NE = 36,                        /* "!="  */
  YYSYMBOL_LT = 37,                        /* "<"  */
  YYSYMBOL_GT = 38,                        /* ">"  */
  YYSYMBOL_LE = 39,                        /* "<="  */
  YYSYMBOL_GE = 40,                        /* ">="  */
  YYSYMBOL_PLUS = 41,                      /* "+"  */
  YYSYMBOL_MINUS = 42,                     /* "-"  */
  YYSYMBOL_STAR = 43,                      /* "*"  */
  YYSYMBOL_SLASH = 44,                     /* "/"  */
  YYSYMBOL_PERCENT = 45,                   /* "%"  */
  YYSYMBOL_DOT = 46,                       /* "."  */
  YYSYMBOL_DOTDOT = 47,                    /* ".."  */
  YYSYMBOL_COMMA = 48,                     /* ","  */
  YYSYMBOL_COLON = 49,                     /* ":"  */
  YYSYMBOL_LPAREN = 50,                    /* "("  */
  YYSYMBOL_RPAREN = 51,                    /* ")"  */
  YYSYMBOL_LBRACKET = 52,                  /* "["  */
  YYSYMBOL_RBRACKET = 53,                  /* "]"  */
  YYSYMBOL_LBRACE = 54,                    /* "{"  */
  YYSYMBOL_RBRACE = 55,                    /* "}"  */
  YYSYMBOL_YYACCEPT = 56,                  /* $accept  */
  YYSYMBOL_program = 57,                   /* program  */
  YYSYMBOL_statement_list = 58,            /* statement_list  */
  YYSYMBOL_statement = 59,                 /* statement  */
  YYSYMBOL_rule_stmt = 60,                 /* rule_stmt  */
  YYSYMBOL_action = 61,                    /* action  */
  YYSYMBOL_protocol_spec = 62,             /* protocol_spec  */
  YYSYMBOL_addr_spec = 63,                 /* addr_spec  */
  YYSYMBOL_port_opt = 64,                  /* port_opt  */
  YYSYMBOL_port_value = 65,                /* port_value  */
  YYSYMBOL_port_range_opt = 66,            /* port_range_opt  */
  YYSYMBOL_assign_stmt = 67,               /* assign_stmt  */
  YYSYMBOL_if_stmt = 68,                   /* if_stmt  */
  YYSYMBOL_else_part = 69,                 /* else_part  */
  YYSYMBOL_for_stmt = 70,                  /* for_stmt  */
  YYSYMBOL_range_opt = 71,                 /* range_opt  */
  YYSYMBOL_input_stmt = 72,                /* input_stmt  */
  YYSYMBOL_print_stmt = 73,                /* print_stmt  */
  YYSYMBOL_print_tail = 74,                /* print_tail  */
  YYSYMBOL_expression = 75,                /* expression  */
  YYSYMBOL_or_expr = 76,                   /* or_expr  */
  YYSYMBOL_or_tail = 77,                   /* or_tail  */
  YYSYMBOL_and_expr = 78,                  /* and_expr  */
  YYSYMBOL_and_tail = 79,                  /* and_tail  */
  YYSYMBOL_not_expr = 80,                  /* not_expr  */
  YYSYMBOL_comparison = 81,                /* comparison  */
  YYSYMBOL_comparison_tail = 82,           /* comparison_tail  */
  YYSYMBOL_comp_op = 83,                   /* comp_op  */
  YYSYMBOL_arith_expr = 84,                /* arith_expr  */
  YYSYMBOL_arith_tail = 85,                /* arith_tail  */
  YYSYMBOL_add_op = 86,                    /* add_op  */
  YYSYMBOL_term = 87,                      /* term  */
  YYSYMBOL_term_tail = 88,                 /* term_tail  */
  YYSYMBOL_mul_op = 89,                    /* mul_op  */
  YYSYMBOL_factor = 90,                    /* factor  */
  YYSYMBOL_postfix_tail = 91,              /* postfix_tail  */
  YYSYMBOL_field_name = 92,                /* field_name  */
  YYSYMBOL_primary = 93,                   /* primary  */
  YYSYMBOL_call_opt = 94,                  /* call_opt  */
  YYSYMBOL_argument_list = 95,             /* argument_list  */
  YYSYMBOL_argument_tail = 96,             /* argument_tail  */
  YYSYMBOL_protocol_name = 97,             /* protocol_name  */
  YYSYMBOL_verdict = 98,                   /* verdict  */
  YYSYMBOL_list_literal = 99,              /* list_literal  */
  YYSYMBOL_element_list = 100,             /* element_list  */
  YYSYMBOL_element_tail = 101,             /* element_tail  */
  YYSYMBOL_packet_literal = 102            /* packet_literal  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  47
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   163

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  56
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  47
/* YYNRULES -- Number of rules.  */
#define YYNRULES  101
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  171

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   353


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,     2
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    76,    76,    80,    81,    85,    86,    87,    88,    89,
      90,    94,    98,    99,   103,   104,   105,   106,   110,   111,
     112,   116,   117,   121,   122,   126,   127,   131,   135,   139,
     140,   144,   148,   149,   153,   157,   161,   162,   166,   170,
     174,   175,   179,   183,   184,   188,   189,   193,   197,   198,
     202,   203,   204,   205,   206,   207,   208,   212,   216,   217,
     221,   222,   226,   230,   231,   235,   236,   237,   241,   245,
     246,   247,   251,   252,   253,   254,   258,   259,   260,   261,
     262,   263,   264,   265,   266,   270,   271,   275,   276,   280,
     281,   285,   286,   287,   291,   292,   296,   300,   301,   305,
     306,   310
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER", "NUMBER",
  "STRING", "ADDRESS", "\"allow\"", "\"and\"", "\"any\"", "\"deny\"",
  "\"do\"", "\"dst\"", "\"else\"", "\"end\"", "\"for\"", "\"from\"",
  "\"icmp\"", "\"if\"", "\"in\"", "\"input\"", "\"not\"", "\"or\"",
  "\"packet\"", "\"port\"", "\"print\"", "\"proto\"", "\"rule\"",
  "\"src\"", "\"tcp\"", "\"then\"", "\"to\"", "\"udp\"", "\"within\"",
  "\"=\"", "\"==\"", "\"!=\"", "\"<\"", "\">\"", "\"<=\"", "\">=\"",
  "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"%\"", "\".\"", "\"..\"", "\",\"",
  "\":\"", "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"{\"", "\"}\"", "$accept",
  "program", "statement_list", "statement", "rule_stmt", "action",
  "protocol_spec", "addr_spec", "port_opt", "port_value", "port_range_opt",
  "assign_stmt", "if_stmt", "else_part", "for_stmt", "range_opt",
  "input_stmt", "print_stmt", "print_tail", "expression", "or_expr",
  "or_tail", "and_expr", "and_tail", "not_expr", "comparison",
  "comparison_tail", "comp_op", "arith_expr", "arith_tail", "add_op",
  "term", "term_tail", "mul_op", "factor", "postfix_tail", "field_name",
  "primary", "call_opt", "argument_list", "argument_tail", "protocol_name",
  "verdict", "list_literal", "element_list", "element_tail",
  "packet_literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-96)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      45,   -21,    14,    -1,    16,    -1,    18,    23,   -96,    45,
     -96,   -96,   -96,   -96,   -96,   -96,    -1,     8,   -11,   -96,
     -96,   -96,   -96,   -96,   -96,    -1,   -25,   -96,   -96,    -1,
      -1,     2,   -96,    20,    36,   -96,    53,    15,    31,   -38,
     -96,   -96,   -96,   -96,   -96,     6,    33,   -96,   -96,   -96,
      -1,    -1,   -96,   -96,    41,    22,    37,    25,    45,    -1,
     -96,    -1,   -96,   -96,   -96,   -96,   -96,   -96,   -96,   -96,
     -96,    30,   -96,   -96,   -96,    30,   -96,   -96,   -96,   -96,
      30,    40,    -1,   -96,    -1,   -96,     5,    24,    46,    44,
      32,   -96,    -1,   -96,   -96,    83,    20,    36,   -96,    15,
      31,   -96,   -96,   -96,   -96,   -38,    47,     6,   -96,   -96,
       9,    -1,    86,    -1,   -96,   -96,    -1,    37,    45,    84,
     -96,   -96,   -96,   -96,   -96,   -38,   -96,   -96,   -96,   -96,
     -96,    85,   -96,    45,    46,    51,   -96,   -96,   -96,   -96,
      52,    88,   -96,    91,   -96,   -96,   -96,    73,   -96,    56,
      52,    -1,    89,    59,    80,   -96,    90,   -96,   -96,    62,
      63,    80,   -96,    -1,   -96,    66,    93,    69,    -1,    60,
     -96
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     0,     0,     0,     0,     0,     0,     2,     4,
       5,     6,     7,     8,     9,    10,     0,     0,    86,    76,
      77,    78,    94,    95,    93,     0,     0,    91,    92,     0,
      98,     0,    38,    41,    44,    46,    49,    59,    64,    71,
      79,    80,    83,    84,    34,    37,     0,     1,     3,    27,
       0,    88,    81,    45,     0,     0,   100,     0,     4,     0,
      39,     0,    42,    56,    50,    51,    52,    53,    54,    55,
      47,     0,    60,    61,    57,     0,    65,    66,    67,    62,
       0,     0,     0,    68,     0,    35,     0,    33,    90,     0,
       0,    82,     0,    97,    96,    30,    41,    44,    48,    59,
      64,    73,    75,    74,    72,    71,     0,    37,    12,    13,
       0,     0,     0,     0,    87,    85,     0,   100,     4,     0,
      40,    43,    58,    63,    69,    71,    36,    17,    16,    14,
      15,     0,    32,     4,    90,     0,    99,    29,    28,    70,
       0,     0,    89,     0,    19,    18,    20,     0,    31,     0,
       0,     0,    22,     0,     0,    11,     0,    24,    23,    26,
       0,     0,    21,     0,    25,     0,     0,     0,     0,     0,
     101
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -96,   -96,    -8,   -96,   -96,   -96,   -96,   -31,   -96,   -41,
     -96,   -96,   -96,   -96,   -96,   -96,   -96,   -96,    17,    -5,
     -96,    26,    64,    29,   -18,   -96,   -96,   -96,    50,    28,
     -96,    54,    34,   -96,    48,   -95,   -96,   -96,   -96,   -96,
      -4,   -96,   -96,   -96,   -96,    19,   -96
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     7,     8,     9,    10,   110,   131,   147,   155,   159,
     162,    11,    12,   119,    13,   112,    14,    15,    85,    31,
      32,    60,    33,    62,    34,    35,    70,    71,    36,    74,
      75,    37,    79,    80,    38,    83,   105,    39,    52,    89,
     114,    40,    41,    42,    57,    93,    43
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      45,    48,    18,    19,    20,    21,    22,    53,    81,    23,
     124,    49,   108,    16,    82,   109,    24,    17,   127,    44,
      25,    46,    26,    47,    55,    56,   128,    50,    27,    54,
     139,    28,    58,    18,    19,    20,    21,    22,   129,    51,
      23,   130,    59,    97,    61,    87,    88,    24,     1,    29,
      95,    30,   101,    26,    84,   144,    72,    73,   145,    27,
       2,   146,    28,     3,   102,     4,   103,    86,   104,    90,
       5,   111,     6,    91,    76,    77,    78,   106,    94,   107,
      29,   116,    30,   157,   158,    92,    63,   117,    64,    65,
      66,    67,    68,    69,   113,   115,   118,   133,   138,   143,
     125,   140,   148,   149,   150,   151,   132,   156,   134,   161,
     137,   135,   163,   154,   166,   170,   160,   167,   168,   152,
     164,    98,   120,    96,   126,   141,   121,   122,   100,    99,
     142,     0,     0,     0,   123,     0,   136,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   153,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   165,     0,
       0,     0,     0,   169
};

static const yytype_int16 yycheck[] =
{
       5,     9,     3,     4,     5,     6,     7,    25,    46,    10,
     105,    16,     7,    34,    52,    10,    17,     3,     9,     3,
      21,     3,    23,     0,    29,    30,    17,    19,    29,    54,
     125,    32,    30,     3,     4,     5,     6,     7,    29,    50,
      10,    32,    22,    61,     8,    50,    51,    17,     3,    50,
      58,    52,    12,    23,    48,     3,    41,    42,     6,    29,
      15,     9,    32,    18,    24,    20,    26,    34,    28,    28,
      25,    47,    27,    51,    43,    44,    45,    82,    53,    84,
      50,    49,    52,     3,     4,    48,    33,    92,    35,    36,
      37,    38,    39,    40,    48,    51,    13,    11,    14,    48,
      53,    16,    14,    12,    31,    49,   111,    48,   113,    47,
     118,   116,    49,    24,    48,    55,    26,    24,    49,   150,
     161,    71,    96,    59,   107,   133,    97,    99,    80,    75,
     134,    -1,    -1,    -1,   100,    -1,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   163,    -1,
      -1,    -1,    -1,   168
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    15,    18,    20,    25,    27,    57,    58,    59,
      60,    67,    68,    70,    72,    73,    34,     3,     3,     4,
       5,     6,     7,    10,    17,    21,    23,    29,    32,    50,
      52,    75,    76,    78,    80,    81,    84,    87,    90,    93,
      97,    98,    99,   102,     3,    75,     3,     0,    58,    75,
      19,    50,    94,    80,    54,    75,    75,   100,    30,    22,
      77,     8,    79,    33,    35,    36,    37,    38,    39,    40,
      82,    83,    41,    42,    85,    86,    43,    44,    45,    88,
      89,    46,    52,    91,    48,    74,    34,    75,    75,    95,
      28,    51,    48,   101,    53,    58,    78,    80,    84,    87,
      90,    12,    24,    26,    28,    92,    75,    75,     7,    10,
      61,    47,    71,    48,    96,    51,    49,    75,    13,    69,
      77,    79,    85,    88,    91,    53,    74,     9,    17,    29,
      32,    62,    75,    11,    75,    75,   101,    58,    14,    91,
      16,    58,    96,    48,     3,     6,     9,    63,    14,    12,
      31,    49,    63,    75,    24,    64,    48,     3,     4,    65,
      26,    47,    66,    49,    65,    75,    48,    24,    49,    75,
      55
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    56,    57,    58,    58,    59,    59,    59,    59,    59,
      59,    60,    61,    61,    62,    62,    62,    62,    63,    63,
      63,    64,    64,    65,    65,    66,    66,    67,    68,    69,
      69,    70,    71,    71,    72,    73,    74,    74,    75,    76,
      77,    77,    78,    79,    79,    80,    80,    81,    82,    82,
      83,    83,    83,    83,    83,    83,    83,    84,    85,    85,
      86,    86,    87,    88,    88,    89,    89,    89,    90,    91,
      91,    91,    92,    92,    92,    92,    93,    93,    93,    93,
      93,    93,    93,    93,    93,    94,    94,    95,    95,    96,
      96,    97,    97,    97,    98,    98,    99,   100,   100,   101,
     101,   102
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     1,     1,
       1,    10,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     3,     0,     1,     1,     2,     0,     3,     6,     2,
       0,     8,     2,     0,     2,     3,     3,     0,     1,     2,
       3,     0,     2,     3,     0,     2,     1,     2,     2,     0,
       1,     1,     1,     1,     1,     1,     1,     2,     3,     0,
       1,     1,     2,     3,     0,     1,     1,     1,     2,     3,
       4,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     3,     1,     1,     3,     0,     2,     0,     3,
       0,     1,     1,     1,     1,     1,     3,     2,     0,     3,
       0,    18
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: statement_list  */
#line 76 "miniwall.y"
                                                                   { P(1); }
#line 1660 "miniwall.tab.c"
    break;

  case 3: /* statement_list: statement statement_list  */
#line 80 "miniwall.y"
                                                                   { P(2); }
#line 1666 "miniwall.tab.c"
    break;

  case 4: /* statement_list: %empty  */
#line 81 "miniwall.y"
                                                                   { P(3); }
#line 1672 "miniwall.tab.c"
    break;

  case 5: /* statement: rule_stmt  */
#line 85 "miniwall.y"
                                                                   { P(4); }
#line 1678 "miniwall.tab.c"
    break;

  case 6: /* statement: assign_stmt  */
#line 86 "miniwall.y"
                                                                   { P(5); }
#line 1684 "miniwall.tab.c"
    break;

  case 7: /* statement: if_stmt  */
#line 87 "miniwall.y"
                                                                   { P(6); }
#line 1690 "miniwall.tab.c"
    break;

  case 8: /* statement: for_stmt  */
#line 88 "miniwall.y"
                                                                   { P(7); }
#line 1696 "miniwall.tab.c"
    break;

  case 9: /* statement: input_stmt  */
#line 89 "miniwall.y"
                                                                   { P(8); }
#line 1702 "miniwall.tab.c"
    break;

  case 10: /* statement: print_stmt  */
#line 90 "miniwall.y"
                                                                   { P(9); }
#line 1708 "miniwall.tab.c"
    break;

  case 11: /* rule_stmt: "rule" IDENTIFIER "=" action protocol_spec "from" addr_spec "to" addr_spec port_opt  */
#line 94 "miniwall.y"
                                                                                          { P(10); }
#line 1714 "miniwall.tab.c"
    break;

  case 12: /* action: "allow"  */
#line 98 "miniwall.y"
                                                                   { P(11); }
#line 1720 "miniwall.tab.c"
    break;

  case 13: /* action: "deny"  */
#line 99 "miniwall.y"
                                                                   { P(12); }
#line 1726 "miniwall.tab.c"
    break;

  case 14: /* protocol_spec: "tcp"  */
#line 103 "miniwall.y"
                                                                   { P(13); }
#line 1732 "miniwall.tab.c"
    break;

  case 15: /* protocol_spec: "udp"  */
#line 104 "miniwall.y"
                                                                   { P(14); }
#line 1738 "miniwall.tab.c"
    break;

  case 16: /* protocol_spec: "icmp"  */
#line 105 "miniwall.y"
                                                                   { P(15); }
#line 1744 "miniwall.tab.c"
    break;

  case 17: /* protocol_spec: "any"  */
#line 106 "miniwall.y"
                                                                   { P(16); }
#line 1750 "miniwall.tab.c"
    break;

  case 18: /* addr_spec: ADDRESS  */
#line 110 "miniwall.y"
                                                                   { P(17); }
#line 1756 "miniwall.tab.c"
    break;

  case 19: /* addr_spec: IDENTIFIER  */
#line 111 "miniwall.y"
                                                                   { P(18); }
#line 1762 "miniwall.tab.c"
    break;

  case 20: /* addr_spec: "any"  */
#line 112 "miniwall.y"
                                                                   { P(19); }
#line 1768 "miniwall.tab.c"
    break;

  case 21: /* port_opt: "port" port_value port_range_opt  */
#line 116 "miniwall.y"
                                                                   { P(20); }
#line 1774 "miniwall.tab.c"
    break;

  case 22: /* port_opt: %empty  */
#line 117 "miniwall.y"
                                                                   { P(21); }
#line 1780 "miniwall.tab.c"
    break;

  case 23: /* port_value: NUMBER  */
#line 121 "miniwall.y"
                                                                   { P(22); }
#line 1786 "miniwall.tab.c"
    break;

  case 24: /* port_value: IDENTIFIER  */
#line 122 "miniwall.y"
                                                                   { P(23); }
#line 1792 "miniwall.tab.c"
    break;

  case 25: /* port_range_opt: ".." port_value  */
#line 126 "miniwall.y"
                                                                   { P(24); }
#line 1798 "miniwall.tab.c"
    break;

  case 26: /* port_range_opt: %empty  */
#line 127 "miniwall.y"
                                                                   { P(25); }
#line 1804 "miniwall.tab.c"
    break;

  case 27: /* assign_stmt: IDENTIFIER "=" expression  */
#line 131 "miniwall.y"
                                                                   { P(26); }
#line 1810 "miniwall.tab.c"
    break;

  case 28: /* if_stmt: "if" expression "then" statement_list else_part "end"  */
#line 135 "miniwall.y"
                                                                   { P(27); }
#line 1816 "miniwall.tab.c"
    break;

  case 29: /* else_part: "else" statement_list  */
#line 139 "miniwall.y"
                                                                   { P(28); }
#line 1822 "miniwall.tab.c"
    break;

  case 30: /* else_part: %empty  */
#line 140 "miniwall.y"
                                                                   { P(29); }
#line 1828 "miniwall.tab.c"
    break;

  case 31: /* for_stmt: "for" IDENTIFIER "in" expression range_opt "do" statement_list "end"  */
#line 144 "miniwall.y"
                                                                           { P(30); }
#line 1834 "miniwall.tab.c"
    break;

  case 32: /* range_opt: ".." expression  */
#line 148 "miniwall.y"
                                                                   { P(31); }
#line 1840 "miniwall.tab.c"
    break;

  case 33: /* range_opt: %empty  */
#line 149 "miniwall.y"
                                                                   { P(32); }
#line 1846 "miniwall.tab.c"
    break;

  case 34: /* input_stmt: "input" IDENTIFIER  */
#line 153 "miniwall.y"
                                                                   { P(33); }
#line 1852 "miniwall.tab.c"
    break;

  case 35: /* print_stmt: "print" expression print_tail  */
#line 157 "miniwall.y"
                                                                   { P(34); }
#line 1858 "miniwall.tab.c"
    break;

  case 36: /* print_tail: "," expression print_tail  */
#line 161 "miniwall.y"
                                                                   { P(35); }
#line 1864 "miniwall.tab.c"
    break;

  case 37: /* print_tail: %empty  */
#line 162 "miniwall.y"
                                                                   { P(36); }
#line 1870 "miniwall.tab.c"
    break;

  case 38: /* expression: or_expr  */
#line 166 "miniwall.y"
                                                                   { P(37); }
#line 1876 "miniwall.tab.c"
    break;

  case 39: /* or_expr: and_expr or_tail  */
#line 170 "miniwall.y"
                                                                   { P(38); }
#line 1882 "miniwall.tab.c"
    break;

  case 40: /* or_tail: "or" and_expr or_tail  */
#line 174 "miniwall.y"
                                                                   { P(39); }
#line 1888 "miniwall.tab.c"
    break;

  case 41: /* or_tail: %empty  */
#line 175 "miniwall.y"
                                                                   { P(40); }
#line 1894 "miniwall.tab.c"
    break;

  case 42: /* and_expr: not_expr and_tail  */
#line 179 "miniwall.y"
                                                                   { P(41); }
#line 1900 "miniwall.tab.c"
    break;

  case 43: /* and_tail: "and" not_expr and_tail  */
#line 183 "miniwall.y"
                                                                   { P(42); }
#line 1906 "miniwall.tab.c"
    break;

  case 44: /* and_tail: %empty  */
#line 184 "miniwall.y"
                                                                   { P(43); }
#line 1912 "miniwall.tab.c"
    break;

  case 45: /* not_expr: "not" not_expr  */
#line 188 "miniwall.y"
                                                                   { P(44); }
#line 1918 "miniwall.tab.c"
    break;

  case 46: /* not_expr: comparison  */
#line 189 "miniwall.y"
                                                                   { P(45); }
#line 1924 "miniwall.tab.c"
    break;

  case 47: /* comparison: arith_expr comparison_tail  */
#line 193 "miniwall.y"
                                                                   { P(46); }
#line 1930 "miniwall.tab.c"
    break;

  case 48: /* comparison_tail: comp_op arith_expr  */
#line 197 "miniwall.y"
                                                                   { P(47); }
#line 1936 "miniwall.tab.c"
    break;

  case 49: /* comparison_tail: %empty  */
#line 198 "miniwall.y"
                                                                   { P(48); }
#line 1942 "miniwall.tab.c"
    break;

  case 50: /* comp_op: "=="  */
#line 202 "miniwall.y"
                                                                   { P(49); }
#line 1948 "miniwall.tab.c"
    break;

  case 51: /* comp_op: "!="  */
#line 203 "miniwall.y"
                                                                   { P(50); }
#line 1954 "miniwall.tab.c"
    break;

  case 52: /* comp_op: "<"  */
#line 204 "miniwall.y"
                                                                   { P(51); }
#line 1960 "miniwall.tab.c"
    break;

  case 53: /* comp_op: ">"  */
#line 205 "miniwall.y"
                                                                   { P(52); }
#line 1966 "miniwall.tab.c"
    break;

  case 54: /* comp_op: "<="  */
#line 206 "miniwall.y"
                                                                   { P(53); }
#line 1972 "miniwall.tab.c"
    break;

  case 55: /* comp_op: ">="  */
#line 207 "miniwall.y"
                                                                   { P(54); }
#line 1978 "miniwall.tab.c"
    break;

  case 56: /* comp_op: "within"  */
#line 208 "miniwall.y"
                                                                   { P(55); }
#line 1984 "miniwall.tab.c"
    break;

  case 57: /* arith_expr: term arith_tail  */
#line 212 "miniwall.y"
                                                                   { P(56); }
#line 1990 "miniwall.tab.c"
    break;

  case 58: /* arith_tail: add_op term arith_tail  */
#line 216 "miniwall.y"
                                                                   { P(57); }
#line 1996 "miniwall.tab.c"
    break;

  case 59: /* arith_tail: %empty  */
#line 217 "miniwall.y"
                                                                   { P(58); }
#line 2002 "miniwall.tab.c"
    break;

  case 60: /* add_op: "+"  */
#line 221 "miniwall.y"
                                                                   { P(59); }
#line 2008 "miniwall.tab.c"
    break;

  case 61: /* add_op: "-"  */
#line 222 "miniwall.y"
                                                                   { P(60); }
#line 2014 "miniwall.tab.c"
    break;

  case 62: /* term: factor term_tail  */
#line 226 "miniwall.y"
                                                                   { P(61); }
#line 2020 "miniwall.tab.c"
    break;

  case 63: /* term_tail: mul_op factor term_tail  */
#line 230 "miniwall.y"
                                                                   { P(62); }
#line 2026 "miniwall.tab.c"
    break;

  case 64: /* term_tail: %empty  */
#line 231 "miniwall.y"
                                                                   { P(63); }
#line 2032 "miniwall.tab.c"
    break;

  case 65: /* mul_op: "*"  */
#line 235 "miniwall.y"
                                                                   { P(64); }
#line 2038 "miniwall.tab.c"
    break;

  case 66: /* mul_op: "/"  */
#line 236 "miniwall.y"
                                                                   { P(65); }
#line 2044 "miniwall.tab.c"
    break;

  case 67: /* mul_op: "%"  */
#line 237 "miniwall.y"
                                                                   { P(66); }
#line 2050 "miniwall.tab.c"
    break;

  case 68: /* factor: primary postfix_tail  */
#line 241 "miniwall.y"
                                                                   { P(67); }
#line 2056 "miniwall.tab.c"
    break;

  case 69: /* postfix_tail: "." field_name postfix_tail  */
#line 245 "miniwall.y"
                                                                   { P(68); }
#line 2062 "miniwall.tab.c"
    break;

  case 70: /* postfix_tail: "[" expression "]" postfix_tail  */
#line 246 "miniwall.y"
                                                                   { P(69); }
#line 2068 "miniwall.tab.c"
    break;

  case 71: /* postfix_tail: %empty  */
#line 247 "miniwall.y"
                                                                   { P(70); }
#line 2074 "miniwall.tab.c"
    break;

  case 72: /* field_name: "src"  */
#line 251 "miniwall.y"
                                                                   { P(71); }
#line 2080 "miniwall.tab.c"
    break;

  case 73: /* field_name: "dst"  */
#line 252 "miniwall.y"
                                                                   { P(72); }
#line 2086 "miniwall.tab.c"
    break;

  case 74: /* field_name: "proto"  */
#line 253 "miniwall.y"
                                                                   { P(73); }
#line 2092 "miniwall.tab.c"
    break;

  case 75: /* field_name: "port"  */
#line 254 "miniwall.y"
                                                                   { P(74); }
#line 2098 "miniwall.tab.c"
    break;

  case 76: /* primary: NUMBER  */
#line 258 "miniwall.y"
                                                                   { P(75); }
#line 2104 "miniwall.tab.c"
    break;

  case 77: /* primary: STRING  */
#line 259 "miniwall.y"
                                                                   { P(76); }
#line 2110 "miniwall.tab.c"
    break;

  case 78: /* primary: ADDRESS  */
#line 260 "miniwall.y"
                                                                   { P(77); }
#line 2116 "miniwall.tab.c"
    break;

  case 79: /* primary: protocol_name  */
#line 261 "miniwall.y"
                                                                   { P(78); }
#line 2122 "miniwall.tab.c"
    break;

  case 80: /* primary: verdict  */
#line 262 "miniwall.y"
                                                                   { P(79); }
#line 2128 "miniwall.tab.c"
    break;

  case 81: /* primary: IDENTIFIER call_opt  */
#line 263 "miniwall.y"
                                                                   { P(80); }
#line 2134 "miniwall.tab.c"
    break;

  case 82: /* primary: "(" expression ")"  */
#line 264 "miniwall.y"
                                                                   { P(81); }
#line 2140 "miniwall.tab.c"
    break;

  case 83: /* primary: list_literal  */
#line 265 "miniwall.y"
                                                                   { P(82); }
#line 2146 "miniwall.tab.c"
    break;

  case 84: /* primary: packet_literal  */
#line 266 "miniwall.y"
                                                                   { P(83); }
#line 2152 "miniwall.tab.c"
    break;

  case 85: /* call_opt: "(" argument_list ")"  */
#line 270 "miniwall.y"
                                                                   { P(84); }
#line 2158 "miniwall.tab.c"
    break;

  case 86: /* call_opt: %empty  */
#line 271 "miniwall.y"
                                                                   { P(85); }
#line 2164 "miniwall.tab.c"
    break;

  case 87: /* argument_list: expression argument_tail  */
#line 275 "miniwall.y"
                                                                   { P(86); }
#line 2170 "miniwall.tab.c"
    break;

  case 88: /* argument_list: %empty  */
#line 276 "miniwall.y"
                                                                   { P(87); }
#line 2176 "miniwall.tab.c"
    break;

  case 89: /* argument_tail: "," expression argument_tail  */
#line 280 "miniwall.y"
                                                                   { P(88); }
#line 2182 "miniwall.tab.c"
    break;

  case 90: /* argument_tail: %empty  */
#line 281 "miniwall.y"
                                                                   { P(89); }
#line 2188 "miniwall.tab.c"
    break;

  case 91: /* protocol_name: "tcp"  */
#line 285 "miniwall.y"
                                                                   { P(90); }
#line 2194 "miniwall.tab.c"
    break;

  case 92: /* protocol_name: "udp"  */
#line 286 "miniwall.y"
                                                                   { P(91); }
#line 2200 "miniwall.tab.c"
    break;

  case 93: /* protocol_name: "icmp"  */
#line 287 "miniwall.y"
                                                                   { P(92); }
#line 2206 "miniwall.tab.c"
    break;

  case 94: /* verdict: "allow"  */
#line 291 "miniwall.y"
                                                                   { P(93); }
#line 2212 "miniwall.tab.c"
    break;

  case 95: /* verdict: "deny"  */
#line 292 "miniwall.y"
                                                                   { P(94); }
#line 2218 "miniwall.tab.c"
    break;

  case 96: /* list_literal: "[" element_list "]"  */
#line 296 "miniwall.y"
                                                                   { P(95); }
#line 2224 "miniwall.tab.c"
    break;

  case 97: /* element_list: expression element_tail  */
#line 300 "miniwall.y"
                                                                   { P(96); }
#line 2230 "miniwall.tab.c"
    break;

  case 98: /* element_list: %empty  */
#line 301 "miniwall.y"
                                                                   { P(97); }
#line 2236 "miniwall.tab.c"
    break;

  case 99: /* element_tail: "," expression element_tail  */
#line 305 "miniwall.y"
                                                                   { P(98); }
#line 2242 "miniwall.tab.c"
    break;

  case 100: /* element_tail: %empty  */
#line 306 "miniwall.y"
                                                                   { P(99); }
#line 2248 "miniwall.tab.c"
    break;

  case 101: /* packet_literal: "packet" "{" "src" ":" expression "," "dst" ":" expression "," "proto" ":" expression "," "port" ":" expression "}"  */
#line 310 "miniwall.y"
                                                                                                                          { P(100); }
#line 2254 "miniwall.tab.c"
    break;


#line 2258 "miniwall.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 312 "miniwall.y"


// called by the parser when it cannot go on
void yyerror(const char *msg) {
    syntax_error(msg);
}
