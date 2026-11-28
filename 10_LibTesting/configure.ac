AC_INIT([libgrowable-buf], [1.0])
AC_CONFIG_SRCDIR([buf.c])
AM_INIT_AUTOMAKE([foreign])
AC_PROG_CC
LT_INIT([disable-static])
PKG_CHECK_MODULES([CHECK], [check >= 0.12])

AC_ARG_ENABLE([coverage],
    [AS_HELP_STRING([--enable-coverage], [instrument the build for GCC gcov])])
AS_IF([test "x$enable_coverage" = xyes], [
    AC_CHECK_TOOL([GCOV], [gcov], [no])
    AS_IF([test "x$GCOV" = xno], [AC_MSG_ERROR([gcov is required])])
    COVERAGE_CFLAGS="-O0 --coverage"
    COVERAGE_LDFLAGS="--coverage"
])
AC_SUBST([COVERAGE_CFLAGS])
AC_SUBST([COVERAGE_LDFLAGS])
AM_CONDITIONAL([COVERAGE], [test "x$enable_coverage" = xyes])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
