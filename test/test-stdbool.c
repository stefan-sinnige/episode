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

#include <stdbool.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable: 4100)
#endif

BEGIN_TESTCASE(15000, "false")
  BEGIN_RUN(15000)
    bool b = false;
    if (b != 0)
        FAILED("incorrect value, should be 0");
  END_RUN(15000)
END_TESTCASE(15000)

BEGIN_TESTCASE(15001, "true")
  BEGIN_RUN(15001)
    bool b = true;
    if (b != 1)
        FAILED("incorrect value, should be 1");
  END_RUN(15001)
END_TESTCASE(15001)

BEGIN_TESTCASE(15002, "__bool_true_false_are_defined")
  BEGIN_RUN(15002)
    bool b = __bool_true_false_are_defined;
    if (b != 1)
        FAILED("incorrect value, should be 1");
  END_RUN(15002)
END_TESTCASE(15002)

BEGIN_TESTCASE(15003, "Redefining")
  BEGIN_RUN(15003)
    #undef bool
    #undef true
    #undef false
    #define bool  char*
    #define true  "true"
    #define false "false"

    {
        bool b;
        b = false;

        if (b[0] != 'f' || b[1] != 'a' || b[2] != 'l' || b[3] != 's') 
            FAILED("\"false\" is not working properly");
        b = true;
        if (b[0] != 't' || b[1] != 'r' || b[2] != 'u' || b[3] != 'e') 
            FAILED("\"true\" is not working properly");
    }
  END_RUN(15003)
END_TESTCASE(15003)

void
test_stdbool(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(15000));
    TestSuiteAppend(ts, TESTCASE(15001));
    TestSuiteAppend(ts, TESTCASE(15002));
    TestSuiteAppend(ts, TESTCASE(15003));
}

/* vi: set ai ts=4 expandtab: */

