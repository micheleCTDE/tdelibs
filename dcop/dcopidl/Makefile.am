
INCLUDES = $(all_includes)
AM_LDFLAGS   = $(all_libraries)
AM_CPPFLAGS = -DYYDEBUG

####### Files

bin_PROGRAMS = dcopidl

dcopidl_SOURCES = main.cpp
nodist_dcopidl_SOURCES = yacc.cpp scanner.cpp

dcopidl_LDADD = $(LIB_TQT)
dcopidl_LDFLAGS = $(KDE_RPATH) $(AM_LDFLAGS)

BUILT_SOURCES = yacc.cpp scanner.cpp
CLEANFILES = scanner.cpp yacc.cpp yacc.cpp.h yacc.cpp.output

scanner.cpp: $(srcdir)/scanner.ll yacc.cpp
	flex -B -8 -o$@ $<

yacc.cpp: $(srcdir)/yacc.yy
	bison -t -d -v --defines=yacc.cpp.h -o $@ $<

####### Build rules

check-local: 
	$(srcdir)/run_test.sh $(srcdir)

EXTRA_DIST = dcopidl_test.h scanner.ll yacc.yy

MAINTAINERCLEANFILES = yacc.cpp.output
