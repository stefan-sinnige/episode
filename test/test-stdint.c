/*
 * Copyright (C) 2002, Stefan Sinnige.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <stdint.h>
#include <stddef.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable:4100 4127 4146)
#endif

#define TESTTYPE(TYPE,SIZE)                             \
    if (sizeof(TYPE) != SIZE)                           \
        FAILED(#TYPE " has wrong size");

#define TESTLIMIT(TYPE, var,LIMIT)                      \
    var = LIMIT;                                        \
    if (var != LIMIT)                                   \
        FAILED(#TYPE " could not set limit " #LIMIT);

#define TESTCONSTANT(var,CONST,LIMIT)                   \
    var = CONST(LIMIT);                                 \
    if (var != LIMIT)                                   \
        FAILED(#CONST "(" #LIMIT ") not working");

BEGIN_TESTCASE(17000, "Size of integer types")
  BEGIN_RUN(17000)
    TESTTYPE(int8_t, 1);
    TESTTYPE(int16_t, 2);
    TESTTYPE(int32_t, 4);
    TESTTYPE(int64_t, 8);
    TESTTYPE(uint8_t, 1);
    TESTTYPE(uint16_t, 2);
    TESTTYPE(uint32_t, 4);
    TESTTYPE(uint64_t, 8);
    TESTTYPE(int_least8_t, 1);
    TESTTYPE(int_least16_t, 2);
    TESTTYPE(int_least32_t, 4);
    TESTTYPE(int_least64_t, 8);
    TESTTYPE(uint_least8_t, 1);
    TESTTYPE(uint_least16_t, 2);
    TESTTYPE(uint_least32_t, 4);
    TESTTYPE(uint_least64_t, 8);
    TESTTYPE(int_fast8_t, 1);
    TESTTYPE(int_fast16_t, 2);
    TESTTYPE(int_fast32_t, 4);
    TESTTYPE(int_fast64_t, 8);
    TESTTYPE(uint_fast8_t, 1);
    TESTTYPE(uint_fast16_t, 2);
    TESTTYPE(uint_fast32_t, 4);
    TESTTYPE(uint_fast64_t, 8);
    TESTTYPE(intptr_t, 4);
    TESTTYPE(uintptr_t, 4);
    TESTTYPE(intmax_t, 8);
    TESTTYPE(uintmax_t, 8);
  END_RUN(17000)
END_TESTCASE(17000)

BEGIN_TESTCASE(17001, "Limits of integer types")
  BEGIN_RUN(17001)
    int8_t i8;
    uint8_t ui8;
    int16_t i16;
    uint16_t ui16;
    int32_t i32;
    uint32_t ui32;
    int64_t i64;
    uint64_t ui64;
    intptr_t iptr;
    uintptr_t uiptr;
    intmax_t imax;
    uintmax_t uimax;
    ptrdiff_t pdiff;
    size_t sz;

    TESTLIMIT(   int8_t,    i8, INT8_MIN);
    TESTLIMIT(   int8_t,    i8, INT8_MAX);
    TESTLIMIT(  int16_t,   i16, INT16_MIN);
    TESTLIMIT(  int16_t,   i16, INT16_MAX);
    TESTLIMIT(  int32_t,   i32, INT32_MIN);
    TESTLIMIT(  int32_t,   i32, INT32_MAX);
    TESTLIMIT(  int64_t,   i64, INT64_MIN);
    TESTLIMIT(  int64_t,   i64, INT64_MAX);
    TESTLIMIT(  uint8_t,   ui8, UINT8_MAX);
    TESTLIMIT( uint16_t,  ui16, UINT16_MAX);
    TESTLIMIT( uint32_t,  ui32, UINT32_MAX);
    TESTLIMIT( uint32_t,  ui64, UINT64_MAX);
    TESTLIMIT( intptr_t,  iptr, INTPTR_MIN);
    TESTLIMIT( intptr_t,  iptr, INTPTR_MAX);
    TESTLIMIT(uintptr_t, uiptr, UINTPTR_MAX);
    TESTLIMIT( intmax_t,  imax, INTMAX_MIN);
    TESTLIMIT( intmax_t,  imax, INTMAX_MAX);
    TESTLIMIT(uintmax_t, uimax, UINTMAX_MAX);
    TESTLIMIT(ptrdiff_t, pdiff, PTRDIFF_MIN);
    TESTLIMIT(ptrdiff_t, pdiff, PTRDIFF_MAX);
    TESTLIMIT(   size_t,    sz, SIZE_MAX);
  END_RUN(17001)
END_TESTCASE(17001)

BEGIN_TESTCASE(17002, "Integer constant macros")
  BEGIN_RUN(17002)
    int_least8_t il8;
    int_least16_t il16;
    int_least32_t il32;
    int_least64_t il64;
    uint_least8_t uil8;
    uint_least16_t uil16;
    uint_least32_t uil32;
    uint_least64_t uil64;
    intmax_t imax;
    uintmax_t uimax;

    TESTCONSTANT(  il8, INT8_C,  -128);
    TESTCONSTANT(  il8, INT8_C,  127);
    TESTCONSTANT( il16, INT16_C, -32768);
    TESTCONSTANT( il16, INT16_C, 32767);
    TESTCONSTANT( il32, INT32_C, -2147483648);
    TESTCONSTANT( il32, INT32_C, 2147483647);
    TESTCONSTANT( il64, INT64_C, -9223372036854775808);
    TESTCONSTANT( il64, INT64_C, 9223372036854775807);

    TESTCONSTANT( uil8, UINT8_C,  255);
    TESTCONSTANT(uil16, UINT16_C, 65535);
    TESTCONSTANT(uil32, UINT32_C, 4294967295);
    TESTCONSTANT(uil64, UINT64_C, 18446744073709551615);

    TESTCONSTANT( imax, INTMAX_C,  -9223372036854775808);
    TESTCONSTANT( imax, INTMAX_C,  9223372036854775807);
    TESTCONSTANT(uimax, UINTMAX_C, 18446744073709551615);
  END_RUN(17002)
END_TESTCASE(17002)

void
test_stdint(struct TestSuite *ts)
{
    TestSuiteAppend(ts, TESTCASE(17000));
    TestSuiteAppend(ts, TESTCASE(17001));
    TestSuiteAppend(ts, TESTCASE(17002));
}

/* vi: set ai ts=4 expandtab: */

