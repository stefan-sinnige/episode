dnl
dnl Configure.ac --
dnl
dnl Copyright (C) 2002 Stefan Sinnige.
dnl 
dnl This library is free software; you can redistribute it and/or
dnl modify it under the terms of the GNU Lesser General Public
dnl License as published by the Free Software Foundation; either
dnl version 2.1 of the License, or (at your option) any later version.
dnl 
dnl This library is distributed in the hope that it will be useful,
dnl but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
dnl Lesser General Public License for more details.
dnl 
dnl You should have received a copy of the GNU Lesser General Public
dnl License along with this library; if not, write to the Free Software
dnl Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
dnl

dnl ======================================================================
dnl AutoConf requirements
dnl ======================================================================

AC_INIT([ESDK],[1.0])
AC_REVISION($Revision$)

dnl ======================================================================
dnl Information on the package
dnl ======================================================================

dnl ======================================================================
dnl Checks for other packages
dnl ======================================================================

dnl ==
dnl == The Symbian EPOC32 C++ SDK package
dnl ==

AC_ARG_WITH(
    [epoc],
    [  --with-epoc=DIR         specifies the Symbian EPOC C++ directory],
    epoc_search=$withval,
    epoc_search='/cygdrive/s')

EPOCDIR=""
AC_MSG_CHECKING(for Symbian EPOC32 C++ SDK)
for dir in $epoc_search; do
    if test -d $dir/epoc32; then
        EPOCDIR=$dir;
        AC_MSG_RESULT($dir)
        AC_SUBST(EPOCDIR)
        break
    fi
done

if test -z "$EPOCDIR"; then
    AC_MSG_ERROR(Can't locate the Symbian EPOC C++ SDK.  Use --with-epoc to specify the root directory of this package.)
fi

EPOCINCLUDE=$EPOCDIR/EPOC32/Include
AC_SUBST(EPOCINCLUDE)

dnl ==
dnl == The Microsoft Visual Studio package
dnl == 

AC_ARG_WITH(
    [msdev],
    [  --with-msdev=DIR        specifies the Microsoft C/C++ directory],
    msdev_search=$withval,
    msdev_search="/cygdrive/c/progra~1/micros~1/vc98 /cygdrive/c/progra~1/miaf9d~1/vc98 /cygdrive/c/progra~1/mia4c6~1")

MSDEVDIR=""
AC_MSG_CHECKING(for Microsoft C/C++)
for dir in $msdev_search; do
    if test -f $dir/bin/cl.exe; then
        MSDEVDIR=$dir;
        AC_MSG_RESULT($dir)
        AC_SUBST(MSDEVDIR)
        AC_SUBST(MSDEV,enabled)
        break
    fi
done

if test -z "$MSDEVDIR"; then
    AC_MSG_RESULT(not found!)
    AC_SUBST(MSDEV,disabled)
else
    MSDEVCRTDIR=$MSDEVDIR/crt/src/intel/st_lib
    AC_SUBST(MSDEVCRTDIR)

    MSDEVCRTDIR=""
    AC_MSG_CHECKING(for Microsoft CRT source code)
    if test -d $MSDEVDIR/crt/src/intel/st_lib; then
        MSDEVCRTDIR=$MSDEVDIR/crt/src/intel/st_lib;
        AC_MSG_RESULT($MSDEVCRTDIR)
        AC_SUBST(MSDEVCRTDIR)
        AC_SUBST(MSDEV,enabled)
        break
    fi

    if test -z "$MSDEVCRTDIR"; then
        AC_MSG_RESULT(not found!)
        AC_SUBST(MSDEV,disabled)
    fi
fi

dnl ==
dnl == The Microsoft Debugging Tools
dnl ==

AC_ARG_WITH(
    [msdev],
    [  --with-msdebug=DIR      specifies the Microsoft Debugging Tools directory],
    msdebug_search=$withval,
    msdebug_search="/cygdrive/c/progra~1/debugg~1")

MSDEBUGDIR=""
AC_MSG_CHECKING(for Microsoft Debugging Tools)
for dir in $msdebug_search; do
    if test -f $dir/windbg.exe; then
        MSDEBUGDIR=$dir;
        AC_MSG_RESULT($dir)
        AC_SUBST(MSDEBUGDIR)
        AC_SUBST(MSDEBUG,enabled)
        break
    fi
done

if test -z "$MSDEBUGDIR"; then
    AC_MSG_RESULT(not found!)
    AC_SUBST(MSDEBUG,disabled)
fi

dnl =
dnl = The ARM-EPOC GNU C/C++ development (at least 2.95)
dnl =

AC_ARG_WITH(
    [arm],
    [  --with-arm=DIR          specifies the GNU arm-epoc-pe directory],
    arm_search=$withval,
    arm_search="/usr/local /usr")

ARMDIR=""
AC_MSG_CHECKING(for GNU arm-epoc-pe C/C++)
for dir in $arm_search; do
    if test -d $dir/arm-epoc-pe; then
        ARMDIR=$dir;
        AC_MSG_RESULT($dir)
        AC_SUBST(ARMDIR)
        AC_SUBST(ARM,installed)
        break
    fi
done

if test "$ARM" = "installed"; then
    AC_MSG_CHECKING(for arm-epoc-pe-gcc version)
    ac_version=`$ARMDIR/arm-epoc-pe/bin/gcc --version`
    ac_major=`echo $ac_version | awk 'BEGIN {FS="."}; {print $1}'`
    ac_minor=`echo $ac_version | awk 'BEGIN {FS="."}; {print $2}'`
    if test $ac_major -lt 2; then
        ac_version=""
    else
        if test $ac_major -eq 2; then
            if test $ac_minor -lt 95; then
                ac_version=""
            fi
        fi
    fi
    if test -z "$ac_version"; then
        ARMDIR=""
        ARM="create"
        AC_MSG_WARN(Version is lower than 2.95 such that the distributed compiler suite will be created and installed)
    else
        AC_MSG_RESULT($ac_version)
    fi 
fi

if test -z "$ARMDIR"; then
    ARMDIR='${prefix}'
    AC_MSG_RESULT($ARMDIR)
    AC_SUBST(ARMDIR)
    AC_SUBST(ARM,create)
fi

dnl ======================================================================
dnl Checks for programs
dnl ======================================================================

dnl ==
dnl == The Symbian EPOC32 C++ SDK Applications
dnl ==

AC_CHECK_PROG(
    [DEFTOOL],
    [deftool],
    ,
    [$EPOCDIR/epoc32/tools/deftool.exe],
    [$EPOCDIR/epoc32/tools])
AC_CHECK_PROG(
    [MAKESIS],
    [makesis],
    ,
    [$EPOCDIR/epoc32/tools/makesis.exe],
    [$EPOCDIR/epoc32/tools])
AC_CHECK_PROG(
    [PETRAN],
    [petran],
    ,
    [$EPOCDIR/epoc32/tools/petran.exe],
    [$EPOCDIR/epoc32/tools])

dnl ==
dnl == The Microsoft Visual Studio Tools (only if enabled)
dnl ==

if test "$MSDEV" = "enabled"; then
    AC_CHECK_PROG(
        [MSDEVAR],
        [lib],
        ,
        [$MSDEVDIR/bin/lib.exe],
        [$MSDEVDIR/bin])
    AC_CHECK_PROG(
        [MSDEVAS],
        [ml],
        ,
        [$MSDEVDIR/bin/ml.exe],
        [$MSDEVDIR/bin])
    AC_CHECK_PROG(
        [MSDEVCC],
        [cl],
        ,
        [$MSDEVDIR/bin/cl.exe],
        [$MSDEVDIR/bin])
    AC_CHECK_PROG(
        [MSDEVCXX],
        [cl],
        ,
        [$MSDEVDIR/bin/cl.exe],
        [$MSDEVDIR/bin])
    AC_CHECK_PROG(
        [MSDEVLD],
        [link],
        ,
        [$MSDEVDIR/bin/link.exe],
        [$MSDEVDIR/bin])
fi

dnl ==
dnl == The Microsoft Debugging Tools (only if enabled)
dnl ==

if test "$MSDEBUG" = "enabled"; then
    AC_CHECK_PROG(
	[MSDEBUGGER],
	[windbg],
	,
	[$MSDEBUGDIR/windbg.exe],
	[$MSDEBUGDIR])
fi


dnl ==
dnl == The GNU arm-epoc-pe C/C++ (only check if installed)
dnl ==

if test "$ARM" = "installed"; then
    AC_CHECK_PROG(
        [ARMAR],
        [arm-epoc-pe-ar],
        ,
        [$ARMDIR/bin/arm-epoc-pe-ar.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMAS],
        [arm-epoc-pe-as],
        ,
        [$ARMDIR/bin/arm-epoc-pe-as.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMCC],
        [arm-epoc-pe-gcc],
        ,
        [$ARMDIR/bin/arm-epoc-pe-gcc.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMCXX],
        [arm-epoc-pe-g++],
        ,
        [$ARMDIR/bin/arm-epoc-pe-g++.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMDLLTOOL],
        [arm-epoc-pe-dlltool],
        ,
        [$ARMDIR/bin/arm-epoc-pe-dlltool.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMLD],
        [arm-epoc-pe-ld],
        ,
        [$ARMDIR/bin/arm-epoc-pe-ld.exe],
        [$ARMDIR/bin])
    AC_CHECK_PROG(
        [ARMRANLIB],
        [arm-epoc-pe-ranlib],
        ,
        [$ARMDIR/bin/arm-epoc-pe-ranlib.exe],
        [$ARMDIR/bin])
else
    AC_SUBST(ARMAR,'${prefix}/bin/arm-epoc-pe-ar.exe')
    AC_SUBST(ARMAS,'${prefix}/bin/arm-epoc-pe-as.exe')
    AC_SUBST(ARMCC,'${prefix}/bin/arm-epoc-pe-gcc.exe')
    AC_SUBST(ARMCXX,'${prefix}/bin/arm-epoc-pe-g++.exe')
    AC_SUBST(ARMDLLTOOL,'${prefix}/bin/arm-epoc-pe-dlltool.exe')
    AC_SUBST(ARMLD,'${prefix}/bin/arm-epoc-pe-ld.exe')
    AC_SUBST(ARMRANLIB,'${prefix}/bin/arm-epoc-pe-ranlib.exe')
fi

dnl ==
dnl == Check for some tools required
dnl ==

AC_CHECK_PROG(
	[HAVE_MAKE], 
	[make],
	[true],
	[false],
	[$PATH])
if ! $HAVE_MAKE; then
    AC_MSG_ERROR(Missing required 'make' tool)
fi

AC_CHECK_PROG(
	[HAVE_TAR], 
	[tar],
	[true],
	[false],
	[$PATH])
if ! $HAVE_TAR; then
    AC_MSG_ERROR(Missing required 'tar' tool)
fi

AC_CHECK_PROG(
	[HAVE_PATCH], 
	[patch],
	[true],
	[false],
	[$PATH])
if ! $HAVE_PATCH; then
    AC_MSG_ERROR(Missing required 'patch' tool)
fi

AC_CHECK_PROG(
	[HAVE_DIFF], 
	[diff],
	[true],
	[false],
	[$PATH])
if ! $HAVE_DIFF; then
    AC_MSG_ERROR(Missing required 'diff' tool)
fi

dnl ======================================================================
dnl Checks for libraries
dnl ======================================================================

dnl ======================================================================
dnl Checks for header files
dnl ======================================================================

dnl ======================================================================
dnl Checks for types
dnl ======================================================================

dnl ======================================================================
dnl Checks for Structures
dnl ======================================================================

dnl ======================================================================
dnl Checks for compiler characteristics
dnl ======================================================================

dnl ======================================================================
dnl Checks for library functions
dnl ======================================================================

dnl ======================================================================
dnl Checks for system services
dnl ======================================================================

AC_CONFIG_FILES([config.make])
dnl AC_CONFIG_TESTDIR(tests)
AC_OUTPUT

dnl ======================================================================
dnl Notifications
dnl ======================================================================

if test "$MSDEV" = "disabled"; then
    echo
    echo "    =============================================================="
    echo "    One or more of the required Microsoft Development Environment "
    echo "    could not be located. Either specify the correct environment "
    echo "    with the --with-msdev option or continue without WINS emulator"
    echo "    support"
    echo "    =============================================================="
fi

PWD=`pwd`
PWDSPACE=`echo $(PWD) | sed 's/ /#/g' | awk '{print index($1, "#")}'`
if test "$PWDSPACE" != "0"; then
    echo
    echo "    =============================================================="
    echo "    The current working directory contains spaces. The building of"
    echo "    of this package cannot handle this condition. Please move this"
    echo "    package to a location whose full path name does not contain"
    echo "    spaces."
    echo "    =============================================================="
fi

dnl vi: set ai expandtab ts=2
