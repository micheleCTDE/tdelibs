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
     LET = 270,
     CONTINUE = 271,
     FUNCTION = 272,
     RETURN = 273,
     VOID = 274,
     DELETE = 275,
     IF = 276,
     THIS = 277,
     DO = 278,
     WHILE = 279,
     ELSE = 280,
     IN = 281,
     INSTANCEOF = 282,
     TYPEOF = 283,
     SWITCH = 284,
     WITH = 285,
     RESERVED = 286,
     THROW = 287,
     TRY = 288,
     CATCH = 289,
     FINALLY = 290,
     DEBUGGER = 291,
     EQEQ = 292,
     NE = 293,
     STREQ = 294,
     STRNEQ = 295,
     LE = 296,
     GE = 297,
     OR = 298,
     AND = 299,
     PLUSPLUS = 300,
     MINUSMINUS = 301,
     LSHIFT = 302,
     RSHIFT = 303,
     URSHIFT = 304,
     PLUSEQUAL = 305,
     MINUSEQUAL = 306,
     MULTEQUAL = 307,
     DIVEQUAL = 308,
     LSHIFTEQUAL = 309,
     RSHIFTEQUAL = 310,
     URSHIFTEQUAL = 311,
     ANDEQUAL = 312,
     MODEQUAL = 313,
     XOREQUAL = 314,
     OREQUAL = 315,
     ARROW = 316,
     ARROWLPAREN = 317,
     ARROWLBRACE = 318,
     OPTIONALCHAIN = 319,
     TEMPLATE_NO_SUBST = 320,
     TEMPLATE_HEAD = 321,
     TEMPLATE_MIDDLE = 322,
     TEMPLATE_TAIL = 323,
     IDENT = 324,
     FUNCEXPRIDENT = 325,
     AUTOPLUSPLUS = 326,
     AUTOMINUSMINUS = 327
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
#define LET 270
#define CONTINUE 271
#define FUNCTION 272
#define RETURN 273
#define VOID 274
#define DELETE 275
#define IF 276
#define THIS 277
#define DO 278
#define WHILE 279
#define ELSE 280
#define IN 281
#define INSTANCEOF 282
#define TYPEOF 283
#define SWITCH 284
#define WITH 285
#define RESERVED 286
#define THROW 287
#define TRY 288
#define CATCH 289
#define FINALLY 290
#define DEBUGGER 291
#define EQEQ 292
#define NE 293
#define STREQ 294
#define STRNEQ 295
#define LE 296
#define GE 297
#define OR 298
#define AND 299
#define PLUSPLUS 300
#define MINUSMINUS 301
#define LSHIFT 302
#define RSHIFT 303
#define URSHIFT 304
#define PLUSEQUAL 305
#define MINUSEQUAL 306
#define MULTEQUAL 307
#define DIVEQUAL 308
#define LSHIFTEQUAL 309
#define RSHIFTEQUAL 310
#define URSHIFTEQUAL 311
#define ANDEQUAL 312
#define MODEQUAL 313
#define XOREQUAL 314
#define OREQUAL 315
#define ARROW 316
#define ARROWLPAREN 317
#define ARROWLBRACE 318
#define OPTIONALCHAIN 319
#define TEMPLATE_NO_SUBST 320
#define TEMPLATE_HEAD 321
#define TEMPLATE_MIDDLE 322
#define TEMPLATE_TAIL 323
#define IDENT 324
#define FUNCEXPRIDENT 325
#define AUTOPLUSPLUS 326
#define AUTOMINUSMINUS 327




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
#line 317 "grammar.tab.c"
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
#line 341 "grammar.tab.c"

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
#define YYFINAL  219
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1837

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  97
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  78
/* YYNRULES -- Number of rules. */
#define YYNRULES  243
/* YYNRULES -- Number of states. */
#define YYNSTATES  442

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   327

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    86,     2,     2,     2,    88,    91,     2,
      74,    75,    87,    83,    78,    84,    82,    73,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    81,    96,
      89,    95,    90,    94,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    79,     2,    80,    92,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    76,    93,    77,    85,     2,     2,     2,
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
      65,    66,    67,    68,    69,    70,    71,    72
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const unsigned short int yyprhs[] =
{
       0,     0,     3,     5,     7,     9,    11,    13,    15,    17,
      19,    23,    25,    29,    31,    33,    35,    37,    39,    43,
      46,    50,    55,    59,    63,    69,    72,    77,    78,    80,
      82,    85,    89,    94,   100,   107,   109,   111,   113,   115,
     117,   122,   126,   130,   132,   135,   138,   141,   146,   150,
     154,   158,   162,   166,   170,   174,   177,   181,   184,   188,
     190,   194,   196,   198,   200,   202,   205,   208,   210,   213,
     216,   219,   222,   225,   228,   231,   234,   237,   240,   243,
     245,   249,   253,   257,   259,   263,   267,   269,   273,   277,
     281,   283,   287,   291,   295,   299,   303,   307,   309,   313,
     317,   321,   325,   327,   331,   333,   337,   339,   343,   345,
     349,   351,   355,   357,   363,   365,   367,   371,   373,   375,
     377,   379,   381,   383,   385,   387,   389,   391,   393,   395,
     397,   401,   403,   405,   407,   409,   411,   413,   415,   417,
     419,   421,   423,   425,   427,   429,   431,   433,   435,   438,
     442,   444,   447,   451,   455,   457,   461,   463,   466,   470,
     474,   476,   480,   482,   485,   489,   493,   495,   499,   501,
     504,   507,   509,   512,   515,   521,   529,   536,   542,   552,
     563,   571,   580,   590,   591,   593,   596,   599,   603,   607,
     610,   613,   617,   621,   624,   627,   631,   635,   641,   647,
     651,   657,   658,   660,   662,   665,   669,   674,   677,   681,
     685,   689,   693,   697,   701,   706,   709,   712,   718,   721,
     724,   726,   729,   735,   742,   747,   753,   759,   766,   770,
     775,   781,   784,   788,   790,   792,   796,   799,   803,   804,
     806,   808,   811,   813
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short int yyrhs[] =
{
     172,     0,    -1,     3,    -1,     4,    -1,     5,    -1,     7,
      -1,     6,    -1,    73,    -1,    53,    -1,    65,    -1,    66,
     128,   100,    -1,    68,    -1,    67,   128,   100,    -1,    22,
      -1,    69,    -1,    98,    -1,    99,    -1,   102,    -1,    74,
     130,    75,    -1,    76,    77,    -1,    76,   106,    77,    -1,
      76,   106,    78,    77,    -1,    79,   104,    80,    -1,    79,
     103,    80,    -1,    79,   103,    78,   104,    80,    -1,   104,
     128,    -1,   103,    78,   104,   128,    -1,    -1,   105,    -1,
      78,    -1,   105,    78,    -1,   107,    81,   128,    -1,    82,
      82,    82,   128,    -1,   106,    78,   107,    81,   128,    -1,
     106,    78,    82,    82,    82,   128,    -1,    69,    -1,     6,
      -1,     7,    -1,   101,    -1,   167,    -1,   108,    79,   130,
      80,    -1,   108,    82,    69,    -1,    12,   108,   112,    -1,
     108,    -1,    12,   109,    -1,   108,   112,    -1,   110,   112,
      -1,   110,    79,   130,    80,    -1,   110,    82,    69,    -1,
     108,    64,    69,    -1,   110,    64,    69,    -1,   108,    64,
     112,    -1,   110,    64,   112,    -1,   111,    82,    69,    -1,
     111,    64,    69,    -1,   111,   112,    -1,   111,    64,   112,
      -1,    74,    75,    -1,    74,   113,    75,    -1,   128,    -1,
     113,    78,   128,    -1,   109,    -1,   110,    -1,   111,    -1,
     114,    -1,   114,    45,    -1,   114,    46,    -1,   115,    -1,
      20,   116,    -1,    19,   116,    -1,    28,   116,    -1,    45,
     116,    -1,    71,   116,    -1,    46,   116,    -1,    72,   116,
      -1,    83,   116,    -1,    84,   116,    -1,    85,   116,    -1,
      86,   116,    -1,   116,    -1,   117,    87,   116,    -1,   117,
      73,   116,    -1,   117,    88,   116,    -1,   117,    -1,   118,
      83,   117,    -1,   118,    84,   117,    -1,   118,    -1,   119,
      47,   118,    -1,   119,    48,   118,    -1,   119,    49,   118,
      -1,   119,    -1,   120,    89,   119,    -1,   120,    90,   119,
      -1,   120,    41,   119,    -1,   120,    42,   119,    -1,   120,
      27,   119,    -1,   120,    26,   119,    -1,   120,    -1,   121,
      37,   120,    -1,   121,    38,   120,    -1,   121,    39,   120,
      -1,   121,    40,   120,    -1,   121,    -1,   122,    91,   121,
      -1,   122,    -1,   123,    92,   122,    -1,   123,    -1,   124,
      93,   123,    -1,   124,    -1,   125,    44,   124,    -1,   125,
      -1,   126,    43,   125,    -1,   126,    -1,   126,    94,   128,
      81,   128,    -1,   127,    -1,   168,    -1,   114,   129,   128,
      -1,    95,    -1,    50,    -1,    51,    -1,    52,    -1,    53,
      -1,    54,    -1,    55,    -1,    56,    -1,    57,    -1,    59,
      -1,    60,    -1,    58,    -1,   128,    -1,   130,    78,   128,
      -1,   132,    -1,   134,    -1,   137,    -1,   140,    -1,   144,
      -1,   145,    -1,   146,    -1,   147,    -1,   149,    -1,   150,
      -1,   151,    -1,   152,    -1,   153,    -1,   159,    -1,   160,
      -1,   161,    -1,   162,    -1,    76,    77,    -1,    76,   173,
      77,    -1,   131,    -1,   133,   131,    -1,    13,   135,    96,
      -1,    13,   135,     1,    -1,   136,    -1,   135,    78,   136,
      -1,    69,    -1,    69,   143,    -1,    14,   138,    96,    -1,
      14,   138,     1,    -1,   139,    -1,   138,    78,   136,    -1,
      69,    -1,    69,   143,    -1,    15,   141,    96,    -1,    15,
     141,     1,    -1,   142,    -1,   141,    78,   142,    -1,    69,
      -1,    69,   143,    -1,    95,   128,    -1,    96,    -1,   130,
      96,    -1,   130,     1,    -1,    21,    74,   130,    75,   131,
      -1,    21,    74,   130,    75,   131,    25,   131,    -1,    23,
     131,    24,    74,   130,    75,    -1,    24,    74,   130,    75,
     131,    -1,    11,    74,   148,    96,   148,    96,   148,    75,
     131,    -1,    11,    74,    13,   135,    96,   148,    96,   148,
      75,   131,    -1,    11,    74,   114,    26,   130,    75,   131,
      -1,    11,    74,    13,    69,    26,   130,    75,   131,    -1,
      11,    74,    13,    69,   143,    26,   130,    75,   131,    -1,
      -1,   130,    -1,    16,    96,    -1,    16,     1,    -1,    16,
      69,    96,    -1,    16,    69,     1,    -1,     8,    96,    -1,
       8,     1,    -1,     8,    69,    96,    -1,     8,    69,     1,
      -1,    18,    96,    -1,    18,     1,    -1,    18,   130,    96,
      -1,    18,   130,     1,    -1,    30,    74,   130,    75,   131,
      -1,    29,    74,   130,    75,   154,    -1,    76,   155,    77,
      -1,    76,   155,   158,   155,    77,    -1,    -1,   156,    -1,
     157,    -1,   156,   157,    -1,     9,   130,    81,    -1,     9,
     130,    81,   133,    -1,    10,    81,    -1,    10,    81,   133,
      -1,    69,    81,   131,    -1,    32,   130,    96,    -1,    32,
     130,     1,    -1,    33,   132,   163,    -1,    33,   132,   164,
      -1,    33,   132,   163,   164,    -1,    36,    96,    -1,    36,
       1,    -1,    34,    74,    69,    75,   132,    -1,    34,   132,
      -1,    35,   132,    -1,   166,    -1,    19,   166,    -1,    17,
      69,    74,    75,   171,    -1,    17,    69,    74,   170,    75,
     171,    -1,    17,    74,    75,   171,    -1,    17,    74,   170,
      75,   171,    -1,    17,    70,    74,    75,   171,    -1,    17,
      70,    74,   170,    75,   171,    -1,    69,    61,   169,    -1,
      62,    75,    61,   169,    -1,    62,   170,    75,    61,   169,
      -1,    63,    77,    -1,    63,   173,    77,    -1,   128,    -1,
      69,    -1,   170,    78,    69,    -1,    76,    77,    -1,    76,
     173,    77,    -1,    -1,   173,    -1,   174,    -1,   173,   174,
      -1,   131,    -1,   165,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short int yyrline[] =
{
       0,   171,   171,   172,   173,   174,   175,   176,   179,   186,
     187,   193,   194,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   212,   213,   214,   218,   219,   224,   225,   229,
     230,   234,   235,   236,   238,   243,   244,   245,   249,   250,
     251,   252,   253,   257,   258,   262,   263,   264,   265,   269,
     270,   271,   273,   275,   276,   278,   279,   284,   285,   289,
     290,   294,   295,   296,   300,   301,   302,   306,   307,   308,
     309,   310,   311,   312,   313,   314,   315,   316,   317,   321,
     322,   323,   324,   328,   329,   330,   334,   335,   336,   337,
     341,   342,   344,   346,   348,   350,   352,   357,   358,   359,
     360,   361,   365,   366,   370,   371,   375,   376,   380,   381,
     386,   387,   392,   393,   398,   399,   400,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   420,
     421,   425,   426,   427,   428,   429,   430,   431,   432,   433,
     434,   435,   436,   437,   438,   439,   440,   441,   445,   446,
     450,   451,   455,   457,   467,   468,   473,   474,   478,   480,
     490,   491,   496,   497,   501,   503,   513,   514,   519,   520,
     524,   528,   532,   534,   542,   543,   548,   549,   550,   553,
     556,   559,   562,   568,   569,   573,   574,   578,   579,   586,
     587,   591,   592,   600,   601,   605,   606,   614,   619,   624,
     625,   630,   631,   635,   636,   640,   641,   645,   646,   650,
     655,   656,   663,   664,   665,   669,   670,   679,   681,   686,
     690,   692,   696,   697,   702,   704,   706,   708,   713,   715,
     717,   722,   724,   727,   736,   737,   741,   743,   748,   751,
     756,   757,   761,   762
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals. */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "NULLTOKEN", "TRUETOKEN", "FALSETOKEN",
  "STRING", "NUMBER", "BREAK", "CASE", "DEFAULT", "FOR", "NEW", "VAR",
  "CONST", "LET", "CONTINUE", "FUNCTION", "RETURN", "VOID", "DELETE", "IF",
  "THIS", "DO", "WHILE", "ELSE", "IN", "INSTANCEOF", "TYPEOF", "SWITCH",
  "WITH", "RESERVED", "THROW", "TRY", "CATCH", "FINALLY", "DEBUGGER",
  "EQEQ", "NE", "STREQ", "STRNEQ", "LE", "GE", "OR", "AND", "PLUSPLUS",
  "MINUSMINUS", "LSHIFT", "RSHIFT", "URSHIFT", "PLUSEQUAL", "MINUSEQUAL",
  "MULTEQUAL", "DIVEQUAL", "LSHIFTEQUAL", "RSHIFTEQUAL", "URSHIFTEQUAL",
  "ANDEQUAL", "MODEQUAL", "XOREQUAL", "OREQUAL", "ARROW", "ARROWLPAREN",
  "ARROWLBRACE", "OPTIONALCHAIN", "TEMPLATE_NO_SUBST", "TEMPLATE_HEAD",
  "TEMPLATE_MIDDLE", "TEMPLATE_TAIL", "IDENT", "FUNCEXPRIDENT",
  "AUTOPLUSPLUS", "AUTOMINUSMINUS", "'/'", "'('", "')'", "'{'", "'}'",
  "','", "'['", "']'", "':'", "'.'", "'+'", "'-'", "'~'", "'!'", "'*'",
  "'%'", "'<'", "'>'", "'&'", "'^'", "'|'", "'?'", "'='", "';'", "$accept",
  "Literal", "TemplateLiteral", "TemplateTail", "PrimaryExpr",
  "ArrayLiteral", "ElementList", "ElisionOpt", "Elision",
  "PropertyNameAndValueList", "PropertyName", "MemberExpr", "NewExpr",
  "CallExpr", "OptionalChainExpr", "Arguments", "ArgumentList",
  "LeftHandSideExpr", "PostfixExpr", "UnaryExpr", "MultiplicativeExpr",
  "AdditiveExpr", "ShiftExpr", "RelationalExpr", "EqualityExpr",
  "BitwiseANDExpr", "BitwiseXORExpr", "BitwiseORExpr", "LogicalANDExpr",
  "LogicalORExpr", "ConditionalExpr", "AssignmentExpr",
  "AssignmentOperator", "Expr", "Statement", "Block", "StatementList",
  "VariableStatement", "VariableDeclarationList", "VariableDeclaration",
  "ConstStatement", "ConstDeclarationList", "ConstDeclaration",
  "LetStatement", "LetDeclarationList", "LetDeclaration", "Initializer",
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
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,    47,    40,    41,   123,   125,    44,    91,
      93,    58,    46,    43,    45,   126,    33,    42,    37,    60,
      62,    38,    94,   124,    63,    61,    59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned char yyr1[] =
{
       0,    97,    98,    98,    98,    98,    98,    98,    98,    99,
      99,   100,   100,   101,   101,   101,   101,   101,   101,   101,
     101,   101,   102,   102,   102,   103,   103,   104,   104,   105,
     105,   106,   106,   106,   106,   107,   107,   107,   108,   108,
     108,   108,   108,   109,   109,   110,   110,   110,   110,   111,
     111,   111,   111,   111,   111,   111,   111,   112,   112,   113,
     113,   114,   114,   114,   115,   115,   115,   116,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   117,
     117,   117,   117,   118,   118,   118,   119,   119,   119,   119,
     120,   120,   120,   120,   120,   120,   120,   121,   121,   121,
     121,   121,   122,   122,   123,   123,   124,   124,   125,   125,
     126,   126,   127,   127,   128,   128,   128,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   130,
     130,   131,   131,   131,   131,   131,   131,   131,   131,   131,
     131,   131,   131,   131,   131,   131,   131,   131,   132,   132,
     133,   133,   134,   134,   135,   135,   136,   136,   137,   137,
     138,   138,   139,   139,   140,   140,   141,   141,   142,   142,
     143,   144,   145,   145,   146,   146,   147,   147,   147,   147,
     147,   147,   147,   148,   148,   149,   149,   149,   149,   150,
     150,   150,   150,   151,   151,   151,   151,   152,   153,   154,
     154,   155,   155,   156,   156,   157,   157,   158,   158,   159,
     160,   160,   161,   161,   161,   162,   162,   163,   163,   164,
     165,   165,   166,   166,   167,   167,   167,   167,   168,   168,
     168,   169,   169,   169,   170,   170,   171,   171,   172,   172,
     173,   173,   174,   174
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     3,     1,     1,     1,     1,     1,     3,     2,
       3,     4,     3,     3,     5,     2,     4,     0,     1,     1,
       2,     3,     4,     5,     6,     1,     1,     1,     1,     1,
       4,     3,     3,     1,     2,     2,     2,     4,     3,     3,
       3,     3,     3,     3,     3,     2,     3,     2,     3,     1,
       3,     1,     1,     1,     1,     2,     2,     1,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     1,
       3,     3,     3,     1,     3,     3,     1,     3,     3,     3,
       1,     3,     3,     3,     3,     3,     3,     1,     3,     3,
       3,     3,     1,     3,     1,     3,     1,     3,     1,     3,
       1,     3,     1,     5,     1,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     3,
       1,     2,     3,     3,     1,     3,     1,     2,     3,     3,
       1,     3,     1,     2,     3,     3,     1,     3,     1,     2,
       2,     1,     2,     2,     5,     7,     6,     5,     9,    10,
       7,     8,     9,     0,     1,     2,     2,     3,     3,     2,
       2,     3,     3,     2,     2,     3,     3,     5,     5,     3,
       5,     0,     1,     1,     2,     3,     4,     2,     3,     3,
       3,     3,     3,     3,     4,     2,     2,     5,     2,     2,
       1,     2,     5,     6,     4,     5,     5,     6,     3,     4,
       5,     2,     3,     1,     1,     3,     2,     3,     0,     1,
       1,     2,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned char yydefact[] =
{
     238,     2,     3,     4,     6,     5,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    13,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     8,
       0,     9,     0,    14,     0,     0,     7,     0,     0,    27,
       0,     0,     0,     0,   171,    15,    16,    38,    17,    43,
      61,    62,    63,    64,    67,    79,    83,    86,    90,    97,
     102,   104,   106,   108,   110,   112,   114,   129,     0,   242,
     131,   132,   133,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   243,   220,    39,
     115,     0,   239,   240,   190,     0,   189,   183,     0,    14,
       0,    43,    44,   156,     0,   154,   162,     0,   160,   168,
       0,   166,   186,     0,   185,     0,     0,     0,   194,     0,
      14,   193,     0,    64,    69,   221,    68,     0,     0,     0,
      70,     0,     0,     0,     0,     0,   216,   215,    71,    73,
     234,     0,     0,     0,     0,     0,    72,    74,     0,     6,
       5,    14,    19,     0,     0,     0,     0,    29,     0,     0,
      28,    75,    76,    77,    78,     0,     0,     0,     0,    45,
       0,     0,     0,    46,     0,     0,    55,    65,    66,   118,
     119,   120,   121,   122,   123,   124,   125,   128,   126,   127,
     117,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   173,     0,   172,     1,
     241,   192,   191,     0,    64,   184,     0,    36,    37,    35,
      19,    42,     0,   157,   153,     0,   152,   163,   159,     0,
     158,   169,   165,     0,   164,   188,   187,     0,     0,     0,
       0,   196,   195,     0,     0,     0,     0,     0,   211,   210,
     148,     0,     0,   212,   213,     0,     0,     0,     0,    11,
      10,     0,   233,   228,   209,    18,     0,    20,     0,     0,
     149,    27,    23,    22,    25,    30,    49,    51,    57,     0,
      59,     0,    41,    50,    52,     0,    48,    54,    56,    53,
     116,    81,    80,    82,    84,    85,    87,    88,    89,    96,
      95,    93,    94,    91,    92,    98,    99,   100,   101,   103,
     105,   107,   109,   111,     0,   130,   156,     0,     0,   183,
     170,   155,   161,   167,     0,     0,     0,     0,     0,   224,
       0,     0,     0,     0,     0,     0,     0,   218,   219,   214,
     229,     0,   235,     0,   231,     0,     0,    21,     0,     0,
      31,     0,    58,     0,    40,    47,     0,     0,   157,   183,
       0,     0,   222,     0,   226,     0,   236,     0,   225,   174,
       0,   177,   201,   198,   197,     0,   230,    12,   232,    32,
       0,     0,    24,    26,    60,   113,     0,     0,     0,     0,
     183,   223,   227,   237,     0,   176,     0,     0,   202,   203,
       0,     0,    33,     0,     0,   183,   180,     0,   175,     0,
       0,   199,   201,   204,   217,    34,   181,     0,     0,     0,
     205,   207,     0,   182,     0,   178,   150,   206,   208,   200,
     179,   151
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short int yydefgoto[] =
{
      -1,    45,    46,   270,    47,    48,   158,   159,   160,   154,
     155,    49,    50,    51,    52,   169,   289,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,   191,    68,    69,    70,   437,    71,   104,   105,
      72,   107,   108,    73,   110,   111,   233,    74,    75,    76,
      77,   226,    78,    79,    80,    81,    82,   383,   407,   408,
     409,   422,    83,    84,    85,    86,   263,   264,    87,    88,
      89,    90,   273,   142,   339,    91,   156,    93
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -296
static const short int yypact[] =
{
    1130,  -296,  -296,  -296,  -296,  -296,     6,   -51,   229,    41,
      54,    65,    12,    27,   442,  1667,  1751,     0,  -296,  1216,
      11,  1751,    69,    85,  1632,   -10,    24,  1751,  1751,  -296,
      78,  -296,  1632,   -14,  1751,  1751,  -296,  1632,   528,   115,
    1751,  1751,  1751,  1751,  -296,  -296,  -296,  -296,  -296,    96,
    -296,   120,     8,   422,  -296,  -296,    57,   -30,   217,   114,
     246,    72,   113,   107,   169,    -5,  -296,  -296,    13,  -296,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,
    -296,   215,  1130,  -296,  -296,    31,  -296,  1345,     3,  -296,
      92,    -3,  -296,   132,    15,  -296,   132,    16,  -296,   132,
      25,  -296,  -296,    32,  -296,   168,   186,    97,  -296,  1751,
     211,  -296,    26,   192,  -296,  -296,  -296,  1632,   295,  1632,
    -296,  1632,  1632,    29,   614,   218,  -296,  -296,  -296,  -296,
    -296,   262,    17,   213,   145,  1216,  -296,  -296,   131,   254,
     256,   -14,  1310,   245,   210,   257,   700,  -296,   -38,  1429,
     261,  -296,  -296,  -296,  -296,   -25,  1513,  1632,   273,  -296,
      14,  1632,   275,  -296,   127,   276,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,
    -296,  1632,  1751,  1751,  1751,  1751,  1751,  1751,  1751,  1751,
    1751,  1751,  1751,  1751,  1751,  1751,  1751,  1751,  1751,  1751,
    1751,  1751,  1751,  1751,  1751,  1632,  -296,  1632,  -296,  -296,
    -296,  -296,  -296,   279,     5,   271,   255,  -296,  -296,  -296,
    -296,  -296,  1632,  -296,  -296,    41,  -296,  -296,  -296,    41,
    -296,  -296,  -296,    65,  -296,  -296,  -296,   108,   110,   274,
     148,  -296,  -296,   172,   278,   179,   183,   221,  -296,  -296,
    -296,   106,   -10,   318,  -296,   145,   294,   288,  1632,  -296,
    -296,   786,  -296,  -296,  -296,  -296,   277,  -296,    99,  1632,
    -296,   115,  -296,  -296,  -296,  -296,  -296,  -296,  -296,   222,
    -296,   142,  -296,  -296,  -296,   250,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,  -296,    57,    57,   -30,   -30,   -30,   217,
     217,   217,   217,   217,   217,   114,   114,   114,   114,   246,
      72,   113,   107,   169,   280,  -296,    -8,   -26,  1632,  1632,
    -296,  -296,  -296,  -296,   274,   226,   274,   231,   872,  -296,
     274,  1216,  1632,  1216,   282,  1216,   291,  -296,  -296,  -296,
    -296,   145,  -296,   213,  -296,   958,  1632,  -296,   281,   283,
    -296,  1548,  -296,  1632,  -296,  -296,  1632,  1632,   336,  1632,
     232,   269,  -296,   274,  -296,   274,  -296,  1044,  -296,   341,
     236,  -296,   358,  -296,  -296,   293,  -296,  -296,  -296,  -296,
     287,  1632,  -296,  -296,  -296,  -296,   242,  1632,   285,  1216,
    1632,  -296,  -296,  -296,  1216,  -296,  1632,    38,   358,  -296,
     -10,  1632,  -296,  1216,   243,  1632,  -296,   297,  -296,   111,
     289,  -296,   358,  -296,  -296,  -296,  -296,  1216,   298,  1216,
    1216,  1216,   299,  -296,  1216,  -296,  -296,  1216,  1216,  -296,
    -296,  -296
};

/* YYPGOTO[NTERM-NUM].  */
static const short int yypgoto[] =
{
    -296,  -296,  -296,    21,  -296,  -296,  -296,    94,  -296,  -296,
     100,   369,   371,  -296,  -296,   -32,  -296,   228,  -296,    -6,
     117,   135,    74,    84,   173,   171,   174,   176,   178,  -296,
    -296,   -20,  -296,   -13,   -19,   -22,   -41,  -296,   175,  -104,
    -296,  -296,  -296,  -296,  -296,   152,  -101,  -296,  -296,  -296,
    -296,  -283,  -296,  -296,  -296,  -296,  -296,  -296,   -23,  -296,
     -12,  -296,  -296,  -296,  -296,  -296,  -296,   134,  -296,   385,
    -296,  -296,  -222,  -111,  -295,  -296,     2,   -88
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -149
static const short int yytable[] =
{
     128,   122,    92,   135,   220,   237,   250,    94,   241,   124,
     126,   133,   143,   112,   216,   130,   234,   238,   367,   173,
     176,   138,   139,    97,   148,   136,   242,   251,   146,   147,
     258,   328,   221,   245,   161,   162,   163,   164,   214,   372,
     281,   374,   282,   350,   286,   378,   371,   144,   420,   166,
     177,   178,   235,   195,   196,   179,   180,   181,   182,   183,
     184,   185,   186,   187,   188,   189,   134,   145,   220,   231,
     369,   166,   174,   116,   127,    95,   167,   117,   401,   168,
     402,   113,   166,   293,   225,   129,   398,   232,   166,   215,
     175,   217,   266,   235,   239,   267,   115,   116,   227,   228,
     190,   117,    96,   243,   217,   227,   228,   217,   114,   218,
     103,   236,   240,   124,   253,   421,   255,   417,   256,   257,
     137,   244,   252,   106,   272,   259,   274,   222,   246,   386,
     192,   331,   428,   287,   109,   332,   335,   337,   294,   284,
     200,   201,   298,   131,   193,   194,   290,   140,     1,     2,
       3,     4,     5,   141,   291,   202,   203,     8,   295,   132,
     165,   229,    98,   210,   119,    16,   140,    18,   229,   230,
     166,   300,   249,    21,   153,   167,   357,   140,   168,   140,
     346,   358,   134,   334,   170,   336,   301,   302,   303,   217,
      27,    28,   430,   157,   166,   324,   297,   325,    29,   171,
     212,   166,   172,   204,   205,   211,   275,    30,   271,   217,
      31,    32,   330,   213,   120,   219,    34,    35,    36,    37,
     217,   100,   364,   340,    39,   368,   267,   232,    40,    41,
      42,    43,     1,     2,     3,     4,     5,   177,   178,   347,
     348,     8,   247,   123,   123,   272,    98,   341,   353,   123,
     217,    18,   261,   262,   343,   123,   123,   217,   344,   360,
     248,   217,   123,   123,   197,   198,   199,   220,   123,   123,
     123,   123,   144,   355,   309,   310,   311,   312,   313,   314,
     268,   269,    29,   206,   207,   208,   209,   277,   278,   220,
     315,   316,   317,   318,    31,    32,   345,   362,    99,   217,
     363,   373,    36,    37,   267,   100,   375,   399,    39,   267,
     217,   405,   304,   305,   217,   370,   225,   413,   427,   254,
     217,   217,   379,   265,   381,   224,   384,   276,   217,   380,
     365,   272,   306,   307,   308,   -36,   389,   -37,   279,   285,
     377,   393,   292,   394,   296,   299,   395,   123,   326,   217,
     338,   329,   342,   262,   396,   351,   225,   352,   382,   356,
     385,   366,   397,   390,   391,   400,   404,   406,   410,   411,
     431,   412,   429,   434,   387,   361,   439,   101,   359,   102,
     416,   415,   320,   319,   414,   418,   321,   225,   424,   322,
     438,   425,   323,   419,   426,   333,   423,   349,   327,   432,
     125,     0,   225,     0,     0,     0,     0,     0,   433,     0,
     435,   436,   436,     0,     0,   440,     0,     0,   441,   441,
     123,   123,   123,   123,   123,   123,   123,   123,   123,   123,
     123,   123,   123,   123,   123,   123,   123,   123,   123,   123,
     123,   123,   123,   118,     0,     1,     2,     3,     4,     5,
       0,     0,     0,     0,     8,     0,     0,     0,     0,    98,
       0,   119,    16,     0,    18,     0,     0,   177,   178,     0,
      21,     0,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,     0,     0,     0,     0,    27,    28,     0,
       0,     0,     0,     0,     0,    29,     0,     0,     0,     0,
       0,     0,     0,     0,    30,     0,     0,    31,    32,     0,
       0,   120,     0,    34,    35,    36,    37,   190,   100,     0,
       0,    39,     0,     0,     0,    40,    41,    42,    43,     0,
       0,     1,     2,     3,   149,   150,     6,     0,   121,     7,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,     0,     0,     0,    21,    22,    23,     0,
      24,    25,     0,     0,    26,     0,     0,     0,     0,     0,
       0,     0,     0,    27,    28,     0,     0,     0,     0,     0,
       0,    29,     0,     0,     0,     0,     0,     0,     0,     0,
      30,     0,     0,    31,    32,     0,     0,   151,     0,    34,
      35,    36,    37,     0,    38,   152,     0,    39,     0,     0,
     153,    40,    41,    42,    43,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    44,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,     0,
       0,     0,    21,    22,    23,     0,    24,    25,     0,     0,
      26,     0,     0,     0,     0,     0,     0,     0,     0,    27,
      28,     0,     0,     0,     0,     0,     0,    29,     0,     0,
       0,     0,     0,     0,     0,     0,    30,     0,     0,    31,
      32,     0,     0,    33,     0,    34,    35,    36,    37,     0,
      38,   260,     0,    39,     0,     0,     0,    40,    41,    42,
      43,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      44,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,     0,     0,     0,    21,    22,
      23,     0,    24,    25,     0,     0,    26,     0,     0,     0,
       0,     0,     0,     0,     0,    27,    28,     0,     0,     0,
       0,     0,     0,    29,     0,     0,     0,     0,     0,     0,
       0,     0,    30,     0,     0,    31,    32,     0,     0,    33,
       0,    34,    35,    36,    37,     0,    38,   280,     0,    39,
       0,     0,     0,    40,    41,    42,    43,     0,     0,     1,
       2,     3,     4,     5,     6,     0,    44,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,     0,     0,     0,    21,    22,    23,     0,    24,    25,
       0,     0,    26,     0,     0,     0,     0,     0,     0,     0,
       0,    27,    28,     0,     0,     0,     0,     0,     0,    29,
       0,     0,     0,     0,     0,     0,     0,     0,    30,     0,
       0,    31,    32,     0,     0,    33,     0,    34,    35,    36,
      37,     0,    38,   354,     0,    39,     0,     0,     0,    40,
      41,    42,    43,     0,     0,     1,     2,     3,     4,     5,
       6,     0,    44,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,     0,     0,     0,
      21,    22,    23,     0,    24,    25,     0,     0,    26,     0,
       0,     0,     0,     0,     0,     0,     0,    27,    28,     0,
       0,     0,     0,     0,     0,    29,     0,     0,     0,     0,
       0,     0,     0,     0,    30,     0,     0,    31,    32,     0,
       0,    33,     0,    34,    35,    36,    37,     0,    38,   376,
       0,    39,     0,     0,     0,    40,    41,    42,    43,     0,
       0,     1,     2,     3,     4,     5,     6,     0,    44,     7,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,     0,     0,     0,    21,    22,    23,     0,
      24,    25,     0,     0,    26,     0,     0,     0,     0,     0,
       0,     0,     0,    27,    28,     0,     0,     0,     0,     0,
       0,    29,     0,     0,     0,     0,     0,     0,     0,     0,
      30,     0,     0,    31,    32,     0,     0,    33,     0,    34,
      35,    36,    37,     0,    38,   388,     0,    39,     0,     0,
       0,    40,    41,    42,    43,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    44,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,     0,
       0,     0,    21,    22,    23,     0,    24,    25,     0,     0,
      26,     0,     0,     0,     0,     0,     0,     0,     0,    27,
      28,     0,     0,     0,     0,     0,     0,    29,     0,     0,
       0,     0,     0,     0,     0,     0,    30,     0,     0,    31,
      32,     0,     0,    33,     0,    34,    35,    36,    37,     0,
      38,   403,     0,    39,     0,     0,     0,    40,    41,    42,
      43,     0,     0,     1,     2,     3,     4,     5,     6,     0,
      44,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,     0,     0,     0,    21,    22,
      23,     0,    24,    25,     0,     0,    26,     0,     0,     0,
       0,     0,     0,     0,     0,    27,    28,     0,     0,     0,
       0,     0,     0,    29,     0,     0,     0,     0,     0,     0,
       0,     0,    30,     0,     0,    31,    32,     0,     0,    33,
       0,    34,    35,    36,    37,     0,    38,     0,     0,    39,
       0,     0,     0,    40,    41,    42,    43,     0,     0,     1,
       2,     3,     4,     5,     6,     0,    44,     7,     8,     9,
      10,    11,    12,    98,    14,   119,    16,    17,    18,    19,
      20,     0,     0,     0,    21,    22,    23,     0,    24,    25,
       0,     0,    26,     0,     0,     0,     0,     0,     0,     0,
       0,    27,    28,     0,     0,     0,     0,     0,     0,    29,
       0,     0,     0,     0,     0,     0,     0,     0,    30,     0,
       0,    31,    32,     0,     0,    33,     0,    34,    35,    36,
      37,     0,    38,     0,     0,    39,     0,     0,     0,    40,
      41,    42,    43,     0,     0,     0,     0,     0,     0,     0,
    -148,     0,    44,  -148,  -148,  -148,  -148,  -148,  -148,  -148,
    -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,
    -148,  -148,  -148,  -148,  -148,  -148,     0,     0,  -148,  -148,
    -148,     0,  -148,  -148,     0,     0,  -148,     0,     1,     2,
       3,     4,     5,     0,     0,     0,     0,     8,   223,     0,
       0,     0,    98,     0,   119,    16,     0,    18,     0,     0,
       0,     0,  -148,    21,     0,  -148,  -148,     0,     0,  -148,
       0,  -148,  -148,     0,     0,     0,  -148,  -148,     0,     0,
      27,    28,     0,     0,     0,  -148,  -148,     0,    29,     0,
       0,     0,     0,     0,     0,     0,     0,    30,     0,     0,
      31,    32,     0,     0,   120,     0,    34,    35,    36,    37,
       0,   100,     0,     0,    39,     0,     0,     0,    40,    41,
      42,    43,     1,     2,     3,     4,     5,     0,     0,     0,
       0,     8,     0,     0,     0,     0,    98,     0,   119,    16,
       0,    18,     0,     0,     0,     0,     0,    21,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    27,    28,     0,     0,     0,     0,
       0,     0,    29,     0,     0,     0,     0,     0,     0,     0,
       0,    30,     0,     0,    31,    32,     0,     0,   120,     0,
      34,    35,    36,    37,     0,   100,     0,     0,    39,   283,
       0,     0,    40,    41,    42,    43,     1,     2,     3,     4,
       5,     0,     0,     0,     0,     8,     0,     0,     0,     0,
      98,     0,   119,    16,     0,    18,     0,     0,     0,     0,
       0,    21,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     1,     2,     3,     4,     5,     0,     0,    27,    28,
       8,     0,     0,     0,     0,    98,    29,   119,    16,     0,
      18,     0,     0,     0,     0,    30,    21,     0,    31,    32,
       0,     0,   120,     0,    34,    35,    36,    37,   288,   100,
       0,     0,    39,    27,    28,     0,    40,    41,    42,    43,
       0,    29,     0,     0,     0,     0,     0,     0,     0,     0,
      30,     0,     0,    31,    32,     0,     0,   120,     0,    34,
      35,    36,    37,     0,   100,     0,     0,    39,   392,     0,
       0,    40,    41,    42,    43,     1,     2,     3,     4,     5,
       0,     0,     0,     0,     8,     0,     0,     0,     0,    98,
       0,   119,    16,     0,    18,     0,     0,     0,     0,     0,
      21,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       1,     2,     3,     4,     5,     0,     0,    27,    28,     8,
       0,     0,     0,     0,    13,    29,   119,    16,     0,    18,
       0,     0,     0,     0,    30,    21,     0,    31,    32,     0,
       0,   120,     0,    34,    35,    36,    37,     0,   100,     0,
       0,    39,    27,    28,     0,    40,    41,    42,    43,     0,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    31,    32,     0,     0,    99,     0,    34,    35,
      36,    37,     0,   100,     0,     0,    39,     0,     0,     0,
      40,    41,    42,    43,     1,     2,     3,     4,     5,     0,
       0,     0,     0,     8,     0,     0,     0,     0,    98,     0,
     119,    16,     0,    18,     0,     0,     0,     0,     0,    21,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    27,    28,     0,     0,
       0,     0,     0,     0,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    31,    32,     0,     0,
      99,     0,    34,    35,    36,    37,     0,   100,     0,     0,
      39,     0,     0,     0,    40,    41,    42,    43
};

static const short int yycheck[] =
{
      19,    14,     0,    25,    92,   106,   117,     1,   109,    15,
      16,    24,    32,     1,     1,    21,     1,     1,    26,    51,
      52,    27,    28,    74,    37,     1,     1,     1,    34,    35,
       1,    26,     1,     1,    40,    41,    42,    43,    43,   334,
      78,   336,    80,   265,    69,   340,   329,    61,    10,    74,
      45,    46,    78,    83,    84,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    76,    81,   156,   101,
      96,    74,    64,    70,    74,    69,    79,    74,   373,    82,
     375,    69,    74,    69,    97,    74,   369,    95,    74,    94,
      82,    78,    75,    78,    78,    78,    69,    70,     6,     7,
      95,    74,    96,    78,    78,     6,     7,    78,    96,    96,
      69,    96,    96,   119,   127,    77,   129,   400,   131,   132,
      96,    96,    96,    69,   144,    96,   145,    96,    96,   351,
      73,   235,   415,   165,    69,   239,   247,   248,   170,   159,
      26,    27,   174,    74,    87,    88,   166,    69,     3,     4,
       5,     6,     7,    75,   167,    41,    42,    12,   171,    74,
      64,    69,    17,    91,    19,    20,    69,    22,    69,    77,
      74,   191,    75,    28,    82,    79,    77,    69,    82,    69,
      74,    82,    76,    75,    64,    75,   192,   193,   194,    78,
      45,    46,    81,    78,    74,   215,    69,   217,    53,    79,
      93,    74,    82,    89,    90,    92,    75,    62,    63,    78,
      65,    66,   232,    44,    69,     0,    71,    72,    73,    74,
      78,    76,    80,    75,    79,   326,    78,    95,    83,    84,
      85,    86,     3,     4,     5,     6,     7,    45,    46,   261,
     262,    12,    74,    15,    16,   265,    17,    75,   268,    21,
      78,    22,    34,    35,    75,    27,    28,    78,    75,   279,
      74,    78,    34,    35,    47,    48,    49,   355,    40,    41,
      42,    43,    61,   271,   200,   201,   202,   203,   204,   205,
      67,    68,    53,    37,    38,    39,    40,    77,    78,   377,
     206,   207,   208,   209,    65,    66,    75,    75,    69,    78,
      78,    75,    73,    74,    78,    76,    75,    75,    79,    78,
      78,    75,   195,   196,    78,   328,   329,    75,    75,    24,
      78,    78,   341,    61,   343,    97,   345,    82,    78,   342,
      80,   351,   197,   198,   199,    81,   356,    81,    81,    78,
     338,   361,    69,   363,    69,    69,   366,   119,    69,    78,
      76,    96,    74,    35,   367,    61,   369,    69,    76,    82,
      69,    81,    26,    82,    81,    96,    25,     9,    75,    82,
      81,   391,    75,    75,   353,   281,    77,     8,   278,     8,
     399,    96,   211,   210,   397,   404,   212,   400,   410,   213,
     431,   411,   214,   406,   413,   243,   408,   263,   223,   422,
      15,    -1,   415,    -1,    -1,    -1,    -1,    -1,   427,    -1,
     429,   430,   431,    -1,    -1,   434,    -1,    -1,   437,   438,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,     1,    -1,     3,     4,     5,     6,     7,
      -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    -1,    17,
      -1,    19,    20,    -1,    22,    -1,    -1,    45,    46,    -1,
      28,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    -1,    -1,    -1,    -1,    45,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    62,    -1,    -1,    65,    66,    -1,
      -1,    69,    -1,    71,    72,    73,    74,    95,    76,    -1,
      -1,    79,    -1,    -1,    -1,    83,    84,    85,    86,    -1,
      -1,     3,     4,     5,     6,     7,     8,    -1,    96,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    -1,    -1,    -1,    28,    29,    30,    -1,
      32,    33,    -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    65,    66,    -1,    -1,    69,    -1,    71,
      72,    73,    74,    -1,    76,    77,    -1,    79,    -1,    -1,
      82,    83,    84,    85,    86,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    96,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    -1,
      -1,    -1,    28,    29,    30,    -1,    32,    33,    -1,    -1,
      36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    62,    -1,    -1,    65,
      66,    -1,    -1,    69,    -1,    71,    72,    73,    74,    -1,
      76,    77,    -1,    79,    -1,    -1,    -1,    83,    84,    85,
      86,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      96,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    -1,    -1,    -1,    28,    29,
      30,    -1,    32,    33,    -1,    -1,    36,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    45,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    62,    -1,    -1,    65,    66,    -1,    -1,    69,
      -1,    71,    72,    73,    74,    -1,    76,    77,    -1,    79,
      -1,    -1,    -1,    83,    84,    85,    86,    -1,    -1,     3,
       4,     5,     6,     7,     8,    -1,    96,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    -1,    -1,    -1,    28,    29,    30,    -1,    32,    33,
      -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    53,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    62,    -1,
      -1,    65,    66,    -1,    -1,    69,    -1,    71,    72,    73,
      74,    -1,    76,    77,    -1,    79,    -1,    -1,    -1,    83,
      84,    85,    86,    -1,    -1,     3,     4,     5,     6,     7,
       8,    -1,    96,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    -1,    -1,    -1,
      28,    29,    30,    -1,    32,    33,    -1,    -1,    36,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    45,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    62,    -1,    -1,    65,    66,    -1,
      -1,    69,    -1,    71,    72,    73,    74,    -1,    76,    77,
      -1,    79,    -1,    -1,    -1,    83,    84,    85,    86,    -1,
      -1,     3,     4,     5,     6,     7,     8,    -1,    96,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    -1,    -1,    -1,    28,    29,    30,    -1,
      32,    33,    -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    65,    66,    -1,    -1,    69,    -1,    71,
      72,    73,    74,    -1,    76,    77,    -1,    79,    -1,    -1,
      -1,    83,    84,    85,    86,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    96,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    -1,
      -1,    -1,    28,    29,    30,    -1,    32,    33,    -1,    -1,
      36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    62,    -1,    -1,    65,
      66,    -1,    -1,    69,    -1,    71,    72,    73,    74,    -1,
      76,    77,    -1,    79,    -1,    -1,    -1,    83,    84,    85,
      86,    -1,    -1,     3,     4,     5,     6,     7,     8,    -1,
      96,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    -1,    -1,    -1,    28,    29,
      30,    -1,    32,    33,    -1,    -1,    36,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    45,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    62,    -1,    -1,    65,    66,    -1,    -1,    69,
      -1,    71,    72,    73,    74,    -1,    76,    -1,    -1,    79,
      -1,    -1,    -1,    83,    84,    85,    86,    -1,    -1,     3,
       4,     5,     6,     7,     8,    -1,    96,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    -1,    -1,    -1,    28,    29,    30,    -1,    32,    33,
      -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    53,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    62,    -1,
      -1,    65,    66,    -1,    -1,    69,    -1,    71,    72,    73,
      74,    -1,    76,    -1,    -1,    79,    -1,    -1,    -1,    83,
      84,    85,    86,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       0,    -1,    96,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    -1,    28,    29,
      30,    -1,    32,    33,    -1,    -1,    36,    -1,     3,     4,
       5,     6,     7,    -1,    -1,    -1,    -1,    12,    13,    -1,
      -1,    -1,    17,    -1,    19,    20,    -1,    22,    -1,    -1,
      -1,    -1,    62,    28,    -1,    65,    66,    -1,    -1,    69,
      -1,    71,    72,    -1,    -1,    -1,    76,    77,    -1,    -1,
      45,    46,    -1,    -1,    -1,    85,    86,    -1,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    62,    -1,    -1,
      65,    66,    -1,    -1,    69,    -1,    71,    72,    73,    74,
      -1,    76,    -1,    -1,    79,    -1,    -1,    -1,    83,    84,
      85,    86,     3,     4,     5,     6,     7,    -1,    -1,    -1,
      -1,    12,    -1,    -1,    -1,    -1,    17,    -1,    19,    20,
      -1,    22,    -1,    -1,    -1,    -1,    -1,    28,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    62,    -1,    -1,    65,    66,    -1,    -1,    69,    -1,
      71,    72,    73,    74,    -1,    76,    -1,    -1,    79,    80,
      -1,    -1,    83,    84,    85,    86,     3,     4,     5,     6,
       7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    -1,
      17,    -1,    19,    20,    -1,    22,    -1,    -1,    -1,    -1,
      -1,    28,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,     4,     5,     6,     7,    -1,    -1,    45,    46,
      12,    -1,    -1,    -1,    -1,    17,    53,    19,    20,    -1,
      22,    -1,    -1,    -1,    -1,    62,    28,    -1,    65,    66,
      -1,    -1,    69,    -1,    71,    72,    73,    74,    75,    76,
      -1,    -1,    79,    45,    46,    -1,    83,    84,    85,    86,
      -1,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    65,    66,    -1,    -1,    69,    -1,    71,
      72,    73,    74,    -1,    76,    -1,    -1,    79,    80,    -1,
      -1,    83,    84,    85,    86,     3,     4,     5,     6,     7,
      -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    -1,    17,
      -1,    19,    20,    -1,    22,    -1,    -1,    -1,    -1,    -1,
      28,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,     4,     5,     6,     7,    -1,    -1,    45,    46,    12,
      -1,    -1,    -1,    -1,    17,    53,    19,    20,    -1,    22,
      -1,    -1,    -1,    -1,    62,    28,    -1,    65,    66,    -1,
      -1,    69,    -1,    71,    72,    73,    74,    -1,    76,    -1,
      -1,    79,    45,    46,    -1,    83,    84,    85,    86,    -1,
      53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    65,    66,    -1,    -1,    69,    -1,    71,    72,
      73,    74,    -1,    76,    -1,    -1,    79,    -1,    -1,    -1,
      83,    84,    85,    86,     3,     4,     5,     6,     7,    -1,
      -1,    -1,    -1,    12,    -1,    -1,    -1,    -1,    17,    -1,
      19,    20,    -1,    22,    -1,    -1,    -1,    -1,    -1,    28,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    65,    66,    -1,    -1,
      69,    -1,    71,    72,    73,    74,    -1,    76,    -1,    -1,
      79,    -1,    -1,    -1,    83,    84,    85,    86
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned char yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    28,    29,    30,    32,    33,    36,    45,    46,    53,
      62,    65,    66,    69,    71,    72,    73,    74,    76,    79,
      83,    84,    85,    86,    96,    98,    99,   101,   102,   108,
     109,   110,   111,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   130,   131,
     132,   134,   137,   140,   144,   145,   146,   147,   149,   150,
     151,   152,   153,   159,   160,   161,   162,   165,   166,   167,
     168,   172,   173,   174,     1,    69,    96,    74,    17,    69,
      76,   108,   109,    69,   135,   136,    69,   138,   139,    69,
     141,   142,     1,    69,    96,    69,    70,    74,     1,    19,
      69,    96,   130,   114,   116,   166,   116,    74,   131,    74,
     116,    74,    74,   130,    76,   132,     1,    96,   116,   116,
      69,    75,   170,   128,    61,    81,   116,   116,   130,     6,
       7,    69,    77,    82,   106,   107,   173,    78,   103,   104,
     105,   116,   116,   116,   116,    64,    74,    79,    82,   112,
      64,    79,    82,   112,    64,    82,   112,    45,    46,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      95,   129,    73,    87,    88,    83,    84,    47,    48,    49,
      26,    27,    41,    42,    89,    90,    37,    38,    39,    40,
      91,    92,    93,    44,    43,    94,     1,    78,    96,     0,
     174,     1,    96,    13,   114,   130,   148,     6,     7,    69,
      77,   112,    95,   143,     1,    78,    96,   143,     1,    78,
      96,   143,     1,    78,    96,     1,    96,    74,    74,    75,
     170,     1,    96,   130,    24,   130,   130,   130,     1,    96,
      77,    34,    35,   163,   164,    61,    75,    78,    67,    68,
     100,    63,   128,   169,   131,    75,    82,    77,    78,    81,
      77,    78,    80,    80,   128,    78,    69,   112,    75,   113,
     128,   130,    69,    69,   112,   130,    69,    69,   112,    69,
     128,   116,   116,   116,   117,   117,   118,   118,   118,   119,
     119,   119,   119,   119,   119,   120,   120,   120,   120,   121,
     122,   123,   124,   125,   128,   128,    69,   135,    26,    96,
     128,   136,   136,   142,    75,   170,    75,   170,    76,   171,
      75,    75,    74,    75,    75,    75,    74,   132,   132,   164,
     169,    61,    69,   128,    77,   173,    82,    77,    82,   107,
     128,   104,    75,    78,    80,    80,    81,    26,   143,    96,
     130,   148,   171,    75,   171,    75,    77,   173,   171,   131,
     130,   131,    76,   154,   131,    69,   169,   100,    77,   128,
      82,    81,    80,   128,   128,   128,   130,    26,   148,    75,
      96,   171,   171,    77,    25,    75,     9,   155,   156,   157,
      75,    82,   128,    75,   130,    96,   131,   148,   131,   130,
      10,    77,   158,   157,   132,   128,   131,    75,   148,    75,
      81,    81,   155,   131,    75,   131,   131,   133,   133,    77,
     131,   131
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
#line 171 "grammar.y"
    { (yyval.node) = new NullNode(); ;}
    break;

  case 3:
#line 172 "grammar.y"
    { (yyval.node) = new BooleanNode(true); ;}
    break;

  case 4:
#line 173 "grammar.y"
    { (yyval.node) = new BooleanNode(false); ;}
    break;

  case 5:
#line 174 "grammar.y"
    { (yyval.node) = new NumberNode((yyvsp[0].dval)); ;}
    break;

  case 6:
#line 175 "grammar.y"
    { (yyval.node) = new StringNode((yyvsp[0].ustr)); ;}
    break;

  case 7:
#line 176 "grammar.y"
    { Lexer *l = Lexer::curr();
                                     if (!l->scanRegExp()) YYABORT;
                                     (yyval.node) = new RegExpNode(l->pattern,l->flags);;}
    break;

  case 8:
#line 180 "grammar.y"
    { Lexer *l = Lexer::curr();
                                     if (!l->scanRegExp()) YYABORT;
                                     (yyval.node) = new RegExpNode(UString('=')+l->pattern,l->flags);;}
    break;

  case 9:
#line 186 "grammar.y"
    { (yyval.node) = new StringNode((yyvsp[0].ustr)); ;}
    break;

  case 10:
#line 188 "grammar.y"
    { (yyval.node) = AddNode::create(new StringNode((yyvsp[-2].ustr)),
                                                          AddNode::create((yyvsp[-1].node), (yyvsp[0].node), '+'), '+'); ;}
    break;

  case 11:
#line 193 "grammar.y"
    { (yyval.node) = new StringNode((yyvsp[0].ustr)); ;}
    break;

  case 12:
#line 195 "grammar.y"
    { (yyval.node) = AddNode::create(new StringNode((yyvsp[-2].ustr)),
                                                          AddNode::create((yyvsp[-1].node), (yyvsp[0].node), '+'), '+'); ;}
    break;

  case 13:
#line 200 "grammar.y"
    { (yyval.node) = new ThisNode(); ;}
    break;

  case 14:
#line 201 "grammar.y"
    { (yyval.node) = new ResolveNode(*(yyvsp[0].ident)); ;}
    break;

  case 18:
#line 205 "grammar.y"
    { (yyval.node) = new GroupNode((yyvsp[-1].node)); ;}
    break;

  case 19:
#line 206 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode(); ;}
    break;

  case 20:
#line 207 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode((yyvsp[-1].plist)); ;}
    break;

  case 21:
#line 208 "grammar.y"
    { (yyval.node) = new ObjectLiteralNode((yyvsp[-2].plist)); ;}
    break;

  case 22:
#line 212 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].ival)); ;}
    break;

  case 23:
#line 213 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].elm)); ;}
    break;

  case 24:
#line 214 "grammar.y"
    { (yyval.node) = new ArrayNode((yyvsp[-1].ival), (yyvsp[-3].elm)); ;}
    break;

  case 25:
#line 218 "grammar.y"
    { (yyval.elm) = new ElementNode((yyvsp[-1].ival), (yyvsp[0].node)); ;}
    break;

  case 26:
#line 220 "grammar.y"
    { (yyval.elm) = new ElementNode((yyvsp[-3].elm), (yyvsp[-1].ival), (yyvsp[0].node)); ;}
    break;

  case 27:
#line 224 "grammar.y"
    { (yyval.ival) = 0; ;}
    break;

  case 29:
#line 229 "grammar.y"
    { (yyval.ival) = 1; ;}
    break;

  case 30:
#line 230 "grammar.y"
    { (yyval.ival) = (yyvsp[-1].ival) + 1; ;}
    break;

  case 31:
#line 234 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[-2].pnode), (yyvsp[0].node)); ;}
    break;

  case 32:
#line 235 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[0].node)); ;}
    break;

  case 33:
#line 237 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[-2].pnode), (yyvsp[0].node), (yyvsp[-4].plist)); ;}
    break;

  case 34:
#line 239 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[0].node), (yyvsp[-5].plist)); ;}
    break;

  case 35:
#line 243 "grammar.y"
    { (yyval.pnode) = new PropertyNode(*(yyvsp[0].ident)); ;}
    break;

  case 36:
#line 244 "grammar.y"
    { (yyval.pnode) = new PropertyNode(Identifier(*(yyvsp[0].ustr))); ;}
    break;

  case 37:
#line 245 "grammar.y"
    { (yyval.pnode) = new PropertyNode((yyvsp[0].dval)); ;}
    break;

  case 40:
#line 251 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 41:
#line 252 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 42:
#line 253 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 44:
#line 258 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[0].node)); ;}
    break;

  case 45:
#line 262 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 46:
#line 263 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 47:
#line 264 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 48:
#line 265 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 49:
#line 269 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 50:
#line 270 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 51:
#line 272 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 52:
#line 274 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 53:
#line 275 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), false); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 54:
#line 277 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 55:
#line 278 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-1].node))->appendCall((yyvsp[0].args), false); (yyval.node) = (yyvsp[-1].node); ;}
    break;

  case 56:
#line 280 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendCall((yyvsp[0].args), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 57:
#line 284 "grammar.y"
    { (yyval.args) = new ArgumentsNode(); ;}
    break;

  case 58:
#line 285 "grammar.y"
    { (yyval.args) = new ArgumentsNode((yyvsp[-1].alist)); ;}
    break;

  case 59:
#line 289 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[0].node)); ;}
    break;

  case 60:
#line 290 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[-2].alist), (yyvsp[0].node)); ;}
    break;

  case 65:
#line 301 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpPlusPlus); ;}
    break;

  case 66:
#line 302 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpMinusMinus); ;}
    break;

  case 68:
#line 307 "grammar.y"
    { (yyval.node) = new DeleteNode((yyvsp[0].node)); ;}
    break;

  case 69:
#line 308 "grammar.y"
    { (yyval.node) = new VoidNode((yyvsp[0].node)); ;}
    break;

  case 70:
#line 309 "grammar.y"
    { (yyval.node) = new TypeOfNode((yyvsp[0].node)); ;}
    break;

  case 71:
#line 310 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 72:
#line 311 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 73:
#line 312 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 74:
#line 313 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 75:
#line 314 "grammar.y"
    { (yyval.node) = new UnaryPlusNode((yyvsp[0].node)); ;}
    break;

  case 76:
#line 315 "grammar.y"
    { (yyval.node) = new NegateNode((yyvsp[0].node)); ;}
    break;

  case 77:
#line 316 "grammar.y"
    { (yyval.node) = new BitwiseNotNode((yyvsp[0].node)); ;}
    break;

  case 78:
#line 317 "grammar.y"
    { (yyval.node) = new LogicalNotNode((yyvsp[0].node)); ;}
    break;

  case 80:
#line 322 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '*'); ;}
    break;

  case 81:
#line 323 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '/'); ;}
    break;

  case 82:
#line 324 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node),(yyvsp[0].node),'%'); ;}
    break;

  case 84:
#line 329 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '+'); ;}
    break;

  case 85:
#line 330 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '-'); ;}
    break;

  case 87:
#line 335 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpLShift, (yyvsp[0].node)); ;}
    break;

  case 88:
#line 336 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpRShift, (yyvsp[0].node)); ;}
    break;

  case 89:
#line 337 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpURShift, (yyvsp[0].node)); ;}
    break;

  case 91:
#line 343 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLess, (yyvsp[0].node)); ;}
    break;

  case 92:
#line 345 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreater, (yyvsp[0].node)); ;}
    break;

  case 93:
#line 347 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLessEq, (yyvsp[0].node)); ;}
    break;

  case 94:
#line 349 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreaterEq, (yyvsp[0].node)); ;}
    break;

  case 95:
#line 351 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpInstanceOf, (yyvsp[0].node)); ;}
    break;

  case 96:
#line 353 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpIn, (yyvsp[0].node)); ;}
    break;

  case 98:
#line 358 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpEqEq, (yyvsp[0].node)); ;}
    break;

  case 99:
#line 359 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpNotEq, (yyvsp[0].node)); ;}
    break;

  case 100:
#line 360 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrEq, (yyvsp[0].node)); ;}
    break;

  case 101:
#line 361 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrNEq, (yyvsp[0].node));;}
    break;

  case 103:
#line 366 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitAnd, (yyvsp[0].node)); ;}
    break;

  case 105:
#line 371 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitXOr, (yyvsp[0].node)); ;}
    break;

  case 107:
#line 376 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitOr, (yyvsp[0].node)); ;}
    break;

  case 109:
#line 382 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpAnd, (yyvsp[0].node)); ;}
    break;

  case 111:
#line 388 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpOr, (yyvsp[0].node)); ;}
    break;

  case 113:
#line 394 "grammar.y"
    { (yyval.node) = new ConditionalNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 116:
#line 401 "grammar.y"
    { (yyval.node) = new AssignNode((yyvsp[-2].node), (yyvsp[-1].op), (yyvsp[0].node));;}
    break;

  case 117:
#line 405 "grammar.y"
    { (yyval.op) = OpEqual; ;}
    break;

  case 118:
#line 406 "grammar.y"
    { (yyval.op) = OpPlusEq; ;}
    break;

  case 119:
#line 407 "grammar.y"
    { (yyval.op) = OpMinusEq; ;}
    break;

  case 120:
#line 408 "grammar.y"
    { (yyval.op) = OpMultEq; ;}
    break;

  case 121:
#line 409 "grammar.y"
    { (yyval.op) = OpDivEq; ;}
    break;

  case 122:
#line 410 "grammar.y"
    { (yyval.op) = OpLShift; ;}
    break;

  case 123:
#line 411 "grammar.y"
    { (yyval.op) = OpRShift; ;}
    break;

  case 124:
#line 412 "grammar.y"
    { (yyval.op) = OpURShift; ;}
    break;

  case 125:
#line 413 "grammar.y"
    { (yyval.op) = OpAndEq; ;}
    break;

  case 126:
#line 414 "grammar.y"
    { (yyval.op) = OpXOrEq; ;}
    break;

  case 127:
#line 415 "grammar.y"
    { (yyval.op) = OpOrEq; ;}
    break;

  case 128:
#line 416 "grammar.y"
    { (yyval.op) = OpModEq; ;}
    break;

  case 130:
#line 421 "grammar.y"
    { (yyval.node) = new CommaNode((yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 148:
#line 445 "grammar.y"
    { (yyval.stat) = new BlockNode(0); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 149:
#line 446 "grammar.y"
    { (yyval.stat) = new BlockNode((yyvsp[-1].srcs)); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 150:
#line 450 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[0].stat)); ;}
    break;

  case 151:
#line 451 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[-1].slist), (yyvsp[0].stat)); ;}
    break;

  case 152:
#line 455 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 153:
#line 457 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 154:
#line 467 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 155:
#line 469 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 156:
#line 473 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Variable); ;}
    break;

  case 157:
#line 474 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Variable); ;}
    break;

  case 158:
#line 478 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 159:
#line 480 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 160:
#line 490 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 161:
#line 492 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 162:
#line 496 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Constant); ;}
    break;

  case 163:
#line 497 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Constant); ;}
    break;

  case 164:
#line 501 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist), true);
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 165:
#line 503 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist), true);
                                          DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
                                          YYABORT;
                                        }
                                      ;}
    break;

  case 166:
#line 513 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 167:
#line 515 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 168:
#line 519 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Lexical); ;}
    break;

  case 169:
#line 520 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Lexical); ;}
    break;

  case 170:
#line 524 "grammar.y"
    { (yyval.init) = new AssignExprNode((yyvsp[0].node)); ;}
    break;

  case 171:
#line 528 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 172:
#line 532 "grammar.y"
    { (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
                                     DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 173:
#line 534 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
				       DBG((yyval.stat), (yylsp[-1]), (yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 174:
#line 542 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-2].node),(yyvsp[0].stat),0);DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 175:
#line 544 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-4].node),(yyvsp[-2].stat),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-6]),(yylsp[-3])); ;}
    break;

  case 176:
#line 548 "grammar.y"
    { (yyval.stat)=new DoWhileNode((yyvsp[-4].stat),(yyvsp[-1].node));DBG((yyval.stat),(yylsp[-5]),(yylsp[-3]));;}
    break;

  case 177:
#line 549 "grammar.y"
    { (yyval.stat) = new WhileNode((yyvsp[-2].node),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 178:
#line 551 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].node),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 179:
#line 554 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].vlist),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-9]),(yylsp[-1])); ;}
    break;

  case 180:
#line 557 "grammar.y"
    { (yyval.stat) = new ForInNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-6]),(yylsp[-1])); ;}
    break;

  case 181:
#line 560 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-4].ident),0,(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-7]),(yylsp[-1])); ;}
    break;

  case 182:
#line 563 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-5].ident),(yyvsp[-4].init),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 183:
#line 568 "grammar.y"
    { (yyval.node) = 0; ;}
    break;

  case 185:
#line 573 "grammar.y"
    { (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 186:
#line 574 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0]));
                                     } else
				       YYABORT; ;}
    break;

  case 187:
#line 578 "grammar.y"
    { (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 188:
#line 579 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident));DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 189:
#line 586 "grammar.y"
    { (yyval.stat) = new BreakNode();DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 190:
#line 587 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 191:
#line 591 "grammar.y"
    { (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 192:
#line 592 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT;
                                   ;}
    break;

  case 193:
#line 600 "grammar.y"
    { (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 194:
#line 601 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 195:
#line 605 "grammar.y"
    { (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 196:
#line 606 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     }
                                     else
				       YYABORT; ;}
    break;

  case 197:
#line 614 "grammar.y"
    { (yyval.stat) = new WithNode((yyvsp[-2].node),(yyvsp[0].stat));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 198:
#line 619 "grammar.y"
    { (yyval.stat) = new SwitchNode((yyvsp[-2].node), (yyvsp[0].cblk));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 199:
#line 624 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-1].clist), 0, 0); ;}
    break;

  case 200:
#line 626 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-3].clist), (yyvsp[-2].ccl), (yyvsp[-1].clist)); ;}
    break;

  case 201:
#line 630 "grammar.y"
    { (yyval.clist) = 0; ;}
    break;

  case 203:
#line 635 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[0].ccl)); ;}
    break;

  case 204:
#line 636 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[-1].clist), (yyvsp[0].ccl)); ;}
    break;

  case 205:
#line 640 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-1].node)); ;}
    break;

  case 206:
#line 641 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-2].node), (yyvsp[0].slist)); ;}
    break;

  case 207:
#line 645 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0); ;}
    break;

  case 208:
#line 646 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0, (yyvsp[0].slist)); ;}
    break;

  case 209:
#line 650 "grammar.y"
    { (yyvsp[0].stat)->pushLabel(*(yyvsp[-2].ident));
                                     (yyval.stat) = new LabelNode(*(yyvsp[-2].ident), (yyvsp[0].stat)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1])); ;}
    break;

  case 210:
#line 655 "grammar.y"
    { (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 211:
#line 656 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     } else {
				       YYABORT; } ;}
    break;

  case 212:
#line 663 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].cnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 213:
#line 664 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 214:
#line 665 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-2].stat), (yyvsp[-1].cnode), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-3]),(yylsp[-3])); ;}
    break;

  case 215:
#line 669 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 216:
#line 670 "grammar.y"
    { if (automatic()) {
                                                (yyval.stat) = new EmptyStatementNode(); 
                                                DBG((yyval.stat), (yylsp[-1]), (yylsp[-1])); 
                                             } else {
                                                YYABORT; } ;}
    break;

  case 217:
#line 679 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode(*(yyvsp[-2].ident), (yyvsp[0].stat));
				     DBG(c,(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 218:
#line 681 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode((yyvsp[0].stat));
				     DBG(c,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 219:
#line 686 "grammar.y"
    { FinallyNode *f; (yyval.fnode) = f = new FinallyNode((yyvsp[0].stat)); DBG(f,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 221:
#line 692 "grammar.y"
    { (yyval.func) = (yyvsp[0].func); ;}
    break;

  case 222:
#line 696 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-3].ident), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 223:
#line 698 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-5]),(yylsp[-1])); ;}
    break;

  case 224:
#line 703 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[0].body)); ;}
    break;

  case 225:
#line 705 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 226:
#line 707 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-3].ident), (yyvsp[0].body)); ;}
    break;

  case 227:
#line 709 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 228:
#line 714 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode(new ParameterNode(*(yyvsp[-2].ident)), (yyvsp[0].body)); ;}
    break;

  case 229:
#line 716 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[0].body)); ;}
    break;

  case 230:
#line 718 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[-3].param), (yyvsp[0].body)); ;}
    break;

  case 231:
#line 722 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
                         DBG((yyval.body), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 232:
#line 725 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
                         DBG((yyval.body), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 233:
#line 728 "grammar.y"
    { ReturnNode *ret = new ReturnNode((yyvsp[0].node));
                         DBG(ret, (yylsp[0]), (yylsp[0]));
                         SourceElementsNode *elements = new SourceElementsNode(ret);
                         (yyval.body) = new FunctionBodyNode(elements);
                         DBG((yyval.body), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 234:
#line 736 "grammar.y"
    { (yyval.param) = new ParameterNode(*(yyvsp[0].ident)); ;}
    break;

  case 235:
#line 737 "grammar.y"
    { (yyval.param) = new ParameterNode((yyvsp[-2].param), *(yyvsp[0].ident)); ;}
    break;

  case 236:
#line 741 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
	                             DBG((yyval.body), (yylsp[-1]), (yylsp[0]));;}
    break;

  case 237:
#line 743 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
	                             DBG((yyval.body), (yylsp[-2]), (yylsp[0]));;}
    break;

  case 238:
#line 748 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode(0);
                                     (yyval.prog)->setLoc(0, 0, Parser::source);
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 239:
#line 751 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode((yyvsp[0].srcs));
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 240:
#line 756 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[0].stat)); ;}
    break;

  case 241:
#line 757 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[-1].srcs), (yyvsp[0].stat)); ;}
    break;

  case 242:
#line 761 "grammar.y"
    { (yyval.stat) = (yyvsp[0].stat); ;}
    break;

  case 243:
#line 762 "grammar.y"
    { (yyval.stat) = (yyvsp[0].func); ;}
    break;


      default: break;
    }

/* Line 1126 of yacc.c.  */
#line 3133 "grammar.tab.c"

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


#line 765 "grammar.y"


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

