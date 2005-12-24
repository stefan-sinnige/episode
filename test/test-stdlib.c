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

#include <stdlib.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable:4100 4101 4127 4189 4702)
#endif
    
BEGIN_TESTCASE(19000, "size_t")
  BEGIN_RUN(19000)
    int *p1 = (int*)NULL;
    int *p2 = (int*)NULL;
    if (sizeof(size_t) != sizeof(sizeof(char)))
        FAILED("Differences in size");
  END_RUN(19000)
END_TESTCASE(19000)

BEGIN_TESTCASE(19001, "div_t")
  BEGIN_RUN(19001)
    div_t d;
    if (sizeof(d.quot) != sizeof(int))
        FAILED("Differences in quot field size");
    if (sizeof(d.rem) != sizeof(int))
        FAILED("Differences in rem field size");
  END_RUN(19001)
END_TESTCASE(19001)

BEGIN_TESTCASE(19002, "ldiv_t")
  BEGIN_RUN(19002)
    ldiv_t d;
    if (sizeof(d.quot) != sizeof(long int))
        FAILED("Differences in quot field size");
    if (sizeof(d.rem) != sizeof(long int))
        FAILED("Differences in rem field size");
  END_RUN(19002)
END_TESTCASE(19002)

BEGIN_TESTCASE(19003, "lldiv_t")
  BEGIN_RUN(19003)
    lldiv_t d;
    if (sizeof(d.quot) != sizeof(__longlong))
        FAILED("Differences in quot field size");
    if (sizeof(d.rem) != sizeof(__longlong))
        FAILED("Differences in rem field size");
  END_RUN(19003)
END_TESTCASE(19003)

BEGIN_TESTCASE(19004, "NULL")
  BEGIN_RUN(19004)
    if (NULL != (void*)0)
        FAILED("Not equal to a zero pointer value");
  END_RUN(19004)
END_TESTCASE(19004)

BEGIN_TESTCASE(19005, "EXIT_FAILURE")
  BEGIN_RUN(19005)
    if (EXIT_FAILURE != 1)
        FAILED("Not equal to 1");
  END_RUN(19005)
END_TESTCASE(19005)

BEGIN_TESTCASE(19006, "EXIT_SUCCESS")
  BEGIN_RUN(19006)
    if (EXIT_SUCCESS != 0)
        FAILED("Not equal to 0");
  END_RUN(19006)
END_TESTCASE(19006)

BEGIN_TESTCASE(19007, "RAND_MAX")
  BEGIN_RUN(19007)
    if (RAND_MAX != 32767)
        FAILED("Not equal to 32767");
  END_RUN(19007)
END_TESTCASE(19007)

BEGIN_TESTCASE(19008, "MB_CUR_MAX")
  BEGIN_SETUP(19008)
    NOTIMPL
  END_SETUP(19008)
  BEGIN_RUN(19008)
  END_RUN(19008)
END_TESTCASE(19008)

BEGIN_TESTCASE(19009, "atof")
  BEGIN_SETUP(19009)
    DEP(4000);
    errno = 0;
  END_SETUP(19009)
  BEGIN_RUN(19009)
    double d;
    d = atof("12.3");
    if (d != 12.3)
        FAILED("Conversion failure of normal float");
    d = atof("12E+1234");
    if (d != HUGE_VALF)
        FAILED("Conversion failure of normal float");
    if (errno != 0)
        FAILED("Error number set");
    /* Format is tested by the vfscanf and strtof/strtod tests */
  END_RUN(19009)
END_TESTCASE(19009)

BEGIN_TESTCASE(19010, "atoi")
  BEGIN_SETUP(19010)
    DEP(4000);
    errno = 0;
  END_SETUP(19010)
  BEGIN_RUN(19010)
    int i;
    i = atoi("12");
    if (i != 12)
        FAILED("Conversion failure of normal int");
    i = atoi("2147483647");
    if (i != INT_MAX)
        FAILED("Conversion failure of INT_MAX");
    i = atoi("-2147483648");
    if (i != INT_MIN)
        FAILED("Conversion failure of INT_MIN");
    i = atoi("21474836470");
    if (errno != 0)
        FAILED("Error number set");
    /* Format is tested by the vfscanf and strtol family tests */
  END_RUN(19010)
END_TESTCASE(19010)

BEGIN_TESTCASE(19011, "atol")
  BEGIN_SETUP(19011)
    DEP(4000);
    errno = 0;
  END_SETUP(19011)
  BEGIN_RUN(19011)
    long i;
    i = atol("12");
    if (i != 12)
        FAILED("Conversion failure of normal long");
    i = atol("2147483647");
    if (i != LONG_MAX)
        FAILED("Conversion failure of LONG_MAX");
    i = atol("-2147483648");
    if (i != LONG_MIN)
        FAILED("Conversion failure of LONG_MIN");
    i = atol("-21474836470");
    if (errno != 0)
        FAILED("Error number set");
  END_RUN(19011)
END_TESTCASE(19011)

BEGIN_TESTCASE(19012, "atoll")
  BEGIN_SETUP(19012)
    DEP(4000);
    errno = 0;
  END_SETUP(19012)
  BEGIN_RUN(19012)
    __longlong i;
    i = atoll("12");
    if (i != 12)
        FAILED("Conversion failure of normal long");
    i = atoll("9223372036854775807");
    if (i != LLONG_MAX)
        FAILED("Conversion failure of LLONG_MAX");
    i = atoll("-9223372036854775808");
    if (i != LLONG_MIN)
        FAILED("Conversion failure of LLONG_MIN");
    i = atoll("92233720368547758070");
    if (errno != 0)
        FAILED("Error number set");
  END_RUN(19012)
END_TESTCASE(19012)

BEGIN_TESTCASE(19013, "strtod")
  BEGIN_SETUP(19013)
    DEP(4000);
    errno = 0;
  END_SETUP(19013)
  BEGIN_RUN(19013)
    double value;
    char *nptr;
    char *endptr;
    /* Normal conversion */
    errno = 0;
    nptr = "12.3a";
    value = strtod(nptr, &endptr);
    if ((value != 12.3) || (endptr != (nptr+4)) || (errno != 0))
        FAILED("Normal conversion");
    /* DBL_MIN - cannot test it because -308 is smaller than DBL_MIN_10_EXP */
    /* DBL_MAX */
    errno = 0;
    nptr = "1.7976931348623157e+308";
    value = strtod(nptr, &endptr);
    if ((value != DBL_MAX) || (endptr != (nptr+23)) || (errno != 0))
        FAILED("DBL_MAX");
    /* NAN */
    errno = 0;
    nptr = "nan";
    value = strtod(nptr, &endptr);
    if (!isnan(value) || (endptr != (nptr+3)) || (errno != 0))
        FAILED("NAN");
    /* INFINITY */
    errno = 0;
    nptr = "inf";
    value = strtod(nptr, &endptr);
    if (!isinf(value) || (endptr != (nptr+3)) || (errno != 0))
        FAILED("INFINITY");
    /* Overflow */
    errno = 0;
    nptr = "1.0e+309";
    value = strtod(nptr, &endptr);
    if ((value != HUGE_VAL) || (endptr != (nptr)) || (errno != ERANGE))
        FAILED("Overflow");
    /* Underflow */
    errno = 0;
    nptr = "1.0e-309";
    value = strtod(nptr, &endptr);
    if ((value != HUGE_VAL) || (endptr != (nptr)) || (errno != ERANGE))
        FAILED("Underflow");
  END_RUN(19013)
END_TESTCASE(19013)

BEGIN_TESTCASE(19014, "strtof")
  BEGIN_SETUP(19014)
    DEP(4000);
    errno = 0;
  END_SETUP(19014)
  BEGIN_RUN(19014)
    float value;
    char *nptr;
    char *endptr;
    /* Normal conversion */
    errno = 0;
    nptr = "12.0a";
    value = strtof(nptr, &endptr);
    if ((value != 12.0) || (endptr != (nptr+4)) || (errno != 0))
        FAILED("Normal conversion");
    /* FLT_MIN - cannot test it because -38 is smaller than FLT_MIN_10_EXP */
    /* FLT_MAX */
    errno = 0;
    nptr = "3.40282347e+38";
    value = strtof(nptr, &endptr);
    if ((value != FLT_MAX) || (endptr != (nptr+14)) || (errno != 0))
        FAILED("FLT_MAX");
    /* NAN */
    errno = 0;
    nptr = "nan";
    value = strtof(nptr, &endptr);
    if (!isnan(value) || (endptr != (nptr+3)) || (errno != 0))
        FAILED("NAN");
    /* INFINITY */
    errno = 0;
    nptr = "inf";
    value = strtof(nptr, &endptr);
    if (!isinf(value) || (endptr != (nptr+3)) || (errno != 0))
        FAILED("INFINITY");
    /* Overflow */
    errno = 0;
    nptr = "1.0e+39";
    value = strtof(nptr, &endptr);
    if ((value != HUGE_VALF) || (endptr != (nptr)) || (errno != ERANGE))
        FAILED("Overflow");
    /* Underflow */
    errno = 0;
    nptr = "1.0e-39";
    value = strtof(nptr, &endptr);
    if ((value != HUGE_VALF) || (endptr != (nptr)) || (errno != ERANGE))
        FAILED("Underflow");
  END_RUN(19014)
END_TESTCASE(19014)

BEGIN_TESTCASE(19015, "strtold")
  BEGIN_SETUP(19015)
    REFER(19013); /* 'long double' is the same as 'double' */
  END_SETUP(19015)
  BEGIN_RUN(19015)
  END_RUN(19015)
END_TESTCASE(19015)

BEGIN_TESTCASE(19016, "strtol")
  BEGIN_SETUP(19016)
    DEP(4000);
    errno = 0;
  END_SETUP(19016)
  BEGIN_RUN(19016)
    int i;
    long value;
    char *endptr;
    struct {
        const char* name;
        const char* nptr;
        int         base;
        long        expected;
        int         endptr;
        int         error;
    } tests[] = {
        /* Normal conversion */

        {"integer value, base 0",  "12ab",          0,       12,  2, 0},
        {"integer value, base 8",  "0128",          8,       10,  3, 0},
        {"integer value, base 10", "12ab",         10,       12,  2, 0},
        {"integer value, base 16", "0xabg",        16,      171,  4, 0},
        {"integer value, base 32", "12vw",         32,     1119,  3, 0},
        {"LONG_MAX, base 10",      "2147483647",   10, LONG_MAX, 10, 0},
        {"LONG_MIN, base 10",      "-2147483648",  10, LONG_MIN, 11, 0},

        /* Error conditions */

        {"Invalid base", "123 ",        37,           0, 0, 0},
        {"Overflow",     "2147483648",  10, LONG_MAX, 0, ERANGE},
        {"Underflow",    "-2147483649", 10, LONG_MIN, 0, ERANGE},

        /* End */

        {0, 0, 0, 0}
    };
    for (i = 0; tests[i].name; ++i)
    {
        errno = 0;
        value = strtol(tests[i].nptr, &endptr, tests[i].base);
        if (value != tests[i].expected)
            FAILED(tests[i].name);
        if (endptr != (tests[i].nptr + tests[i].endptr))
            FAILED(tests[i].name);
        if (errno != tests[i].error)
            FAILED(tests[i].name);
    }
  END_RUN(19016)
END_TESTCASE(19016)
 
BEGIN_TESTCASE(19017, "strtoll")
  BEGIN_SETUP(19017)
    DEP(4000);
    errno = 0;
  END_SETUP(19017)
  BEGIN_RUN(19017)
    int i;
    __longlong value;
    char *endptr;
    struct {
        const char* name;
        const char* nptr;
        int         base;
        __longlong  expected;
        int         endptr;
        int         error;
    } tests[] = {
        /* Normal conversion */

        {"integer value, base 0",  "12ab",  0,  12,   2, 0},
        {"integer value, base 8",  "0128",  8,  10,   3, 0},
        {"integer value, base 10", "12ab",  10, 12,   2, 0},
        {"integer value, base 16", "0xabg", 16, 171,  4, 0},
        {"integer value, base 32", "12vw",  32, 1119, 3, 0},
        {"LLONG_MAX, base 10", "9223372036854775807",   10, LLONG_MAX, 19, 0},
        {"LLONG_MIN, base 10", "-9223372036854775808",  10, LLONG_MIN, 20, 0},

        /* Error conditions */

        {"Invalid base", "123 ",         37,           0,  0, 0},
        {"Overflow",     "9223372036854775808", 10,  LLONG_MAX, 0, ERANGE},
        {"Underflow",    "-9223372036854775809",10,  LLONG_MIN, 0, ERANGE},

        /* End */

        {0, 0, 0, 0}
    };
    for (i = 0; tests[i].name; ++i)
    {
        errno = 0;
        value = strtoll(tests[i].nptr, &endptr, tests[i].base);
        if (value != tests[i].expected)
            FAILED(tests[i].name);
        if (endptr != (tests[i].nptr + tests[i].endptr))
            FAILED(tests[i].name);
        if (errno != tests[i].error)
            FAILED(tests[i].name);
    }
  END_RUN(19017)
END_TESTCASE(19017)

BEGIN_TESTCASE(19018, "strtoul")
  BEGIN_SETUP(19018)
    DEP(4000);
    errno = 0;
  END_SETUP(19018)
  BEGIN_RUN(19018)
    int i;
    unsigned long value;
    char *endptr;
    struct {
        const char*   name;
        const char*   nptr;
        int           base;
        unsigned long expected;
        int           endptr;
        int           error;
    } tests[] = {
        /* Normal conversion */

        {"integer value, base 0",  "12ab",          0,          12,  2, 0},
        {"integer value, base 8",  "0128",          8,          10,  3, 0},
        {"integer value, base 10", "12ab",         10,          12,  2, 0},
        {"integer value, base 16", "0xabg",        16,         171,  4, 0},
        {"integer value, base 32", "12vw",         32,        1119,  3, 0},
        {"ULONG_MAX, base 10",     "4294967295",   10,  ULONG_MAX,  10, 0},

        /* Error conditions */

        {"Invalid base", "123 ",        37,          0, 0, 0},
        {"Overflow",     "4294967296",  10,  ULONG_MAX, 0, ERANGE},

        /* End */

        {0, 0, 0, 0}
    };
    for (i = 0; tests[i].name; ++i)
    {
        errno = 0;
        value = strtoul(tests[i].nptr, &endptr, tests[i].base);
        if (value != tests[i].expected)
            FAILED(tests[i].name);
        if (endptr != (tests[i].nptr + tests[i].endptr))
            FAILED(tests[i].name);
        if (errno != tests[i].error)
            FAILED(tests[i].name);
    }
  END_RUN(19018)
END_TESTCASE(19018)

BEGIN_TESTCASE(19019, "strtoull")
  BEGIN_SETUP(19019)
    DEP(4000);
    errno = 0;
  END_SETUP(19019)
  BEGIN_RUN(19019)
    int i;
    unsigned __longlong value;
    char *endptr;
    struct {
        const char*         name;
        const char*         nptr;
        int                 base;
        unsigned __longlong expected;
        int                 endptr;
        int                 error;
    } tests[] = {
        /* Normal conversion */

        {"integer value, base 0",  "12ab",               0,         12,  2, 0},
        {"integer value, base 8",  "0128",               8,         10,  3, 0},
        {"integer value, base 10", "12ab",              10,         12,  2, 0},
        {"integer value, base 16", "0xabg",             16,        171,  4, 0},
        {"integer value, base 32", "12vw",              32,       1119,  3, 0},
        {"ULLONG_MAX, base 10", "18446744073709551615", 10, ULLONG_MAX, 20, 0},

        /* Error conditions */

        {"Invalid base", "123 ",                 37,          0, 0, 0},
        {"Overflow",     "18446744073709551616", 10, ULLONG_MAX, 0, ERANGE},

        /* End */

        {0, 0, 0, 0}
    };
    for (i = 0; tests[i].name; ++i)
    {
        errno = 0;
        value = strtoull(tests[i].nptr, &endptr, tests[i].base);
        if (value != tests[i].expected)
            FAILED(tests[i].name);
        if (endptr != (tests[i].nptr + tests[i].endptr))
            FAILED(tests[i].name);
        if (errno != tests[i].error)
            FAILED(tests[i].name);
    }
  END_RUN(19019)
END_TESTCASE(19019)

BEGIN_TESTCASE(19020, "rand")
  BEGIN_RUN(19020)
    /* Default sequence (seed = 1) should be 32422, 12519, 25748, ... */
    if ((rand() != 32422) || (rand() != 12519) || (rand() != 25748))
        FAILED("Wrong sequence");
  END_RUN(19020)
END_TESTCASE(19020)

BEGIN_TESTCASE(19021, "srand")
  BEGIN_SETUP(19021)
    DEP(19020);
  END_SETUP(19021)
  BEGIN_RUN(19021)
    /* Sequence should be 19731, 19280, 8521, ... */
    srand(2);
    if ((rand() != 19731) || (rand() != 19280) || (rand() != 8521))
        FAILED("Wrong sequence");
  END_RUN(19021)
END_TESTCASE(19021)

void
test_stdlib(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(19000));
    TestSuiteAppend(ts, TESTCASE(19001));
    TestSuiteAppend(ts, TESTCASE(19002));
    TestSuiteAppend(ts, TESTCASE(19003));
    TestSuiteAppend(ts, TESTCASE(19004));
    TestSuiteAppend(ts, TESTCASE(19005));
    TestSuiteAppend(ts, TESTCASE(19006));
    TestSuiteAppend(ts, TESTCASE(19007));
    TestSuiteAppend(ts, TESTCASE(19008));
    TestSuiteAppend(ts, TESTCASE(19009));
    TestSuiteAppend(ts, TESTCASE(19010));
    TestSuiteAppend(ts, TESTCASE(19011));
    TestSuiteAppend(ts, TESTCASE(19012));
    TestSuiteAppend(ts, TESTCASE(19013));
    TestSuiteAppend(ts, TESTCASE(19014));
    TestSuiteAppend(ts, TESTCASE(19015));
    TestSuiteAppend(ts, TESTCASE(19016));
    TestSuiteAppend(ts, TESTCASE(19017));
    TestSuiteAppend(ts, TESTCASE(19018));
    TestSuiteAppend(ts, TESTCASE(19019));
    TestSuiteAppend(ts, TESTCASE(19020));
    TestSuiteAppend(ts, TESTCASE(19021));
}

/* vi: set ai ts=4 expandtab: */

