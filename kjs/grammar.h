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
/* Line 1403 of yacc.c.  */
#line 211 "grammar.tab.h"
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE kjsyylval;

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

extern YYLTYPE kjsyylloc;


