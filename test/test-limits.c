/*
 * Copyright (C) 2002-2003 Stefan Sinnige.
 * 
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include <limits.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable:4100 4127)
#endif

#define TESTSIZEOF(type,size)                                   \
    if (sizeof(type) != size)                                   \
        FAILED("Size of " #type " is not correct")

#define TESTLIMIT(var,LIMIT)                                    \
    var = LIMIT;                                                \
    if (var != LIMIT)                                           \
        FAILED("Unable to set variable to " #LIMIT)

BEGIN_TESTCASE(9000, "sizeof integer types")
  BEGIN_RUN(9000)
    TESTSIZEOF(char,  1);
    TESTSIZEOF(short, 2);
    TESTSIZEOF(int,   4);
    TESTSIZEOF(long,  4);
#if defined(_MSC_VER)
    TESTSIZEOF(__int64, 8);
#else
    TESTSIZEOF(long long, 8);
#endif
  END_RUN(9000)
END_TESTCASE(9000)

BEGIN_TESTCASE(9001, "Limits of integer types")
  BEGIN_RUN(9001)
    char c;
    signed char sc;
    unsigned char uc;
    short s;
    unsigned short us;
    int i;
    unsigned int ui;
    long l;
    unsigned long ul;
#if defined(_MSC_VER)
    __int64 ll;
    unsigned __int64 ull;
#else
    long long ll;
    unsigned long long ull;
#endif
    TESTLIMIT(  c, CHAR_MIN);
    TESTLIMIT(  c, CHAR_MAX);
    TESTLIMIT( sc, SCHAR_MIN);
    TESTLIMIT( sc, SCHAR_MAX);
    TESTLIMIT( uc, UCHAR_MAX);
    TESTLIMIT(  s, SHRT_MIN);
    TESTLIMIT(  s, SHRT_MAX);
    TESTLIMIT( us, USHRT_MAX);
    TESTLIMIT(  i, INT_MIN);
    TESTLIMIT(  i, INT_MAX);
    TESTLIMIT( ui, UINT_MAX);
    TESTLIMIT(  l, LONG_MIN);
    TESTLIMIT(  l, LONG_MAX);
    TESTLIMIT( ul, ULONG_MAX);
    TESTLIMIT( ll, LLONG_MIN);
    TESTLIMIT( ll, LLONG_MAX);
    TESTLIMIT(ull, ULLONG_MAX);
  END_RUN(9001)
END_TESTCASE(9001)

void
test_limits(struct TestSuite *ts)
{
    TestSuiteAppend(ts, TESTCASE(9000));
    TestSuiteAppend(ts, TESTCASE(9001));
}

/* vi: set ai ts=4 expandtab: */

