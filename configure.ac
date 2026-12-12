dnl
dnl Copyright 2008, 2009, 2010 Free Software Foundation, Inc.
dnl Copyright 2014 Range Networks, Inc.
dnl
dnl This software is distributed under the terms of the GNU Public License.
dnl See the COPYING file in the main directory for details.
dnl
dnl This program is free software: you can redistribute it and/or modify
dnl it under the terms of the GNU General Public License as published by
dnl the Free Software Foundation, either version 3 of the License, or
dnl (at your option) any later version.
dnl
dnl This program is distributed in the hope that it will be useful,
dnl but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
dnl GNU General Public License for more details.
dnl
dnl You should have received a copy of the GNU General Public License
dnl along with this program.  If not, see <http://www.gnu.org/licenses/>.
dnl

AC_PREREQ(2.57)
AC_INIT(smqueue,5.0-master)

AC_CANONICAL_BUILD
AC_CANONICAL_HOST
AC_CANONICAL_TARGET

AC_CONFIG_AUX_DIR([.])
AM_INIT_AUTOMAKE([-Wno-portability])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_MACRO_DIR([config])
AC_CONFIG_SRCDIR([smqueue/smqueue.cpp])

dnl Install layout. On Linux the historical absolute FHS locations are kept
dnl (/OpenBTS, /etc/OpenBTS, /var/run, ...). On macOS none of them is a good
dnl default: / is read-only (SIP) and /etc/init, rsyslog and logrotate do not
dnl exist, so everything lives under the prefix, which defaults to /opt/openbts.
dnl Each directory can be overridden; they reach the C++ sources as
dnl -DOPENBTS_*_DIR (see CommonLibs/OpenBTSPaths.h and Makefile.common; the same block is in OpenBTS).
openbts_darwin=no
case "$host_os" in
  darwin*) openbts_darwin=yes; ac_default_prefix=/opt/openbts ;;
esac

AC_ARG_WITH([openbts-root],
    [AS_HELP_STRING([--with-openbts-root=DIR], [where the OpenBTS binaries are installed (default: /OpenBTS, macOS: PREFIX/OpenBTS)])],
    [OPENBTS_ROOT_DIR="$withval"], [OPENBTS_ROOT_DIR=""])
AC_ARG_WITH([config-dir],
    [AS_HELP_STRING([--with-config-dir=DIR], [where the configuration databases live (default: /etc/OpenBTS, macOS: PREFIX/etc/OpenBTS)])],
    [OPENBTS_CONFIG_DIR="$withval"], [OPENBTS_CONFIG_DIR=""])
AC_ARG_WITH([run-dir],
    [AS_HELP_STRING([--with-run-dir=DIR], [where the real-time reporting databases live (default: /var/run, macOS: PREFIX/var/run/openbts)])],
    [OPENBTS_RUN_DIR="$withval"], [OPENBTS_RUN_DIR=""])
AC_ARG_WITH([log-dir],
    [AS_HELP_STRING([--with-log-dir=DIR], [where the statistics database and logs live (default: /var/log, macOS: PREFIX/var/log)])],
    [OPENBTS_LOG_DIR="$withval"], [OPENBTS_LOG_DIR=""])
AC_ARG_WITH([subscriber-db],
    [AS_HELP_STRING([--with-subscriber-db=FILE], [subscriber registry database (default: /var/lib/asterisk/sqlite3dir/sqlite3.db, macOS: PREFIX/var/lib/OpenBTS/sqlite3.db)])],
    [OPENBTS_SUBSCRIBER_DB="$withval"], [OPENBTS_SUBSCRIBER_DB=""])
AC_ARG_WITH([lib-dir],
    [AS_HELP_STRING([--with-lib-dir=DIR], [where persistent state such as the smqueue CDR lives (default: /var/lib/OpenBTS, macOS: PREFIX/var/lib/OpenBTS)])],
    [OPENBTS_LIB_DIR="$withval"], [OPENBTS_LIB_DIR=""])

case "$host_os" in
  darwin*)
    if test "x$prefix" = "xNONE"; then openbts_pfx="$ac_default_prefix"; else openbts_pfx="$prefix"; fi
    : ${OPENBTS_ROOT_DIR:="$openbts_pfx/OpenBTS"}
    : ${OPENBTS_CONFIG_DIR:="$openbts_pfx/etc/OpenBTS"}
    : ${OPENBTS_RUN_DIR:="$openbts_pfx/var/run/openbts"}
    : ${OPENBTS_LOG_DIR:="$openbts_pfx/var/log"}
    : ${OPENBTS_LIB_DIR:="$openbts_pfx/var/lib/OpenBTS"}
    : ${OPENBTS_SUBSCRIBER_DB:="$OPENBTS_LIB_DIR/sqlite3.db"}
    ;;
  *)
    : ${OPENBTS_ROOT_DIR:=/OpenBTS}
    : ${OPENBTS_CONFIG_DIR:=/etc/OpenBTS}
    : ${OPENBTS_RUN_DIR:=/var/run}
    : ${OPENBTS_LOG_DIR:=/var/log}
    : ${OPENBTS_LIB_DIR:=/var/lib/OpenBTS}
    : ${OPENBTS_SUBSCRIBER_DB:=/var/lib/asterisk/sqlite3dir/sqlite3.db}
    ;;
esac
AC_SUBST([OPENBTS_ROOT_DIR])
AC_SUBST([OPENBTS_CONFIG_DIR])
AC_SUBST([OPENBTS_RUN_DIR])
AC_SUBST([OPENBTS_LOG_DIR])
AC_SUBST([OPENBTS_LIB_DIR])
AC_SUBST([OPENBTS_SUBSCRIBER_DB])

# librt (clock_gettime, etc.) is a separate library on Linux/glibc but
# doesn't exist at all on macOS (those functions are just part of libSystem
# there) -- "-lrt" is a hard link failure on Darwin.
case "$host_os" in
  linux*) RT_LIBS="-lrt" ;;
  *)      RT_LIBS="" ;;
esac
AC_SUBST([RT_LIBS])

AM_PROG_AS
AC_PROG_CXX
AC_PROG_LN_S
AC_PROG_MAKE_SET
AC_PROG_INSTALL
AC_PATH_PROG([RM_PROG], [rm])

dnl AC_LIBTOOL_WIN32_DLL
AC_ENABLE_SHARED	dnl do build shared libraries
AC_DISABLE_STATIC	dnl don't build static libraries
AC_PROG_LIBTOOL

dnl Checks for header files.
AC_HEADER_STDC
dnl This is required for GnuRadio includes to understand endianess correctly:
AC_CHECK_HEADERS([byteswap.h])

dnl Checks for typedefs, structures, and compiler characteristics.
AC_C_CONST
AC_C_INLINE
AC_TYPE_SIZE_T
AC_HEADER_TIME
AC_C_BIGENDIAN

dnl On macOS (and other non-FHS systems), dependencies installed via Homebrew
dnl or MacPorts don't live under /usr/include or /usr/local/include, so the
dnl historical hardcoded path checks below never find them. Probe for common
dnl package-manager prefixes and add them to CPPFLAGS/LDFLAGS/PKG_CONFIG_PATH
dnl before doing any header/library checks. This is additive and a no-op on
dnl a stock Ubuntu/Debian system. (Kept in sync with ../configure.ac.)
case "$host_os" in
  darwin*)
    for BREWCMD in brew /opt/homebrew/bin/brew /usr/local/bin/brew; do
      if $BREWCMD --prefix >/dev/null 2>&1; then
        BREW_PREFIX=`$BREWCMD --prefix`
        break
      fi
    done
    if test -n "$BREW_PREFIX"; then
      CPPFLAGS="$CPPFLAGS -I$BREW_PREFIX/include"
      LDFLAGS="$LDFLAGS -L$BREW_PREFIX/lib"
      for pkg in zeromq cppzmq libosip openssl@3 sqlite; do
        pkgdir=`$BREWCMD --prefix "$pkg" 2>/dev/null`
        if test -n "$pkgdir" -a -d "$pkgdir/include"; then
          CPPFLAGS="$CPPFLAGS -I$pkgdir/include"
          LDFLAGS="$LDFLAGS -L$pkgdir/lib"
        fi
        if test -n "$pkgdir" -a -d "$pkgdir/lib/pkgconfig"; then
          PKG_CONFIG_PATH="$pkgdir/lib/pkgconfig:$PKG_CONFIG_PATH"
        fi
      done
      export PKG_CONFIG_PATH
    fi
    if test -d /opt/local/include; then
      dnl MacPorts
      CPPFLAGS="$CPPFLAGS -I/opt/local/include"
      LDFLAGS="$LDFLAGS -L/opt/local/lib"
    fi
    ;;
esac

dnl Check for libzmq
AC_CHECK_HEADER([zmq.h], ,
    [AC_MSG_ERROR([zmq.h not found. On Ubuntu, install the libzmq3-dev package; on macOS, run $ brew install zeromq])])
dnl zmq.hpp is a C++ header; AC_CHECK_HEADER defaults to the C compiler,
dnl which fails to preprocess it (it needs <cassert> etc).
AC_LANG_PUSH([C++])
AC_CHECK_HEADER([zmq.hpp], ,
    [AC_MSG_ERROR([zmq.hpp not found. On Ubuntu, install the libzmq3-dev package (or cppzmq-dev on 24.04+); on macOS, run $ brew install cppzmq])])
AC_LANG_POP([C++])
AC_CHECK_LIB(zmq, zmq_init, ,[AC_MSG_ERROR([Cannot link with -lzmq. On Ubuntu, install the libzmq3-dev package; on macOS, run $ brew install zeromq])])
AC_MSG_CHECKING([whether libzmq installation works])
AC_LINK_IFELSE([AC_LANG_PROGRAM([#include <zmq.h>],
                                [zmq_init(1);])
               ],
               [AC_MSG_RESULT([yes])],
               [AC_MSG_ERROR([no. On Ubuntu, install the libzmq3-dev package; on macOS, run $ brew install zeromq])])

# Defines OSIP_CFLAGS, OSIP_INCLUDEDIR, and OSIP_LIBS
PKG_CHECK_MODULES(OSIP, libosip2)

# Check for glibc-specific network functions
AC_CHECK_FUNC(gethostbyname_r, [AC_DEFINE(HAVE_GETHOSTBYNAME_R, 1, Define if libc implements gethostbyname_r)])
AC_CHECK_FUNC(gethostbyname2_r, [AC_DEFINE(HAVE_GETHOSTBYNAME2_R, 1, Define if libc implements gethostbyname2_r)])

dnl Output files
AC_CONFIG_FILES([\
    Makefile \
    config/Makefile \
    doc/Makefile \
    CommonLibs/Makefile \
    Globals/Makefile \
    GSM/Makefile \
    SMS/Makefile \
    NodeManager/Makefile \
    smqueue/Makefile \
    testing/Makefile \
])

AC_OUTPUT
