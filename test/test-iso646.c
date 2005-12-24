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

#include <iso646.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable:4100)
#endif

BEGIN_TESTCASE(8000, "and")
  BEGIN_RUN(8000)
    int i;
    i = 1 and 1;
    if (i != 1) 
        FAILED("not working");
  END_RUN(8000)
END_TESTCASE(8000)

BEGIN_TESTCASE(8001, "and_eq")
  BEGIN_RUN(8001)
    int i;
    i = 5;
    i and_eq 6;
    if (i != 4) 
        FAILED("not working");
  END_RUN(8001)
END_TESTCASE(8001)

BEGIN_TESTCASE(8002, "bitand")
  BEGIN_RUN(8002)
    int i;
    i = 5 bitand 6;
    if (i != 4) 
        FAILED("not working");
  END_RUN(8002)
END_TESTCASE(8002)

BEGIN_TESTCASE(8003, "bitor")
  BEGIN_RUN(8003)
    int i;
    i = 1 bitor 4;
    if (i != 5) 
        FAILED("not working");
  END_RUN(8003)
END_TESTCASE(8003)

BEGIN_TESTCASE(8004, "bitor")
  BEGIN_RUN(8004)
    int i;
    i = 1 bitor 4;
    if (i != 5) 
        FAILED("not working");
  END_RUN(8004)
END_TESTCASE(8004)

BEGIN_TESTCASE(8005, "compl")
  BEGIN_RUN(8005)
    int i;
    i = compl 0xF0FFFF0F;
    if (i != 0x0F0000F0) 
        FAILED("not working");
  END_RUN(8005)
END_TESTCASE(8005)

BEGIN_TESTCASE(8006, "not")
  BEGIN_RUN(8006)
    int i;
    i = not 1;
    if (i != 0) 
        FAILED("not working");
  END_RUN(8006)
END_TESTCASE(8006)

BEGIN_TESTCASE(8007, "not_eq")
  BEGIN_RUN(8007)
    int i;
    i = 1;
    if (i not_eq 1) 
        FAILED("not working");
  END_RUN(8007)
END_TESTCASE(8007)

BEGIN_TESTCASE(8008, "or")
  BEGIN_RUN(8008)
    int i;
    i = 0 or 1;
    if (i != 1) 
        FAILED("not working");
  END_RUN(8008)
END_TESTCASE(8008)

BEGIN_TESTCASE(8009, "or_eq")
  BEGIN_RUN(8009)
    int i;
    i = 4;
    i or_eq 1; 
    if (i != 5)  
        FAILED("not working");
  END_RUN(8009)
END_TESTCASE(8009)

BEGIN_TESTCASE(8010, "xor")
  BEGIN_RUN(8010)
    int i;
    i = 0x0F xor 0xFF;
    if (i != 0xF0) 
        FAILED("not working");
  END_RUN(8010)
END_TESTCASE(8010)

BEGIN_TESTCASE(8011, "xor_eq")
  BEGIN_RUN(8011)
    int i;
    i = 0x0F;
    i xor_eq 0xFF;
    if (i != 0xF0) 
        FAILED("not working");
  END_RUN(8011)
END_TESTCASE(8011)

void
test_iso646(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(8000));
    TestSuiteAppend(ts, TESTCASE(8001));
    TestSuiteAppend(ts, TESTCASE(8002));
    TestSuiteAppend(ts, TESTCASE(8003));
    TestSuiteAppend(ts, TESTCASE(8004));
    TestSuiteAppend(ts, TESTCASE(8005));
    TestSuiteAppend(ts, TESTCASE(8006));
    TestSuiteAppend(ts, TESTCASE(8007));
    TestSuiteAppend(ts, TESTCASE(8008));
    TestSuiteAppend(ts, TESTCASE(8009));
    TestSuiteAppend(ts, TESTCASE(8010));
    TestSuiteAppend(ts, TESTCASE(8011));
}

/* vi: set ai ts=4 expandtab: */

