AC_INIT([nomenclature], [0.3.0], [bugs@nomenclature.org])
AM_INIT_AUTOMAKE([-Wall -Werror foreign subdir-objects])
AC_PROG_CC
AC_PROG_CC_C99

# Check for required headers
AC_CHECK_HEADERS([stdio.h stdlib.h string.h stdbool.h sys/stat.h dirent.h dlfcn.h], [],
  [AC_MSG_ERROR([Required header not found])])

# Check for dlopen
AC_CHECK_LIB([dl], [dlopen], [],
  [AC_MSG_ERROR([libdl not found - required for dynamic parser loading])])

# Check for math library
AC_CHECK_LIB([m], [sqrt])

# Check for tree-sitter
AC_CHECK_HEADERS([tree_sitter/api.h], [],
  [AC_MSG_WARN([tree_sitter/api.h not found - will use embedded version])])

AC_CONFIG_HEADERS([config.h])
AC_CONFIG_FILES([Makefile src/Makefile tests/Makefile])
AC_OUTPUT
