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

#include <stdarg.h>
#include <TestSuite.h>

#ifdef _MSC_VER
    #pragma warning(disable: 4100)
    #define __longlong __int64
#else
    #define __longlong long long
#endif

static char* reason = 0;

static int test1(int dummy,  ...)
{
    va_list ap;
    char first;
    short second;
    int third;
    long fourth;
    __longlong fifth;
    float sixth;
    double seventh;
    
    va_start(ap, dummy);
    if (dummy != 0) {
        reason = "va_start not working properly";
        return 1;
    }
    
    first = (char)va_arg(ap, int);
    if (first != '1') {
        reason = "va_arg [char - promoted to int] not working";
        return 1;
    }

    second = (short)va_arg(ap, int);
    if (second != 2) {
        reason = "va_arg [short - promoted to int] not working";
        return 1;
    }

    third = va_arg(ap, int);
    if (third != 3) {
        reason = "va_arg [int] not working";
        return 1;
    }

    fourth = va_arg(ap, long);
    if (fourth != 4) {
        reason = "va_arg [long] not working";
        return 1;
    }

    fifth = va_arg(ap, __longlong);
    if (fifth != 5) {
        reason = "va_arg [long long] not working";
        return 1;
    }

    sixth = (float)va_arg(ap, double);
    if (sixth != 6.0f) {
        reason = "va_arg [float - promoted to double] not working";
        return 1;
    }

    seventh = va_arg(ap, double);
    if (seventh != 7.0) {
        reason = "va_arg [double] not working";
        return 1;
    }

    va_end(ap);
    if (ap != 0) {
        reason = "va_end not working properly";
        return 1;
    }
    return 0;
}

int
test2(int dummy,  ...)
{
    int i1, i2, i3;
    int j2, j3;
    va_list ap, copy;
    
    va_start(ap, dummy);
    i1 = va_arg(ap, int);
    va_copy(copy, ap);
    i2 = va_arg(ap, int);
    i3 = va_arg(ap, int);
    j2 = va_arg(copy, int);
    j3 = va_arg(copy, int);
    if ((i1 != 1) || (i2 != j2) || (i3 != j3)) {
        reason = "not working properly";
        return 1;
    }
    return 0;
}
BEGIN_TESTCASE(14000, "va_start/va_arg/va_end")
  BEGIN_RUN(14000)
    if (test1(0,
              (char)'1',
              (short)2, 
              (int)3, 
              (long)4,
              (__longlong)5,
              (float)6.0f,
              (double)7.0))
        FAILED(reason);
  END_RUN(14000)
END_TESTCASE(14000)

BEGIN_TESTCASE(14001, "va_copy")
  BEGIN_RUN(14001)
    if (test2(0, 1, 2, 3))
        FAILED(reason);
  END_RUN(14001)
END_TESTCASE(14001)

void 
test_stdarg(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(14000));
    TestSuiteAppend(ts, TESTCASE(14001));
}

/* vi: set ai ts=4 expandtab: */

