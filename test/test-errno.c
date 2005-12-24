/*
 * Copyright (C) 2002 Stefan Sinnige.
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

#include <errno.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable: 4100)
#endif

BEGIN_TESTCASE(4000, "Setting/retrieving error numbers")
  BEGIN_RUN(4000)
    errno = ERANGE;
    if (errno != ERANGE) 
        FAILED("Error number set is different from what is retrieved");
  END_RUN(4000)
END_TESTCASE(4000)

void
test_errno(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(4000));
}

/* vi: set ai ts=4 expandtab: */

