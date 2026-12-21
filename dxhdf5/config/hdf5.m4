dnl ######################################################################
dnl
dnl Purpose: this file defines HDF5 macros which dxhdf5 uses
dnl
dnl Version: $Id: hdf5.m4,v 1.3 2006/11/12 19:41:20 ijs Exp $
dnl
dnl ######################################################################

dnl ######################################################################
dnl
dnl Finds HDF5
dnl
dnl ######################################################################

AC_DEFUN([HDF5_CHECK],
[
AC_ARG_WITH(hdf5-dir,
            [--with-hdf5-dir=<location of HDF5 installation>],
            [HDF5_DIR=$withval])

AC_ARG_WITH(hdf5-incdir,
            [--with-hdf5-incdir=<location of HDF5 includes>],
            [HDF5_INCDIR=$withval])

AC_ARG_WITH(hdf5-libdir,
            [--with-hdf5-libdir=<location of HDF5 library>],
            [HDF5_LIBDIR=$withval])

dnl If we know HDF5_DIR, then we can know HDF5_INCDIR.
dnl We don't overwrite HDF5_INCDIR.
if test -n "${HDF5_DIR}" -a -z "${HDF5_INCDIR}"; then
        HDF5_INCDIR="${HDF5_DIR}/include";
fi

dnl If we know HDF5_DIR, then we can know HDF5_LIBDIR.
dnl We don't overwrite HDF5_LIBDIR.
if test -n "${HDF5_DIR}" -a -z "${HDF5_LIBDIR}"; then
        HDF5_LIBDIR="${HDF5_DIR}/lib";
fi

dnl Add "-I" to HDF5_INCDIR.
if test -n "${HDF5_INCDIR}"; then
	HDF5_INCDIR="-I${HDF5_INCDIR}"
fi

dnl Add "-L" to HDF5_LIBDIR.
if test -n "${HDF5_LIBDIR}"; then
	HDF5_LIBDIR="-L${HDF5_LIBDIR}"
fi


AC_SUBST([HDF5_INCDIR])
AC_SUBST([HDF5_LIBDIR])
])
