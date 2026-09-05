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
     TEMPLATE_NO_SUBST = 319,
     TEMPLATE_HEAD = 320,
     TEMPLATE_MIDDLE = 321,
     TEMPLATE_TAIL = 322,
     IDENT = 323,
     FUNCEXPRIDENT = 324,
     AUTOPLUSPLUS = 325,
     AUTOMINUSMINUS = 326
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
#define TEMPLATE_NO_SUBST 319
#define TEMPLATE_HEAD 320
#define TEMPLATE_MIDDLE 321
#define TEMPLATE_TAIL 322
#define IDENT 323
#define FUNCEXPRIDENT 324
#define AUTOPLUSPLUS 325
#define AUTOMINUSMINUS 326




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
#line 315 "grammar.tab.c"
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
#line 339 "grammar.tab.c"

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
#define YYFINAL  213
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1827

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  96
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  75
/* YYNRULES -- Number of rules. */
#define YYNRULES  234
/* YYNRULES -- Number of states. */
#define YYNSTATES  424

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   326

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    85,     2,     2,     2,    87,    90,     2,
      73,    74,    86,    82,    77,    83,    81,    72,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    80,    95,
      88,    94,    89,    93,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    78,     2,    79,    91,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    75,    92,    76,    84,     2,     2,     2,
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
      65,    66,    67,    68,    69,    70,    71
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const unsigned short int yyprhs[] =
{
       0,     0,     3,     5,     7,     9,    11,    13,    15,    17,
      19,    23,    25,    29,    31,    33,    35,    37,    39,    43,
      46,    50,    55,    59,    63,    69,    72,    77,    78,    80,
      82,    85,    89,    95,    97,    99,   101,   103,   105,   110,
     114,   118,   120,   123,   126,   129,   134,   138,   142,   146,
     150,   154,   158,   162,   165,   169,   172,   176,   178,   182,
     184,   186,   188,   190,   193,   196,   198,   201,   204,   207,
     210,   213,   216,   219,   222,   225,   228,   231,   233,   237,
     241,   245,   247,   251,   255,   257,   261,   265,   269,   271,
     275,   279,   283,   287,   291,   295,   297,   301,   305,   309,
     313,   315,   319,   321,   325,   327,   331,   333,   337,   339,
     343,   345,   351,   353,   355,   359,   361,   363,   365,   367,
     369,   371,   373,   375,   377,   379,   381,   383,   385,   389,
     391,   393,   395,   397,   399,   401,   403,   405,   407,   409,
     411,   413,   415,   417,   419,   421,   424,   428,   430,   433,
     437,   441,   443,   447,   449,   452,   456,   460,   462,   466,
     468,   471,   474,   476,   479,   482,   488,   496,   503,   509,
     519,   530,   538,   547,   557,   558,   560,   563,   566,   570,
     574,   577,   580,   584,   588,   591,   594,   598,   602,   608,
     614,   618,   624,   625,   627,   629,   632,   636,   641,   644,
     648,   652,   656,   660,   664,   668,   673,   676,   679,   685,
     688,   691,   693,   696,   702,   709,   714,   720,   726,   733,
     737,   742,   748,   751,   755,   757,   759,   763,   766,   770,
     771,   773,   775,   778,   780
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short int yyrhs[] =
{
     168,     0,    -1,     3,    -1,     4,    -1,     5,    -1,     7,
      -1,     6,    -1,    72,    -1,    52,    -1,    64,    -1,    65,
     127,    99,    -1,    67,    -1,    66,   127,    99,    -1,    21,
      -1,    68,    -1,    97,    -1,    98,    -1,   101,    -1,    73,
     129,    74,    -1,    75,    76,    -1,    75,   105,    76,    -1,
      75,   105,    77,    76,    -1,    78,   103,    79,    -1,    78,
     102,    79,    -1,    78,   102,    77,   103,    79,    -1,   103,
     127,    -1,   102,    77,   103,   127,    -1,    -1,   104,    -1,
      77,    -1,   104,    77,    -1,   106,    80,   127,    -1,   105,
      77,   106,    80,   127,    -1,    68,    -1,     6,    -1,     7,
      -1,   100,    -1,   163,    -1,   107,    78,   129,    79,    -1,
     107,    81,    68,    -1,    12,   107,   111,    -1,   107,    -1,
      12,   108,    -1,   107,   111,    -1,   109,   111,    -1,   109,
      78,   129,    79,    -1,   109,    81,    68,    -1,   107,    63,
      68,    -1,   109,    63,    68,    -1,   107,    63,   111,    -1,
     109,    63,   111,    -1,   110,    81,    68,    -1,   110,    63,
      68,    -1,   110,   111,    -1,   110,    63,   111,    -1,    73,
      74,    -1,    73,   112,    74,    -1,   127,    -1,   112,    77,
     127,    -1,   108,    -1,   109,    -1,   110,    -1,   113,    -1,
     113,    44,    -1,   113,    45,    -1,   114,    -1,    19,   115,
      -1,    18,   115,    -1,    27,   115,    -1,    44,   115,    -1,
      70,   115,    -1,    45,   115,    -1,    71,   115,    -1,    82,
     115,    -1,    83,   115,    -1,    84,   115,    -1,    85,   115,
      -1,   115,    -1,   116,    86,   115,    -1,   116,    72,   115,
      -1,   116,    87,   115,    -1,   116,    -1,   117,    82,   116,
      -1,   117,    83,   116,    -1,   117,    -1,   118,    46,   117,
      -1,   118,    47,   117,    -1,   118,    48,   117,    -1,   118,
      -1,   119,    88,   118,    -1,   119,    89,   118,    -1,   119,
      40,   118,    -1,   119,    41,   118,    -1,   119,    26,   118,
      -1,   119,    25,   118,    -1,   119,    -1,   120,    36,   119,
      -1,   120,    37,   119,    -1,   120,    38,   119,    -1,   120,
      39,   119,    -1,   120,    -1,   121,    90,   120,    -1,   121,
      -1,   122,    91,   121,    -1,   122,    -1,   123,    92,   122,
      -1,   123,    -1,   124,    43,   123,    -1,   124,    -1,   125,
      42,   124,    -1,   125,    -1,   125,    93,   127,    80,   127,
      -1,   126,    -1,   164,    -1,   113,   128,   127,    -1,    94,
      -1,    49,    -1,    50,    -1,    51,    -1,    52,    -1,    53,
      -1,    54,    -1,    55,    -1,    56,    -1,    58,    -1,    59,
      -1,    57,    -1,   127,    -1,   129,    77,   127,    -1,   131,
      -1,   133,    -1,   136,    -1,   140,    -1,   141,    -1,   142,
      -1,   143,    -1,   145,    -1,   146,    -1,   147,    -1,   148,
      -1,   149,    -1,   155,    -1,   156,    -1,   157,    -1,   158,
      -1,    75,    76,    -1,    75,   169,    76,    -1,   130,    -1,
     132,   130,    -1,    13,   134,    95,    -1,    13,   134,     1,
      -1,   135,    -1,   134,    77,   135,    -1,    68,    -1,    68,
     139,    -1,    14,   137,    95,    -1,    14,   137,     1,    -1,
     138,    -1,   137,    77,   135,    -1,    68,    -1,    68,   139,
      -1,    94,   127,    -1,    95,    -1,   129,    95,    -1,   129,
       1,    -1,    20,    73,   129,    74,   130,    -1,    20,    73,
     129,    74,   130,    24,   130,    -1,    22,   130,    23,    73,
     129,    74,    -1,    23,    73,   129,    74,   130,    -1,    11,
      73,   144,    95,   144,    95,   144,    74,   130,    -1,    11,
      73,    13,   134,    95,   144,    95,   144,    74,   130,    -1,
      11,    73,   113,    25,   129,    74,   130,    -1,    11,    73,
      13,    68,    25,   129,    74,   130,    -1,    11,    73,    13,
      68,   139,    25,   129,    74,   130,    -1,    -1,   129,    -1,
      15,    95,    -1,    15,     1,    -1,    15,    68,    95,    -1,
      15,    68,     1,    -1,     8,    95,    -1,     8,     1,    -1,
       8,    68,    95,    -1,     8,    68,     1,    -1,    17,    95,
      -1,    17,     1,    -1,    17,   129,    95,    -1,    17,   129,
       1,    -1,    29,    73,   129,    74,   130,    -1,    28,    73,
     129,    74,   150,    -1,    75,   151,    76,    -1,    75,   151,
     154,   151,    76,    -1,    -1,   152,    -1,   153,    -1,   152,
     153,    -1,     9,   129,    80,    -1,     9,   129,    80,   132,
      -1,    10,    80,    -1,    10,    80,   132,    -1,    68,    80,
     130,    -1,    31,   129,    95,    -1,    31,   129,     1,    -1,
      32,   131,   159,    -1,    32,   131,   160,    -1,    32,   131,
     159,   160,    -1,    35,    95,    -1,    35,     1,    -1,    33,
      73,    68,    74,   131,    -1,    33,   131,    -1,    34,   131,
      -1,   162,    -1,    18,   162,    -1,    16,    68,    73,    74,
     167,    -1,    16,    68,    73,   166,    74,   167,    -1,    16,
      73,    74,   167,    -1,    16,    73,   166,    74,   167,    -1,
      16,    69,    73,    74,   167,    -1,    16,    69,    73,   166,
      74,   167,    -1,    68,    60,   165,    -1,    61,    74,    60,
     165,    -1,    61,   166,    74,    60,   165,    -1,    62,    76,
      -1,    62,   169,    76,    -1,   127,    -1,    68,    -1,   166,
      77,    68,    -1,    75,    76,    -1,    75,   169,    76,    -1,
      -1,   169,    -1,   170,    -1,   169,   170,    -1,   130,    -1,
     161,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short int yyrline[] =
{
       0,   171,   171,   172,   173,   174,   175,   176,   179,   186,
     187,   193,   194,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   212,   213,   214,   218,   219,   224,   225,   229,
     230,   234,   235,   240,   241,   242,   246,   247,   248,   249,
     250,   254,   255,   259,   260,   261,   262,   266,   267,   268,
     270,   272,   273,   275,   276,   281,   282,   286,   287,   291,
     292,   293,   297,   298,   299,   303,   304,   305,   306,   307,
     308,   309,   310,   311,   312,   313,   314,   318,   319,   320,
     321,   325,   326,   327,   331,   332,   333,   334,   338,   339,
     341,   343,   345,   347,   349,   354,   355,   356,   357,   358,
     362,   363,   367,   368,   372,   373,   377,   378,   383,   384,
     389,   390,   395,   396,   397,   402,   403,   404,   405,   406,
     407,   408,   409,   410,   411,   412,   413,   417,   418,   422,
     423,   424,   425,   426,   427,   428,   429,   430,   431,   432,
     433,   434,   435,   436,   437,   441,   442,   446,   447,   451,
     453,   463,   464,   469,   470,   474,   476,   486,   487,   492,
     493,   497,   501,   505,   507,   515,   516,   521,   522,   523,
     526,   529,   532,   535,   541,   542,   546,   547,   551,   552,
     559,   560,   564,   565,   573,   574,   578,   579,   587,   592,
     597,   598,   603,   604,   608,   609,   613,   614,   618,   619,
     623,   628,   629,   636,   637,   638,   642,   643,   652,   654,
     659,   663,   665,   669,   670,   675,   677,   679,   681,   686,
     688,   690,   695,   697,   700,   709,   710,   714,   716,   721,
     724,   729,   730,   734,   735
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
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,    47,    40,    41,   123,   125,    44,    91,    93,
      58,    46,    43,    45,   126,    33,    42,    37,    60,    62,
      38,    94,   124,    63,    61,    59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned char yyr1[] =
{
       0,    96,    97,    97,    97,    97,    97,    97,    97,    98,
      98,    99,    99,   100,   100,   100,   100,   100,   100,   100,
     100,   100,   101,   101,   101,   102,   102,   103,   103,   104,
     104,   105,   105,   106,   106,   106,   107,   107,   107,   107,
     107,   108,   108,   109,   109,   109,   109,   110,   110,   110,
     110,   110,   110,   110,   110,   111,   111,   112,   112,   113,
     113,   113,   114,   114,   114,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   116,   116,   116,
     116,   117,   117,   117,   118,   118,   118,   118,   119,   119,
     119,   119,   119,   119,   119,   120,   120,   120,   120,   120,
     121,   121,   122,   122,   123,   123,   124,   124,   125,   125,
     126,   126,   127,   127,   127,   128,   128,   128,   128,   128,
     128,   128,   128,   128,   128,   128,   128,   129,   129,   130,
     130,   130,   130,   130,   130,   130,   130,   130,   130,   130,
     130,   130,   130,   130,   130,   131,   131,   132,   132,   133,
     133,   134,   134,   135,   135,   136,   136,   137,   137,   138,
     138,   139,   140,   141,   141,   142,   142,   143,   143,   143,
     143,   143,   143,   143,   144,   144,   145,   145,   145,   145,
     146,   146,   146,   146,   147,   147,   147,   147,   148,   149,
     150,   150,   151,   151,   152,   152,   153,   153,   154,   154,
     155,   156,   156,   157,   157,   157,   158,   158,   159,   159,
     160,   161,   161,   162,   162,   163,   163,   163,   163,   164,
     164,   164,   165,   165,   165,   166,   166,   167,   167,   168,
     168,   169,   169,   170,   170
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     3,     1,     1,     1,     1,     1,     3,     2,
       3,     4,     3,     3,     5,     2,     4,     0,     1,     1,
       2,     3,     5,     1,     1,     1,     1,     1,     4,     3,
       3,     1,     2,     2,     2,     4,     3,     3,     3,     3,
       3,     3,     3,     2,     3,     2,     3,     1,     3,     1,
       1,     1,     1,     2,     2,     1,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     1,     3,     3,
       3,     1,     3,     3,     1,     3,     3,     3,     1,     3,
       3,     3,     3,     3,     3,     1,     3,     3,     3,     3,
       1,     3,     1,     3,     1,     3,     1,     3,     1,     3,
       1,     5,     1,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     3,     1,     2,     3,
       3,     1,     3,     1,     2,     3,     3,     1,     3,     1,
       2,     2,     1,     2,     2,     5,     7,     6,     5,     9,
      10,     7,     8,     9,     0,     1,     2,     2,     3,     3,
       2,     2,     3,     3,     2,     2,     3,     3,     5,     5,
       3,     5,     0,     1,     1,     2,     3,     4,     2,     3,
       3,     3,     3,     3,     3,     4,     2,     2,     5,     2,
       2,     1,     2,     5,     6,     4,     5,     5,     6,     3,
       4,     5,     2,     3,     1,     1,     3,     2,     3,     0,
       1,     1,     2,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned char yydefact[] =
{
     229,     2,     3,     4,     6,     5,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    13,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     8,     0,
       9,     0,    14,     0,     0,     7,     0,     0,    27,     0,
       0,     0,     0,   162,    15,    16,    36,    17,    41,    59,
      60,    61,    62,    65,    77,    81,    84,    88,    95,   100,
     102,   104,   106,   108,   110,   112,   127,     0,   233,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   234,   211,    37,   113,     0,
     230,   231,   181,     0,   180,   174,     0,    14,     0,    41,
      42,   153,     0,   151,   159,     0,   157,   177,     0,   176,
       0,     0,     0,   185,     0,    14,   184,     0,    62,    67,
     212,    66,     0,     0,     0,    68,     0,     0,     0,     0,
       0,   207,   206,    69,    71,   225,     0,     0,     0,     0,
       0,    70,    72,     0,     6,     5,    14,    19,     0,     0,
       0,    29,     0,     0,    28,    73,    74,    75,    76,     0,
       0,     0,     0,    43,     0,     0,     0,    44,     0,     0,
      53,    63,    64,   116,   117,   118,   119,   120,   121,   122,
     123,   126,   124,   125,   115,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     164,     0,   163,     1,   232,   183,   182,     0,    62,   175,
       0,    34,    35,    33,    19,    40,     0,   154,   150,     0,
     149,   160,   156,     0,   155,   179,   178,     0,     0,     0,
       0,   187,   186,     0,     0,     0,     0,     0,   202,   201,
     145,     0,     0,   203,   204,     0,     0,     0,     0,    11,
      10,     0,   224,   219,   200,    18,    20,     0,     0,   146,
      27,    23,    22,    25,    30,    47,    49,    55,     0,    57,
       0,    39,    48,    50,     0,    46,    52,    54,    51,   114,
      79,    78,    80,    82,    83,    85,    86,    87,    94,    93,
      91,    92,    89,    90,    96,    97,    98,    99,   101,   103,
     105,   107,   109,     0,   128,   153,     0,     0,   174,   161,
     152,   158,     0,     0,     0,     0,     0,   215,     0,     0,
       0,     0,     0,     0,     0,   209,   210,   205,   220,     0,
     226,     0,   222,     0,    21,     0,    31,     0,    56,     0,
      38,    45,     0,     0,   154,   174,     0,     0,   213,     0,
     217,     0,   227,     0,   216,   165,     0,   168,   192,   189,
     188,     0,   221,    12,   223,     0,    24,    26,    58,   111,
       0,     0,     0,     0,   174,   214,   218,   228,     0,   167,
       0,     0,   193,   194,     0,    32,     0,     0,   174,   171,
       0,   166,     0,     0,   190,   192,   195,   208,   172,     0,
       0,     0,   196,   198,     0,   173,     0,   169,   147,   197,
     199,   191,   170,   148
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short int yydefgoto[] =
{
      -1,    44,    45,   260,    46,    47,   152,   153,   154,   148,
     149,    48,    49,    50,    51,   163,   278,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,   185,    67,    68,    69,   419,    70,   102,   103,
      71,   105,   106,   227,    72,    73,    74,    75,   220,    76,
      77,    78,    79,    80,   369,   391,   392,   393,   405,    81,
      82,    83,    84,   253,   254,    85,    86,    87,    88,   263,
     137,   327,    89,   150,    91
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -296
static const short int yypact[] =
{
    1114,  -296,  -296,  -296,  -296,  -296,    11,   -28,   283,    53,
      65,    14,     3,   434,  1646,  1729,   116,  -296,  1199,   120,
    1729,   136,   150,  1611,   163,    30,  1729,  1729,  -296,   -15,
    -296,  1611,   -19,  1729,  1729,  -296,  1611,   519,   156,  1729,
    1729,  1729,  1729,  -296,  -296,  -296,  -296,  -296,   -24,  -296,
     -11,     0,   414,  -296,  -296,    12,     5,   131,   103,   159,
     173,   188,   186,   237,     4,  -296,  -296,    15,  -296,  -296,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,   281,
    1114,  -296,  -296,    31,  -296,  1327,    17,  -296,    59,   -30,
    -296,   189,    16,  -296,   189,    18,  -296,  -296,    36,  -296,
     209,   211,     6,  -296,  1729,   225,  -296,    24,    97,  -296,
    -296,  -296,  1611,   268,  1611,  -296,  1611,  1611,    28,   604,
     210,  -296,  -296,  -296,  -296,  -296,   232,   -27,   183,   142,
    1199,  -296,  -296,    76,   213,   214,   -19,  1292,   197,   216,
     689,  -296,   177,  1410,   220,  -296,  -296,  -296,  -296,    10,
    1493,  1611,   230,  -296,    84,  1611,   233,  -296,    94,   234,
    -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,  -296,  -296,  1611,  1729,  1729,  1729,  1729,
    1729,  1729,  1729,  1729,  1729,  1729,  1729,  1729,  1729,  1729,
    1729,  1729,  1729,  1729,  1729,  1729,  1729,  1729,  1729,  1611,
    -296,  1611,  -296,  -296,  -296,  -296,  -296,   235,  1733,   223,
     215,  -296,  -296,  -296,  -296,  -296,  1611,  -296,  -296,    53,
    -296,  -296,  -296,    53,  -296,  -296,  -296,    26,    66,   231,
      82,  -296,  -296,    91,   236,   134,   144,   145,  -296,  -296,
    -296,   -17,   163,   271,  -296,   142,   252,   246,  1611,  -296,
    -296,   774,  -296,  -296,  -296,  -296,  -296,    62,  1611,  -296,
     156,  -296,  -296,  -296,  -296,  -296,  -296,  -296,   154,  -296,
     192,  -296,  -296,  -296,   193,  -296,  -296,  -296,  -296,  -296,
    -296,  -296,  -296,    12,    12,     5,     5,     5,   131,   131,
     131,   131,   131,   131,   103,   103,   103,   103,   159,   173,
     188,   186,   237,   239,  -296,    -3,   -53,  1611,  1611,  -296,
    -296,  -296,   231,   158,   231,   162,   859,  -296,   231,  1199,
    1611,  1199,   241,  1199,   249,  -296,  -296,  -296,  -296,   142,
    -296,   183,  -296,   944,  -296,   242,  -296,  1528,  -296,  1611,
    -296,  -296,  1611,  1611,   298,  1611,   168,   229,  -296,   231,
    -296,   231,  -296,  1029,  -296,   301,   174,  -296,   320,  -296,
    -296,   256,  -296,  -296,  -296,  1611,  -296,  -296,  -296,  -296,
     181,  1611,   238,  1199,  1611,  -296,  -296,  -296,  1199,  -296,
    1611,    20,   320,  -296,   163,  -296,  1199,   187,  1611,  -296,
     258,  -296,    27,   254,  -296,   320,  -296,  -296,  -296,  1199,
     262,  1199,  1199,  1199,   261,  -296,  1199,  -296,  -296,  1199,
    1199,  -296,  -296,  -296
};

/* YYPGOTO[NTERM-NUM].  */
static const short int yypgoto[] =
{
    -296,  -296,  -296,    -2,  -296,  -296,  -296,    68,  -296,  -296,
      74,   334,   336,  -296,  -296,   -44,  -296,   226,  -296,    -6,
      86,    -8,   -23,    -1,   146,   141,   143,   152,   149,  -296,
    -296,   -21,  -296,   -10,   -18,   -22,   -61,  -296,   147,   -63,
    -296,  -296,  -296,   -99,  -296,  -296,  -296,  -296,  -295,  -296,
    -296,  -296,  -296,  -296,  -296,   -52,  -296,   -32,  -296,  -296,
    -296,  -296,  -296,  -296,   109,  -296,   349,  -296,  -296,  -237,
    -101,  -284,  -296,     1,   -86
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -146
static const short int yytable[] =
{
     123,    90,   130,   117,   214,   231,   167,   170,   119,   121,
     138,   240,    92,   128,   125,   107,   210,   228,   338,   232,
     133,   134,   353,   357,   229,   241,   143,   141,   142,   248,
     403,   131,   215,   155,   156,   157,   158,   235,   358,   159,
     360,   139,   355,   160,   364,    95,   208,   256,   161,   160,
     257,   162,   164,   135,   161,   225,   334,   162,   129,   136,
     382,   140,   160,   168,   214,   221,   222,   165,   221,   222,
     166,   110,   111,   160,   135,   385,   112,   386,   275,    93,
     239,   169,   108,   160,   186,   219,   111,   189,   190,   400,
     112,   226,   211,   229,   135,   233,   404,   209,   187,   188,
     322,   211,   372,   410,   211,   211,    94,   412,   119,   109,
     212,   230,   243,   234,   245,   276,   246,   247,   262,   242,
     283,   101,   264,   249,   287,   132,   216,   223,   194,   195,
     223,   236,   273,   104,   135,   224,   323,   325,   344,   279,
     324,   171,   172,   196,   197,     1,     2,     3,     4,     5,
     265,   280,   282,   211,     8,   284,   328,   160,    96,   257,
     114,    15,   286,    17,   289,   329,   320,   160,   211,    20,
     321,   298,   299,   300,   301,   302,   303,   191,   192,   193,
     290,   291,   292,   295,   296,   297,    26,    27,   313,   122,
     314,   198,   199,   124,    28,   200,   201,   202,   203,   304,
     305,   306,   307,    29,   261,   319,    30,    31,   331,   126,
     115,   211,    33,    34,    35,    36,   354,    98,   332,   333,
      38,   211,   211,   127,    39,    40,    41,    42,   348,   335,
     336,   349,   359,   151,   262,   257,   361,   341,   129,   257,
     118,   118,   383,   251,   252,   211,   118,   346,   389,   258,
     259,   211,   118,   118,   270,   396,   271,   214,   211,   118,
     118,   409,   343,   204,   211,   118,   118,   118,   118,   211,
     211,   350,   351,   266,   267,   293,   294,   214,   206,   205,
     207,   213,   237,   226,   238,   139,     1,     2,     3,     4,
       5,   244,   255,   -34,   -35,     8,   268,   274,   281,    96,
     211,   285,   288,   315,    17,   252,   326,   356,   219,   330,
     318,   365,   339,   367,   340,   370,   368,   371,   262,   352,
     366,   218,   375,   381,   384,   388,   377,   363,   378,   390,
     394,   379,   411,   398,   413,    28,   416,   421,   347,   373,
     118,   345,    99,   380,   100,   219,   309,    30,    31,   310,
     308,    97,   420,   414,   395,    35,    36,   312,    98,   311,
     406,    38,   337,   120,   316,   399,     0,     0,     0,     0,
     401,   397,   407,     0,   219,     0,     0,     0,   408,     0,
     402,     0,     0,     0,     0,     0,     0,     0,   219,     0,
       0,   415,     0,   417,   418,   418,     0,     0,   422,     0,
       0,   423,   423,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   118,   118,   118,   118,   118,   118,   118,   118,
     118,   118,   118,   118,   118,   118,   118,   118,   118,   118,
     118,   118,   118,   118,   118,   113,     0,     1,     2,     3,
       4,     5,     0,     0,     0,     0,     8,     0,     0,     0,
      96,     0,   114,    15,     0,    17,     0,     0,   171,   172,
       0,    20,     0,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,    30,    31,
       0,     0,   115,     0,    33,    34,    35,    36,   184,    98,
       0,     0,    38,     0,     0,     0,    39,    40,    41,    42,
       0,     0,     1,     2,     3,   144,   145,     6,     0,   116,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,    31,     0,     0,   146,     0,    33,
      34,    35,    36,     0,    37,   147,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    43,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,     0,     0,
       0,    20,    21,    22,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,    30,    31,
       0,     0,    32,     0,    33,    34,    35,    36,     0,    37,
     250,     0,    38,     0,     0,     0,    39,    40,    41,    42,
       0,     0,     1,     2,     3,     4,     5,     6,     0,    43,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,    31,     0,     0,    32,     0,    33,
      34,    35,    36,     0,    37,   269,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    43,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,     0,     0,
       0,    20,    21,    22,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,    30,    31,
       0,     0,    32,     0,    33,    34,    35,    36,     0,    37,
     342,     0,    38,     0,     0,     0,    39,    40,    41,    42,
       0,     0,     1,     2,     3,     4,     5,     6,     0,    43,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,    31,     0,     0,    32,     0,    33,
      34,    35,    36,     0,    37,   362,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    43,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,     0,     0,
       0,    20,    21,    22,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,    30,    31,
       0,     0,    32,     0,    33,    34,    35,    36,     0,    37,
     374,     0,    38,     0,     0,     0,    39,    40,    41,    42,
       0,     0,     1,     2,     3,     4,     5,     6,     0,    43,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,    31,     0,     0,    32,     0,    33,
      34,    35,    36,     0,    37,   387,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     1,     2,     3,
       4,     5,     6,     0,    43,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,     0,     0,
       0,    20,    21,    22,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,     0,     0,     0,    26,    27,
       0,     0,     0,     0,     0,     0,    28,     0,     0,     0,
       0,     0,     0,     0,     0,    29,     0,     0,    30,    31,
       0,     0,    32,     0,    33,    34,    35,    36,     0,    37,
       0,     0,    38,     0,     0,     0,    39,    40,    41,    42,
       0,     0,     1,     2,     3,     4,     5,     6,     0,    43,
       7,     8,     9,    10,    11,    96,    13,   114,    15,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,     0,     0,     0,
       0,    28,     0,     0,     0,     0,     0,     0,     0,     0,
      29,     0,     0,    30,    31,     0,     0,    32,     0,    33,
      34,    35,    36,     0,    37,     0,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     0,     0,     0,
       0,     0,  -145,     0,    43,  -145,  -145,  -145,  -145,  -145,
    -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,
    -145,  -145,  -145,  -145,  -145,  -145,  -145,     0,     0,  -145,
    -145,  -145,     0,  -145,  -145,     0,     0,  -145,     0,     0,
       1,     2,     3,     4,     5,     0,     0,     0,     0,     8,
     217,     0,     0,    96,     0,   114,    15,     0,    17,     0,
       0,     0,     0,  -145,    20,     0,  -145,  -145,     0,     0,
    -145,     0,  -145,  -145,     0,     0,     0,  -145,  -145,     0,
       0,    26,    27,     0,     0,     0,  -145,  -145,     0,    28,
       0,     0,     0,     0,     0,     0,     0,     0,    29,     0,
       0,    30,    31,     0,     0,   115,     0,    33,    34,    35,
      36,     0,    98,     0,     0,    38,     0,     0,     0,    39,
      40,    41,    42,     1,     2,     3,     4,     5,     0,     0,
       0,     0,     8,     0,     0,     0,    96,     0,   114,    15,
       0,    17,     0,     0,     0,     0,     0,    20,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    26,    27,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,     0,     0,     0,     0,
       0,    29,     0,     0,    30,    31,     0,     0,   115,     0,
      33,    34,    35,    36,     0,    98,     0,     0,    38,   272,
       0,     0,    39,    40,    41,    42,     1,     2,     3,     4,
       5,     0,     0,     0,     0,     8,     0,     0,     0,    96,
       0,   114,    15,     0,    17,     0,     0,     0,     0,     0,
      20,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     1,     2,     3,     4,     5,     0,    26,    27,     0,
       8,     0,     0,     0,    96,    28,   114,    15,     0,    17,
       0,     0,     0,     0,    29,    20,     0,    30,    31,     0,
       0,   115,     0,    33,    34,    35,    36,   277,    98,     0,
       0,    38,    26,    27,     0,    39,    40,    41,    42,     0,
      28,     0,     0,     0,     0,     0,     0,     0,     0,    29,
       0,     0,    30,    31,     0,     0,   115,     0,    33,    34,
      35,    36,     0,    98,     0,     0,    38,   376,     0,     0,
      39,    40,    41,    42,     1,     2,     3,     4,     5,     0,
       0,     0,     0,     8,     0,     0,     0,    96,     0,   114,
      15,     0,    17,     0,     0,     0,     0,     0,    20,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     1,
       2,     3,     4,     5,     0,    26,    27,     0,     8,     0,
       0,     0,    12,    28,   114,    15,     0,    17,     0,     0,
       0,     0,    29,    20,     0,    30,    31,     0,     0,   115,
       0,    33,    34,    35,    36,     0,    98,     0,     0,    38,
      26,    27,     0,    39,    40,    41,    42,     0,    28,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,     0,     0,    97,     0,    33,    34,    35,    36,
       0,    98,     0,     0,    38,     0,     0,     0,    39,    40,
      41,    42,     1,     2,     3,     4,     5,     0,     0,     0,
       0,     8,     0,     0,     0,    96,     0,   114,    15,     0,
      17,     0,     0,     0,     0,     0,    20,     0,   317,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    26,    27,     0,     0,   171,   172,     0,
       0,    28,   173,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,    30,    31,     0,     0,    97,     0,    33,
      34,    35,    36,     0,    98,     0,     0,    38,     0,     0,
       0,    39,    40,    41,    42,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   184
};

static const short int yycheck[] =
{
      18,     0,    24,    13,    90,   104,    50,    51,    14,    15,
      31,   112,     1,    23,    20,     1,     1,     1,   255,     1,
      26,    27,    25,   318,    77,     1,    36,    33,    34,     1,
      10,     1,     1,    39,    40,    41,    42,     1,   322,    63,
     324,    60,    95,    73,   328,    73,    42,    74,    78,    73,
      77,    81,    63,    68,    78,    99,    73,    81,    75,    74,
     355,    80,    73,    63,   150,     6,     7,    78,     6,     7,
      81,    68,    69,    73,    68,   359,    73,   361,    68,    68,
      74,    81,    68,    73,    72,    95,    69,    82,    83,   384,
      73,    94,    77,    77,    68,    77,    76,    93,    86,    87,
      74,    77,   339,   398,    77,    77,    95,    80,   114,    95,
      95,    95,   122,    95,   124,   159,   126,   127,   139,    95,
     164,    68,   140,    95,   168,    95,    95,    68,    25,    26,
      68,    95,   153,    68,    68,    76,   237,   238,    76,   160,
      74,    44,    45,    40,    41,     3,     4,     5,     6,     7,
      74,   161,    68,    77,    12,   165,    74,    73,    16,    77,
      18,    19,    68,    21,   185,    74,   229,    73,    77,    27,
     233,   194,   195,   196,   197,   198,   199,    46,    47,    48,
     186,   187,   188,   191,   192,   193,    44,    45,   209,    73,
     211,    88,    89,    73,    52,    36,    37,    38,    39,   200,
     201,   202,   203,    61,    62,   226,    64,    65,    74,    73,
      68,    77,    70,    71,    72,    73,   315,    75,    74,    74,
      78,    77,    77,    73,    82,    83,    84,    85,    74,   251,
     252,    77,    74,    77,   255,    77,    74,   258,    75,    77,
      14,    15,    74,    33,    34,    77,    20,   268,    74,    66,
      67,    77,    26,    27,    77,    74,    79,   343,    77,    33,
      34,    74,   261,    90,    77,    39,    40,    41,    42,    77,
      77,    79,    79,    76,    77,   189,   190,   363,    92,    91,
      43,     0,    73,    94,    73,    60,     3,     4,     5,     6,
       7,    23,    60,    80,    80,    12,    80,    77,    68,    16,
      77,    68,    68,    68,    21,    34,    75,   317,   318,    73,
      95,   329,    60,   331,    68,   333,    75,    68,   339,    80,
     330,    95,    80,    25,    95,    24,   347,   326,   349,     9,
      74,   352,    74,    95,    80,    52,    74,    76,   270,   341,
     114,   267,     8,   353,     8,   355,   205,    64,    65,   206,
     204,    68,   413,   405,   375,    72,    73,   208,    75,   207,
     392,    78,   253,    14,   217,   383,    -1,    -1,    -1,    -1,
     388,   381,   394,    -1,   384,    -1,    -1,    -1,   396,    -1,
     390,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   398,    -1,
      -1,   409,    -1,   411,   412,   413,    -1,    -1,   416,    -1,
      -1,   419,   420,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   186,   187,   188,   189,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,     1,    -1,     3,     4,     5,
       6,     7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,
      16,    -1,    18,    19,    -1,    21,    -1,    -1,    44,    45,
      -1,    27,    -1,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    65,
      -1,    -1,    68,    -1,    70,    71,    72,    73,    94,    75,
      -1,    -1,    78,    -1,    -1,    -1,    82,    83,    84,    85,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    95,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    76,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    95,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    -1,    -1,
      -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    65,
      -1,    -1,    68,    -1,    70,    71,    72,    73,    -1,    75,
      76,    -1,    78,    -1,    -1,    -1,    82,    83,    84,    85,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    95,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    76,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    95,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    -1,    -1,
      -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    65,
      -1,    -1,    68,    -1,    70,    71,    72,    73,    -1,    75,
      76,    -1,    78,    -1,    -1,    -1,    82,    83,    84,    85,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    95,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    76,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    95,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    -1,    -1,
      -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    65,
      -1,    -1,    68,    -1,    70,    71,    72,    73,    -1,    75,
      76,    -1,    78,    -1,    -1,    -1,    82,    83,    84,    85,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    95,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    76,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,     3,     4,     5,
       6,     7,     8,    -1,    95,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    -1,    -1,
      -1,    27,    28,    29,    -1,    31,    32,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    64,    65,
      -1,    -1,    68,    -1,    70,    71,    72,    73,    -1,    75,
      -1,    -1,    78,    -1,    -1,    -1,    82,    83,    84,    85,
      -1,    -1,     3,     4,     5,     6,     7,     8,    -1,    95,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    -1,    -1,    -1,    27,    28,    29,    -1,
      31,    32,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    -1,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     0,    -1,    95,     3,     4,     5,     6,     7,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    -1,    -1,    27,
      28,    29,    -1,    31,    32,    -1,    -1,    35,    -1,    -1,
       3,     4,     5,     6,     7,    -1,    -1,    -1,    -1,    12,
      13,    -1,    -1,    16,    -1,    18,    19,    -1,    21,    -1,
      -1,    -1,    -1,    61,    27,    -1,    64,    65,    -1,    -1,
      68,    -1,    70,    71,    -1,    -1,    -1,    75,    76,    -1,
      -1,    44,    45,    -1,    -1,    -1,    84,    85,    -1,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,
      -1,    64,    65,    -1,    -1,    68,    -1,    70,    71,    72,
      73,    -1,    75,    -1,    -1,    78,    -1,    -1,    -1,    82,
      83,    84,    85,     3,     4,     5,     6,     7,    -1,    -1,
      -1,    -1,    12,    -1,    -1,    -1,    16,    -1,    18,    19,
      -1,    21,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,
      70,    71,    72,    73,    -1,    75,    -1,    -1,    78,    79,
      -1,    -1,    82,    83,    84,    85,     3,     4,     5,     6,
       7,    -1,    -1,    -1,    -1,    12,    -1,    -1,    -1,    16,
      -1,    18,    19,    -1,    21,    -1,    -1,    -1,    -1,    -1,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,     4,     5,     6,     7,    -1,    44,    45,    -1,
      12,    -1,    -1,    -1,    16,    52,    18,    19,    -1,    21,
      -1,    -1,    -1,    -1,    61,    27,    -1,    64,    65,    -1,
      -1,    68,    -1,    70,    71,    72,    73,    74,    75,    -1,
      -1,    78,    44,    45,    -1,    82,    83,    84,    85,    -1,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,
      -1,    -1,    64,    65,    -1,    -1,    68,    -1,    70,    71,
      72,    73,    -1,    75,    -1,    -1,    78,    79,    -1,    -1,
      82,    83,    84,    85,     3,     4,     5,     6,     7,    -1,
      -1,    -1,    -1,    12,    -1,    -1,    -1,    16,    -1,    18,
      19,    -1,    21,    -1,    -1,    -1,    -1,    -1,    27,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
       4,     5,     6,     7,    -1,    44,    45,    -1,    12,    -1,
      -1,    -1,    16,    52,    18,    19,    -1,    21,    -1,    -1,
      -1,    -1,    61,    27,    -1,    64,    65,    -1,    -1,    68,
      -1,    70,    71,    72,    73,    -1,    75,    -1,    -1,    78,
      44,    45,    -1,    82,    83,    84,    85,    -1,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      64,    65,    -1,    -1,    68,    -1,    70,    71,    72,    73,
      -1,    75,    -1,    -1,    78,    -1,    -1,    -1,    82,    83,
      84,    85,     3,     4,     5,     6,     7,    -1,    -1,    -1,
      -1,    12,    -1,    -1,    -1,    16,    -1,    18,    19,    -1,
      21,    -1,    -1,    -1,    -1,    -1,    27,    -1,    25,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    44,    45,    -1,    -1,    44,    45,    -1,
      -1,    52,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    64,    65,    -1,    -1,    68,    -1,    70,
      71,    72,    73,    -1,    75,    -1,    -1,    78,    -1,    -1,
      -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    94
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned char yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      27,    28,    29,    31,    32,    35,    44,    45,    52,    61,
      64,    65,    68,    70,    71,    72,    73,    75,    78,    82,
      83,    84,    85,    95,    97,    98,   100,   101,   107,   108,
     109,   110,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   129,   130,   131,
     133,   136,   140,   141,   142,   143,   145,   146,   147,   148,
     149,   155,   156,   157,   158,   161,   162,   163,   164,   168,
     169,   170,     1,    68,    95,    73,    16,    68,    75,   107,
     108,    68,   134,   135,    68,   137,   138,     1,    68,    95,
      68,    69,    73,     1,    18,    68,    95,   129,   113,   115,
     162,   115,    73,   130,    73,   115,    73,    73,   129,    75,
     131,     1,    95,   115,   115,    68,    74,   166,   127,    60,
      80,   115,   115,   129,     6,     7,    68,    76,   105,   106,
     169,    77,   102,   103,   104,   115,   115,   115,   115,    63,
      73,    78,    81,   111,    63,    78,    81,   111,    63,    81,
     111,    44,    45,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    94,   128,    72,    86,    87,    82,
      83,    46,    47,    48,    25,    26,    40,    41,    88,    89,
      36,    37,    38,    39,    90,    91,    92,    43,    42,    93,
       1,    77,    95,     0,   170,     1,    95,    13,   113,   129,
     144,     6,     7,    68,    76,   111,    94,   139,     1,    77,
      95,   139,     1,    77,    95,     1,    95,    73,    73,    74,
     166,     1,    95,   129,    23,   129,   129,   129,     1,    95,
      76,    33,    34,   159,   160,    60,    74,    77,    66,    67,
      99,    62,   127,   165,   130,    74,    76,    77,    80,    76,
      77,    79,    79,   127,    77,    68,   111,    74,   112,   127,
     129,    68,    68,   111,   129,    68,    68,   111,    68,   127,
     115,   115,   115,   116,   116,   117,   117,   117,   118,   118,
     118,   118,   118,   118,   119,   119,   119,   119,   120,   121,
     122,   123,   124,   127,   127,    68,   134,    25,    95,   127,
     135,   135,    74,   166,    74,   166,    75,   167,    74,    74,
      73,    74,    74,    74,    73,   131,   131,   160,   165,    60,
      68,   127,    76,   169,    76,   106,   127,   103,    74,    77,
      79,    79,    80,    25,   139,    95,   129,   144,   167,    74,
     167,    74,    76,   169,   167,   130,   129,   130,    75,   150,
     130,    68,   165,    99,    76,    80,    79,   127,   127,   127,
     129,    25,   144,    74,    95,   167,   167,    76,    24,    74,
       9,   151,   152,   153,    74,   127,    74,   129,    95,   130,
     144,   130,   129,    10,    76,   154,   153,   131,   130,    74,
     144,    74,    80,    80,   151,   130,    74,   130,   130,   132,
     132,    76,   130,   130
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
#line 236 "grammar.y"
    { (yyval.plist) = new PropertyValueNode((yyvsp[-2].pnode), (yyvsp[0].node), (yyvsp[-4].plist)); ;}
    break;

  case 33:
#line 240 "grammar.y"
    { (yyval.pnode) = new PropertyNode(*(yyvsp[0].ident)); ;}
    break;

  case 34:
#line 241 "grammar.y"
    { (yyval.pnode) = new PropertyNode(Identifier(*(yyvsp[0].ustr))); ;}
    break;

  case 35:
#line 242 "grammar.y"
    { (yyval.pnode) = new PropertyNode((yyvsp[0].dval)); ;}
    break;

  case 38:
#line 248 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 39:
#line 249 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 40:
#line 250 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 42:
#line 255 "grammar.y"
    { (yyval.node) = new NewExprNode((yyvsp[0].node)); ;}
    break;

  case 43:
#line 259 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 44:
#line 260 "grammar.y"
    { (yyval.node) = new FunctionCallNode((yyvsp[-1].node), (yyvsp[0].args)); ;}
    break;

  case 45:
#line 261 "grammar.y"
    { (yyval.node) = new AccessorNode1((yyvsp[-3].node), (yyvsp[-1].node)); ;}
    break;

  case 46:
#line 262 "grammar.y"
    { (yyval.node) = new AccessorNode2((yyvsp[-2].node), *(yyvsp[0].ident)); ;}
    break;

  case 47:
#line 266 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 48:
#line 267 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), *(yyvsp[0].ident), true); ;}
    break;

  case 49:
#line 269 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 50:
#line 271 "grammar.y"
    { (yyval.node) = new OptionalChainNode((yyvsp[-2].node), (yyvsp[0].args), true); ;}
    break;

  case 51:
#line 272 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), false); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 52:
#line 274 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendProperty(*(yyvsp[0].ident), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 53:
#line 275 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-1].node))->appendCall((yyvsp[0].args), false); (yyval.node) = (yyvsp[-1].node); ;}
    break;

  case 54:
#line 277 "grammar.y"
    { static_cast<OptionalChainNode *>((yyvsp[-2].node))->appendCall((yyvsp[0].args), true); (yyval.node) = (yyvsp[-2].node); ;}
    break;

  case 55:
#line 281 "grammar.y"
    { (yyval.args) = new ArgumentsNode(); ;}
    break;

  case 56:
#line 282 "grammar.y"
    { (yyval.args) = new ArgumentsNode((yyvsp[-1].alist)); ;}
    break;

  case 57:
#line 286 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[0].node)); ;}
    break;

  case 58:
#line 287 "grammar.y"
    { (yyval.alist) = new ArgumentListNode((yyvsp[-2].alist), (yyvsp[0].node)); ;}
    break;

  case 63:
#line 298 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpPlusPlus); ;}
    break;

  case 64:
#line 299 "grammar.y"
    { (yyval.node) = new PostfixNode((yyvsp[-1].node), OpMinusMinus); ;}
    break;

  case 66:
#line 304 "grammar.y"
    { (yyval.node) = new DeleteNode((yyvsp[0].node)); ;}
    break;

  case 67:
#line 305 "grammar.y"
    { (yyval.node) = new VoidNode((yyvsp[0].node)); ;}
    break;

  case 68:
#line 306 "grammar.y"
    { (yyval.node) = new TypeOfNode((yyvsp[0].node)); ;}
    break;

  case 69:
#line 307 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 70:
#line 308 "grammar.y"
    { (yyval.node) = new PrefixNode(OpPlusPlus, (yyvsp[0].node)); ;}
    break;

  case 71:
#line 309 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 72:
#line 310 "grammar.y"
    { (yyval.node) = new PrefixNode(OpMinusMinus, (yyvsp[0].node)); ;}
    break;

  case 73:
#line 311 "grammar.y"
    { (yyval.node) = new UnaryPlusNode((yyvsp[0].node)); ;}
    break;

  case 74:
#line 312 "grammar.y"
    { (yyval.node) = new NegateNode((yyvsp[0].node)); ;}
    break;

  case 75:
#line 313 "grammar.y"
    { (yyval.node) = new BitwiseNotNode((yyvsp[0].node)); ;}
    break;

  case 76:
#line 314 "grammar.y"
    { (yyval.node) = new LogicalNotNode((yyvsp[0].node)); ;}
    break;

  case 78:
#line 319 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '*'); ;}
    break;

  case 79:
#line 320 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node), (yyvsp[0].node), '/'); ;}
    break;

  case 80:
#line 321 "grammar.y"
    { (yyval.node) = new MultNode((yyvsp[-2].node),(yyvsp[0].node),'%'); ;}
    break;

  case 82:
#line 326 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '+'); ;}
    break;

  case 83:
#line 327 "grammar.y"
    { (yyval.node) = AddNode::create((yyvsp[-2].node), (yyvsp[0].node), '-'); ;}
    break;

  case 85:
#line 332 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpLShift, (yyvsp[0].node)); ;}
    break;

  case 86:
#line 333 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpRShift, (yyvsp[0].node)); ;}
    break;

  case 87:
#line 334 "grammar.y"
    { (yyval.node) = new ShiftNode((yyvsp[-2].node), OpURShift, (yyvsp[0].node)); ;}
    break;

  case 89:
#line 340 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLess, (yyvsp[0].node)); ;}
    break;

  case 90:
#line 342 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreater, (yyvsp[0].node)); ;}
    break;

  case 91:
#line 344 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpLessEq, (yyvsp[0].node)); ;}
    break;

  case 92:
#line 346 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpGreaterEq, (yyvsp[0].node)); ;}
    break;

  case 93:
#line 348 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpInstanceOf, (yyvsp[0].node)); ;}
    break;

  case 94:
#line 350 "grammar.y"
    { (yyval.node) = new RelationalNode((yyvsp[-2].node), OpIn, (yyvsp[0].node)); ;}
    break;

  case 96:
#line 355 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpEqEq, (yyvsp[0].node)); ;}
    break;

  case 97:
#line 356 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpNotEq, (yyvsp[0].node)); ;}
    break;

  case 98:
#line 357 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrEq, (yyvsp[0].node)); ;}
    break;

  case 99:
#line 358 "grammar.y"
    { (yyval.node) = new EqualNode((yyvsp[-2].node), OpStrNEq, (yyvsp[0].node));;}
    break;

  case 101:
#line 363 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitAnd, (yyvsp[0].node)); ;}
    break;

  case 103:
#line 368 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitXOr, (yyvsp[0].node)); ;}
    break;

  case 105:
#line 373 "grammar.y"
    { (yyval.node) = new BitOperNode((yyvsp[-2].node), OpBitOr, (yyvsp[0].node)); ;}
    break;

  case 107:
#line 379 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpAnd, (yyvsp[0].node)); ;}
    break;

  case 109:
#line 385 "grammar.y"
    { (yyval.node) = new BinaryLogicalNode((yyvsp[-2].node), OpOr, (yyvsp[0].node)); ;}
    break;

  case 111:
#line 391 "grammar.y"
    { (yyval.node) = new ConditionalNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 114:
#line 398 "grammar.y"
    { (yyval.node) = new AssignNode((yyvsp[-2].node), (yyvsp[-1].op), (yyvsp[0].node));;}
    break;

  case 115:
#line 402 "grammar.y"
    { (yyval.op) = OpEqual; ;}
    break;

  case 116:
#line 403 "grammar.y"
    { (yyval.op) = OpPlusEq; ;}
    break;

  case 117:
#line 404 "grammar.y"
    { (yyval.op) = OpMinusEq; ;}
    break;

  case 118:
#line 405 "grammar.y"
    { (yyval.op) = OpMultEq; ;}
    break;

  case 119:
#line 406 "grammar.y"
    { (yyval.op) = OpDivEq; ;}
    break;

  case 120:
#line 407 "grammar.y"
    { (yyval.op) = OpLShift; ;}
    break;

  case 121:
#line 408 "grammar.y"
    { (yyval.op) = OpRShift; ;}
    break;

  case 122:
#line 409 "grammar.y"
    { (yyval.op) = OpURShift; ;}
    break;

  case 123:
#line 410 "grammar.y"
    { (yyval.op) = OpAndEq; ;}
    break;

  case 124:
#line 411 "grammar.y"
    { (yyval.op) = OpXOrEq; ;}
    break;

  case 125:
#line 412 "grammar.y"
    { (yyval.op) = OpOrEq; ;}
    break;

  case 126:
#line 413 "grammar.y"
    { (yyval.op) = OpModEq; ;}
    break;

  case 128:
#line 418 "grammar.y"
    { (yyval.node) = new CommaNode((yyvsp[-2].node), (yyvsp[0].node)); ;}
    break;

  case 145:
#line 441 "grammar.y"
    { (yyval.stat) = new BlockNode(0); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 146:
#line 442 "grammar.y"
    { (yyval.stat) = new BlockNode((yyvsp[-1].srcs)); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 147:
#line 446 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[0].stat)); ;}
    break;

  case 148:
#line 447 "grammar.y"
    { (yyval.slist) = new StatListNode((yyvsp[-1].slist), (yyvsp[0].stat)); ;}
    break;

  case 149:
#line 451 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 150:
#line 453 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 151:
#line 463 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 152:
#line 465 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 153:
#line 469 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Variable); ;}
    break;

  case 154:
#line 470 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Variable); ;}
    break;

  case 155:
#line 474 "grammar.y"
    { (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
                                      DBG((yyval.stat), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 156:
#line 476 "grammar.y"
    { if (automatic()) {
                                          (yyval.stat) = new VarStatementNode((yyvsp[-1].vlist));
					  DBG((yyval.stat), (yylsp[-2]), (yylsp[-1]));
                                        } else {
					  YYABORT;
					}
                                      ;}
    break;

  case 157:
#line 486 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[0].decl)); ;}
    break;

  case 158:
#line 488 "grammar.y"
    { (yyval.vlist) = new VarDeclListNode((yyvsp[-2].vlist), (yyvsp[0].decl)); ;}
    break;

  case 159:
#line 492 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[0].ident), 0, VarDeclNode::Constant); ;}
    break;

  case 160:
#line 493 "grammar.y"
    { (yyval.decl) = new VarDeclNode(*(yyvsp[-1].ident), (yyvsp[0].init), VarDeclNode::Constant); ;}
    break;

  case 161:
#line 497 "grammar.y"
    { (yyval.init) = new AssignExprNode((yyvsp[0].node)); ;}
    break;

  case 162:
#line 501 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 163:
#line 505 "grammar.y"
    { (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
                                     DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 164:
#line 507 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ExprStatementNode((yyvsp[-1].node));
				       DBG((yyval.stat), (yylsp[-1]), (yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 165:
#line 515 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-2].node),(yyvsp[0].stat),0);DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 166:
#line 517 "grammar.y"
    { (yyval.stat) = new IfNode((yyvsp[-4].node),(yyvsp[-2].stat),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-6]),(yylsp[-3])); ;}
    break;

  case 167:
#line 521 "grammar.y"
    { (yyval.stat)=new DoWhileNode((yyvsp[-4].stat),(yyvsp[-1].node));DBG((yyval.stat),(yylsp[-5]),(yylsp[-3]));;}
    break;

  case 168:
#line 522 "grammar.y"
    { (yyval.stat) = new WhileNode((yyvsp[-2].node),(yyvsp[0].stat));DBG((yyval.stat),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 169:
#line 524 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].node),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 170:
#line 527 "grammar.y"
    { (yyval.stat) = new ForNode((yyvsp[-6].vlist),(yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-9]),(yylsp[-1])); ;}
    break;

  case 171:
#line 530 "grammar.y"
    { (yyval.stat) = new ForInNode((yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-6]),(yylsp[-1])); ;}
    break;

  case 172:
#line 533 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-4].ident),0,(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-7]),(yylsp[-1])); ;}
    break;

  case 173:
#line 536 "grammar.y"
    { (yyval.stat) = new ForInNode(*(yyvsp[-5].ident),(yyvsp[-4].init),(yyvsp[-2].node),(yyvsp[0].stat));
	                             DBG((yyval.stat),(yylsp[-8]),(yylsp[-1])); ;}
    break;

  case 174:
#line 541 "grammar.y"
    { (yyval.node) = 0; ;}
    break;

  case 176:
#line 546 "grammar.y"
    { (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 177:
#line 547 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[0]));
                                     } else
				       YYABORT; ;}
    break;

  case 178:
#line 551 "grammar.y"
    { (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 179:
#line 552 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ContinueNode(*(yyvsp[-1].ident));DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 180:
#line 559 "grammar.y"
    { (yyval.stat) = new BreakNode();DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 181:
#line 560 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 182:
#line 564 "grammar.y"
    { (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 183:
#line 565 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new BreakNode(*(yyvsp[-1].ident)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1]));
                                     } else
				       YYABORT;
                                   ;}
    break;

  case 184:
#line 573 "grammar.y"
    { (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[0])); ;}
    break;

  case 185:
#line 574 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode(0); DBG((yyval.stat),(yylsp[-1]),(yylsp[-1]));
                                     } else
				       YYABORT; ;}
    break;

  case 186:
#line 578 "grammar.y"
    { (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 187:
#line 579 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ReturnNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     }
                                     else
				       YYABORT; ;}
    break;

  case 188:
#line 587 "grammar.y"
    { (yyval.stat) = new WithNode((yyvsp[-2].node),(yyvsp[0].stat));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 189:
#line 592 "grammar.y"
    { (yyval.stat) = new SwitchNode((yyvsp[-2].node), (yyvsp[0].cblk));
                                     DBG((yyval.stat), (yylsp[-4]), (yylsp[-1])); ;}
    break;

  case 190:
#line 597 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-1].clist), 0, 0); ;}
    break;

  case 191:
#line 599 "grammar.y"
    { (yyval.cblk) = new CaseBlockNode((yyvsp[-3].clist), (yyvsp[-2].ccl), (yyvsp[-1].clist)); ;}
    break;

  case 192:
#line 603 "grammar.y"
    { (yyval.clist) = 0; ;}
    break;

  case 194:
#line 608 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[0].ccl)); ;}
    break;

  case 195:
#line 609 "grammar.y"
    { (yyval.clist) = new ClauseListNode((yyvsp[-1].clist), (yyvsp[0].ccl)); ;}
    break;

  case 196:
#line 613 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-1].node)); ;}
    break;

  case 197:
#line 614 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode((yyvsp[-2].node), (yyvsp[0].slist)); ;}
    break;

  case 198:
#line 618 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0); ;}
    break;

  case 199:
#line 619 "grammar.y"
    { (yyval.ccl) = new CaseClauseNode(0, (yyvsp[0].slist)); ;}
    break;

  case 200:
#line 623 "grammar.y"
    { (yyvsp[0].stat)->pushLabel(*(yyvsp[-2].ident));
                                     (yyval.stat) = new LabelNode(*(yyvsp[-2].ident), (yyvsp[0].stat)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-1])); ;}
    break;

  case 201:
#line 628 "grammar.y"
    { (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[0])); ;}
    break;

  case 202:
#line 629 "grammar.y"
    { if (automatic()) {
                                       (yyval.stat) = new ThrowNode((yyvsp[-1].node)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2]));
                                     } else {
				       YYABORT; } ;}
    break;

  case 203:
#line 636 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].cnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 204:
#line 637 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-1].stat), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-2]),(yylsp[-2])); ;}
    break;

  case 205:
#line 638 "grammar.y"
    { (yyval.stat) = new TryNode((yyvsp[-2].stat), (yyvsp[-1].cnode), (yyvsp[0].fnode)); DBG((yyval.stat),(yylsp[-3]),(yylsp[-3])); ;}
    break;

  case 206:
#line 642 "grammar.y"
    { (yyval.stat) = new EmptyStatementNode(); DBG((yyval.stat), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 207:
#line 643 "grammar.y"
    { if (automatic()) {
                                                (yyval.stat) = new EmptyStatementNode(); 
                                                DBG((yyval.stat), (yylsp[-1]), (yylsp[-1])); 
                                             } else {
                                                YYABORT; } ;}
    break;

  case 208:
#line 652 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode(*(yyvsp[-2].ident), (yyvsp[0].stat));
				     DBG(c,(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 209:
#line 654 "grammar.y"
    { CatchNode *c; (yyval.cnode) = c = new CatchNode((yyvsp[0].stat));
				     DBG(c,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 210:
#line 659 "grammar.y"
    { FinallyNode *f; (yyval.fnode) = f = new FinallyNode((yyvsp[0].stat)); DBG(f,(yylsp[-1]),(yylsp[-1])); ;}
    break;

  case 212:
#line 665 "grammar.y"
    { (yyval.func) = (yyvsp[0].func); ;}
    break;

  case 213:
#line 669 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-3].ident), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-4]),(yylsp[-1])); ;}
    break;

  case 214:
#line 671 "grammar.y"
    { (yyval.func) = new FuncDeclNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); DBG((yyval.func),(yylsp[-5]),(yylsp[-1])); ;}
    break;

  case 215:
#line 676 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[0].body)); ;}
    break;

  case 216:
#line 678 "grammar.y"
    { (yyval.node) = new FuncExprNode(Identifier::null(), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 217:
#line 680 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-3].ident), (yyvsp[0].body)); ;}
    break;

  case 218:
#line 682 "grammar.y"
    { (yyval.node) = new FuncExprNode(*(yyvsp[-4].ident), (yyvsp[-2].param), (yyvsp[0].body)); ;}
    break;

  case 219:
#line 687 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode(new ParameterNode(*(yyvsp[-2].ident)), (yyvsp[0].body)); ;}
    break;

  case 220:
#line 689 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[0].body)); ;}
    break;

  case 221:
#line 691 "grammar.y"
    { (yyval.node) = new ArrowFuncExprNode((yyvsp[-3].param), (yyvsp[0].body)); ;}
    break;

  case 222:
#line 695 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
                         DBG((yyval.body), (yylsp[-1]), (yylsp[0])); ;}
    break;

  case 223:
#line 698 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
                         DBG((yyval.body), (yylsp[-2]), (yylsp[0])); ;}
    break;

  case 224:
#line 701 "grammar.y"
    { ReturnNode *ret = new ReturnNode((yyvsp[0].node));
                         DBG(ret, (yylsp[0]), (yylsp[0]));
                         SourceElementsNode *elements = new SourceElementsNode(ret);
                         (yyval.body) = new FunctionBodyNode(elements);
                         DBG((yyval.body), (yylsp[0]), (yylsp[0])); ;}
    break;

  case 225:
#line 709 "grammar.y"
    { (yyval.param) = new ParameterNode(*(yyvsp[0].ident)); ;}
    break;

  case 226:
#line 710 "grammar.y"
    { (yyval.param) = new ParameterNode((yyvsp[-2].param), *(yyvsp[0].ident)); ;}
    break;

  case 227:
#line 714 "grammar.y"
    { (yyval.body) = new FunctionBodyNode(0);
	                             DBG((yyval.body), (yylsp[-1]), (yylsp[0]));;}
    break;

  case 228:
#line 716 "grammar.y"
    { (yyval.body) = new FunctionBodyNode((yyvsp[-1].srcs));
	                             DBG((yyval.body), (yylsp[-2]), (yylsp[0]));;}
    break;

  case 229:
#line 721 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode(0);
                                     (yyval.prog)->setLoc(0, 0, Parser::source);
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 230:
#line 724 "grammar.y"
    { (yyval.prog) = new FunctionBodyNode((yyvsp[0].srcs));
                                     Parser::progNode = (yyval.prog); ;}
    break;

  case 231:
#line 729 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[0].stat)); ;}
    break;

  case 232:
#line 730 "grammar.y"
    { (yyval.srcs) = new SourceElementsNode((yyvsp[-1].srcs), (yyvsp[0].stat)); ;}
    break;

  case 233:
#line 734 "grammar.y"
    { (yyval.stat) = (yyvsp[0].stat); ;}
    break;

  case 234:
#line 735 "grammar.y"
    { (yyval.stat) = (yyvsp[0].func); ;}
    break;


      default: break;
    }

/* Line 1126 of yacc.c.  */
#line 3069 "grammar.tab.c"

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


#line 738 "grammar.y"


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

