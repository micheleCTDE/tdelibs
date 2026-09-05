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
     IDENT = 318,
     FUNCEXPRIDENT = 319,
     AUTOPLUSPLUS = 320,
     AUTOMINUSMINUS = 321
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
#define IDENT 318
#define FUNCEXPRIDENT 319
#define AUTOPLUSPLUS 320
#define AUTOMINUSMINUS 321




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
#line 305 "grammar.tab.c"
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
#line 329 "grammar.tab.c"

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
#define YYFINAL  203
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1681

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  91
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  72
/* YYNRULES -- Number of rules. */
#define YYNRULES  219
/* YYNRULES -- Number of states. */
#define YYNSTATES  401

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   321

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    80,     2,     2,     2,    82,    85,     2,
      68,    69,    81,    77,    72,    78,    76,    67,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    75,    90,
      83,    89,    84,    88,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    73,     2,    74,    86,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    70,    87,    71,    79,     2,     2,     2,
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
      65,    66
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
     115,   120,   124,   127,   131,   133,   137,   139,   141,   143,
     146,   149,   151,   154,   157,   160,   163,   166,   169,   172,
     175,   178,   181,   184,   186,   190,   194,   198,   200,   204,
     208,   210,   214,   218,   222,   224,   228,   232,   236,   240,
     244,   248,   250,   254,   258,   262,   266,   268,   272,   274,
     278,   280,   284,   286,   290,   292,   296,   298,   304,   306,
     308,   312,   314,   316,   318,   320,   322,   324,   326,   328,
     330,   332,   334,   336,   338,   342,   344,   346,   348,   350,
     352,   354,   356,   358,   360,   362,   364,   366,   368,   370,
     372,   374,   377,   381,   383,   386,   390,   394,   396,   400,
     402,   405,   409,   413,   415,   419,   421,   424,   427,   429,
     432,   435,   441,   449,   456,   462,   472,   483,   491,   500,
     510,   511,   513,   516,   519,   523,   527,   530,   533,   537,
     541,   544,   547,   551,   555,   561,   567,   571,   577,   578,
     580,   582,   585,   589,   594,   597,   601,   605,   609,   613,
     617,   621,   626,   629,   632,   638,   641,   643,   646,   652,
     659,   664,   670,   676,   683,   687,   692,   698,   701,   705,
     707,   709,   713,   716,   720,   721,   723,   725,   728,   730
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short int yyrhs[] =
{
     160,     0,    -1,     3,    -1,     4,    -1,     5,    -1,     7,
      -1,     6,    -1,    67,    -1,    52,    -1,    21,    -1,    63,
      -1,    92,    -1,    94,    -1,    68,   121,    69,    -1,    70,
      71,    -1,    70,    98,    71,    -1,    70,    98,    72,    71,
      -1,    73,    96,    74,    -1,    73,    95,    74,    -1,    73,
      95,    72,    96,    74,    -1,    96,   119,    -1,    95,    72,
      96,   119,    -1,    -1,    97,    -1,    72,    -1,    97,    72,
      -1,    99,    75,   119,    -1,    98,    72,    99,    75,   119,
      -1,    63,    -1,     6,    -1,     7,    -1,    93,    -1,   155,
      -1,   100,    73,   121,    74,    -1,   100,    76,    63,    -1,
      12,   100,   103,    -1,   100,    -1,    12,   101,    -1,   100,
     103,    -1,   102,   103,    -1,   102,    73,   121,    74,    -1,
     102,    76,    63,    -1,    68,    69,    -1,    68,   104,    69,
      -1,   119,    -1,   104,    72,   119,    -1,   101,    -1,   102,
      -1,   105,    -1,   105,    44,    -1,   105,    45,    -1,   106,
      -1,    19,   107,    -1,    18,   107,    -1,    27,   107,    -1,
      44,   107,    -1,    65,   107,    -1,    45,   107,    -1,    66,
     107,    -1,    77,   107,    -1,    78,   107,    -1,    79,   107,
      -1,    80,   107,    -1,   107,    -1,   108,    81,   107,    -1,
     108,    67,   107,    -1,   108,    82,   107,    -1,   108,    -1,
     109,    77,   108,    -1,   109,    78,   108,    -1,   109,    -1,
     110,    46,   109,    -1,   110,    47,   109,    -1,   110,    48,
     109,    -1,   110,    -1,   111,    83,   110,    -1,   111,    84,
     110,    -1,   111,    40,   110,    -1,   111,    41,   110,    -1,
     111,    26,   110,    -1,   111,    25,   110,    -1,   111,    -1,
     112,    36,   111,    -1,   112,    37,   111,    -1,   112,    38,
     111,    -1,   112,    39,   111,    -1,   112,    -1,   113,    85,
     112,    -1,   113,    -1,   114,    86,   113,    -1,   114,    -1,
     115,    87,   114,    -1,   115,    -1,   116,    43,   115,    -1,
     116,    -1,   117,    42,   116,    -1,   117,    -1,   117,    88,
     119,    75,   119,    -1,   118,    -1,   156,    -1,   105,   120,
     119,    -1,    89,    -1,    49,    -1,    50,    -1,    51,    -1,
      52,    -1,    53,    -1,    54,    -1,    55,    -1,    56,    -1,
      58,    -1,    59,    -1,    57,    -1,   119,    -1,   121,    72,
     119,    -1,   123,    -1,   125,    -1,   128,    -1,   132,    -1,
     133,    -1,   134,    -1,   135,    -1,   137,    -1,   138,    -1,
     139,    -1,   140,    -1,   141,    -1,   147,    -1,   148,    -1,
     149,    -1,   150,    -1,    70,    71,    -1,    70,   161,    71,
      -1,   122,    -1,   124,   122,    -1,    13,   126,    90,    -1,
      13,   126,     1,    -1,   127,    -1,   126,    72,   127,    -1,
      63,    -1,    63,   131,    -1,    14,   129,    90,    -1,    14,
     129,     1,    -1,   130,    -1,   129,    72,   127,    -1,    63,
      -1,    63,   131,    -1,    89,   119,    -1,    90,    -1,   121,
      90,    -1,   121,     1,    -1,    20,    68,   121,    69,   122,
      -1,    20,    68,   121,    69,   122,    24,   122,    -1,    22,
     122,    23,    68,   121,    69,    -1,    23,    68,   121,    69,
     122,    -1,    11,    68,   136,    90,   136,    90,   136,    69,
     122,    -1,    11,    68,    13,   126,    90,   136,    90,   136,
      69,   122,    -1,    11,    68,   105,    25,   121,    69,   122,
      -1,    11,    68,    13,    63,    25,   121,    69,   122,    -1,
      11,    68,    13,    63,   131,    25,   121,    69,   122,    -1,
      -1,   121,    -1,    15,    90,    -1,    15,     1,    -1,    15,
      63,    90,    -1,    15,    63,     1,    -1,     8,    90,    -1,
       8,     1,    -1,     8,    63,    90,    -1,     8,    63,     1,
      -1,    17,    90,    -1,    17,     1,    -1,    17,   121,    90,
      -1,    17,   121,     1,    -1,    29,    68,   121,    69,   122,
      -1,    28,    68,   121,    69,   142,    -1,    70,   143,    71,
      -1,    70,   143,   146,   143,    71,    -1,    -1,   144,    -1,
     145,    -1,   144,   145,    -1,     9,   121,    75,    -1,     9,
     121,    75,   124,    -1,    10,    75,    -1,    10,    75,   124,
      -1,    63,    75,   122,    -1,    31,   121,    90,    -1,    31,
     121,     1,    -1,    32,   123,   151,    -1,    32,   123,   152,
      -1,    32,   123,   151,   152,    -1,    35,    90,    -1,    35,
       1,    -1,    33,    68,    63,    69,   123,    -1,    34,   123,
      -1,   154,    -1,    18,   154,    -1,    16,    63,    68,    69,
     159,    -1,    16,    63,    68,   158,    69,   159,    -1,    16,
      68,    69,   159,    -1,    16,    68,   158,    69,   159,    -1,
      16,    64,    68,    69,   159,    -1,    16,    64,    68,   158,
      69,   159,    -1,    63,    60,   157,    -1,    61,    69,    60,
     157,    -1,    61,   158,    69,    60,   157,    -1,    62,    71,
      -1,    62,   161,    71,    -1,   119,    -1,    63,    -1,   158,
      72,    63,    -1,    70,    71,    -1,    70,   161,    71,    -1,
      -1,   161,    -1,   162,    -1,   161,   162,    -1,   122,    -1,
     153,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short int yyrline[] =
{
       0,   170,   170,   171,   172,   173,   174,   175,   178,   185,
     186,   187,   188,   189,   190,   191,   192,   196,   197,   198,
     202,   203,   208,   209,   213,   214,   218,   219,   224,   225,
     226,   230,   231,   232,   233,   234,   238,   239,   243,   244,
     245,   246,   250,   251,   255,   256,   260,   261,   265,   266,
     267,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   286,   287,   288,   289,   293,   294,   295,
     299,   300,   301,   302,   306,   307,   309,   311,   313,   315,
     317,   322,   323,   324,   325,   326,   330,   331,   335,   336,
     340,   341,   345,   346,   351,   352,   357,   358,   363,   364,
     365,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   385,   386,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   409,   410,   414,   415,   419,   421,   431,   432,   437,
     438,   442,   444,   454,   455,   460,   461,   465,   469,   473,
     475,   483,   484,   489,   490,   491,   494,   497,   500,   503,
     509,   510,   514,   515,   519,   520,   527,   528,   532,   533,
     541,   542,   546,   547,   555,   560,   565,   566,   571,   572,
     576,   577,   581,   582,   586,   587,   591,   596,   597,   604,
     605,   606,   610,   611,   620,   625,   629,   631,   635,   636,
     641,   643,   645,   647,   652,   654,   656,   661,   663,   666,
     675,   676,   680,   682,   687,   690,   695,   696,   700,   701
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
  "ARROWLBRACE", "IDENT", "FUNCEXPRIDENT", "AUTOPLUSPLUS",
  "AUTOMINUSMINUS", "'/'", "'('", "')'", "'{'", "'}'", "','", "'['", "']'",
  "':'", "'.'", "'+'", "'-'", "'~'", "'!'", "'*'", "'%'", "'<'", "'>'",
  "'&'", "'^'", "'|'", "'?'", "'='", "';'", "$accept", "Literal",
  "PrimaryExpr", "ArrayLiteral", "ElementList", "ElisionOpt", "Elision",
  "PropertyNameAndValueList", "PropertyName", "MemberExpr", "NewExpr",
  "CallExpr", "Arguments", "ArgumentList", "LeftHandSideExpr",
  "PostfixExpr", "UnaryExpr", "MultiplicativeExpr", "AdditiveExpr",
  "ShiftExpr", "RelationalExpr", "EqualityExpr", "BitwiseANDExpr",
  "BitwiseXORExpr", "BitwiseORExpr", "LogicalANDExpr", "LogicalORExpr",
  "ConditionalExpr", "AssignmentExpr", "AssignmentOperator", "Expr",
  "Statement", "Block", "StatementList", "VariableStatement",
  "VariableDeclarationList", "VariableDeclaration", "ConstStatement",
  "ConstDeclarationList", "ConstDeclaration", "Initializer",
  "EmptyStatement", "ExprStatement", "IfStatement", "IterationStatement",
  "ExprOpt", "ContinueStatement", "BreakStatement", "ReturnStatement",
  "WithStatement", "SwitchStatement", "CaseBlock", "CaseClausesOpt",
  "CaseClauses", "CaseClause", "DefaultClause", "LabelledStatement",
  "ThrowStatement", "TryStatement", "DebuggerStatement", "Catch",
  "Finally", "FunctionDeclaration", "FunctionDeclarationInternal",
  "FunctionExpr", "ArrowFunction", "ArrowBody", "FormalParameterList",
  "FunctionBody", "Program", "SourceElements", "SourceElement", 0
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
     315,   316,   317,   318,   319,   320,   321,    47,    40,    41,
     123,   125,    44,    91,    93,    58,    46,    43,    45,   126,
      33,    42,    37,    60,    62,    38,    94,   124,    63,    61,
      59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned char yyr1[] =
{
       0,    91,    92,    92,    92,    92,    92,    92,    92,    93,
      93,    93,    93,    93,    93,    93,    93,    94,    94,    94,
      95,    95,    96,    96,    97,    97,    98,    98,    99,    99,
      99,   100,   100,   100,   100,   100,   101,   101,   102,   102,
     102,   102,   103,   103,   104,   104,   105,   105,   106,   106,
     106,   107,   107,   107,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   108,   108,   108,   108,   109,   109,   109,
     110,   110,   110,   110,   111,   111,   111,   111,   111,   111,
     111,   112,   112,   112,   112,   112,   113,   113,   114,   114,
     115,   115,   116,   116,   117,   117,   118,   118,   119,   119,
     119,   120,   120,   120,   120,   120,   120,   120,   120,   120,
     120,   120,   120,   121,   121,   122,   122,   122,   122,   122,
     122,   122,   122,   122,   122,   122,   122,   122,   122,   122,
     122,   123,   123,   124,   124,   125,   125,   126,   126,   127,
     127,   128,   128,   129,   129,   130,   130,   131,   132,   133,
     133,   134,   134,   135,   135,   135,   135,   135,   135,   135,
     136,   136,   137,   137,   137,   137,   138,   138,   138,   138,
     139,   139,   139,   139,   140,   141,   142,   142,   143,   143,
     144,   144,   145,   145,   146,   146,   147,   148,   148,   149,
     149,   149,   150,   150,   151,   152,   153,   153,   154,   154,
     155,   155,   155,   155,   156,   156,   156,   157,   157,   157,
     158,   158,   159,   159,   160,   160,   161,   161,   162,   162
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     2,     3,     4,     3,     3,     5,
       2,     4,     0,     1,     1,     2,     3,     5,     1,     1,
       1,     1,     1,     4,     3,     3,     1,     2,     2,     2,
       4,     3,     2,     3,     1,     3,     1,     1,     1,     2,
       2,     1,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     1,     3,     3,     3,     1,     3,     3,
       1,     3,     3,     3,     1,     3,     3,     3,     3,     3,
       3,     1,     3,     3,     3,     3,     1,     3,     1,     3,
       1,     3,     1,     3,     1,     3,     1,     5,     1,     1,
       3,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     3,     1,     2,     3,     3,     1,     3,     1,
       2,     3,     3,     1,     3,     1,     2,     2,     1,     2,
       2,     5,     7,     6,     5,     9,    10,     7,     8,     9,
       0,     1,     2,     2,     3,     3,     2,     2,     3,     3,
       2,     2,     3,     3,     5,     5,     3,     5,     0,     1,
       1,     2,     3,     4,     2,     3,     3,     3,     3,     3,
       3,     4,     2,     2,     5,     2,     1,     2,     5,     6,
       4,     5,     5,     6,     3,     4,     5,     2,     3,     1,
       1,     3,     2,     3,     0,     1,     1,     2,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned char yydefact[] =
{
     214,     2,     3,     4,     6,     5,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     9,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     8,     0,
      10,     0,     0,     7,     0,     0,    22,     0,     0,     0,
       0,   148,    11,    31,    12,    36,    46,    47,    48,    51,
      63,    67,    70,    74,    81,    86,    88,    90,    92,    94,
      96,    98,   113,     0,   218,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   124,   125,   126,   127,   128,   129,
     130,   219,   196,    32,    99,     0,   215,   216,   167,     0,
     166,   160,     0,    10,     0,    36,    37,   139,     0,   137,
     145,     0,   143,   163,     0,   162,     0,     0,     0,   171,
       0,    10,   170,     0,    48,    53,   197,    52,     0,     0,
       0,    54,     0,     0,     0,     0,     0,   193,   192,    55,
      57,   210,     0,     0,     0,     0,    56,    58,     0,     6,
       5,    10,    14,     0,     0,     0,    24,     0,     0,    23,
      59,    60,    61,    62,     0,     0,     0,    38,     0,     0,
      39,    49,    50,   102,   103,   104,   105,   106,   107,   108,
     109,   112,   110,   111,   101,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     150,     0,   149,     1,   217,   169,   168,     0,    48,   161,
       0,    29,    30,    28,    14,    35,     0,   140,   136,     0,
     135,   146,   142,     0,   141,   165,   164,     0,     0,     0,
       0,   173,   172,     0,     0,     0,     0,     0,   188,   187,
     131,     0,     0,   189,   190,     0,     0,     0,     0,   209,
     204,   186,    13,    15,     0,     0,   132,    22,    18,    17,
      20,    25,    42,     0,    44,     0,    34,     0,    41,   100,
      65,    64,    66,    68,    69,    71,    72,    73,    80,    79,
      77,    78,    75,    76,    82,    83,    84,    85,    87,    89,
      91,    93,    95,     0,   114,   139,     0,     0,   160,   147,
     138,   144,     0,     0,     0,     0,     0,   200,     0,     0,
       0,     0,     0,     0,     0,   195,   191,   205,     0,   211,
     207,     0,    16,     0,    26,     0,    43,     0,    33,    40,
       0,     0,   140,   160,     0,     0,   198,     0,   202,     0,
     212,     0,   201,   151,     0,   154,   178,   175,   174,     0,
     206,   208,     0,    19,    21,    45,    97,     0,     0,     0,
       0,   160,   199,   203,   213,     0,   153,     0,     0,   179,
     180,     0,    27,     0,     0,   160,   157,     0,   152,     0,
       0,   176,   178,   181,   194,   158,     0,     0,     0,   182,
     184,     0,   159,     0,   155,   133,   183,   185,   177,   156,
     134
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short int yydefgoto[] =
{
      -1,    42,    43,    44,   147,   148,   149,   143,   144,    45,
      46,    47,   157,   263,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,   175,
      63,    64,    65,   396,    66,    98,    99,    67,   101,   102,
     217,    68,    69,    70,    71,   210,    72,    73,    74,    75,
      76,   347,   368,   369,   370,   382,    77,    78,    79,    80,
     243,   244,    81,    82,    83,    84,   250,   133,   307,    85,
     145,    87
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -279
static const short int yypact[] =
{
     970,  -279,  -279,  -279,  -279,  -279,    11,   -16,  1562,    -4,
       8,    13,   127,    88,  1465,  1543,     5,  -279,  1050,    18,
    1543,    70,    75,  1435,    28,    35,  1543,  1543,  -279,    -2,
     -32,  1543,  1543,  -279,  1435,   410,    80,  1543,  1543,  1543,
    1543,  -279,  -279,  -279,  -279,    -8,  -279,    12,  1229,  -279,
    -279,   -37,   -60,   179,   134,   175,    62,    76,    82,   139,
     -19,  -279,  -279,    30,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,   176,   970,  -279,  -279,    40,
    -279,   203,   -15,  -279,    51,    -8,  -279,   110,    39,  -279,
     110,    46,  -279,  -279,    41,  -279,   182,   195,    72,  -279,
    1543,   183,  -279,    47,    79,  -279,  -279,  -279,  1435,   233,
    1435,  -279,  1435,  1435,    49,   490,   159,  -279,  -279,  -279,
    -279,  -279,   207,    27,  1171,  1050,  -279,  -279,   108,   197,
     204,   -32,  1138,   133,   215,   570,  -279,   -35,  1249,   220,
    -279,  -279,  -279,  -279,  1327,  1435,   239,  -279,  1435,   241,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  1435,  1543,  1543,  1543,  1543,
    1543,  1543,  1543,  1543,  1543,  1543,  1543,  1543,  1543,  1543,
    1543,  1543,  1543,  1543,  1543,  1543,  1543,  1543,  1543,  1435,
    -279,  1435,  -279,  -279,  -279,  -279,  -279,   245,  1592,   237,
     221,  -279,  -279,  -279,  -279,  -279,  1435,  -279,  -279,    -4,
    -279,  -279,  -279,    -4,  -279,  -279,  -279,    94,   101,   240,
     125,  -279,  -279,   131,   244,   188,   189,   193,  -279,  -279,
    -279,   246,    28,   279,  -279,  1171,   255,   253,   650,  -279,
    -279,  -279,  -279,  -279,    71,  1435,  -279,    80,  -279,  -279,
    -279,  -279,  -279,   205,  -279,    10,  -279,   170,  -279,  -279,
    -279,  -279,  -279,   -37,   -37,   -60,   -60,   -60,   179,   179,
     179,   179,   179,   179,   134,   134,   134,   134,   175,    62,
      76,    82,   139,   242,  -279,   -14,   -34,  1435,  1435,  -279,
    -279,  -279,   240,   206,   240,   217,   730,  -279,   240,  1050,
    1435,  1050,   248,  1050,   256,  -279,  -279,  -279,  1171,  -279,
    -279,   810,  -279,   247,  -279,  1357,  -279,  1435,  -279,  -279,
    1435,  1435,   295,  1435,   225,   235,  -279,   240,  -279,   240,
    -279,   890,  -279,   302,   227,  -279,   318,  -279,  -279,   259,
    -279,  -279,  1435,  -279,  -279,  -279,  -279,   229,  1435,   243,
    1050,  1435,  -279,  -279,  -279,  1050,  -279,  1435,    19,   318,
    -279,    28,  -279,  1050,   234,  1435,  -279,   260,  -279,   -21,
     257,  -279,   318,  -279,  -279,  -279,  1050,   261,  1050,  1050,
    1050,   263,  -279,  1050,  -279,  -279,  1050,  1050,  -279,  -279,
    -279
};

/* YYPGOTO[NTERM-NUM].  */
static const short int yypgoto[] =
{
    -279,  -279,  -279,  -279,  -279,    74,  -279,  -279,    81,   328,
     329,  -279,   -31,  -279,   214,  -279,    -5,   105,    50,    -1,
      45,   144,   145,   143,   146,   147,  -279,  -279,  -129,  -279,
     -10,   -18,   -22,   -49,  -279,   137,  -157,  -279,  -279,  -279,
     -93,  -279,  -279,  -279,  -279,  -278,  -279,  -279,  -279,  -279,
    -279,  -279,   -36,  -279,   -17,  -279,  -279,  -279,  -279,  -279,
    -279,   107,  -279,   339,  -279,  -279,  -239,  -100,  -158,  -279,
       1,   -82
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -132
static const short int yytable[] =
{
     119,    86,   126,   113,   204,   249,   317,   221,   230,   115,
     117,   331,    88,   124,   103,   121,   160,   179,   180,   260,
     335,   129,   130,   198,   138,   264,   136,   137,   134,   380,
     176,   200,   150,   151,   152,   153,   127,   257,   219,   258,
     218,   205,   225,   135,   177,   178,   269,   222,   231,   107,
     238,   201,    91,   108,   389,   359,   333,   211,   212,    97,
     154,   131,   300,   204,   215,   155,   301,   132,   156,   199,
     293,   100,   294,   118,    89,   216,   104,   211,   212,   350,
     154,   209,   201,   377,   328,   158,   120,   299,   159,   109,
     381,     1,     2,     3,     4,     5,   246,   387,   125,   247,
       8,    90,   201,   105,    92,   115,   110,    15,   233,    17,
     235,   219,   236,   237,   213,    20,   249,   251,   223,   201,
     202,   201,   214,   161,   162,   128,   324,   303,   305,   220,
     206,   226,    26,    27,   213,   131,   224,   232,   122,   239,
      28,   229,   322,   123,   336,   265,   338,   194,   267,    29,
     342,   111,   146,    31,    32,    33,    34,   131,    94,   184,
     185,    36,   195,   302,   131,    37,    38,    39,    40,   196,
     304,   270,   271,   272,   186,   187,   203,   252,   112,   362,
     201,   363,   197,   278,   279,   280,   281,   282,   283,   249,
     106,   107,   241,   242,   308,   108,   354,   247,   355,   216,
     309,   356,   332,   201,   253,   254,     1,     2,     3,     4,
       5,   190,   191,   192,   193,     8,   207,   188,   189,    92,
     315,   110,    15,   372,    17,   181,   182,   183,   114,   114,
      20,   275,   276,   277,   114,   284,   285,   286,   287,   204,
     114,   114,   201,   134,   329,   114,   114,    26,    27,   321,
     227,   114,   114,   114,   114,    28,   234,   311,   312,   204,
     201,   201,   313,   228,    29,   201,   111,   245,    31,    32,
      33,    34,   -29,    94,   326,   337,    36,   327,   247,   -30,
      37,    38,    39,    40,   273,   274,   339,   334,   209,   247,
     255,   343,   261,   345,   360,   348,   366,   201,   373,   201,
     344,   201,   266,   386,   268,   208,   201,   341,   295,   201,
     306,   298,   310,   242,   314,   318,   319,   330,   346,   349,
     358,   357,   352,   209,   114,   361,   365,   367,   371,   388,
     393,   325,   390,   375,   398,   323,    95,    96,   288,   290,
     289,   397,   376,   291,   296,   292,   391,   378,   374,   384,
     316,   209,   383,   116,     0,   385,     0,   379,     0,     0,
       0,     0,     0,     0,     0,   209,     0,     0,   392,     0,
     394,   395,   395,     0,     0,   399,     0,     0,   400,   400,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     114,   114,   114,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   114,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   114,     1,     2,     3,   139,   140,     6,     0,
       0,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,   141,     0,    31,    32,    33,    34,     0,
      35,   142,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   240,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   256,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   320,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   340,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   351,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,   364,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,     0,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      41,     7,     8,     9,    10,    11,    92,    13,   110,    15,
      16,    17,    18,    19,     0,     0,     0,    20,    21,    22,
       0,    23,    24,     0,     0,    25,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,    30,     0,    31,    32,    33,    34,     0,
      35,     0,     0,    36,     0,     0,     0,    37,    38,    39,
      40,     0,     0,     0,     0,     0,     0,     0,  -131,     0,
      41,  -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,
    -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,
    -131,  -131,  -131,     0,     0,  -131,  -131,  -131,     0,  -131,
    -131,     0,     0,  -131,     1,     2,     3,     4,     5,     0,
       0,     0,     0,     8,     0,     0,     0,    92,     0,   110,
      15,     0,    17,     0,     0,     0,     0,     0,    20,  -131,
       0,  -131,     0,  -131,  -131,     0,     0,     0,  -131,  -131,
       0,     0,     0,     0,     0,    26,    27,  -131,  -131,     0,
       0,     0,     0,    28,     0,     0,     0,     0,     0,     0,
       0,     0,    29,   248,   111,     0,    31,    32,    33,    34,
       0,    94,     0,     0,    36,     0,     0,     0,    37,    38,
      39,    40,     1,     2,     3,     4,     5,     0,     0,     0,
       0,     8,     0,     0,     0,    92,     0,   110,    15,     0,
      17,     0,     0,   161,   162,     0,    20,     0,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,   111,     0,    31,    32,    33,    34,   174,    94,
       0,     0,    36,   259,     0,     0,    37,    38,    39,    40,
       1,     2,     3,     4,     5,     0,     0,     0,     0,     8,
       0,     0,     0,    92,     0,   110,    15,     0,    17,     0,
       0,     0,     0,     0,    20,     0,     0,     0,     0,     0,
       1,     2,     3,     4,     5,     0,     0,     0,     0,     8,
       0,    26,    27,    92,     0,   110,    15,     0,    17,    28,
       0,     0,     0,     0,    20,     0,     0,     0,    29,     0,
     111,     0,    31,    32,    33,    34,   262,    94,     0,     0,
      36,    26,    27,     0,    37,    38,    39,    40,     0,    28,
       0,     0,     0,     0,     0,     0,     0,     0,    29,     0,
     111,     0,    31,    32,    33,    34,     0,    94,     0,     0,
      36,   353,     0,     0,    37,    38,    39,    40,     1,     2,
       3,     4,     5,     0,     0,     0,     0,     8,     0,     0,
       0,    92,     0,   110,    15,     0,    17,     0,     0,     0,
       0,     0,    20,     0,     0,     0,     0,     0,     1,     2,
       3,     4,     5,     0,     0,     0,     0,     8,     0,    26,
      27,    12,     0,   110,    15,     0,    17,    28,     0,     0,
       0,     0,    20,     0,     0,     0,    29,     0,   111,     0,
      31,    32,    33,    34,     0,    94,     0,     0,    36,    26,
      27,     0,    37,    38,    39,    40,     0,    28,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    93,     0,
      31,    32,    33,    34,     0,    94,     0,     0,    36,     0,
       0,     0,    37,    38,    39,    40,     1,     2,     3,     4,
       5,     0,     0,     0,     0,     8,     0,     0,     0,    92,
       0,   110,    15,     0,    17,     1,     2,     3,     4,     5,
      20,     0,     0,     0,     8,     0,     0,     0,    92,     0,
       0,     0,     0,    17,     0,     0,     0,    26,    27,     0,
       0,     0,     0,     0,     0,    28,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    93,     0,    31,    32,
      33,    34,     0,    94,    28,     0,    36,   297,     0,     0,
      37,    38,    39,    40,     0,    93,     0,     0,     0,    33,
      34,     0,    94,     0,     0,    36,   161,   162,     0,     0,
       0,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   174
};

static const short int yycheck[] =
{
      18,     0,    24,    13,    86,   134,   245,   100,   108,    14,
      15,    25,     1,    23,     1,    20,    47,    77,    78,   148,
     298,    26,    27,    42,    34,   154,    31,    32,    60,    10,
      67,     1,    37,    38,    39,    40,     1,    72,    72,    74,
       1,     1,     1,    75,    81,    82,   175,     1,     1,    64,
       1,    72,    68,    68,    75,   333,    90,     6,     7,    63,
      68,    63,   219,   145,    95,    73,   223,    69,    76,    88,
     199,    63,   201,    68,    63,    89,    63,     6,     7,   318,
      68,    91,    72,   361,    74,    73,    68,   216,    76,     1,
      71,     3,     4,     5,     6,     7,    69,   375,    70,    72,
      12,    90,    72,    90,    16,   110,    18,    19,   118,    21,
     120,    72,   122,   123,    63,    27,   245,   135,    72,    72,
      90,    72,    71,    44,    45,    90,   255,   227,   228,    90,
      90,    90,    44,    45,    63,    63,    90,    90,    68,    90,
      52,    69,    71,    68,   302,   155,   304,    85,   158,    61,
     308,    63,    72,    65,    66,    67,    68,    63,    70,    25,
      26,    73,    86,    69,    63,    77,    78,    79,    80,    87,
      69,   176,   177,   178,    40,    41,     0,    69,    90,   337,
      72,   339,    43,   184,   185,   186,   187,   188,   189,   318,
      63,    64,    33,    34,    69,    68,   325,    72,   327,    89,
      69,   330,   295,    72,    71,    72,     3,     4,     5,     6,
       7,    36,    37,    38,    39,    12,    13,    83,    84,    16,
     242,    18,    19,   352,    21,    46,    47,    48,    14,    15,
      27,   181,   182,   183,    20,   190,   191,   192,   193,   321,
      26,    27,    72,    60,    74,    31,    32,    44,    45,   248,
      68,    37,    38,    39,    40,    52,    23,    69,    69,   341,
      72,    72,    69,    68,    61,    72,    63,    60,    65,    66,
      67,    68,    75,    70,    69,    69,    73,    72,    72,    75,
      77,    78,    79,    80,   179,   180,    69,   297,   298,    72,
      75,   309,    72,   311,    69,   313,    69,    72,    69,    72,
     310,    72,    63,    69,    63,    91,    72,   306,    63,    72,
      70,    90,    68,    34,    68,    60,    63,    75,    70,    63,
      25,   331,    75,   333,   110,    90,    24,     9,    69,    69,
      69,   257,    75,    90,    71,   254,     8,     8,   194,   196,
     195,   390,   360,   197,   207,   198,   382,   365,   358,   371,
     243,   361,   369,    14,    -1,   373,    -1,   367,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   375,    -1,    -1,   386,    -1,
     388,   389,   390,    -1,    -1,   393,    -1,    -1,   396,   397,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,     3,     4,     5,     6,     7,     8,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    71,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    -1,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      90,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    -1,    -1,    27,    28,    29,
      -1,    31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    63,    -1,    65,    66,    67,    68,    -1,
      70,    -1,    -1,    73,    -1,    -1,    -1,    77,    78,    79,
      80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     0,    -1,
      90,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    -1,    -1,    27,    28,    29,    -1,    31,
      32,    -1,    -1,    35,     3,     4,     5,     6,     7,    -1,
      -1,    -1,    -1,    12,    -1,    -1,    -1,    16,    -1,    18,
      19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    27,    61,
      -1,    63,    -1,    65,    66,    -1,    -1,    -1,    70,    71,
      -1,    -1,    -1,    -1,    -1,    44,    45,    79,    80,    -1,
      -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    62,    63,    -1,    65,    66,    67,    68,
      -1,    70,    -1,    -1,    73,    -1,    -1,    -1,    77,    78,
      79,    80,     3,     4,     5,     6,     7,    -1,    -1,    -1,
      -1,    12,    -1,    -1,    -1,    16,    -1,    18,    19,    -1,
      21,    -1,    -1,    44,    45,    -1,    27,    -1,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    63,    -1,    65,    66,    67,    68,    89,    70,
      -1,    -1,    73,    74,    -1,    -1,    77,    78,    79,    80,
       3,     4,     5,     6,     7,    -1,    -1,    -1,    -1,    12,
      -1,    -1,    -1,    16,    -1,    18,    19,    -1,    21,    -1,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,
       3,     4,     5,     6,     7,    -1,    -1,    -1,    -1,    12,
      -1,    44,    45,    16,    -1,    18,    19,    -1,    21,    52,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    61,    -1,
      63,    -1,    65,    66,    67,    68,    69,    70,    -1,    -1,
      73,    44,    45,    -1,    77,    78,    79,    80,    -1,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,
      63,    -1,    65,    66,    67,    68,    -1,    70,    -1,    -1,
      73,    74,    -1,    -1,    77,    78,    79,    80,     3,     4,
       5,     6,     7,    -1,    -1,    -1,    -1,    12,    -1,    -1,
      -1,    16,    -1,    18,    19,    -1,    21,    -1,    -1,    -1,
      -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,     3,     4,
       5,     6,     7,    -1,    -1,    -1,    -1,    12,    -1,    44,
      45,    16,    -1,    18,    19,    -1,    21,    52,    -1,    -1,
      -1,    -1,    27,    -1,    -1,    -1,    61,    -1,    63,    -1,
      65,    66,    67,    68,    -1,    70,    -1,    -1,    73,    44,
      45,    -1,    77,    78,    79,    80,    -1,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,    -1,
      65,    66,    67,    68,    -1,    70,    -1,    -1,    73,    -1,
      -1,    -1,    77,    78,    79,    80,     3,     4,     5,     6,
       7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    16,
      -1,    18,    19,    -1,    21,     3,     4,     5,     6,     7,
      27,    -1,    -1,    -1,    12,    -1,    -1,    -1,    16,    -1,
      -1,    -1,    -1,    21,    -1,    -1,    -1,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    63,    -1,    65,    66,
      67,    68,    -1,    70,    52,    -1,    73,    25,    -1,    -1,
      77,    78,    79,    80,    -1,    63,    -1,    -1,    -1,    67,
      68,    -1,    70,    -1,    -1,    73,    44,    45,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned char yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      27,    28,    29,    31,    32,    35,    44,    45,    52,    61,
      63,    65,    66,    67,    68,    70,    73,    77,    78,    79,
      80,    90,    92,    93,    94,   100,   101,   102,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   119,   121,   122,   123,   125,   128,   132,   133,
     134,   135,   137,   138,   139,   140,   141,   147,   148,   149,
     150,   153,   154,   155,   156,   160,   161,   162,     1,    63,
      90,    68,    16,    63,    70,   100,   101,    63,   126,   127,
      63,   129,   130,     1,    63,    90,    63,    64,    68,     1,
      18,    63,    90,   121,   105,   107,   154,   107,    68,   122,
      68,   107,    68,    68,   121,    70,   123,     1,    90,   107,
     107,    63,    69,   158,    60,    75,   107,   107,   121,     6,
       7,    63,    71,    98,    99,   161,    72,    95,    96,    97,
     107,   107,   107,   107,    68,    73,    76,   103,    73,    76,
     103,    44,    45,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    89,   120,    67,    81,    82,    77,
      78,    46,    47,    48,    25,    26,    40,    41,    83,    84,
      36,    37,    38,    39,    85,    86,    87,    43,    42,    88,
       1,    72,    90,     0,   162,     1,    90,    13,   105,   121,
     136,     6,     7,    63,    71,   103,    89,   131,     1,    72,
      90,   131,     1,    72,    90,     1,    90,    68,    68,    69,
     158,     1,    90,   121,    23,   121,   121,   121,     1,    90,
      71,    33,    34,   151,   152,    60,    69,    72,    62,   119,
     157,   122,    69,    71,    72,    75,    71,    72,    74,    74,
     119,    72,    69,   104,   119,   121,    63,   121,    63,   119,
     107,   107,   107,   108,   108,   109,   109,   109,   110,   110,
     110,   110,   110,   110,   111,   111,   111,   111,   112,   113,
     114,   115,   116,   119,   119,    63,   126,    25,    90,   119,
     127,   127,    69,   158,    69,   158,    70,   159,    69,    69,
      68,    69,    69,    69,    68,   123,   152,   157,    60,    63,
      71,   161,    71,    99,   119,    96,    69,    72,    74,    74,
      75,    25,   131,    90,   121,   136,   159,    69,   159,    69,
      71,   161,   159,   122,   121,   122,    70,   142,   122,    63,
     157,    71,    75,    74,   119,   119,   119,   121,    25,   136,
      69,    90,   159,   159,    71,    24,    69,     9,   143,   144,
     145,    69,   119,    69,   121,    90,   122,   136,   122,   121,
      10,    71,   146,   145,   123,   122,    69,   136,    69,    75,
      75,   143,   122,    69,   122,   122,   124,   124,    71,   122,
     122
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
    { (yyval.args) = new ArgumentsNode(); ;}
    break;

  case 43:
#line 251 "grammar.y"
    { (yyval.args) = new ArgumentsNode((yyvsp[-1].alist)); ;}
    break;

  case 44:
#line 255 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[0].node)); ;}
    break;

  case 45:
#line 256 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[-2].alist), (yyvsp[0].node)); ;}
    break;

  case 49:
#line 266 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpPlusPlus); ;}
    break;

  case 50:
#line 267 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpMinusMinus); ;}
    break;

  case 52:
#line 272 "grammar.y"
    { (yyval.node) = new DeleteNode((yyvsp[0].node)); ;}
    break;

  case 53:
#line 273 "grammar.y"
    { (yyval.node) = new VoidNode((yyvsp[0].node)); ;}
    break;

  case 54:
#line 274 "grammar.y"
    { (yyval.node) = new TypeOfNode((yyvsp[0].node)); ;}
    break;

  case 55:
#line 275 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 56:
#line 276 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 57:
#line 277 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 58:
#line 278 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 59:
#line 279 "grammar.y"
    { (yyval.node) = new UnaryPlusNode((yyvsp[0].node)); ;}
    break;

  case 60:
#line 280 "grammar.y"
    { (yyval.node) = new NegateNode((yyvsp[0].node)); ;}
    break;

  case 61:
#line 281 "grammar.y"
    { (yyval.node) = new BitwiseNotNode((yyvsp[0].node)); ;}
    break;

  case 62:
#line 282 "grammar.y"
    { (yyval.node) = new LogicalNotNode((yyvsp[0].node)); ;}
    break;

  case 64:
#line 287 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '*'); ;}
    break;

  case 65:
#line 288 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '/'); ;}
    break;

  case 66:
#line 289 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node),(yyvsp[0].node),'%'); ;}
    break;

  case 68:
#line 294 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '+'); ;}
    break;

  case 69:
#line 295 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '-'); ;}
    break;

  case 71:
#line 300 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpLShift, (yyvsp[0].node)); ;}
    break;

  case 72:
#line 301 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpRShift, (yyvsp[0].node)); ;}
    break;

  case 73:
#line 302 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpURShift, (yyvsp[0].node)); ;}
    break;

  case 75:
#line 308 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLess, (yyvsp[0].node)); ;}
    break;

  case 76:
#line 310 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreater, (yyvsp[0].node)); ;}
    break;

  case 77:
#line 312 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLessEq, (yyvsp[0].node)); ;}
    break;

  case 78:
#line 314 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreaterEq, (yyvsp[0].node)); ;}
    break;

  case 79:
#line 316 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpInstanceOf, (yyvsp[0].node)); ;}
    break;

  case 80:
#line 318 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpIn, (yyvsp[0].node)); ;}
    break;

  case 82:
#line 323 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpEqEq, (yyvsp[0].node)); ;}
    break;

  case 83:
#line 324 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpNotEq, (yyvsp[0].node)); ;}
    break;

  case 84:
#line 325 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrEq, (yyvsp[0].node)); ;}
    break;

  case 85:
#line 326 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrNEq, (yyvsp[0].node));;}
    break;

  case 87:
#line 331 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitAnd, (yyvsp[0].node)); ;}
    break;

  case 89:
#line 336 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitXOr, (yyvsp[0].node)); ;}
    break;

  case 91:
#line 341 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitOr, (yyvsp[0].node)); ;}
    break;

  case 93:
#line 347 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpAnd, (yyvsp[0].node)); ;}
    break;

  case 95:
#line 353 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpOr, (yyvsp[0].node)); ;}
    break;

  case 97:
#line 359 "grammar.y"
    { (yyval.node) = new ConditionalNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 100:
#line 366 "grammar.y"
    { (yyval.node) = new AssignNode((yyvsp[-2].node), (yyvsp[-1].op), (yyvsp[0].node));;}
    break;

  case 101:
#line 370 "grammar.y"
    { (yyval.op) = OpEqual; ;}
    break;

  case 102:
#line 371 "grammar.y"
    { (yyval.op) = OpPlusEq; ;}
    break;

  case 103:
#line 372 "grammar.y"
    { (yyval.op) = OpMinusEq; ;}
    break;

  case 104:
#line 373 "grammar.y"
    { (yyval.op) = OpMultEq; ;}
    break;

  case 105:
#line 374 "grammar.y"
    { (yyval.op) = OpDivEq; ;}
    break;

  case 106:
#line 375 "grammar.y"
    { (yyval.op) = OpLShift; ;}
    break;

  case 107:
#line 376 "grammar.y"
    { (yyval.op) = OpRShift; ;}
    break;

  case 108:
#line 377 "grammar.y"
    { (yyval.op) = OpURShift; ;}
    break;

  case 109:
#line 378 "grammar.y"
    { (yyval.op) = OpAndEq; ;}
    break;

  case 110:
#line 379 "grammar.y"
    { (yyval.op) = OpXOrEq; ;}
    break;

  case 111:
#line 380 "grammar.y"
    { (yyval.op) = OpOrEq; ;}
    break;

  case 112:
#line 381 "grammar.y"
    { (yyval.op) = OpModEq; ;}
    break;

  case 114:
#line 386 "grammar.y"
    { (yyval.node) = new CommaNode((yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 131:
#line 409 "grammar.y"
    { (yyval.stat) = new BlockNode(0); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 132:
#line 410 "grammar.y"
    { (yyval.stat) = new BlockNode((yyvsp[-1].srcs)); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 133:
#line 414 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[0].stat)); ;}
    break;

  case 134:
#line 415 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[-1].slist), (yyvsp[0].stat)); ;}
    break;

  case 135:
#line 419 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 136:
#line 421 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 137:
#line 431 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 138:
#line 433 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 139:
#line 437 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Variable); ;}
    break;

  case 140:
#line 438 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Variable); ;}
    break;

  case 141:
#line 442 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 142:
#line 444 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 143:
#line 454 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 144:
#line 456 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 145:
#line 460 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Constant); ;}
    break;

  case 146:
#line 461 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Constant); ;}
    break;

  case 147:
#line 465 "grammar.y"
    { (yyval.init) = new AssignExprNode((yyvsp[0].node)); ;}
    break;

  case 148:
#line 469 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 149:
#line 473 "grammar.y"
    { (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
                                     DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 150:
#line 475 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
				       DBG((yyval.stat), (yylsp[-1]), (yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 151:
#line 483 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-2].node),(yyvsp[0].stat),0);DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 152:
#line 485 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-4].node),(yyvsp[-2].stat),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-6]),(yylsp[-3])); ;}
    break;

  case 153:
#line 489 "grammar.y"
    { (yyval.stat)=new DoWhileNode((yyvsp[-4].stat),(yyvsp[-1].node));DBG((yyval.stat),(yylsp[-5]),(yylsp[-3]));;}
    break;

  case 154:
#line 490 "grammar.y"
    { (yyval.stat) = new WhileNode((yyvsp[-2].node),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 155:
#line 492 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].node),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 156:
#line 495 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].vlist),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-9]),(yylsp[-1])); ;}
    break;

  case 157:
#line 498 "grammar.y"
    { (yyval.stat) = new ForInNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-6]),(yylsp[-1])); ;}
    break;

  case 158:
#line 501 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-4].ident),0,(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-7]),(yylsp[-1])); ;}
    break;

  case 159:
#line 504 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-5].ident),(yyvsp[-4].init),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 160:
#line 509 "grammar.y"
    { (yyval.node) = 0; ;}
    break;

  case 162:
#line 514 "grammar.y"
    { (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 163:
#line 515 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0]));
                                     } else
				       YYABORT; ;}
    break;

  case 164:
#line 519 "grammar.y"
    { (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 165:
#line 520 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident));DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 166:
#line 527 "grammar.y"
    { (yyval.stat) = new BreakNode();DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 167:
#line 528 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 168:
#line 532 "grammar.y"
    { (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 169:
#line 533 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT;
                                   ;}
    break;

  case 170:
#line 541 "grammar.y"
    { (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 171:
#line 542 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 172:
#line 546 "grammar.y"
    { (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 173:
#line 547 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     }
                                     else
				       YYABORT; ;}
    break;

  case 174:
#line 555 "grammar.y"
    { (yyval.stat) = new WithNode((yyvsp[-2].node),(yyvsp[0].stat));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 175:
#line 560 "grammar.y"
    { (yyval.stat) = new SwitchNode((yyvsp[-2].node), (yyvsp[0].cblk));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 176:
#line 565 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-1].clist), 0, 0); ;}
    break;

  case 177:
#line 567 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-3].clist), (yyvsp[-2].ccl), (yyvsp[-1].clist)); ;}
    break;

  case 178:
#line 571 "grammar.y"
    { (yyval.clist) = 0; ;}
    break;

  case 180:
#line 576 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[0].ccl)); ;}
    break;

  case 181:
#line 577 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[-1].clist), (yyvsp[0].ccl)); ;}
    break;

  case 182:
#line 581 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-1].node)); ;}
    break;

  case 183:
#line 582 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-2].node), (yyvsp[0].slist)); ;}
    break;

  case 184:
#line 586 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0); ;}
    break;

  case 185:
#line 587 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0, (yyvsp[0].slist)); ;}
    break;

  case 186:
#line 591 "grammar.y"
    { (yyvsp[0].stat)->pushLabel(*(yyvsp[-2].ident));
                                     (yyval.stat) = new LabelNode(*(yyvsp[-2].ident), (yyvsp[0].stat)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1])); ;}
    break;

  case 187:
#line 596 "grammar.y"
    { (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 188:
#line 597 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     } else {
				       YYABORT; } ;}
    break;

  case 189:
#line 604 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].cnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 190:
#line 605 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 191:
#line 606 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-2].stat), (yyvsp[-1].cnode), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-3]),(yylsp[-3])); ;}
    break;

  case 192:
#line 610 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 193:
#line 611 "grammar.y"
    { if (automatic()) {
                                                (yyval.stat) = new EmptyStatementNode(); 
                                                DBG((yyval.stat), (yylsp[-1]), (yylsp[-1])); 
                                             } else {
                                                YYABORT; } ;}
    break;

  case 194:
#line 620 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode(*(yyvsp[-2].ident), (yyvsp[0].stat));
				     DBG(c,(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 195:
#line 625 "grammar.y"
    { FinallyNode *f; (yyval.fnode) = f = new FinallyNode((yyvsp[0].stat)); DBG(f,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 197:
#line 631 "grammar.y"
    { (yyval.func) = (yyvsp[0].func); ;}
    break;

  case 198:
#line 635 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-3].ident), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 199:
#line 637 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-5]),(yylsp[-1])); ;}
    break;

  case 200:
#line 642 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[0].body)); ;}
    break;

  case 201:
#line 644 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 202:
#line 646 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-3].ident), (yyvsp[0].body)); ;}
    break;

  case 203:
#line 648 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 204:
#line 653 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode(new ParameterNode(*(yyvsp[-2].ident)), (yyvsp[0].body)); ;}
    break;

  case 205:
#line 655 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[0].body)); ;}
    break;

  case 206:
#line 657 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[-3].param), (yyvsp[0].body)); ;}
    break;

  case 207:
#line 661 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
                         DBG((yyval.body), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 208:
#line 664 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
                         DBG((yyval.body), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 209:
#line 667 "grammar.y"
    { ReturnNode *ret = new ReturnNode((yyvsp[0].node));
                         DBG(ret, (yylsp[0]), (yylsp[0]));
                         SourceElementsNode *elements = new SourceElementsNode(ret);
                         (yyval.body) = new FunctionBodyNode(elements);
                         DBG((yyval.body), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 210:
#line 675 "grammar.y"
    { (yyval.param) = new ParameterNode(*(yyvsp[0].ident)); ;}
    break;

  case 211:
#line 676 "grammar.y"
    { (yyval.param) = new ParameterNode((yyvsp[-2].param), *(yyvsp[0].ident)); ;}
    break;

  case 212:
#line 680 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
	                             DBG((yyval.body), (yylsp[-1]), (yylsp[0]));;}
    break;

  case 213:
#line 682 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
	                             DBG((yyval.body), (yylsp[-2]), (yylsp[0]));;}
    break;

  case 214:
#line 687 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode(0);
                                     (yyval.prog)->setLoc(0, 0, Parser::source);
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 215:
#line 690 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode((yyvsp[0].srcs));
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 216:
#line 695 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[0].stat)); ;}
    break;

  case 217:
#line 696 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[-1].srcs), (yyvsp[0].stat)); ;}
    break;

  case 218:
#line 700 "grammar.y"
    { (yyval.stat) = (yyvsp[0].stat); ;}
    break;

  case 219:
#line 701 "grammar.y"
    { (yyval.stat) = (yyvsp[0].func); ;}
    break;


      default: break;
    }

/* Line 1126 of yacc.c.  */
#line 2941 "grammar.tab.c"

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


#line 704 "grammar.y"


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

