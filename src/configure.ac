#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.67])
AC_INIT([orbit], [1.0], [orbit@genesis.nred.ma.us])
AC_CONFIG_SRCDIR([mouse.c])
AM_INIT_AUTOMAKE([foreign -Wall -Werror])

# Checks for programs.
AC_PROG_CC
AM_PROG_AR

# Initialize library lists
XLIBS=
GLLIBS="-lm"

# Checks for libraries.
AC_CHECK_LIB([glut], [main], [GLLIBS="$GLLIBS -lglut"], [])
AC_CHECK_LIB([GL], [main], [GLLIBS="$GLLIBS -lGL"], [])
AC_CHECK_LIB([GLU], [main], [GLLIBS="$GLLIBS -lGLU"], [])
AC_CHECK_LIB([X11], [main], [XLIBS="$XLIBS -lX11"], [])
AC_CHECK_LIB([Xext], [main], [XLIBS="$XLIBS -lXext"], [])
AC_CHECK_LIB([Xi], [main], [XLIBS="$XLIBS -lXi"], [])
AC_CHECK_LIB([Xmu], [main], [XLIBS="$XLIBS -lXmu"], [])
AC_CHECK_LIB([Xt], [main], [XLIBS="$XLIBS -lXt"], [])

# Export library lists for Makefile substitution
AC_SUBST([GLLIBS])
AC_SUBST([XLIBS])

# Checks for header files.
AC_CHECK_HEADERS([arpa/inet.h fcntl.h limits.h netdb.h netinet/in.h stdlib.h string.h sys/socket.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.

# Checks for library functions.
AC_FUNC_MALLOC
AC_CHECK_FUNCS([inet_ntoa memset socket sqrt strcasecmp strncasecmp strtol])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
