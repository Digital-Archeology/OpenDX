dnl ######################################################################
dnl
dnl File: acinclude.m4
dnl
dnl Purpose: this file defines additional macros which dxhdf5 uses
dnl
dnl Version: $Id: dxhdf5.m4,v 1.2 2006/11/11 18:53:41 ijs Exp $
dnl
dnl ######################################################################

dnl ######################################################################
dnl
dnl  DXHDF5_PREFIX
dnl
dnl  Sets the prefix where to install the package.
dnl
dnl ######################################################################

AC_DEFUN([DXHDF5_PREFIX],
[
AC_REQUIRE([OPENDX_CHECK])

AC_MSG_CHECKING([dxhdf5 installation path])

DXHDF5_DEFAULT_PREFIX=/usr/local/dxhdf5

if test "x${prefix}" = "xNONE" ; then
  if test -n "${DXROOT}" ; then
       	prefix=${DXROOT}
  else
        prefix=${DXHDF5_DEFAULT_PREFIX}
  fi
fi

AC_MSG_RESULT([${prefix}])
])


dnl ######################################################################
dnl
dnl Sets one flag needed by AIX
dnl
dnl ######################################################################

AC_DEFUN([DXHDF5_AIX],
[
AC_REQUIRE([OPENDX_CHECK])

if test "$DXARCH" = "ibm6000"; then
        AIX_IMPORT_FLAG="-Wl,-bI:${DXROOT}/lib/dxexec.imp"
else
        AIX_IMPORT_FLAG=""
fi

AC_SUBST([AIX_IMPORT_FLAG])
])

