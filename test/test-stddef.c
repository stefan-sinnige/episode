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

#include <stddef.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable:4100 4127 4189)
#endif

BEGIN_TESTCASE(16000, "ptrdiff_t")
  BEGIN_RUN(16000)
    int *p1 = (int*)NULL;
    int *p2 = (int*)NULL;
    if (sizeof(ptrdiff_t) != sizeof(p1-p2)) 
        FAILED("Differences in size");
  END_RUN(16000)
END_TESTCASE(16000)

BEGIN_TESTCASE(16001, "size_t")
  BEGIN_RUN(16001)
    int *p1 = (int*)NULL;
    int *p2 = (int*)NULL;
    if (sizeof(size_t) != sizeof(sizeof(char)))
        FAILED("Differences in size");
  END_RUN(16001)
END_TESTCASE(16001)

BEGIN_TESTCASE(16002, "wchar_t")
  BEGIN_SETUP(16002)
    NOTIMPL
  END_SETUP(16002)
  BEGIN_RUN(16002)
  END_RUN(16002)
END_TESTCASE(16002)

BEGIN_TESTCASE(16003, "offsetof")
  BEGIN_RUN(16003)
    struct s {
        char c1;
        int  i1;
        char c2;
        int  i2;
    };
    if (offsetof(struct s,c1) != 0)
        FAILED("Offset failed for field #1");
    if (offsetof(struct s,i1) != 4) 
        FAILED("Offset failed for field #2");
    if (offsetof(struct s,c2) != 8) 
        FAILED("Offset failed for field #3");
    if (offsetof(struct s,i2) != 12) 
        FAILED("Offset failed for field #4");
  END_RUN(16003)
END_TESTCASE(16003)

void
test_stddef(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(16000));
    TestSuiteAppend(ts, TESTCASE(16001));
    TestSuiteAppend(ts, TESTCASE(16002));
    TestSuiteAppend(ts, TESTCASE(16003));
}

/* vi: set ai ts=4 expandtab: */

