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
 *
 */

#include <locale.h>
#include <limits.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable:4100)
#endif

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
        ++s1, ++s2;
    return (*s1 == *s2);
}

#define TESTSTR(locale, field, expected)                                    \
    if (!strequal(locale->field, expected))                                 \
        FAILED("Field " #field " has wrong value")

#define TESTINT(locale, field, expected)                                    \
    if (locale->field != expected)                                          \
        FAILED("Field " #field " has wrong value")

BEGIN_TESTCASE(10000, "Setting minimal environment")
  BEGIN_RUN(10000)
    if (setlocale(LC_ALL, "C") == NULL) 
        FAILED("Return value of setlocale should be non-NULL")
  END_RUN(10000)
END_TESTCASE(10000)

BEGIN_TESTCASE(10001, "Retrieving minimal environment")
  BEGIN_SETUP(10001)
    DEP(10000);
    if (setlocale(LC_ALL, "C") == NULL) 
        FAILED("Unable to set \"C\" locale environment");
  BEGIN_RUN(10001)
    struct lconv *lc = 0;
    if ((lc = localeconv()) == NULL)
        FAILED("Returned locale environment should not be NULL");
    TESTSTR(lc, decimal_point, ".");
    TESTSTR(lc, thousands_sep, "");
    TESTSTR(lc, grouping, "");
    TESTSTR(lc, mon_decimal_point, "");
    TESTSTR(lc, mon_thousands_sep, "");
    TESTSTR(lc, mon_grouping, "");
    TESTSTR(lc, positive_sign, "");
    TESTSTR(lc, negative_sign, "");
    TESTSTR(lc, currency_symbol, "");
    TESTINT(lc, frac_digits, CHAR_MAX);
    TESTINT(lc, p_cs_precedes, CHAR_MAX);
    TESTINT(lc, n_cs_precedes, CHAR_MAX);
    TESTINT(lc, p_sep_by_space, CHAR_MAX);
    TESTINT(lc, n_sep_by_space, CHAR_MAX);
    TESTINT(lc, p_sign_posn, CHAR_MAX);
    TESTINT(lc, n_sign_posn, CHAR_MAX);
    TESTSTR(lc, int_curr_symbol, "");
    TESTINT(lc, int_frac_digits, CHAR_MAX);
    TESTINT(lc, int_p_cs_precedes, CHAR_MAX);
    TESTINT(lc, int_n_cs_precedes, CHAR_MAX);
    TESTINT(lc, int_p_sep_by_space, CHAR_MAX);
    TESTINT(lc, int_n_sep_by_space, CHAR_MAX);
    TESTINT(lc, int_p_sign_posn, CHAR_MAX);
    TESTINT(lc, int_n_sign_posn, CHAR_MAX);
  END_RUN(10001)
END_TESTCASE(10001)

BEGIN_TESTCASE(10002, "Retrieving native (UK) environment")
  BEGIN_SETUP(10002)
    DEP(10000);
    if (setlocale(LC_ALL, "") == NULL) 
        FAILED("Unable to set native locale environment");
  BEGIN_RUN(10002)
    struct lconv *lc = 0;
    if ((lc = localeconv()) == NULL)
        FAILED("Returned locale environment should not be NULL");
    TESTSTR(lc, decimal_point, ".");
    TESTSTR(lc, thousands_sep, ",");
    TESTSTR(lc, grouping, "\3");
    TESTSTR(lc, mon_decimal_point, ".");
    TESTSTR(lc, mon_thousands_sep, ",");
    TESTSTR(lc, mon_grouping, "\3");
    TESTSTR(lc, positive_sign, "+");
    TESTSTR(lc, negative_sign, "-");
    TESTSTR(lc, currency_symbol, "\xA3\x00");
    TESTINT(lc, frac_digits, 2);
    TESTINT(lc, p_cs_precedes, 1);
    TESTINT(lc, n_cs_precedes, 1);
    TESTINT(lc, p_sep_by_space, 0);
    TESTINT(lc, n_sep_by_space, 0);
    TESTINT(lc, p_sign_posn, 3);
    TESTINT(lc, n_sign_posn, 3);
    TESTSTR(lc, int_curr_symbol, "\xA3\x00");
    TESTINT(lc, int_frac_digits, 2);
    TESTINT(lc, int_p_cs_precedes, 1);
    TESTINT(lc, int_n_cs_precedes, 1);
    TESTINT(lc, int_p_sep_by_space, 0);
    TESTINT(lc, int_n_sep_by_space, 0);
    TESTINT(lc, int_p_sign_posn, 3);
    TESTINT(lc, int_n_sign_posn, 3);
  END_RUN(10002)
END_TESTCASE(10002)

void 
test_locale(struct TestSuite *ts)
{
    TestSuiteAppend(ts, TESTCASE(10000));
    TestSuiteAppend(ts, TESTCASE(10001));
#if defined(_MSC_VER)
    TestSuiteAppend(ts, TESTCASE(10002));
#endif
}

/* vi: set ai ts=4 expandtab: */

