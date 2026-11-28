AM_CFLAGS = -std=c99 -Wall -Wextra $(COVERAGE_CFLAGS)
AM_LDFLAGS = $(COVERAGE_LDFLAGS)

lib_LTLIBRARIES = libgrowable-buf.la
libgrowable_buf_la_SOURCES = buf.c
libgrowable_buf_la_LDFLAGS = -version-info 0:0:0 -no-undefined $(AM_LDFLAGS)
include_HEADERS = buf.h

check_PROGRAMS = tests
TESTS = $(check_PROGRAMS)
tests_SOURCES = tests.c
tests_CPPFLAGS = $(CHECK_CFLAGS)
tests_LDADD = libgrowable-buf.la $(CHECK_LIBS)

EXTRA_DIST = UNLICENSE

if COVERAGE
.PHONY: coverage
coverage:
	rm -f .libs/buf.gcda
	CK_FORK=no $(MAKE) check
	$(GCOV) -b -n -o .libs $(srcdir)/buf.c
endif
