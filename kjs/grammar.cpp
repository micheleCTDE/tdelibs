/* A Bison parser, made by GNU Bison 2.1.  */

/* Skeleton parser for Yacc-like parsing with Bison,
   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, when this file is copied by Bison into a
   Bison output file, you may use that output file without restriction.
   This special exception was added by the Free Software Foundation
   in version 1.24 of Bison.  */

/* Written by Richard Stallman by simplifying the original so called
   ``semantic'' parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 1

/* Substitute the variable and function names.  */
#define yyparse kjsyyparse
#define yylex   kjsyylex
#define yyerror kjsyyerror
#define yylval  kjsyylval
#define yychar  kjsyychar
#define yydebug kjsyydebug
#define yynerrs kjsyynerrs
#define yylloc kjsyylloc

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     NULLTOKEN = 258,
     TRUETOKEN = 259,
     FALSETOKEN = 260,
     STRING = 261,
     NUMBER = 262,
     BREAK = 263,
     CASE = 264,
     DEFAULT = 265,
     FOR = 266,
     NEW = 267,
     VAR = 268,
     CONST = 269,
     CONTINUE = 270,
     FUNCTION = 271,
     RETURN = 272,
     VOID = 273,
     DELETE = 274,
     IF = 275,
     THIS = 276,
     DO = 277,
     WHILE = 278,
     ELSE = 279,
     IN = 280,
     INSTANCEOF = 281,
     TYPEOF = 282,
     SWITCH = 283,
     WITH = 284,
     RESERVED = 285,
     THROW = 286,
     TRY = 287,
     CATCH = 288,
     FINALLY = 289,
     DEBUGGER = 290,
     EQEQ = 291,
     NE = 292,
     STREQ = 293,
     STRNEQ = 294,
     LE = 295,
     GE = 296,
     OR = 297,
     AND = 298,
     PLUSPLUS = 299,
     MINUSMINUS = 300,
     LSHIFT = 301,
     RSHIFT = 302,
     URSHIFT = 303,
     PLUSEQUAL = 304,
     MINUSEQUAL = 305,
     MULTEQUAL = 306,
     DIVEQUAL = 307,
     LSHIFTEQUAL = 308,
     RSHIFTEQUAL = 309,
     URSHIFTEQUAL = 310,
     ANDEQUAL = 311,
     MODEQUAL = 312,
     XOREQUAL = 313,
     OREQUAL = 314,
     ARROW = 315,
     ARROWLPAREN = 316,
     ARROWLBRACE = 317,
     OPTIONALCHAIN = 318,
     IDENT = 319,
     FUNCEXPRIDENT = 320,
     AUTOPLUSPLUS = 321,
     AUTOMINUSMINUS = 322
   };
#endif
/* Tokens.  */
#define NULLTOKEN 258
#define TRUETOKEN 259
#define FALSETOKEN 260
#define STRING 261
#define NUMBER 262
#define BREAK 263
#define CASE 264
#define DEFAULT 265
#define FOR 266
#define NEW 267
#define VAR 268
#define CONST 269
#define CONTINUE 270
#define FUNCTION 271
#define RETURN 272
#define VOID 273
#define DELETE 274
#define IF 275
#define THIS 276
#define DO 277
#define WHILE 278
#define ELSE 279
#define IN 280
#define INSTANCEOF 281
#define TYPEOF 282
#define SWITCH 283
#define WITH 284
#define RESERVED 285
#define THROW 286
#define TRY 287
#define CATCH 288
#define FINALLY 289
#define DEBUGGER 290
#define EQEQ 291
#define NE 292
#define STREQ 293
#define STRNEQ 294
#define LE 295
#define GE 296
#define OR 297
#define AND 298
#define PLUSPLUS 299
#define MINUSMINUS 300
#define LSHIFT 301
#define RSHIFT 302
#define URSHIFT 303
#define PLUSEQUAL 304
#define MINUSEQUAL 305
#define MULTEQUAL 306
#define DIVEQUAL 307
#define LSHIFTEQUAL 308
#define RSHIFTEQUAL 309
#define URSHIFTEQUAL 310
#define ANDEQUAL 311
#define MODEQUAL 312
#define XOREQUAL 313
#define OREQUAL 314
#define ARROW 315
#define ARROWLPAREN 316
#define ARROWLBRACE 317
#define OPTIONALCHAIN 318
#define IDENT 319
#define FUNCEXPRIDENT 320
#define AUTOPLUSPLUS 321
#define AUTOMINUSMINUS 322




/* Copy the first part of user declarations.  */
#line 1 "grammar.y"


/*
 *  This file is part of the KDE libraries
 *  Copyright (C) 1999-2000 Harri Porten (porten@kde.org)
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 *
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif
#include <string.h>
#include <stdlib.h>
#include "value.h"
#include "object.h"
#include "types.h"
#include "interpreter.h"
#include "nodes.h"
#include "lexer.h"
#include "internal.h"

/* default values for bison */
#define YYDEBUG 0
#ifdef YYMAXDEPTH
#undef YYMAXDEPTH
#endif
#define YYERROR_VERBOSE
#define DBG(l, s, e) { l->setLoc(s.first_line, e.last_line, Parser::source); } // location

extern int yylex();
static int yyerror (const char *);
static bool automatic();

using namespace KJS;



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined (YYSTYPE) && ! defined (YYSTYPE_IS_DECLARED)
#line 52 "grammar.y"
typedef union YYSTYPE {
  int                 ival;
  double              dval;
  UString             *ustr;
  Identifier          *ident;
  Node                *node;
  StatementNode       *stat;
  ParameterNode       *param;
  FunctionBodyNode    *body;
  FuncDeclNode        *func;
  FunctionBodyNode    *prog;
  AssignExprNode      *init;
  SourceElementsNode  *srcs;
  StatListNode        *slist;
  ArgumentsNode       *args;
  ArgumentListNode    *alist;
  VarDeclNode         *decl;
  VarDeclListNode     *vlist;
  CaseBlockNode       *cblk;
  ClauseListNode      *clist;
  CaseClauseNode      *ccl;
  ElementNode         *elm;
  Operator            op;
  PropertyValueNode   *plist;
  PropertyNode        *pnode;
  CatchNode           *cnode;
  FinallyNode         *fnode;
} YYSTYPE;
/* Line 191 of yacc.c.  */
#line 307 "grammar.tab.c"
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

#if ! defined (YYLTYPE) && ! defined (YYLTYPE_IS_DECLARED)
typedef struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
} YYLTYPE;
# define yyltype YYLTYPE /* obsolescent; will be withdrawn */
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


/* Copy the second part of user declarations.  */


/* Line 219 of yacc.c.  */
#line 331 "grammar.tab.c"

#if ! defined (YYSIZE_T) && defined (__SIZE_TYPE__)
# define YYSIZE_T __SIZE_TYPE__
#endif
#if ! defined (YYSIZE_T) && defined (size_t)
# define YYSIZE_T size_t
#endif
#if ! defined (YYSIZE_T) && (defined (__STDC__) || defined (__cplusplus))
# include <stddef.h> /* INFRINGES ON USER NAME SPACE */
# define YYSIZE_T size_t
#endif
#if ! defined (YYSIZE_T)
# define YYSIZE_T unsigned int
#endif

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

#if ! defined (yyoverflow) || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if defined (__STDC__) || defined (__cplusplus)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     define YYINCLUDED_STDLIB_H
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning. */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2005 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM ((YYSIZE_T) -1)
#  endif
#  ifdef __cplusplus
extern "C" {
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if (! defined (malloc) && ! defined (YYINCLUDED_STDLIB_H) \
	&& (defined (__STDC__) || defined (__cplusplus)))
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if (! defined (free) && ! defined (YYINCLUDED_STDLIB_H) \
	&& (defined (__STDC__) || defined (__cplusplus)))
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifdef __cplusplus
}
#  endif
# endif
#endif /* ! defined (yyoverflow) || YYERROR_VERBOSE */


#if (! defined (yyoverflow) \
     && (! defined (__cplusplus) \
	 || (defined (YYLTYPE_IS_TRIVIAL) && YYLTYPE_IS_TRIVIAL \
             && defined (YYSTYPE_IS_TRIVIAL) && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  short int yyss;
  YYSTYPE yyvs;
    YYLTYPE yyls;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (short int) + sizeof (YYSTYPE) + sizeof (YYLTYPE))	\
      + 2 * YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined (__GNUC__) && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (0)
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (0)

#endif

#if defined (__STDC__) || defined (__cplusplus)
   typedef signed char yysigned_char;
#else
   typedef short int yysigned_char;
#endif

/* YYFINAL -- State number of the termination state. */
#define YYFINAL  209
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1799

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  92
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  73
/* YYNRULES -- Number of rules. */
#define YYNRULES  229
/* YYNRULES -- Number of states. */
#define YYNSTATES  415

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   322

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    81,     2,     2,     2,    83,    86,     2,
      69,    70,    82,    78,    73,    79,    77,    68,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    76,    91,
      84,    90,    85,    89,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    74,     2,    75,    87,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    71,    88,    72,    80,     2,     2,     2,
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
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const unsigned short int yyprhs[] =
{
       0,     0,     3,     5,     7,     9,    11,    13,    15,    17,
      19,    21,    23,    25,    29,    32,    36,    41,    45,    49,
      55,    58,    63,    64,    66,    68,    71,    75,    81,    83,
      85,    87,    89,    91,    96,   100,   104,   106,   109,   112,
     115,   120,   124,   128,   132,   136,   140,   144,   148,   151,
     155,   158,   162,   164,   168,   170,   172,   174,   176,   179,
     182,   184,   187,   190,   193,   196,   199,   202,   205,   208,
     211,   214,   217,   219,   223,   227,   231,   233,   237,   241,
     243,   247,   251,   255,   257,   261,   265,   269,   273,   277,
     281,   283,   287,   291,   295,   299,   301,   305,   307,   311,
     313,   317,   319,   323,   325,   329,   331,   337,   339,   341,
     345,   347,   349,   351,   353,   355,   357,   359,   361,   363,
     365,   367,   369,   371,   375,   377,   379,   381,   383,   385,
     387,   389,   391,   393,   395,   397,   399,   401,   403,   405,
     407,   410,   414,   416,   419,   423,   427,   429,   433,   435,
     438,   442,   446,   448,   452,   454,   457,   460,   462,   465,
     468,   474,   482,   489,   495,   505,   516,   524,   533,   543,
     544,   546,   549,   552,   556,   560,   563,   566,   570,   574,
     577,   580,   584,   588,   594,   600,   604,   610,   611,   613,
     615,   618,   622,   627,   630,   634,   638,   642,   646,   650,
     654,   659,   662,   665,   671,   674,   677,   679,   682,   688,
     695,   700,   706,   712,   719,   723,   728,   734,   737,   741,
     743,   745,   749,   752,   756,   757,   759,   761,   764,   766
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short int yyrhs[] =
{
     162,     0,    -1,     3,    -1,     4,    -1,     5,    -1,     7,
      -1,     6,    -1,    68,    -1,    52,    -1,    21,    -1,    64,
      -1,    93,    -1,    95,    -1,    69,   123,    70,    -1,    71,
      72,    -1,    71,    99,    72,    -1,    71,    99,    73,    72,
      -1,    74,    97,    75,    -1,    74,    96,    75,    -1,    74,
      96,    73,    97,    75,    -1,    97,   121,    -1,    96,    73,
      97,   121,    -1,    -1,    98,    -1,    73,    -1,    98,    73,
      -1,   100,    76,   121,    -1,    99,    73,   100,    76,   121,
      -1,    64,    -1,     6,    -1,     7,    -1,    94,    -1,   157,
      -1,   101,    74,   123,    75,    -1,   101,    77,    64,    -1,
      12,   101,   105,    -1,   101,    -1,    12,   102,    -1,   101,
     105,    -1,   103,   105,    -1,   103,    74,   123,    75,    -1,
     103,    77,    64,    -1,   101,    63,    64,    -1,   103,    63,
      64,    -1,   101,    63,   105,    -1,   103,    63,   105,    -1,
     104,    77,    64,    -1,   104,    63,    64,    -1,   104,   105,
      -1,   104,    63,   105,    -1,    69,    70,    -1,    69,   106,
      70,    -1,   121,    -1,   106,    73,   121,    -1,   102,    -1,
     103,    -1,   104,    -1,   107,    -1,   107,    44,    -1,   107,
      45,    -1,   108,    -1,    19,   109,    -1,    18,   109,    -1,
      27,   109,    -1,    44,   109,    -1,    66,   109,    -1,    45,
     109,    -1,    67,   109,    -1,    78,   109,    -1,    79,   109,
      -1,    80,   109,    -1,    81,   109,    -1,   109,    -1,   110,
      82,   109,    -1,   110,    68,   109,    -1,   110,    83,   109,
      -1,   110,    -1,   111,    78,   110,    -1,   111,    79,   110,
      -1,   111,    -1,   112,    46,   111,    -1,   112,    47,   111,
      -1,   112,    48,   111,    -1,   112,    -1,   113,    84,   112,
      -1,   113,    85,   112,    -1,   113,    40,   112,    -1,   113,
      41,   112,    -1,   113,    26,   112,    -1,   113,    25,   112,
      -1,   113,    -1,   114,    36,   113,    -1,   114,    37,   113,
      -1,   114,    38,   113,    -1,   114,    39,   113,    -1,   114,
      -1,   115,    86,   114,    -1,   115,    -1,   116,    87,   115,
      -1,   116,    -1,   117,    88,   116,    -1,   117,    -1,   118,
      43,   117,    -1,   118,    -1,   119,    42,   118,    -1,   119,
      -1,   119,    89,   121,    76,   121,    -1,   120,    -1,   158,
      -1,   107,   122,   121,    -1,    90,    -1,    49,    -1,    50,
      -1,    51,    -1,    52,    -1,    53,    -1,    54,    -1,    55,
      -1,    56,    -1,    58,    -1,    59,    -1,    57,    -1,   121,
      -1,   123,    73,   121,    -1,   125,    -1,   127,    -1,   130,
      -1,   134,    -1,   135,    -1,   136,    -1,   137,    -1,   139,
      -1,   140,    -1,   141,    -1,   142,    -1,   143,    -1,   149,
      -1,   150,    -1,   151,    -1,   152,    -1,    71,    72,    -1,
      71,   163,    72,    -1,   124,    -1,   126,   124,    -1,    13,
     128,    91,    -1,    13,   128,     1,    -1,   129,    -1,   128,
      73,   129,    -1,    64,    -1,    64,   133,    -1,    14,   131,
      91,    -1,    14,   131,     1,    -1,   132,    -1,   131,    73,
     129,    -1,    64,    -1,    64,   133,    -1,    90,   121,    -1,
      91,    -1,   123,    91,    -1,   123,     1,    -1,    20,    69,
     123,    70,   124,    -1,    20,    69,   123,    70,   124,    24,
     124,    -1,    22,   124,    23,    69,   123,    70,    -1,    23,
      69,   123,    70,   124,    -1,    11,    69,   138,    91,   138,
      91,   138,    70,   124,    -1,    11,    69,    13,   128,    91,
     138,    91,   138,    70,   124,    -1,    11,    69,   107,    25,
     123,    70,   124,    -1,    11,    69,    13,    64,    25,   123,
      70,   124,    -1,    11,    69,    13,    64,   133,    25,   123,
      70,   124,    -1,    -1,   123,    -1,    15,    91,    -1,    15,
       1,    -1,    15,    64,    91,    -1,    15,    64,     1,    -1,
       8,    91,    -1,     8,     1,    -1,     8,    64,    91,    -1,
       8,    64,     1,    -1,    17,    91,    -1,    17,     1,    -1,
      17,   123,    91,    -1,    17,   123,     1,    -1,    29,    69,
     123,    70,   124,    -1,    28,    69,   123,    70,   144,    -1,
      71,   145,    72,    -1,    71,   145,   148,   145,    72,    -1,
      -1,   146,    -1,   147,    -1,   146,   147,    -1,     9,   123,
      76,    -1,     9,   123,    76,   126,    -1,    10,    76,    -1,
      10,    76,   126,    -1,    64,    76,   124,    -1,    31,   123,
      91,    -1,    31,   123,     1,    -1,    32,   125,   153,    -1,
      32,   125,   154,    -1,    32,   125,   153,   154,    -1,    35,
      91,    -1,    35,     1,    -1,    33,    69,    64,    70,   125,
      -1,    33,   125,    -1,    34,   125,    -1,   156,    -1,    18,
     156,    -1,    16,    64,    69,    70,   161,    -1,    16,    64,
      69,   160,    70,   161,    -1,    16,    69,    70,   161,    -1,
      16,    69,   160,    70,   161,    -1,    16,    65,    69,    70,
     161,    -1,    16,    65,    69,   160,    70,   161,    -1,    64,
      60,   159,    -1,    61,    70,    60,   159,    -1,    61,   160,
      70,    60,   159,    -1,    62,    72,    -1,    62,   163,    72,
      -1,   121,    -1,    64,    -1,   160,    73,    64,    -1,    71,
      72,    -1,    71,   163,    72,    -1,    -1,   163,    -1,   164,
      -1,   163,   164,    -1,   124,    -1,   155,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short int yyrline[] =
{
       0,   170,   170,   171,   172,   173,   174,   175,   178,   185,
     186,   187,   188,   189,   190,   191,   192,   196,   197,   198,
     202,   203,   208,   209,   213,   214,   218,   219,   224,   225,
     226,   230,   231,   232,   233,   234,   238,   239,   243,   244,
     245,   246,   250,   251,   252,   254,   256,   257,   259,   260,
     265,   266,   270,   271,   275,   276,   277,   281,   282,   283,
     287,   288,   289,   290,   291,   292,   293,   294,   295,   296,
     297,   298,   302,   303,   304,   305,   309,   310,   311,   315,
     316,   317,   318,   322,   323,   325,   327,   329,   331,   333,
     338,   339,   340,   341,   342,   346,   347,   351,   352,   356,
     357,   361,   362,   367,   368,   373,   374,   379,   380,   381,
     386,   387,   388,   389,   390,   391,   392,   393,   394,   395,
     396,   397,   401,   402,   406,   407,   408,   409,   410,   411,
     412,   413,   414,   415,   416,   417,   418,   419,   420,   421,
     425,   426,   430,   431,   435,   437,   447,   448,   453,   454,
     458,   460,   470,   471,   476,   477,   481,   485,   489,   491,
     499,   500,   505,   506,   507,   510,   513,   516,   519,   525,
     526,   530,   531,   535,   536,   543,   544,   548,   549,   557,
     558,   562,   563,   571,   576,   581,   582,   587,   588,   592,
     593,   597,   598,   602,   603,   607,   612,   613,   620,   621,
     622,   626,   627,   636,   638,   643,   647,   649,   653,   654,
     659,   661,   663,   665,   670,   672,   674,   679,   681,   684,
     693,   694,   698,   700,   705,   708,   713,   714,   718,   719
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals. */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "NULLTOKEN", "TRUETOKEN", "FALSETOKEN",
  "STRING", "NUMBER", "BREAK", "CASE", "DEFAULT", "FOR", "NEW", "VAR",
  "CONST", "CONTINUE", "FUNCTION", "RETURN", "VOID", "DELETE", "IF",
  "THIS", "DO", "WHILE", "ELSE", "IN", "INSTANCEOF", "TYPEOF", "SWITCH",
  "WITH", "RESERVED", "THROW", "TRY", "CATCH", "FINALLY", "DEBUGGER",
  "EQEQ", "NE", "STREQ", "STRNEQ", "LE", "GE", "OR", "AND", "PLUSPLUS",
  "MINUSMINUS", "LSHIFT", "RSHIFT", "URSHIFT", "PLUSEQUAL", "MINUSEQUAL",
  "MULTEQUAL", "DIVEQUAL", "LSHIFTEQUAL", "RSHIFTEQUAL", "URSHIFTEQUAL",
  "ANDEQUAL", "MODEQUAL", "XOREQUAL", "OREQUAL", "ARROW", "ARROWLPAREN",
  "ARROWLBRACE", "OPTIONALCHAIN", "IDENT", "FUNCEXPRIDENT", "AUTOPLUSPLUS",
  "AUTOMINUSMINUS", "'/'", "'('", "')'", "'{'", "'}'", "','", "'['", "']'",
  "':'", "'.'", "'+'", "'-'", "'~'", "'!'", "'*'", "'%'", "'<'", "'>'",
  "'&'", "'^'", "'|'", "'?'", "'='", "';'", "$accept", "Literal",
  "PrimaryExpr", "ArrayLiteral", "ElementList", "ElisionOpt", "Elision",
  "PropertyNameAndValueList", "PropertyName", "MemberExpr", "NewExpr",
  "CallExpr", "OptionalChainExpr", "Arguments", "ArgumentList",
  "LeftHandSideExpr", "PostfixExpr", "UnaryExpr", "MultiplicativeExpr",
  "AdditiveExpr", "ShiftExpr", "RelationalExpr", "EqualityExpr",
  "BitwiseANDExpr", "BitwiseXORExpr", "BitwiseORExpr", "LogicalANDExpr",
  "LogicalORExpr", "ConditionalExpr", "AssignmentExpr",
  "AssignmentOperator", "Expr", "Statement", "Block", "StatementList",
  "VariableStatement", "VariableDeclarationList", "VariableDeclaration",
  "ConstStatement", "ConstDeclarationList", "ConstDeclaration",
  "Initializer", "EmptyStatement", "ExprStatement", "IfStatement",
  "IterationStatement", "ExprOpt", "ContinueStatement", "BreakStatement",
  "ReturnStatement", "WithStatement", "SwitchStatement", "CaseBlock",
  "CaseClausesOpt", "CaseClauses", "CaseClause", "DefaultClause",
  "LabelledStatement", "ThrowStatement", "TryStatement",
  "DebuggerStatement", "Catch", "Finally", "FunctionDeclaration",
  "FunctionDeclarationInternal", "FunctionExpr", "ArrowFunction",
  "ArrowBody", "FormalParameterList", "FunctionBody", "Program",
  "SourceElements", "SourceElement", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const unsigned short int yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,    47,    40,
      41,   123,   125,    44,    91,    93,    58,    46,    43,    45,
     126,    33,    42,    37,    60,    62,    38,    94,   124,    63,
      61,    59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned char yyr1[] =
{
       0,    92,    93,    93,    93,    93,    93,    93,    93,    94,
      94,    94,    94,    94,    94,    94,    94,    95,    95,    95,
      96,    96,    97,    97,    98,    98,    99,    99,   100,   100,
     100,   101,   101,   101,   101,   101,   102,   102,   103,   103,
     103,   103,   104,   104,   104,   104,   104,   104,   104,   104,
     105,   105,   106,   106,   107,   107,   107,   108,   108,   108,
     109,   109,   109,   109,   109,   109,   109,   109,   109,   109,
     109,   109,   110,   110,   110,   110,   111,   111,   111,   112,
     112,   112,   112,   113,   113,   113,   113,   113,   113,   113,
     114,   114,   114,   114,   114,   115,   115,   116,   116,   117,
     117,   118,   118,   119,   119,   120,   120,   121,   121,   121,
     122,   122,   122,   122,   122,   122,   122,   122,   122,   122,
     122,   122,   123,   123,   124,   124,   124,   124,   124,   124,
     124,   124,   124,   124,   124,   124,   124,   124,   124,   124,
     125,   125,   126,   126,   127,   127,   128,   128,   129,   129,
     130,   130,   131,   131,   132,   132,   133,   134,   135,   135,
     136,   136,   137,   137,   137,   137,   137,   137,   137,   138,
     138,   139,   139,   139,   139,   140,   140,   140,   140,   141,
     141,   141,   141,   142,   143,   144,   144,   145,   145,   146,
     146,   147,   147,   148,   148,   149,   150,   150,   151,   151,
     151,   152,   152,   153,   153,   154,   155,   155,   156,   156,
     157,   157,   157,   157,   158,   158,   158,   159,   159,   159,
     160,   160,   161,   161,   162,   162,   163,   163,   164,   164
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     2,     3,     4,     3,     3,     5,
       2,     4,     0,     1,     1,     2,     3,     5,     1,     1,
       1,     1,     1,     4,     3,     3,     1,     2,     2,     2,
       4,     3,     3,     3,     3,     3,     3,     3,     2,     3,
       2,     3,     1,     3,     1,     1,     1,     1,     2,     2,
       1,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     1,     3,     3,     3,     1,     3,     3,     1,
       3,     3,     3,     1,     3,     3,     3,     3,     3,     3,
       1,     3,     3,     3,     3,     1,     3,     1,     3,     1,
       3,     1,     3,     1,     3,     1,     5,     1,     1,     3,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     3,     1,     2,     3,     3,     1,     3,     1,     2,
       3,     3,     1,     3,     1,     2,     2,     1,     2,     2,
       5,     7,     6,     5,     9,    10,     7,     8,     9,     0,
       1,     2,     2,     3,     3,     2,     2,     3,     3,     2,
       2,     3,     3,     5,     5,     3,     5,     0,     1,     1,
       2,     3,     4,     2,     3,     3,     3,     3,     3,     3,
       4,     2,     2,     5,     2,     2,     1,     2,     5,     6,
       4,     5,     5,     6,     3,     4,     5,     2,     3,     1,
       1,     3,     2,     3,     0,     1,     1,     2,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned char yydefact[] =
{
     224,     2,     3,     4,     6,     5,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     9,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     8,     0,
      10,     0,     0,     7,     0,     0,    22,     0,     0,     0,
       0,   157,    11,    31,    12,    36,    54,    55,    56,    57,
      60,    72,    76,    79,    83,    90,    95,    97,    99,   101,
     103,   105,   107,   122,     0,   228,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   229,   206,    32,   108,     0,   225,   226,   176,
       0,   175,   169,     0,    10,     0,    36,    37,   148,     0,
     146,   154,     0,   152,   172,     0,   171,     0,     0,     0,
     180,     0,    10,   179,     0,    57,    62,   207,    61,     0,
       0,     0,    63,     0,     0,     0,     0,     0,   202,   201,
      64,    66,   220,     0,     0,     0,     0,    65,    67,     0,
       6,     5,    10,    14,     0,     0,     0,    24,     0,     0,
      23,    68,    69,    70,    71,     0,     0,     0,     0,    38,
       0,     0,     0,    39,     0,     0,    48,    58,    59,   111,
     112,   113,   114,   115,   116,   117,   118,   121,   119,   120,
     110,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   159,     0,   158,     1,
     227,   178,   177,     0,    57,   170,     0,    29,    30,    28,
      14,    35,     0,   149,   145,     0,   144,   155,   151,     0,
     150,   174,   173,     0,     0,     0,     0,   182,   181,     0,
       0,     0,     0,     0,   197,   196,   140,     0,     0,   198,
     199,     0,     0,     0,     0,   219,   214,   195,    13,    15,
       0,     0,   141,    22,    18,    17,    20,    25,    42,    44,
      50,     0,    52,     0,    34,    43,    45,     0,    41,    47,
      49,    46,   109,    74,    73,    75,    77,    78,    80,    81,
      82,    89,    88,    86,    87,    84,    85,    91,    92,    93,
      94,    96,    98,   100,   102,   104,     0,   123,   148,     0,
       0,   169,   156,   147,   153,     0,     0,     0,     0,     0,
     210,     0,     0,     0,     0,     0,     0,     0,   204,   205,
     200,   215,     0,   221,   217,     0,    16,     0,    26,     0,
      51,     0,    33,    40,     0,     0,   149,   169,     0,     0,
     208,     0,   212,     0,   222,     0,   211,   160,     0,   163,
     187,   184,   183,     0,   216,   218,     0,    19,    21,    53,
     106,     0,     0,     0,     0,   169,   209,   213,   223,     0,
     162,     0,     0,   188,   189,     0,    27,     0,     0,   169,
     166,     0,   161,     0,     0,   185,   187,   190,   203,   167,
       0,     0,     0,   191,   193,     0,   168,     0,   164,   142,
     192,   194,   186,   165,   143
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short int yydefgoto[] =
{
      -1,    42,    43,    44,   148,   149,   150,   144,   145,    45,
      46,    47,    48,   159,   271,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
     181,    64,    65,    66,   410,    67,    99,   100,    68,   102,
     103,   223,    69,    70,    71,    72,   216,    73,    74,    75,
      76,    77,   361,   382,   383,   384,   396,    78,    79,    80,
      81,   249,   250,    82,    83,    84,    85,   256,   134,   320,
      86,   146,    88
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -278
static const short int yypact[] =
{
    1041,  -278,  -278,  -278,  -278,  -278,    14,    27,   241,   -25,
      -7,    19,    85,   393,  1639,  1718,    34,  -278,  1122,    48,
    1718,    59,    67,  1560,    88,    24,  1718,  1718,  -278,   -14,
     -15,  1718,  1718,  -278,  1560,   474,    69,  1718,  1718,  1718,
    1718,  -278,  -278,  -278,  -278,   164,  -278,   196,    60,   274,
    -278,  -278,    12,   152,   311,   120,   138,    87,    66,   130,
     181,   -21,  -278,  -278,     6,  -278,  -278,  -278,  -278,  -278,
    -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,
    -278,  -278,  -278,  -278,  -278,  -278,   240,  1041,  -278,  -278,
      29,  -278,   216,    20,  -278,    36,   189,  -278,   166,     8,
    -278,   166,    11,  -278,  -278,    31,  -278,   200,   212,   -12,
    -278,  1718,   226,  -278,    13,   277,  -278,  -278,  -278,  1560,
     275,  1560,  -278,  1560,  1560,    28,   555,   217,  -278,  -278,
    -278,  -278,  -278,   243,   -24,  1244,  1122,  -278,  -278,    54,
     231,   235,   -15,  1211,   301,   268,   636,  -278,    -6,  1323,
     282,  -278,  -278,  -278,  -278,   137,  1402,  1560,   252,  -278,
     143,  1560,   296,  -278,   185,   313,  -278,  -278,  -278,  -278,
    -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,  -278,
    -278,  1560,  1718,  1718,  1718,  1718,  1718,  1718,  1718,  1718,
    1718,  1718,  1718,  1718,  1718,  1718,  1718,  1718,  1718,  1718,
    1718,  1718,  1718,  1718,  1718,  1560,  -278,  1560,  -278,  -278,
    -278,  -278,  -278,   314,   113,   307,   290,  -278,  -278,  -278,
    -278,  -278,  1560,  -278,  -278,   -25,  -278,  -278,  -278,   -25,
    -278,  -278,  -278,    23,    71,   312,    82,  -278,  -278,   169,
     318,   194,   201,   205,  -278,  -278,  -278,   139,    88,   354,
    -278,  1244,   330,   327,   717,  -278,  -278,  -278,  -278,  -278,
      84,  1560,  -278,    69,  -278,  -278,  -278,  -278,  -278,  -278,
    -278,   206,  -278,   261,  -278,  -278,  -278,   297,  -278,  -278,
    -278,  -278,  -278,  -278,  -278,  -278,    12,    12,   152,   152,
     152,   311,   311,   311,   311,   311,   311,   120,   120,   120,
     120,   138,    87,    66,   130,   181,   319,  -278,    16,   -36,
    1560,  1560,  -278,  -278,  -278,   312,   218,   312,   219,   798,
    -278,   312,  1122,  1560,  1122,   331,  1122,   337,  -278,  -278,
    -278,  -278,  1244,  -278,  -278,   879,  -278,   328,  -278,  1481,
    -278,  1560,  -278,  -278,  1560,  1560,   378,  1560,   229,   315,
    -278,   312,  -278,   312,  -278,   960,  -278,   383,   244,  -278,
     399,  -278,  -278,   340,  -278,  -278,  1560,  -278,  -278,  -278,
    -278,   279,  1560,   322,  1122,  1560,  -278,  -278,  -278,  1122,
    -278,  1560,    44,   399,  -278,    88,  -278,  1122,   280,  1560,
    -278,   345,  -278,   278,   341,  -278,   399,  -278,  -278,  -278,
    1122,   346,  1122,  1122,  1122,   347,  -278,  1122,  -278,  -278,
    1122,  1122,  -278,  -278,  -278
};

/* YYPGOTO[NTERM-NUM].  */
static const short int yypgoto[] =
{
    -278,  -278,  -278,  -278,  -278,   155,  -278,  -278,   161,   414,
     415,  -278,  -278,   -30,  -278,    -4,  -278,    33,   190,   179,
     148,   149,   224,   225,   223,   227,   228,  -278,  -278,  -130,
    -278,   -10,   -18,   -22,    25,  -278,   214,   -86,  -278,  -278,
    -278,   -95,  -278,  -278,  -278,  -278,  -249,  -278,  -278,  -278,
    -278,  -278,  -278,    32,  -278,    50,  -278,  -278,  -278,  -278,
    -278,  -278,   182,  -278,   420,  -278,  -278,  -220,  -101,  -277,
    -278,     1,   -83
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -141
static const short int yytable[] =
{
     120,    87,   127,   114,   210,   255,   227,   206,   236,   224,
     115,   115,   228,   125,   237,    89,   115,   163,   166,   266,
     104,   204,   115,   115,   139,   128,   272,   115,   115,   244,
     211,   331,   231,   115,   115,   115,   115,   225,   350,    98,
     352,   345,   217,   218,   356,   135,   252,   116,   118,   253,
     132,   282,   132,   122,   394,   347,   133,   101,   235,   130,
     131,   136,   349,   210,   137,   138,   221,   263,   205,   264,
     151,   152,   153,   154,   376,   306,   377,   307,    90,   207,
     182,   225,   215,   105,   229,   108,   207,   132,   214,   109,
     217,   218,   312,   315,   183,   184,    92,   208,   373,   226,
     219,   207,   230,   119,   238,    91,   222,   115,   220,   239,
     106,   241,   364,   242,   243,   129,   395,   121,   257,   245,
     212,   255,   232,   164,   258,   269,   391,   207,   123,   156,
     276,   338,   316,   318,   280,   132,   124,   165,   310,   313,
     401,   317,   147,   314,   116,   190,   191,   273,   219,   107,
     108,   277,   321,   201,   109,   253,   336,   167,   168,   126,
     192,   193,   169,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   200,   196,   197,   198,   199,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   268,   255,   180,   194,   195,   156,   275,   327,   368,
     126,   369,   156,   346,   370,   283,   284,   285,   202,     1,
       2,     3,     4,     5,   203,   328,   329,   155,     8,   213,
     185,   186,    93,   156,   111,    15,   386,    17,   157,   322,
     209,   158,   207,    20,     1,     2,     3,     4,     5,   279,
     247,   248,   210,     8,   156,   335,   222,    93,   156,   160,
      26,    27,    17,   157,   324,   156,   158,   207,    28,   233,
     161,   325,   210,   162,   207,   326,   340,    29,   207,   341,
     112,   234,    31,    32,    33,    34,   135,    95,   351,   353,
      36,   253,   253,    28,    37,    38,    39,    40,   240,   374,
     348,   215,   207,   251,   357,    94,   359,   -29,   362,    33,
      34,   -30,    95,   358,   380,    36,   274,   207,   167,   168,
     355,   167,   168,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,   179,   207,   371,   342,   215,   291,   292,
     293,   294,   295,   296,   261,   297,   298,   299,   300,   387,
     400,   207,   207,   207,   403,   267,   390,   187,   188,   189,
     278,   392,   388,   398,   180,   215,   288,   289,   290,   399,
     207,   393,   343,   259,   260,   286,   287,   281,   308,   215,
     207,   311,   406,   319,   408,   409,   409,   323,   248,   413,
     332,   333,   414,   414,   110,   344,     1,     2,     3,     4,
       5,   363,   360,   372,   366,     8,   375,   379,   381,    93,
     385,   111,    15,   389,    17,   402,   407,   404,   339,   412,
      20,   337,    96,    97,   301,   303,   302,   309,   405,   411,
     304,   330,   305,   397,   117,     0,     0,    26,    27,     0,
       0,     0,     0,     0,     0,    28,     0,     0,     0,     0,
       0,     0,     0,     0,    29,     0,     0,   112,     0,    31,
      32,    33,    34,     0,    95,     0,     0,    36,     0,     0,
       0,    37,    38,    39,    40,     0,     0,     1,     2,     3,
     140,   141,     6,     0,   113,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,     0,     0,
       0,    20,    21,    22,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,   142,     0,
      31,    32,    33,    34,     0,    35,   143,     0,    36,     0,
       0,     0,    37,    38,    39,    40,     0,     0,     1,     2,
       3,     4,     5,     6,     0,    41,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,     0,
       0,     0,    20,    21,    22,     0,    23,    24,     0,     0,
      25,     0,     0,     0,     0,     0,     0,     0,     0,    26,
      27,     0,     0,     0,     0,     0,     0,    28,     0,     0,
       0,     0,     0,     0,     0,     0,    29,     0,     0,    30,
       0,    31,    32,    33,    34,     0,    35,   246,     0,    36,
       0,     0,     0,    37,    38,    39,    40,     0,     0,     1,
       2,     3,     4,     5,     6,     0,    41,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
       0,     0,     0,    20,    21,    22,     0,    23,    24,     0,
       0,    25,     0,     0,     0,     0,     0,     0,     0,     0,
      26,    27,     0,     0,     0,     0,     0,     0,    28,     0,
       0,     0,     0,     0,     0,     0,     0,    29,     0,     0,
      30,     0,    31,    32,    33,    34,     0,    35,   262,     0,
      36,     0,     0,     0,    37,    38,    39,    40,     0,     0,
       1,     2,     3,     4,     5,     6,     0,    41,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,     0,     0,     0,    20,    21,    22,     0,    23,    24,
       0,     0,    25,     0,     0,     0,     0,     0,     0,     0,
       0,    26,    27,     0,     0,     0,     0,     0,     0,    28,
       0,     0,     0,     0,     0,     0,     0,     0,    29,     0,
       0,    30,     0,    31,    32,    33,    34,     0,    35,   334,
       0,    36,     0,     0,     0,    37,    38,    39,    40,     0,
       0,     1,     2,     3,     4,     5,     6,     0,    41,     7,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,     0,     0,     0,    20,    21,    22,     0,    23,
      24,     0,     0,    25,     0,     0,     0,     0,     0,     0,
       0,     0,    26,    27,     0,     0,     0,     0,     0,     0,
      28,     0,     0,     0,     0,     0,     0,     0,     0,    29,
       0,     0,    30,     0,    31,    32,    33,    34,     0,    35,
     354,     0,    36,     0,     0,     0,    37,    38,    39,    40,
       0,     0,     1,     2,     3,     4,     5,     6,     0,    41,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   365,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,     0,    30,     0,    31,    32,    33,    34,
       0,    35,   378,     0,    36,     0,     0,     0,    37,    38,
      39,    40,     0,     0,     1,     2,     3,     4,     5,     6,
       0,    41,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,     0,     0,     0,    20,    21,
      22,     0,    23,    24,     0,     0,    25,     0,     0,     0,
       0,     0,     0,     0,     0,    26,    27,     0,     0,     0,
       0,     0,     0,    28,     0,     0,     0,     0,     0,     0,
       0,     0,    29,     0,     0,    30,     0,    31,    32,    33,
      34,     0,    35,     0,     0,    36,     0,     0,     0,    37,
      38,    39,    40,     0,     0,     1,     2,     3,     4,     5,
       6,     0,    41,     7,     8,     9,    10,    11,    93,    13,
     111,    15,    16,    17,    18,    19,     0,     0,     0,    20,
      21,    22,     0,    23,    24,     0,     0,    25,     0,     0,
       0,     0,     0,     0,     0,     0,    26,    27,     0,     0,
       0,     0,     0,     0,    28,     0,     0,     0,     0,     0,
       0,     0,     0,    29,     0,     0,    30,     0,    31,    32,
      33,    34,     0,    35,     0,     0,    36,     0,     0,     0,
      37,    38,    39,    40,     0,     0,     0,     0,     0,     0,
       0,  -140,     0,    41,  -140,  -140,  -140,  -140,  -140,  -140,
    -140,  -140,  -140,  -140,  -140,  -140,  -140,  -140,  -140,  -140,
    -140,  -140,  -140,  -140,  -140,  -140,     0,     0,  -140,  -140,
    -140,     0,  -140,  -140,     0,     0,  -140,     1,     2,     3,
       4,     5,     0,     0,     0,     0,     8,     0,     0,     0,
      93,     0,   111,    15,     0,    17,     0,     0,     0,     0,
       0,    20,  -140,     0,     0,  -140,     0,  -140,  -140,     0,
       0,     0,  -140,  -140,     0,     0,     0,     0,    26,    27,
       0,  -140,  -140,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,   254,     0,   112,     0,
      31,    32,    33,    34,     0,    95,     0,     0,    36,     0,
       0,     0,    37,    38,    39,    40,     1,     2,     3,     4,
       5,     0,     0,     0,     0,     8,     0,     0,     0,    93,
       0,   111,    15,     0,    17,     0,     0,     0,     0,     0,
      20,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    26,    27,     0,
       0,     0,     0,     0,     0,    28,     0,     0,     0,     0,
       0,     0,     0,     0,    29,     0,     0,   112,     0,    31,
      32,    33,    34,     0,    95,     0,     0,    36,   265,     0,
       0,    37,    38,    39,    40,     1,     2,     3,     4,     5,
       0,     0,     0,     0,     8,     0,     0,     0,    93,     0,
     111,    15,     0,    17,     0,     0,     0,     0,     0,    20,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    26,    27,     0,     0,
       0,     0,     0,     0,    28,     0,     0,     0,     0,     0,
       0,     0,     0,    29,     0,     0,   112,     0,    31,    32,
      33,    34,   270,    95,     0,     0,    36,     0,     0,     0,
      37,    38,    39,    40,     1,     2,     3,     4,     5,     0,
       0,     0,     0,     8,     0,     0,     0,    93,     0,   111,
      15,     0,    17,     0,     0,     0,     0,     0,    20,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    26,    27,     0,     0,     0,
       0,     0,     0,    28,     0,     0,     0,     0,     0,     0,
       0,     0,    29,     0,     0,   112,     0,    31,    32,    33,
      34,     0,    95,     0,     0,    36,   367,     0,     0,    37,
      38,    39,    40,     1,     2,     3,     4,     5,     0,     0,
       0,     0,     8,     0,     0,     0,    93,     0,   111,    15,
       0,    17,     0,     0,     0,     0,     0,    20,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,     0,   112,     0,    31,    32,    33,    34,
       0,    95,     0,     0,    36,     0,     0,     0,    37,    38,
      39,    40,     1,     2,     3,     4,     5,     0,     0,     0,
       0,     8,     0,     0,     0,    12,     0,   111,    15,     0,
      17,     0,     0,     0,     0,     0,    20,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    94,     0,    31,    32,    33,    34,     0,
      95,     0,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     1,     2,     3,     4,     5,     0,     0,     0,     0,
       8,     0,     0,     0,    93,     0,   111,    15,     0,    17,
       0,     0,     0,     0,     0,    20,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    26,    27,     0,     0,     0,     0,     0,     0,
      28,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    94,     0,    31,    32,    33,    34,     0,    95,
       0,     0,    36,     0,     0,     0,    37,    38,    39,    40
};

static const short int yycheck[] =
{
      18,     0,    24,    13,    87,   135,   101,     1,   109,     1,
      14,    15,     1,    23,     1,     1,    20,    47,    48,   149,
       1,    42,    26,    27,    34,     1,   156,    31,    32,     1,
       1,   251,     1,    37,    38,    39,    40,    73,   315,    64,
     317,    25,     6,     7,   321,    60,    70,    14,    15,    73,
      64,   181,    64,    20,    10,    91,    70,    64,    70,    26,
      27,    76,   311,   146,    31,    32,    96,    73,    89,    75,
      37,    38,    39,    40,   351,   205,   353,   207,    64,    73,
      68,    73,    92,    64,    73,    65,    73,    64,    92,    69,
       6,     7,   222,    70,    82,    83,    69,    91,   347,    91,
      64,    73,    91,    69,    91,    91,    90,   111,    72,   119,
      91,   121,   332,   123,   124,    91,    72,    69,   136,    91,
      91,   251,    91,    63,    70,   155,   375,    73,    69,    69,
     160,   261,   233,   234,   164,    64,    69,    77,    25,   225,
     389,    70,    73,   229,   111,    25,    26,   157,    64,    64,
      65,   161,    70,    87,    69,    73,    72,    44,    45,    71,
      40,    41,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    86,    36,    37,    38,    39,   182,   183,
     184,   185,   186,   187,   188,   189,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,    64,   332,    90,    84,    85,    69,    64,    69,   339,
      71,   341,    69,   308,   344,   182,   183,   184,    88,     3,
       4,     5,     6,     7,    43,   247,   248,    63,    12,    13,
      78,    79,    16,    69,    18,    19,   366,    21,    74,    70,
       0,    77,    73,    27,     3,     4,     5,     6,     7,    64,
      33,    34,   335,    12,    69,   254,    90,    16,    69,    63,
      44,    45,    21,    74,    70,    69,    77,    73,    52,    69,
      74,    70,   355,    77,    73,    70,    70,    61,    73,    73,
      64,    69,    66,    67,    68,    69,    60,    71,    70,    70,
      74,    73,    73,    52,    78,    79,    80,    81,    23,    70,
     310,   311,    73,    60,   322,    64,   324,    76,   326,    68,
      69,    76,    71,   323,    70,    74,    64,    73,    44,    45,
     319,    44,    45,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    73,   345,    75,   347,   190,   191,
     192,   193,   194,   195,    76,   196,   197,   198,   199,    70,
      70,    73,    73,    73,    76,    73,   374,    46,    47,    48,
      64,   379,   372,   385,    90,   375,   187,   188,   189,   387,
      73,   381,    75,    72,    73,   185,   186,    64,    64,   389,
      73,    91,   400,    71,   402,   403,   404,    69,    34,   407,
      60,    64,   410,   411,     1,    76,     3,     4,     5,     6,
       7,    64,    71,    25,    76,    12,    91,    24,     9,    16,
      70,    18,    19,    91,    21,    70,    70,    76,   263,    72,
      27,   260,     8,     8,   200,   202,   201,   213,   396,   404,
     203,   249,   204,   383,    14,    -1,    -1,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    -1,    66,
      67,    68,    69,    -1,    71,    -1,    -1,    74,    -1,    -1,
      -1,    78,    79,    80,    81,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    91,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    -1,    -1,
      -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    -1,
      66,    67,    68,    69,    -1,    71,    72,    -1,    74,    -1,
      -1,    -1,    78,    79,    80,    81,    -1,    -1,     3,     4,
       5,     6,     7,     8,    -1,    91,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    -1,
      -1,    -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,
      35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,
      45,    -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,
      -1,    66,    67,    68,    69,    -1,    71,    72,    -1,    74,
      -1,    -1,    -1,    78,    79,    80,    81,    -1,    -1,     3,
       4,     5,     6,     7,     8,    -1,    91,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      -1,    -1,    -1,    27,    28,    29,    -1,    31,    32,    -1,
      -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,
      64,    -1,    66,    67,    68,    69,    -1,    71,    72,    -1,
      74,    -1,    -1,    -1,    78,    79,    80,    81,    -1,    -1,
       3,     4,     5,     6,     7,     8,    -1,    91,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    -1,    -1,    -1,    27,    28,    29,    -1,    31,    32,
      -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,
      -1,    64,    -1,    66,    67,    68,    69,    -1,    71,    72,
      -1,    74,    -1,    -1,    -1,    78,    79,    80,    81,    -1,
      -1,     3,     4,     5,     6,     7,     8,    -1,    91,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,    31,
      32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,
      -1,    -1,    64,    -1,    66,    67,    68,    69,    -1,    71,
      72,    -1,    74,    -1,    -1,    -1,    78,    79,    80,    81,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    91,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    -1,    66,    67,    68,    69,    -1,
      71,    72,    -1,    74,    -1,    -1,    -1,    78,    79,    80,
      81,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      91,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    -1,    64,    -1,    66,    67,    68,    69,
      -1,    71,    72,    -1,    74,    -1,    -1,    -1,    78,    79,
      80,    81,    -1,    -1,     3,     4,     5,     6,     7,     8,
      -1,    91,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    -1,    -1,    -1,    27,    28,
      29,    -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    -1,    -1,    64,    -1,    66,    67,    68,
      69,    -1,    71,    -1,    -1,    74,    -1,    -1,    -1,    78,
      79,    80,    81,    -1,    -1,     3,     4,     5,     6,     7,
       8,    -1,    91,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    -1,    -1,    -1,    27,
      28,    29,    -1,    31,    32,    -1,    -1,    35,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    44,    45,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    61,    -1,    -1,    64,    -1,    66,    67,
      68,    69,    -1,    71,    -1,    -1,    74,    -1,    -1,    -1,
      78,    79,    80,    81,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     0,    -1,    91,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    -1,    -1,    27,    28,
      29,    -1,    31,    32,    -1,    -1,    35,     3,     4,     5,
       6,     7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,
      16,    -1,    18,    19,    -1,    21,    -1,    -1,    -1,    -1,
      -1,    27,    61,    -1,    -1,    64,    -1,    66,    67,    -1,
      -1,    -1,    71,    72,    -1,    -1,    -1,    -1,    44,    45,
      -1,    80,    81,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    62,    -1,    64,    -1,
      66,    67,    68,    69,    -1,    71,    -1,    -1,    74,    -1,
      -1,    -1,    78,    79,    80,    81,     3,     4,     5,     6,
       7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    16,
      -1,    18,    19,    -1,    21,    -1,    -1,    -1,    -1,    -1,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    -1,    66,
      67,    68,    69,    -1,    71,    -1,    -1,    74,    75,    -1,
      -1,    78,    79,    80,    81,     3,     4,     5,     6,     7,
      -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    16,    -1,
      18,    19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    44,    45,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    61,    -1,    -1,    64,    -1,    66,    67,
      68,    69,    70,    71,    -1,    -1,    74,    -1,    -1,    -1,
      78,    79,    80,    81,     3,     4,     5,     6,     7,    -1,
      -1,    -1,    -1,    12,    -1,    -1,    -1,    16,    -1,    18,
      19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    27,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    -1,    -1,    64,    -1,    66,    67,    68,
      69,    -1,    71,    -1,    -1,    74,    75,    -1,    -1,    78,
      79,    80,    81,     3,     4,     5,     6,     7,    -1,    -1,
      -1,    -1,    12,    -1,    -1,    -1,    16,    -1,    18,    19,
      -1,    21,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    -1,    64,    -1,    66,    67,    68,    69,
      -1,    71,    -1,    -1,    74,    -1,    -1,    -1,    78,    79,
      80,    81,     3,     4,     5,     6,     7,    -1,    -1,    -1,
      -1,    12,    -1,    -1,    -1,    16,    -1,    18,    19,    -1,
      21,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    -1,    66,    67,    68,    69,    -1,
      71,    -1,    -1,    74,    -1,    -1,    -1,    78,    79,    80,
      81,     3,     4,     5,     6,     7,    -1,    -1,    -1,    -1,
      12,    -1,    -1,    -1,    16,    -1,    18,    19,    -1,    21,
      -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    64,    -1,    66,    67,    68,    69,    -1,    71,
      -1,    -1,    74,    -1,    -1,    -1,    78,    79,    80,    81
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned char yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      27,    28,    29,    31,    32,    35,    44,    45,    52,    61,
      64,    66,    67,    68,    69,    71,    74,    78,    79,    80,
      81,    91,    93,    94,    95,   101,   102,   103,   104,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
     118,   119,   120,   121,   123,   124,   125,   127,   130,   134,
     135,   136,   137,   139,   140,   141,   142,   143,   149,   150,
     151,   152,   155,   156,   157,   158,   162,   163,   164,     1,
      64,    91,    69,    16,    64,    71,   101,   102,    64,   128,
     129,    64,   131,   132,     1,    64,    91,    64,    65,    69,
       1,    18,    64,    91,   123,   107,   109,   156,   109,    69,
     124,    69,   109,    69,    69,   123,    71,   125,     1,    91,
     109,   109,    64,    70,   160,    60,    76,   109,   109,   123,
       6,     7,    64,    72,    99,   100,   163,    73,    96,    97,
      98,   109,   109,   109,   109,    63,    69,    74,    77,   105,
      63,    74,    77,   105,    63,    77,   105,    44,    45,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      90,   122,    68,    82,    83,    78,    79,    46,    47,    48,
      25,    26,    40,    41,    84,    85,    36,    37,    38,    39,
      86,    87,    88,    43,    42,    89,     1,    73,    91,     0,
     164,     1,    91,    13,   107,   123,   138,     6,     7,    64,
      72,   105,    90,   133,     1,    73,    91,   133,     1,    73,
      91,     1,    91,    69,    69,    70,   160,     1,    91,   123,
      23,   123,   123,   123,     1,    91,    72,    33,    34,   153,
     154,    60,    70,    73,    62,   121,   159,   124,    70,    72,
      73,    76,    72,    73,    75,    75,   121,    73,    64,   105,
      70,   106,   121,   123,    64,    64,   105,   123,    64,    64,
     105,    64,   121,   109,   109,   109,   110,   110,   111,   111,
     111,   112,   112,   112,   112,   112,   112,   113,   113,   113,
     113,   114,   115,   116,   117,   118,   121,   121,    64,   128,
      25,    91,   121,   129,   129,    70,   160,    70,   160,    71,
     161,    70,    70,    69,    70,    70,    70,    69,   125,   125,
     154,   159,    60,    64,    72,   163,    72,   100,   121,    97,
      70,    73,    75,    75,    76,    25,   133,    91,   123,   138,
     161,    70,   161,    70,    72,   163,   161,   124,   123,   124,
      71,   144,   124,    64,   159,    72,    76,    75,   121,   121,
     121,   123,    25,   138,    70,    91,   161,   161,    72,    24,
      70,     9,   145,   146,   147,    70,   121,    70,   123,    91,
     124,   138,   124,   123,    10,    72,   148,   147,   125,   124,
      70,   138,    70,    76,    76,   145,   124,    70,   124,   124,
     126,   126,    72,   124,   124
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK;						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (0)


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (N)								\
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (0)
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
              (Loc).first_line, (Loc).first_column,	\
              (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (0)

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)		\
do {								\
  if (yydebug)							\
    {								\
      YYFPRINTF (stderr, "%s ", Title);				\
      yysymprint (stderr,					\
                  Type, Value, Location);	\
      YYFPRINTF (stderr, "\n");					\
    }								\
} while (0)

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yy_stack_print (short int *bottom, short int *top)
#else
static void
yy_stack_print (bottom, top)
    short int *bottom;
    short int *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (/* Nothing. */; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yy_reduce_print (int yyrule)
#else
static void
yy_reduce_print (yyrule)
    int yyrule;
#endif
{
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu), ",
             yyrule - 1, yylno);
  /* Print the symbols being reduced, and their result.  */
  for (yyi = yyprhs[yyrule]; 0 <= yyrhs[yyi]; yyi++)
    YYFPRINTF (stderr, "%s ", yytname[yyrhs[yyi]]);
  YYFPRINTF (stderr, "-> %s\n", yytname[yyr1[yyrule]]);
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (Rule);		\
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined (__GLIBC__) && defined (_STRING_H)
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
static YYSIZE_T
#   if defined (__STDC__) || defined (__cplusplus)
yystrlen (const char *yystr)
#   else
yystrlen (yystr)
     const char *yystr;
#   endif
{
  const char *yys = yystr;

  while (*yys++ != '\0')
    continue;

  return yys - yystr - 1;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined (__GLIBC__) && defined (_STRING_H) && defined (_GNU_SOURCE)
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
#   if defined (__STDC__) || defined (__cplusplus)
yystpcpy (char *yydest, const char *yysrc)
#   else
yystpcpy (yydest, yysrc)
     char *yydest;
     const char *yysrc;
#   endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      size_t yyn = 0;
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
	    /* Fall through.  */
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

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

#endif /* YYERROR_VERBOSE */



#if YYDEBUG
/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yysymprint (FILE *yyoutput, int yytype, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
#else
static void
yysymprint (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE *yyvaluep;
    YYLTYPE *yylocationp;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvaluep;
  (void) yylocationp;

  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  YY_LOCATION_PRINT (yyoutput, *yylocationp);
  YYFPRINTF (yyoutput, ": ");

# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# endif
  switch (yytype)
    {
      default:
        break;
    }
  YYFPRINTF (yyoutput, ")");
}

#endif /* ! YYDEBUG */
/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

#if defined (__STDC__) || defined (__cplusplus)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
#else
static void
yydestruct (yymsg, yytype, yyvaluep, yylocationp)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
    YYLTYPE *yylocationp;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvaluep;
  (void) yylocationp;

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
        break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
int yyparse (void *YYPARSE_PARAM);
# else
int yyparse ();
# endif
#else /* ! YYPARSE_PARAM */
#if defined (__STDC__) || defined (__cplusplus)
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;
/* Location data for the look-ahead symbol.  */
YYLTYPE yylloc;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
int yyparse (void *YYPARSE_PARAM)
# else
int yyparse (YYPARSE_PARAM)
  void *YYPARSE_PARAM;
# endif
#else /* ! YYPARSE_PARAM */
#if defined (__STDC__) || defined (__cplusplus)
int
yyparse (void)
#else
int
yyparse ()
    ;
#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  short int yyssa[YYINITDEPTH];
  short int *yyss = yyssa;
  short int *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;

  /* The location stack.  */
  YYLTYPE yylsa[YYINITDEPTH];
  YYLTYPE *yyls = yylsa;
  YYLTYPE *yylsp;
  /* The locations where the error started and ended. */
  YYLTYPE yyerror_range[2];

#define YYPOPSTACK   (yyvsp--, yyssp--, yylsp--)

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* When reducing, the number of symbols on the RHS of the reduced
     rule.  */
  int yylen;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;
  yylsp = yyls;
#if YYLTYPE_IS_TRIVIAL
  /* Initialize the default location before parsing starts.  */
  yylloc.first_line   = yylloc.last_line   = 1;
  yylloc.first_column = yylloc.last_column = 0;
#endif

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed. so pushing a state here evens the stacks.
     */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack. Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	short int *yyss1 = yyss;
	YYLTYPE *yyls1 = yyls;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yyls1, yysize * sizeof (*yylsp),
		    &yystacksize);
	yyls = yyls1;
	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	short int *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);
	YYSTACK_RELOCATE (yyls);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

/* Do appropriate processing given the current state.  */
/* Read a look-ahead token if we need one and don't already have one.  */
/* yyresume: */

  /* First try to decide what to do without reference to look-ahead token.  */

  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the token being shifted unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  *++yyvsp = yylval;
  *++yylsp = yylloc;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  yystate = yyn;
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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, yylsp - yylen, yylen);
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 170 "grammar.y"
    { (yyval.node) = new NullNode(); ;}
    break;

  case 3:
#line 171 "grammar.y"
    { (yyval.node) = new BooleanNode(true); ;}
    break;

  case 4:
#line 172 "grammar.y"
    { (yyval.node) = new BooleanNode(false); ;}
    break;

  case 5:
#line 173 "grammar.y"
    { (yyval.node) = new NumberNode((yyvsp[0].dval)); ;}
    break;

  case 6:
#line 174 "grammar.y"
    { (yyval.node) = new StringNode((yyvsp[0].ustr)); ;}
    break;

  case 7:
#line 175 "grammar.y"
    { Lexer *l = Lexer::curr();
                                     if (!l->scanRegExp()) YYABORT;
                                     (yyval.node) = new RegExpNode(l->pattern,l->flags);;}
    break;

  case 8:
#line 179 "grammar.y"
    { Lexer *l = Lexer::curr();
                                     if (!l->scanRegExp()) YYABORT;
                                     (yyval.node) = new RegExpNode(UString('=')+l->pattern,l->flags);;}
    break;

  case 9:
#line 185 "grammar.y"
    { (yyval.node) = new ThisNode(); ;}
    break;

  case 10:
#line 186 "grammar.y"
    { (yyval.node) = new ResolveNode(*(yyvsp[0].ident)); ;}
    break;

  case 13:
#line 189 "grammar.y"
    { (yyval.node) = new GroupNode((yyvsp[-1].node)); ;}
    break;

  case 14:
#line 190 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode(); ;}
    break;

  case 15:
#line 191 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode((yyvsp[-1].plist)); ;}
    break;

  case 16:
#line 192 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode((yyvsp[-2].plist)); ;}
    break;

  case 17:
#line 196 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].ival)); ;}
    break;

  case 18:
#line 197 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].elm)); ;}
    break;

  case 19:
#line 198 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].ival), (yyvsp[-3].elm)); ;}
    break;

  case 20:
#line 202 "grammar.y"
    { (yyval.elm) = new ElementNode((yyvsp[-1].ival), (yyvsp[0].node)); ;}
    break;

  case 21:
#line 204 "grammar.y"
    { (yyval.elm) = new ElementNode((yyvsp[-3].elm), (yyvsp[-1].ival), (yyvsp[0].node)); ;}
    break;

  case 22:
#line 208 "grammar.y"
    { (yyval.ival) = 0; ;}
    break;

  case 24:
#line 213 "grammar.y"
    { (yyval.ival) = 1; ;}
    break;

  case 25:
#line 214 "grammar.y"
    { (yyval.ival) = (yyvsp[-1].ival) + 1; ;}
    break;

  case 26:
#line 218 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[-2].pnode), (yyvsp[0].node)); ;}
    break;

  case 27:
#line 220 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[-2].pnode), (yyvsp[0].node), (yyvsp[-4].plist)); ;}
    break;

  case 28:
#line 224 "grammar.y"
    { (yyval.pnode) = new PropertyNode(*(yyvsp[0].ident)); ;}
    break;

  case 29:
#line 225 "grammar.y"
    { (yyval.pnode) = new PropertyNode(Identifier(*(yyvsp[0].ustr))); ;}
    break;

  case 30:
#line 226 "grammar.y"
    { (yyval.pnode) = new PropertyNode((yyvsp[0].dval)); ;}
    break;

  case 33:
#line 232 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 34:
#line 233 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 35:
#line 234 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 37:
#line 239 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[0].node)); ;}
    break;

  case 38:
#line 243 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 39:
#line 244 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 40:
#line 245 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 41:
#line 246 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 42:
#line 250 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 43:
#line 251 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 44:
#line 253 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 45:
#line 255 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 46:
#line 256 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), false); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 47:
#line 258 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 48:
#line 259 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-1].node))->appendCall((yyvsp[0].args), false); (yyval.node) = (yyvsp[-1].node); ;}
    break;

  case 49:
#line 261 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendCall((yyvsp[0].args), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 50:
#line 265 "grammar.y"
    { (yyval.args) = new ArgumentsNode(); ;}
    break;

  case 51:
#line 266 "grammar.y"
    { (yyval.args) = new ArgumentsNode((yyvsp[-1].alist)); ;}
    break;

  case 52:
#line 270 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[0].node)); ;}
    break;

  case 53:
#line 271 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[-2].alist), (yyvsp[0].node)); ;}
    break;

  case 58:
#line 282 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpPlusPlus); ;}
    break;

  case 59:
#line 283 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpMinusMinus); ;}
    break;

  case 61:
#line 288 "grammar.y"
    { (yyval.node) = new DeleteNode((yyvsp[0].node)); ;}
    break;

  case 62:
#line 289 "grammar.y"
    { (yyval.node) = new VoidNode((yyvsp[0].node)); ;}
    break;

  case 63:
#line 290 "grammar.y"
    { (yyval.node) = new TypeOfNode((yyvsp[0].node)); ;}
    break;

  case 64:
#line 291 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 65:
#line 292 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 66:
#line 293 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 67:
#line 294 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 68:
#line 295 "grammar.y"
    { (yyval.node) = new UnaryPlusNode((yyvsp[0].node)); ;}
    break;

  case 69:
#line 296 "grammar.y"
    { (yyval.node) = new NegateNode((yyvsp[0].node)); ;}
    break;

  case 70:
#line 297 "grammar.y"
    { (yyval.node) = new BitwiseNotNode((yyvsp[0].node)); ;}
    break;

  case 71:
#line 298 "grammar.y"
    { (yyval.node) = new LogicalNotNode((yyvsp[0].node)); ;}
    break;

  case 73:
#line 303 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '*'); ;}
    break;

  case 74:
#line 304 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '/'); ;}
    break;

  case 75:
#line 305 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node),(yyvsp[0].node),'%'); ;}
    break;

  case 77:
#line 310 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '+'); ;}
    break;

  case 78:
#line 311 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '-'); ;}
    break;

  case 80:
#line 316 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpLShift, (yyvsp[0].node)); ;}
    break;

  case 81:
#line 317 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpRShift, (yyvsp[0].node)); ;}
    break;

  case 82:
#line 318 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpURShift, (yyvsp[0].node)); ;}
    break;

  case 84:
#line 324 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLess, (yyvsp[0].node)); ;}
    break;

  case 85:
#line 326 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreater, (yyvsp[0].node)); ;}
    break;

  case 86:
#line 328 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLessEq, (yyvsp[0].node)); ;}
    break;

  case 87:
#line 330 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreaterEq, (yyvsp[0].node)); ;}
    break;

  case 88:
#line 332 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpInstanceOf, (yyvsp[0].node)); ;}
    break;

  case 89:
#line 334 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpIn, (yyvsp[0].node)); ;}
    break;

  case 91:
#line 339 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpEqEq, (yyvsp[0].node)); ;}
    break;

  case 92:
#line 340 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpNotEq, (yyvsp[0].node)); ;}
    break;

  case 93:
#line 341 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrEq, (yyvsp[0].node)); ;}
    break;

  case 94:
#line 342 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrNEq, (yyvsp[0].node));;}
    break;

  case 96:
#line 347 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitAnd, (yyvsp[0].node)); ;}
    break;

  case 98:
#line 352 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitXOr, (yyvsp[0].node)); ;}
    break;

  case 100:
#line 357 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitOr, (yyvsp[0].node)); ;}
    break;

  case 102:
#line 363 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpAnd, (yyvsp[0].node)); ;}
    break;

  case 104:
#line 369 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpOr, (yyvsp[0].node)); ;}
    break;

  case 106:
#line 375 "grammar.y"
    { (yyval.node) = new ConditionalNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 109:
#line 382 "grammar.y"
    { (yyval.node) = new AssignNode((yyvsp[-2].node), (yyvsp[-1].op), (yyvsp[0].node));;}
    break;

  case 110:
#line 386 "grammar.y"
    { (yyval.op) = OpEqual; ;}
    break;

  case 111:
#line 387 "grammar.y"
    { (yyval.op) = OpPlusEq; ;}
    break;

  case 112:
#line 388 "grammar.y"
    { (yyval.op) = OpMinusEq; ;}
    break;

  case 113:
#line 389 "grammar.y"
    { (yyval.op) = OpMultEq; ;}
    break;

  case 114:
#line 390 "grammar.y"
    { (yyval.op) = OpDivEq; ;}
    break;

  case 115:
#line 391 "grammar.y"
    { (yyval.op) = OpLShift; ;}
    break;

  case 116:
#line 392 "grammar.y"
    { (yyval.op) = OpRShift; ;}
    break;

  case 117:
#line 393 "grammar.y"
    { (yyval.op) = OpURShift; ;}
    break;

  case 118:
#line 394 "grammar.y"
    { (yyval.op) = OpAndEq; ;}
    break;

  case 119:
#line 395 "grammar.y"
    { (yyval.op) = OpXOrEq; ;}
    break;

  case 120:
#line 396 "grammar.y"
    { (yyval.op) = OpOrEq; ;}
    break;

  case 121:
#line 397 "grammar.y"
    { (yyval.op) = OpModEq; ;}
    break;

  case 123:
#line 402 "grammar.y"
    { (yyval.node) = new CommaNode((yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 140:
#line 425 "grammar.y"
    { (yyval.stat) = new BlockNode(0); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 141:
#line 426 "grammar.y"
    { (yyval.stat) = new BlockNode((yyvsp[-1].srcs)); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 142:
#line 430 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[0].stat)); ;}
    break;

  case 143:
#line 431 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[-1].slist), (yyvsp[0].stat)); ;}
    break;

  case 144:
#line 435 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 145:
#line 437 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 146:
#line 447 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 147:
#line 449 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 148:
#line 453 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Variable); ;}
    break;

  case 149:
#line 454 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Variable); ;}
    break;

  case 150:
#line 458 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 151:
#line 460 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 152:
#line 470 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 153:
#line 472 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 154:
#line 476 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Constant); ;}
    break;

  case 155:
#line 477 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Constant); ;}
    break;

  case 156:
#line 481 "grammar.y"
    { (yyval.init) = new AssignExprNode((yyvsp[0].node)); ;}
    break;

  case 157:
#line 485 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 158:
#line 489 "grammar.y"
    { (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
                                     DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 159:
#line 491 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
				       DBG((yyval.stat), (yylsp[-1]), (yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 160:
#line 499 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-2].node),(yyvsp[0].stat),0);DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 161:
#line 501 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-4].node),(yyvsp[-2].stat),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-6]),(yylsp[-3])); ;}
    break;

  case 162:
#line 505 "grammar.y"
    { (yyval.stat)=new DoWhileNode((yyvsp[-4].stat),(yyvsp[-1].node));DBG((yyval.stat),(yylsp[-5]),(yylsp[-3]));;}
    break;

  case 163:
#line 506 "grammar.y"
    { (yyval.stat) = new WhileNode((yyvsp[-2].node),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 164:
#line 508 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].node),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 165:
#line 511 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].vlist),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-9]),(yylsp[-1])); ;}
    break;

  case 166:
#line 514 "grammar.y"
    { (yyval.stat) = new ForInNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-6]),(yylsp[-1])); ;}
    break;

  case 167:
#line 517 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-4].ident),0,(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-7]),(yylsp[-1])); ;}
    break;

  case 168:
#line 520 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-5].ident),(yyvsp[-4].init),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 169:
#line 525 "grammar.y"
    { (yyval.node) = 0; ;}
    break;

  case 171:
#line 530 "grammar.y"
    { (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 172:
#line 531 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0]));
                                     } else
				       YYABORT; ;}
    break;

  case 173:
#line 535 "grammar.y"
    { (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 174:
#line 536 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident));DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 175:
#line 543 "grammar.y"
    { (yyval.stat) = new BreakNode();DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 176:
#line 544 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 177:
#line 548 "grammar.y"
    { (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 178:
#line 549 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT;
                                   ;}
    break;

  case 179:
#line 557 "grammar.y"
    { (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 180:
#line 558 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 181:
#line 562 "grammar.y"
    { (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 182:
#line 563 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     }
                                     else
				       YYABORT; ;}
    break;

  case 183:
#line 571 "grammar.y"
    { (yyval.stat) = new WithNode((yyvsp[-2].node),(yyvsp[0].stat));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 184:
#line 576 "grammar.y"
    { (yyval.stat) = new SwitchNode((yyvsp[-2].node), (yyvsp[0].cblk));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 185:
#line 581 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-1].clist), 0, 0); ;}
    break;

  case 186:
#line 583 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-3].clist), (yyvsp[-2].ccl), (yyvsp[-1].clist)); ;}
    break;

  case 187:
#line 587 "grammar.y"
    { (yyval.clist) = 0; ;}
    break;

  case 189:
#line 592 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[0].ccl)); ;}
    break;

  case 190:
#line 593 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[-1].clist), (yyvsp[0].ccl)); ;}
    break;

  case 191:
#line 597 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-1].node)); ;}
    break;

  case 192:
#line 598 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-2].node), (yyvsp[0].slist)); ;}
    break;

  case 193:
#line 602 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0); ;}
    break;

  case 194:
#line 603 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0, (yyvsp[0].slist)); ;}
    break;

  case 195:
#line 607 "grammar.y"
    { (yyvsp[0].stat)->pushLabel(*(yyvsp[-2].ident));
                                     (yyval.stat) = new LabelNode(*(yyvsp[-2].ident), (yyvsp[0].stat)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1])); ;}
    break;

  case 196:
#line 612 "grammar.y"
    { (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 197:
#line 613 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     } else {
				       YYABORT; } ;}
    break;

  case 198:
#line 620 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].cnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 199:
#line 621 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 200:
#line 622 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-2].stat), (yyvsp[-1].cnode), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-3]),(yylsp[-3])); ;}
    break;

  case 201:
#line 626 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 202:
#line 627 "grammar.y"
    { if (automatic()) {
                                                (yyval.stat) = new EmptyStatementNode(); 
                                                DBG((yyval.stat), (yylsp[-1]), (yylsp[-1])); 
                                             } else {
                                                YYABORT; } ;}
    break;

  case 203:
#line 636 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode(*(yyvsp[-2].ident), (yyvsp[0].stat));
				     DBG(c,(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 204:
#line 638 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode((yyvsp[0].stat));
				     DBG(c,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 205:
#line 643 "grammar.y"
    { FinallyNode *f; (yyval.fnode) = f = new FinallyNode((yyvsp[0].stat)); DBG(f,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 207:
#line 649 "grammar.y"
    { (yyval.func) = (yyvsp[0].func); ;}
    break;

  case 208:
#line 653 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-3].ident), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 209:
#line 655 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-5]),(yylsp[-1])); ;}
    break;

  case 210:
#line 660 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[0].body)); ;}
    break;

  case 211:
#line 662 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 212:
#line 664 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-3].ident), (yyvsp[0].body)); ;}
    break;

  case 213:
#line 666 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 214:
#line 671 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode(new ParameterNode(*(yyvsp[-2].ident)), (yyvsp[0].body)); ;}
    break;

  case 215:
#line 673 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[0].body)); ;}
    break;

  case 216:
#line 675 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[-3].param), (yyvsp[0].body)); ;}
    break;

  case 217:
#line 679 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
                         DBG((yyval.body), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 218:
#line 682 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
                         DBG((yyval.body), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 219:
#line 685 "grammar.y"
    { ReturnNode *ret = new ReturnNode((yyvsp[0].node));
                         DBG(ret, (yylsp[0]), (yylsp[0]));
                         SourceElementsNode *elements = new SourceElementsNode(ret);
                         (yyval.body) = new FunctionBodyNode(elements);
                         DBG((yyval.body), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 220:
#line 693 "grammar.y"
    { (yyval.param) = new ParameterNode(*(yyvsp[0].ident)); ;}
    break;

  case 221:
#line 694 "grammar.y"
    { (yyval.param) = new ParameterNode((yyvsp[-2].param), *(yyvsp[0].ident)); ;}
    break;

  case 222:
#line 698 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
	                             DBG((yyval.body), (yylsp[-1]), (yylsp[0]));;}
    break;

  case 223:
#line 700 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
	                             DBG((yyval.body), (yylsp[-2]), (yylsp[0]));;}
    break;

  case 224:
#line 705 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode(0);
                                     (yyval.prog)->setLoc(0, 0, Parser::source);
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 225:
#line 708 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode((yyvsp[0].srcs));
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 226:
#line 713 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[0].stat)); ;}
    break;

  case 227:
#line 714 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[-1].srcs), (yyvsp[0].stat)); ;}
    break;

  case 228:
#line 718 "grammar.y"
    { (yyval.stat) = (yyvsp[0].stat); ;}
    break;

  case 229:
#line 719 "grammar.y"
    { (yyval.stat) = (yyvsp[0].func); ;}
    break;


      default: break;
    }

/* Line 1126 of yacc.c.  */
#line 3022 "grammar.tab.c"

  yyvsp -= yylen;
  yyssp -= yylen;
  yylsp -= yylen;

  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if YYERROR_VERBOSE
      yyn = yypact[yystate];

      if (YYPACT_NINF < yyn && yyn < YYLAST)
	{
	  int yytype = YYTRANSLATE (yychar);
	  YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
	  YYSIZE_T yysize = yysize0;
	  YYSIZE_T yysize1;
	  int yysize_overflow = 0;
	  char *yymsg = 0;
#	  define YYERROR_VERBOSE_ARGS_MAXIMUM 5
	  char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
	  int yyx;

#if 0
	  /* This is so xgettext sees the translatable formats that are
	     constructed on the fly.  */
	  YY_("syntax error, unexpected %s");
	  YY_("syntax error, unexpected %s, expecting %s");
	  YY_("syntax error, unexpected %s, expecting %s or %s");
	  YY_("syntax error, unexpected %s, expecting %s or %s or %s");
	  YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
#endif
	  char *yyfmt;
	  char const *yyf;
	  static char const yyunexpected[] = "syntax error, unexpected %s";
	  static char const yyexpecting[] = ", expecting %s";
	  static char const yyor[] = " or %s";
	  char yyformat[sizeof yyunexpected
			+ sizeof yyexpecting - 1
			+ ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
			   * (sizeof yyor - 1))];
	  char const *yyprefix = yyexpecting;

	  /* Start YYX at -YYN if negative to avoid negative indexes in
	     YYCHECK.  */
	  int yyxbegin = yyn < 0 ? -yyn : 0;

	  /* Stay within bounds of both yycheck and yytname.  */
	  int yychecklim = YYLAST - yyn;
	  int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
	  int yycount = 1;

	  yyarg[0] = yytname[yytype];
	  yyfmt = yystpcpy (yyformat, yyunexpected);

	  for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	    if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	      {
		if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
		  {
		    yycount = 1;
		    yysize = yysize0;
		    yyformat[sizeof yyunexpected - 1] = '\0';
		    break;
		  }
		yyarg[yycount++] = yytname[yyx];
		yysize1 = yysize + yytnamerr (0, yytname[yyx]);
		yysize_overflow |= yysize1 < yysize;
		yysize = yysize1;
		yyfmt = yystpcpy (yyfmt, yyprefix);
		yyprefix = yyor;
	      }

	  yyf = YY_(yyformat);
	  yysize1 = yysize + yystrlen (yyf);
	  yysize_overflow |= yysize1 < yysize;
	  yysize = yysize1;

	  if (!yysize_overflow && yysize <= YYSTACK_ALLOC_MAXIMUM)
	    yymsg = (char *) YYSTACK_ALLOC (yysize);
	  if (yymsg)
	    {
	      /* Avoid sprintf, as that infringes on the user's name space.
		 Don't have undefined behavior even if the translation
		 produced a string with the wrong number of "%s"s.  */
	      char *yyp = yymsg;
	      int yyi = 0;
	      while ((*yyp = *yyf))
		{
		  if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		    {
		      yyp += yytnamerr (yyp, yyarg[yyi++]);
		      yyf += 2;
		    }
		  else
		    {
		      yyp++;
		      yyf++;
		    }
		}
	      yyerror (yymsg);
	      YYSTACK_FREE (yymsg);
	    }
	  else
	    {
	      yyerror (YY_("syntax error"));
	      goto yyexhaustedlab;
	    }
	}
      else
#endif /* YYERROR_VERBOSE */
	yyerror (YY_("syntax error"));
    }

  yyerror_range[0] = yylloc;

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
        {
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
        }
      else
	{
	  yydestruct ("Error: discarding", yytoken, &yylval, &yylloc);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (0)
     goto yyerrorlab;

  yyerror_range[0] = yylsp[1-yylen];
  yylsp -= yylen;
  yyvsp -= yylen;
  yyssp -= yylen;
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      yyerror_range[0] = *yylsp;
      yydestruct ("Error: popping", yystos[yystate], yyvsp, yylsp);
      YYPOPSTACK;
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;

  yyerror_range[1] = yylloc;
  /* Using YYLLOC is tempting, but would change the location of
     the look-ahead.  YYLOC is available though. */
  YYLLOC_DEFAULT (yyloc, yyerror_range - 1, 2);
  *++yylsp = yyloc;

  /* Shift the error token. */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval, &yylloc);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp, yylsp);
      YYPOPSTACK;
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  return yyresult;
}


#line 722 "grammar.y"


int yyerror (const char * /* s */)  /* Called by yyparse on error */
{
  //  fprintf(stderr, "ERROR: %s at line %d\n",
  //	  s, KJS::Lexer::curr()->lineNo());
  return 1;
}

/* may we automatically insert a semicolon ? */
bool automatic()
{
  if (Lexer::curr()->hadError())
    return false;
  if (yychar == '}' || yychar == 0)
    return true;
  else if (Lexer::curr()->prevTerminator())
    return true;

  return false;
}

