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

#include <setjmp.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable:4100)
#endif

jmp_buf env;
int expected = 0;

BEGIN_TESTCASE(12000,"setjmp/longjmp")
  BEGIN_RUN(12000)
    int returned;
    returned = setjmp(env);
    if (returned != expected) {
        if (expected == 0) {
            FAILED("Direct invocation not working");
        } else {
            FAILED("Returned from longjmp not working");
        }
    } else {
        if (expected == 0)
        {
            expected = 2;
            longjmp(env, 2);
        }
    }
  END_RUN(12000)
END_TESTCASE(12000)

void test_setjmp(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(12000));
}

/* vi: set ai ts=4 expandtab: */

