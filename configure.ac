dnl Process this file with autoconf to produce a configure script.
dnl Created by Anjuta application wizard.

AC_INIT(zaz, 0.3.0)

AM_INIT_AUTOMAKE(AC_PACKAGE_NAME, AC_PACKAGE_VERSION)
AM_CONFIG_HEADER([config.h])
AM_MAINTAINER_MODE
AM_GNU_GETTEXT([external])
AC_ISC_POSIX
AC_PROG_CXX
AM_PROG_CC_STDC
AC_HEADER_STDC
AC_PROG_RANLIB

PKG_CHECK_MODULES(ZAZ, [sdl vorbisfile gl theoraenc theoradec])
PKG_CHECK_MODULES(FTGL, ftgl >= 2.1.3)

AC_CHECK_LIB(GLU, gluLookAt, [], AC_MSG_ERROR(no libGLU found))
AC_CHECK_LIB(SDL_image, IMG_Load, [], AC_MSG_ERROR(no SDL_image found))
AC_CHECK_LIB(vorbisenc, vorbis_encode_init, [], AC_MSG_ERROR(no vorbisenc found))

AC_CHECK_HEADER(GL/glu.h, [], AC_MSG_ERROR(no GL/glu.h found))
AC_CHECK_HEADER(SDL/SDL_image.h, [], AC_MSG_ERROR(no SDL/SDL_image.h found))


AC_OUTPUT([ po/Makefile.in
Makefile
data/Makefile
src/Makefile
extra/Makefile
])
