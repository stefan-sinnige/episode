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

#include <math.h>
#include <fenv.h>
#include <float.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h> // uint32_t
#include <stdio.h>  // sprintf
#include <TestSuite.h>

#ifdef _MSC_VER
#pragma warning(disable:4100 4127 4146 4244 4305)
#endif

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
        ++s1, ++s2;
    return (*s1 == *s2);
}

typedef union
{
    uint32_t x;
    float f;
} __ieee_32__;

typedef union
{
    uint64_t x;
    struct {
#if defined(_MSC_VER)
        uint32_t lx;
        uint32_t hx;
#else
        uint32_t hx;
        uint32_t lx;
#endif
    } highlow;
    double d;
} __ieee_64__;

#define TESTD(func,value)                                               \
    sprintf(buf, "%10.5E", d);                                          \
    if (errno != 0)                                                     \
        FAILED("not working on " #func ": should not have set errno");  \
    if (!strequal(buf, #value))                                         \
        FAILED("not working on " #func ": returned wrong value");

#define TESTE(func,value)                                               \
    sprintf(buf, "%10.5E", e);                                          \
    if (errno != 0)                                                     \
        FAILED("not working on " #func ": should not have set errno");  \
    if (!strequal(buf, #value))                                         \
        FAILED("not working on " #func ": returned wrong value");

#define TESTI(func, value)                                              \
    if (i != value)                                                     \
        FAILED("not working on " #func ": returned wrong value");

#define TESTLI(func, value)                                             \
    if (li != value)                                                    \
        FAILED("not working on " #func ": returned wrong value");

#define TESTLLI(func, value)                                            \
    if (lli != value)                                                   \
        FAILED("not working on " #func ": returned wrong value");

#define TESTNAN(func)                                                   \
    if (!isnan(d))                                                      \
        FAILED("not working on " #func ": should return NaN");

#define TESTPINF(func)                                                  \
    if (!isinf(d) || signbit(d))                                        \
        FAILED("not working on " #func ": should return +infinity");

#define TESTNINF(func)                                                  \
    if (!isinf(d) || !signbit(d))                                       \
        FAILED("not working on " #func ": should return -infinity");

#define TESTPHUGEVAL(func) TESTPINF(func)

#define TESTNHUGEVAL(func) TESTNINF(func)

#define TESTNOERROR(func)                                               \
    if (errno != 0)                                                     \
        FAILED("not working on " #func ": should have set errno");

#define TESTEDOM(func)                                                  \
    if (errno != EDOM)                                                  \
        FAILED("not working on " #func ": should have set errno to EDOM");

#define TESTERANGE(func)                                                \
    if (errno != ERANGE)                                                \
        FAILED("not working on " #func ": should have set errno to ERANGE");

BEGIN_TESTCASE(11000, "FLT_EVAL_METHOD")
  BEGIN_RUN(11000)
    if (FLT_EVAL_METHOD != 0) 
        FAILED("Should be 0")
  END_RUN(11000)
END_TESTCASE(11000)

BEGIN_TESTCASE(11001, "float_t")
  BEGIN_RUN(11001)
    if (sizeof(float_t) != sizeof(float)) 
        FAILED("should be equal to \"float\"")
  END_RUN(11001)
END_TESTCASE(11001)

BEGIN_TESTCASE(11002, "double_t")
  BEGIN_RUN(11002)
    if (sizeof(double_t) != sizeof(double)) 
        FAILED("should be equal to \"double\"")
  END_RUN(11002)
END_TESTCASE(11002)

BEGIN_TESTCASE(11003, "HUGE_VAL")
  BEGIN_RUN(11003)
    __ieee_64__ ieee64;
    char buf[20];
    ieee64.d = HUGE_VAL;
    sprintf(buf, "0x%08lX%08lX", ieee64.highlow.hx, ieee64.highlow.lx);
    if (!strequal(buf, "0x7FF0000000000000")) 
        FAILED("Wrong value");
  END_RUN(11003)
END_TESTCASE(11003)

BEGIN_TESTCASE(11004, "HUGE_VALF")
  BEGIN_RUN(11004)
    __ieee_32__ ieee32;
    char buf[20];
    ieee32.f = HUGE_VALF;
    sprintf(buf, "0x%lX", ieee32.x);
    if (!strequal(buf, "0x7F800000")) 
        FAILED("Wrong value");
  END_RUN(11004)
END_TESTCASE(11004)

BEGIN_TESTCASE(11005, "HUGE_VALL")
  BEGIN_RUN(11005)
    __ieee_64__ ieee64;
    char buf[20];
    ieee64.d = HUGE_VALL;
    sprintf(buf, "0x%08lX%08lX", ieee64.highlow.hx, ieee64.highlow.lx);
    if (!strequal(buf, "0x7FF0000000000000")) 
        FAILED("Wrong value");
  END_RUN(11005)
END_TESTCASE(11005)

BEGIN_TESTCASE(11006, "INFINITY")
  BEGIN_RUN(11006)
    __ieee_32__ ieee32;
    __ieee_64__ ieee64;
    char buf[20];
    ieee32.f = INFINITY;
    sprintf(buf, "0x%08lX", ieee32.x);
    if (!strequal(buf, "0x7F800000")) 
        FAILED("Wrong value for infinity [float]");
    ieee64.d = INFINITY;
    sprintf(buf, "0x%08lX%08lX", ieee64.highlow.hx, ieee64.highlow.lx);
    if (!strequal(buf, "0x7FF0000000000000")) 
        FAILED("Wrong value for infinity [double]");
  END_RUN(11006)
END_TESTCASE(11006)

BEGIN_TESTCASE(11007, "NAN")
  BEGIN_RUN(11007)
    __ieee_32__ ieee32;
    __ieee_64__ ieee64;
    char buf[20];
    ieee32.f = NAN;
    sprintf(buf, "0x%08lX", ieee32.x);
    if (!strequal(buf, "0x7FFFFFFF")) 
        FAILED("Wrong value for NaN [float]");
    ieee64.d = NAN;
    sprintf(buf, "0x%08lX%08lX", ieee64.highlow.hx, ieee64.highlow.lx);
    if (!strequal(buf, "0x7FFFFFFFE0000000")) 
        FAILED("Wrong value for NaN [double]");
  END_RUN(11007)
END_TESTCASE(11007)

BEGIN_TESTCASE(11008, "FP_ILOGB")
  BEGIN_RUN(11008)
    if (FP_ILOGB0 != INT_MIN) 
        FAILED("Wrong value");
  END_RUN(11008)
END_TESTCASE(11008)

BEGIN_TESTCASE(11009, "FP_ILOGBNAN")
  BEGIN_RUN(11009)
    if (FP_ILOGBNAN != INT_MAX) 
        FAILED("Wrong value");
  END_RUN(11009)
END_TESTCASE(11009)

BEGIN_TESTCASE(11010, "MATH_ERRNO")
  BEGIN_RUN(11010)
    if (MATH_ERRNO != 1) 
        FAILED("Wrong value");
  END_RUN(11010)
END_TESTCASE(11010)

BEGIN_TESTCASE(11011, "MATH_ERREXCEPT")
  BEGIN_RUN(11011)
    if (MATH_ERREXCEPT != 2) 
        FAILED("Wrong value");
  END_RUN(11011)
END_TESTCASE(11011)

BEGIN_TESTCASE(11012, "math_errhandling ")
  BEGIN_RUN(11012)
    if (math_errhandling != MATH_ERRNO) 
        FAILED("Wrong value");
  END_RUN(11012)
END_TESTCASE(11012)

BEGIN_TESTCASE(11013, "fpclassify [float]")
  BEGIN_RUN(11013)
    if (fpclassify((float)NAN) != FP_NAN) 
        FAILED("not working with NAN\n");
    if (fpclassify((float)INFINITY) != FP_INFINITE) 
        FAILED("not working with INFINITE");
    if (fpclassify(0.0f) != FP_ZERO) 
        FAILED("not working with 0.0f");
    if (fpclassify(5.2f) != FP_NORMAL) 
        FAILED("not working with normal value");
  END_RUN(11013)
END_TESTCASE(11013)
    
BEGIN_TESTCASE(11014, "fpclassify [double]")
  BEGIN_RUN(11014)
    if (fpclassify((double)NAN) != FP_NAN) 
        FAILED("not working with NAN");
    if (fpclassify((double)INFINITY) != FP_INFINITE) 
        FAILED("not working with INFINITE");
    if (fpclassify((double)0.0) != FP_ZERO) 
        FAILED("not working with 0.0");
    if (fpclassify((double)5.2) != FP_NORMAL) 
        FAILED("not working with normal value");
  END_RUN(11014)
END_TESTCASE(11014)
    
BEGIN_TESTCASE(11015, "isfinite")
  BEGIN_RUN(11015)
    if (isfinite(INFINITY)) 
        FAILED("not working on INFINITY");
    if (isfinite(NAN)) 
        FAILED("not working on NAN");
    if (!isfinite(1.5e2)) 
        FAILED("not working on a valid number");
  END_RUN(11015)
END_TESTCASE(11015)

BEGIN_TESTCASE(11016, "isinf")
  BEGIN_RUN(11016)
    if (!isinf(INFINITY)) 
        FAILED("not working on INFINITY");
    if (isinf(NAN)) 
        FAILED("not working on NAN");
    if (isinf(1.5e2)) 
        FAILED("not working on a valid number");
  END_RUN(11016)
END_TESTCASE(11016)

BEGIN_TESTCASE(11017, "isnan")
  BEGIN_RUN(11017)
    if (isnan(INFINITY)) 
        FAILED("not working on INFINITY");
    if (!isnan(NAN)) 
        FAILED("not working on NAN");
    if (isnan(1.5e2)) 
        FAILED("not working on a valid number");
  END_RUN(11017)
END_TESTCASE(11017)

BEGIN_TESTCASE(11018, "isnormal")
  BEGIN_RUN(11018)
    if (isnormal(INFINITY)) 
        FAILED("not working on INFINITY");
    if (isnormal(NAN)) 
        FAILED("not working on NAN");
    if (!isnormal(1.5e2)) 
        FAILED("not working on a valid number");
  END_RUN(11018)
END_TESTCASE(11018)

BEGIN_TESTCASE(11019, "signbit")
  BEGIN_RUN(11019)
    if (signbit(1.0f) != 0) 
        FAILED("not working on positive number");
    if (signbit(-1.0f) == 0) 
        FAILED("not working on negative number");
  END_RUN(11019)
END_TESTCASE(11019)

BEGIN_TESTCASE(11020, "acos")
  BEGIN_RUN(11020)
    double d;
    char buf[20];
    errno = 0;
    d = acos(5.0E-01);
    TESTD("acos", 1.04719E+00);
    errno = 0;
    d = acos(DBL_MIN);
    TESTD("acos(DBL_MIN)", 1.57079E+00);
    errno = 0;
    d = acos(INFINITY);
    TESTEDOM("acos(INFINITY)");
    TESTNAN( "acos(INFINITY)");
    errno = 0;
    d = acos(-2.0E+00);
    TESTEDOM("acos - domain error #1");
    TESTNAN( "acos - domain error #1");
    errno = 0;
    d = acos(2.0E+00);
    TESTEDOM("acos - domain error #2");
    TESTNAN( "acos - domain error #2");
    errno = 0;
    d = acos(NAN);
    TESTEDOM("acos(NAN)");
    TESTNAN( "acos(NAN)");
  END_RUN(11020)
END_TESTCASE(11020)

BEGIN_TESTCASE(11021, "asin")
  BEGIN_RUN(11021)
    double d;
    char buf[20];
    errno = 0;
    d = asin(5.0E-01);
    TESTD("asin", 5.23598E-01);
    errno = 0;
    d = asin(DBL_MIN); 
    TESTD("asin(DBL_MIN)", 2.22507E-308);
    errno = 0;
    d = asin(INFINITY);
    TESTEDOM("asin(INFINITY)");
    TESTNAN( "asin(INFINITY)");
    errno = 0;
    d = asin(-2.0E+00);
    TESTEDOM("asin - domain error #1");
    TESTNAN( "asin - domain error #1");
    errno = 0;
    d = asin(2.0E+00);
    TESTEDOM("asin - domain error #2");
    TESTNAN( "asin - domain error #2");
    errno = 0;
    d = asin(NAN);
    TESTEDOM("asin(NAN)");
    TESTNAN( "asin(NAN)");
  END_RUN(11021)
END_TESTCASE(11021)

BEGIN_TESTCASE(11022, "atan")
  BEGIN_RUN(11022)
    double d;
    char buf[20];
    errno = 0;
    d = atan(5.0E-01);
    TESTD("atan", 4.63647E-01);
    errno = 0;
    d = atan(DBL_MAX); 
    TESTD("atan(DBL_MAX)", 1.57079E+00);
    errno = 0;
    d = atan(DBL_MIN); 
    TESTD("atan(DBL_MIN)", 2.22507E-308);
    errno = 0;
    d = atan(INFINITY);
    TESTD("atan(INFINITY)", 1.57079E+00);
    errno = 0;
    d = atan(-INFINITY);
    TESTD("atan(-INFINITY)", -1.57079E+00);
    errno = 0;
    d = atan(NAN);
    TESTEDOM("atan(NAN) - domain error");
    TESTNAN( "atan(NAN) - domain error");
  END_RUN(11022)
END_TESTCASE(11022)

BEGIN_TESTCASE(11023, "atan2")
  BEGIN_RUN(11023)
    double d;
    char buf[20];
    errno = 0;
    d = atan2(1.00000E+00, 2.00000E+00);
    TESTD("atan2 #1", 4.63647E-01);
    errno = 0;
    d = atan2(0.00000E+00, 1.00000E+00);
    TESTD("atan2 #2", 0.00000E+00);
    errno = 0;
    d = atan2(1.00000E+00, 0.0);
    TESTEDOM("atan2(-,0)");
    TESTNAN( "atan2(-,0)");
    errno = 0;
    d = atan2(INFINITY, 2.00000E+00);
    TESTD("atan2(INFINITY,-)", 1.57079E+00);
    errno = 0;
    d = atan2(-INFINITY, 2.00000E+00);
    TESTD("atan2(-INFINITY,-)", -1.57079E+00);
    errno = 0;
    d = atan2(2.00000E+00, INFINITY);
    TESTD("atan2(-,INFINITY)", 0.00000E+00);
    errno = 0;
    d = atan2(2.00000E+00, -INFINITY);
    TESTD("atan2(-,-INFINITY)", 0.00000E+00);
    errno = 0;
    d = atan2(INFINITY, INFINITY);
    TESTEDOM("atan2(INFINITY,INFINITY)");
    TESTNAN( "atan2(INFINITY,INFINITY)");
    errno = 0;
    d = atan2(NAN, 0.0E+00);
    TESTEDOM("atan2(NAN,-)");
    TESTNAN( "atan2(NAN,-)");
    errno = 0;
    d = atan2(0.0E+00, NAN);
    TESTEDOM("atan2(-,NAN)");
    TESTNAN( "atan2(-,NAN)");
    errno = 0;
    d = atan2(NAN, NAN);
    TESTEDOM("atan2(NAN,NAN)");
    TESTNAN( "atan2(NAN,NAN)");
  END_RUN(11023)
END_TESTCASE(11023)

BEGIN_TESTCASE(11024, "cos")
  BEGIN_RUN(11024)
    double d;
    char buf[20];
    errno = 0;
    d = cos(5.0E-01);
    TESTD("cos", 8.77582E-01);
    errno = 0;
    d = cos(DBL_MAX);
    TESTERANGE("cos(DBL_MAX)");
    TESTNAN(   "cos(DBL_MAX)");
    errno = 0;
    d = cos(DBL_MIN);
    TESTD("cos(DBL_MIN)", 1.00000E+00);
    errno = 0;
    d = cos(INFINITY);
    TESTERANGE("cos(INFINITY)");
    TESTNAN(   "cos(INFINITY)");
    errno = 0;
    d = cos(NAN);
    TESTEDOM("cos(NAN)");
    TESTNAN( "cos(NAN)");
  END_RUN(11024)
END_TESTCASE(11024)

BEGIN_TESTCASE(11025, "sin")
  BEGIN_RUN(11025)
    double d;
    char buf[20];
    errno = 0;
    d = sin(5.0E-01);
    TESTD("sin", 4.79425E-01);
    errno = 0;
    d = sin(DBL_MAX);
    TESTERANGE("sin(DBL_MAX)");
    TESTNAN(   "sin(DBL_MAX)");
    errno = 0;
    d = sin(DBL_MIN);
    TESTD("sin(DBL_MIN)", 2.22507E-308);
    errno = 0;
    d = sin(INFINITY);
    TESTERANGE("sin(INFINITY)");
    TESTNAN(   "sin(INFINITY)");
    errno = 0;
    d = sin(NAN);
    TESTEDOM("sin(NAN)");
    TESTNAN( "sin(NAN)");
  END_RUN(11025)
END_TESTCASE(11025)

BEGIN_TESTCASE(11026, "tan")
  BEGIN_RUN(11026)
    double d;
    char buf[20];
    errno = 0;
    d = tan(5.0E-01);
    TESTD("tan", 5.46302E-01);
    errno = 0;
    d = tan(DBL_MAX);
    TESTERANGE("tan(DBL_MAX)");
    TESTNAN(   "tan(DBL_MAX)");
    errno = 0;
    d = tan(DBL_MIN);
    TESTD("tan(DBL_MIN)", 2.22507E-308);
    errno = 0;
    d = tan(INFINITY);
    TESTERANGE("tan(INFINITY)");
    TESTNAN(   "tan(INFINITY)");
    errno = 0;
    d = tan(1.57079632679489661923);
    TESTEDOM("tan(pi/2)");
    TESTNAN ("tan(pi/2)");
    errno = 0;
    d = tan(NAN);
    TESTEDOM("tan(NAN)");
    TESTNAN( "tan(NAN)");
  END_RUN(11026)
END_TESTCASE(11026)

BEGIN_TESTCASE(11027, "acosh")
  BEGIN_RUN(11027)
    double d;
    char buf[20];
    errno = 0;
    d = acosh(1.5E+00);
    TESTD("acosh", 9.62423E-01);
    errno = 0;
    d = acosh(DBL_MAX);
    TESTERANGE("acosh(DBL_MAX)");
    TESTNAN(   "acosh(DBL_MAX)");
    errno = 0;
    d = acosh(INFINITY);
    TESTNOERROR("acosh(INFINITY)");
    TESTPINF(   "acosh(INFINITY)");
    errno = 0;
    d = acosh(5.0E-01);
    TESTEDOM("acosh - domain error");
    TESTNAN( "acosh - domain error");
    errno = 0;
    d = acosh(NAN);
    TESTEDOM("acosh(NAN)");
    TESTNAN( "acosh(NAN)");
  END_RUN(11027)
END_TESTCASE(11027)

BEGIN_TESTCASE(11028, "asinh")
  BEGIN_RUN(11028)
    double d;
    char buf[20];
    errno = 0;
    d = asinh(1.5E+00);
    TESTD("asinh", 1.19476E+00);
    errno = 0;
    d = asinh(DBL_MAX);
    TESTERANGE("asinh(DBL_MAX)");
    TESTNAN(   "asinh(DBL_MAX)");
    errno = 0;
    d = asinh(DBL_MIN);
    TESTD("asinh(DBL_MIN)", 0.00000E+00);
    errno = 0;
    d = asinh(INFINITY);
    TESTPINF(   "asinh(INFINITY)");
    TESTNOERROR("asinh(INFINITY)");
    errno = 0;
    d = asinh(-INFINITY);
    TESTNINF(   "asinh(-INFINITY)");
    TESTNOERROR("asinh(-INFINITY)");
    errno = 0;
    d = asinh(NAN);
    TESTEDOM("asinh(NAN)");
    TESTNAN( "asinh(NAN)");
  END_RUN(11028)
END_TESTCASE(11028)

BEGIN_TESTCASE(11029, "atanh")
  BEGIN_RUN(11029)
    double d;
    char buf[20];
    errno = 0;
    d = atanh(0.5E+00);
    TESTD("atanh", 5.49306E-01);
    errno = 0;
    d = atanh(INFINITY);
    TESTEDOM("atanh(INFINITY)");
    TESTNAN( "atanh(INFINITY)");
    errno = 0;
    d = atanh(-2.0E+00);
    TESTEDOM("atanh - domain error #1");
    TESTNAN( "atanh - domain error #1");
    errno = 0;
    d = atanh(2.0E+00);
    TESTEDOM("atanh - domain error #2");
    TESTNAN( "atanh - domain error #2");
    errno = 0;
    d = atanh(-1.0E+00);
    TESTERANGE("atanh - range error #1");
    TESTNAN(   "atanh - range error #1");
    errno = 0;
    d = atanh(1.0E+00);
    TESTERANGE("atanh - range error #2");
    TESTNAN(   "atanh - range error #2");
    errno = 0;
    d = atanh(NAN);
    TESTEDOM("atanh(NAN)");
    TESTNAN( "atanh(NAN)");
  END_RUN(11029)
END_TESTCASE(11029)

BEGIN_TESTCASE(11030, "cosh")
  BEGIN_RUN(11030)
    double d;
    char buf[20];
    errno = 0;
    d = cosh(0.5E+00);
    TESTD("cosh", 1.12762E+00);
    errno = 0;
    d = cosh(DBL_MAX);
    TESTERANGE("cosh(DBL_MAX)");
    TESTNAN(   "cosh(DBL_MAX)");
    errno = 0;
    d = cosh(INFINITY);
    TESTNOERROR("cosh(INFINITY)");
    TESTPINF(   "cosh(INFINITY)");
    errno = 0;
    d = cosh(-INFINITY);
    TESTNOERROR("cosh(-INFINITY)");
    TESTPINF(   "cosh(-INFINITY)");
    errno = 0;
    d = cosh(1.0E+100);
    TESTERANGE("cosh - range error #1");
    TESTNAN(   "cosh - range error #1");
    errno = 0;
    d = cosh(-1.0E+100);
    TESTERANGE("cosh - range error #2");
    TESTNAN(   "cosh - range error #2");
    errno = 0;
    d = cosh(NAN);
    TESTEDOM("cosh(NAN)");
    TESTNAN( "cosh(NAN)");
  END_RUN(11030)
END_TESTCASE(11030)

BEGIN_TESTCASE(11031, "sinh")
  BEGIN_RUN(11031)
    double d;
    char buf[20];
    errno = 0;
    d = sinh(0.5E+00);
    TESTD("sinh", 5.21095E-01);
    errno = 0;
    d = sinh(DBL_MAX);
    TESTERANGE("sinh(DBL_MAX)");
    TESTNAN(   "sinh(DBL_MAX)");
    errno = 0;
    d = sinh(INFINITY);
    TESTNOERROR("sinh(INFINITY)");
    TESTPINF(   "sinh(INFINITY)");
    errno = 0;
    d = sinh(-INFINITY);
    TESTNOERROR("sinh(-INFINITY)");
    TESTNINF(   "sinh(-INFINITY)");
    errno = 0;
    d = sinh(1.0E+100);
    TESTERANGE("sinh - range error #1");
    TESTNAN(   "sinh - range error #1");
    errno = 0;
    d = sinh(-1.0E+100);
    TESTERANGE("sinh - range error #2");
    TESTNAN(   "sinh - range error #2");
    errno = 0;
    d = sinh(NAN);
    TESTEDOM("sinh(NAN)");
    TESTNAN( "sinh(NAN)");
  END_RUN(11031)
END_TESTCASE(11031)

BEGIN_TESTCASE(11032, "tanh")
  BEGIN_RUN(11032)
    double d;
    char buf[20];
    errno = 0;
    d = tanh(0.5E+00);
    TESTD("tanh", 4.62117E-01);
    errno = 0;
    d = tanh( DBL_MAX);
    TESTERANGE("tanh(DBL_MAX)");
    TESTNAN(   "tanh(DBL_MAX)");
    errno = 0;
    d = tanh(INFINITY);
    TESTD("tanh(INFINITY)", 1.00000E+00);
    errno = 0;
    d = tanh(-INFINITY);
    TESTD("tanh(-INFINITY)", -1.00000E+00);
    errno = 0;
    d = tanh(NAN);
    TESTEDOM("tanh(NAN)");
    TESTNAN( "tanh(NAN)");
  END_RUN(11032)
END_TESTCASE(11032)

BEGIN_TESTCASE(11033, "exp")
  BEGIN_RUN(11033)
    double d;
    char buf[20];
    errno = 0;
    d = exp(0.5E+00);
    TESTD("exp", 1.64872E+00);
    errno = 0;
    d = exp(DBL_MAX);
    TESTERANGE("exp(DBL_MAX)");
    TESTNAN(   "exp(DBL_MAX)");
    errno = 0;
    d = exp(-DBL_MAX);
    TESTERANGE("exp(-DBL_MAX)");
    TESTNAN(   "exp(-DBL_MAX)");
    errno = 0;
    d = exp(INFINITY);
    TESTNOERROR("exp(INFINITY)");
    TESTPINF(   "exp(INFINITY)");
    errno = 0;
    d = exp(-INFINITY);
    TESTD("exp(-INFINITY)", 0.00000E+00);
    errno = 0;
    d = exp(NAN);
    TESTEDOM("exp(NAN)");
    TESTNAN( "exp(NAN)");
  END_RUN(11033)
END_TESTCASE(11033)

BEGIN_TESTCASE(11034, "exp2")
  BEGIN_RUN(11034)
    double d;
    char buf[20];
    errno = 0;
    d = exp2(0.5E+00);
    TESTD("exp2", 1.41421E+00);
    errno = 0;
    d = exp2(DBL_MAX);
    TESTERANGE("exp2(DBL_MAX)");
    TESTNAN(   "exp2(DBL_MAX)");
    errno = 0;
    d = exp2(-DBL_MAX);
    TESTERANGE("exp2(-DBL_MAX)");
    TESTNAN(   "exp2(-DBL_MAX)");
    errno = 0;
    d = exp2(INFINITY);
    TESTNOERROR("exp2(INFINITY)");
    TESTPINF(   "exp2(INFINITY)");
    errno = 0;
    d = exp2(-INFINITY);
    TESTD("exp2(-INFINITY)", 0.00000E+00);
    errno = 0;
    d = exp2(NAN);
    TESTEDOM("exp2(NAN)");
    TESTNAN( "exp2(NAN)");
  END_RUN(11034)
END_TESTCASE(11034)

BEGIN_TESTCASE(11035, "expm1")
  BEGIN_RUN(11035)
    double d;
    char buf[20];
    errno = 0;
    d = expm1(0.5E+00);
    TESTD("expm1", 6.48721E-01);
    errno = 0;
    d = expm1(DBL_MAX);
    TESTERANGE("expm1(DBL_MAX)");
    TESTNAN(   "expm1(DBL_MAX)");
    errno = 0;
    d = expm1(-DBL_MAX);
    TESTERANGE("expm1(-DBL_MAX)");
    TESTNAN(   "expm1(-DBL_MAX)");
    errno = 0;
    d = expm1(INFINITY);
    TESTNOERROR("expm1(INFINITY)");
    TESTPINF(   "expm1(INFINITY)");
    errno = 0;
    d = expm1(-INFINITY);
    TESTD("expm1(-INFINITY)", -1.00000E+00);
    errno = 0;
    d = expm1(NAN);
    TESTEDOM("expm1(NAN)");
    TESTNAN( "expm1(NAN)");
  END_RUN(11035)
END_TESTCASE(11035)

BEGIN_TESTCASE(11036, "frexp")
  BEGIN_RUN(11036)
    double d;
    int i;
    char buf[20];
    errno = 0;
    d = frexp(12.8, &i);
    TESTD("frexp(12.8) - mantisse", 8.00000E-01);
    TESTI("frexp(12.8) - exponent", 4);
    errno = 0;
    d = frexp(0.0, &i);
    TESTD("frexp(0.0) - mantisse", 0.00000E+00);
    TESTI("frexp(0.0) - exponent", 0);
    errno = 0;
    d = frexp(INFINITY, &i);
    TESTEDOM("frexp(INFINITY)");
    TESTNAN( "frexp(INFINITY)");
    errno = 0;
    d = frexp(NAN, &i);
    TESTEDOM("frexp(NAN)");
    TESTNAN( "frexp(NAN)");
  END_RUN(11036)
END_TESTCASE(11036)

BEGIN_TESTCASE(11037, "ilogb")
  BEGIN_RUN(11037)
    int i;
    errno = 0;
    i = ilogb(5.0E-05);
    TESTI("ilogb", -15);
    errno = 0;
    i = ilogb(0.0);
    TESTI("ilogb", FP_ILOGB0);
    TESTERANGE("ilogb - range error");
    errno = 0;
    i = ilogb(INFINITY);
    TESTI("ilogb(INFINITY)", INT_MAX);
    errno = 0;
    i = ilogb(NAN);
    TESTI("ilogb(NAN)", FP_ILOGBNAN);
  END_RUN(11037)
END_TESTCASE(11037)

BEGIN_TESTCASE(11038, "ldexp")
  BEGIN_RUN(11038)
    double d;
    char buf[20];
    errno = 0;
    d = ldexp(0.8, 4);
    TESTD("ldexp", 1.28000E+01);
    errno = 0;
    d = ldexp(2.0, INT_MAX);
    TESTERANGE("ldexp(x,INT_MAX)");
    TESTNAN(   "ldexp(x,INT_MAX)");
    errno = 0;
    d = ldexp(INFINITY,2);
    TESTNOERROR("ldexp(INFINITY,x)");
    TESTPINF(   "ldexp(INFINITY,x)");
    errno = 0;
    d = ldexp(-INFINITY,2);
    TESTNOERROR("ldexp(-INFINITY,x)");
    TESTNINF(   "ldexp(-INFINITY,x)");
    errno = 0;
    d = ldexp(1.0, 2000);
    TESTERANGE("ldexp - range error");
    TESTNAN(   "ldexp - range error");
    errno = 0;
    d = ldexp(NAN,2);
    TESTEDOM("ldexp(NAN)");
    TESTNAN( "ldexp(NAN)");
  END_RUN(11038)
END_TESTCASE(11038)

BEGIN_TESTCASE(11039, "log")
  BEGIN_RUN(11039)
    double d;
    char buf[20];
    errno = 0;
    d = log(2.0E+00);
    TESTD("log", 6.93147E-01);
    errno = 0;
    d = log(DBL_MAX);
    TESTD("log(DBL_MAX)", 7.09782E+02);
    errno = 0;
    d = log(INFINITY);
    TESTNOERROR("log(INFINITY)");
    TESTPINF(   "log(INFINITY)");
    errno = 0;
    d = log(-2.0E+00);
    TESTEDOM("log - domain error");
    TESTNAN( "log - domain error)");
    errno = 0;
    d = log(0.0);
    TESTERANGE("log - range error");
    TESTNAN(   "log - range error");
    errno = 0;
    d = log(NAN);
    TESTEDOM("log(NAN)");
    TESTNAN( "log(NAN)");
  END_RUN(11039)
END_TESTCASE(11039)

BEGIN_TESTCASE(11040, "log10")
  BEGIN_RUN(11040)
    double d;
    char buf[20];
    errno = 0;
    d = log10(2.0E+00);
    TESTD("log10", 3.01029E-01);
    errno = 0;
    d = log10(INFINITY);
    TESTNOERROR("log10(INFINITY)");
    TESTPINF(   "log10(INFINITY)");
    errno = 0;
    d = log10(-2.0E+00);
    TESTEDOM("log10 - domain error");
    TESTNAN( "log10 - domain error");
    errno = 0;
    d = log10(0.0);
    TESTERANGE("log10 - range error");
    TESTNAN(   "log10 - range error");
    errno = 0;
    d = log10(NAN);
    TESTEDOM("log10(NAN)");
    TESTNAN( "log10(NAN)");
  END_RUN(11040)
END_TESTCASE(11040)

BEGIN_TESTCASE(11041, "log1p")
  BEGIN_RUN(11041)
    double d;
    char buf[20];
    errno = 0;
    d = log1p(2.0E+00);
    TESTD("log1p", 1.09861E+00);
    errno = 0;
    d = log1p(INFINITY);
    TESTNOERROR("log1p(INFINITY)");
    TESTPINF(   "log1p(INFINITY)");
    errno = 0;
    d = log1p(-2.0E+00);
    TESTEDOM("log1p - domain error");
    TESTNAN( "log1p - domain error");
    errno = 0;
    d = log1p(-1.0);
    TESTERANGE("log1p - range error");
    TESTNAN(   "log1p - range error");
    errno = 0;
    d = log1p(NAN);
    TESTEDOM("log1p(NAN)");
    TESTNAN( "log1p(NAN)");
  END_RUN(11041)
END_TESTCASE(11041)

BEGIN_TESTCASE(11042, "log2")
  BEGIN_RUN(11042)
    double d;
    char buf[20];
    errno = 0;
    d = log2(1024.0);
    TESTD("log2", 1.00000E+01);
    errno = 0;
    d = log2(INFINITY);
    TESTNOERROR("log2(INFINITY)");
    TESTPINF(   "log2(INFINITY)");
    errno = 0;
    d = log2(-2.0E+00);
    TESTEDOM("log2 - domain error");
    TESTNAN( "log2 - domain error (not nan)");
    errno = 0;
    d = log2(0.0);
    TESTERANGE("log2 - range error");
    TESTNAN(   "log2 - range error (not infinity)");
    errno = 0;
    d = log2(NAN);
    TESTEDOM("log2(NAN)");
    TESTNAN( "log2(NAN)");
  END_RUN(11042)
END_TESTCASE(11042)

BEGIN_TESTCASE(11043, "logb")
  BEGIN_RUN(11043)
    double d;
    char buf[20];
    errno = 0;
    d = logb(5.0E-05);
    TESTD("logb", -1.50000E+01);
    errno = 0;
    d = logb(INFINITY);
    TESTEDOM("logb(INFINITY)");
    TESTNAN( "logb(INFINITY)");
    errno = 0;
    d = logb(0.0);
    TESTEDOM("logb - domain error");
    TESTNAN( "logb - domain error (not nan)");
    errno = 0;
    d = logb(NAN);
    TESTEDOM("logb(NAN)");
    TESTNAN( "logb(NAN)");
  END_RUN(11043)
END_TESTCASE(11043)

BEGIN_TESTCASE(11044, "modf")
  BEGIN_RUN(11044)
    double d, e;
    char buf[20];
    errno = 0;
    d = modf(2.08172E+00, &e);
    TESTD("modf - fractional", 8.17199E-02);
    TESTE("modf - integral",   2.00000E+00);
    errno = 0;
    d = modf(INFINITY, &e);
    TESTEDOM("modf(INFINITY)");
    TESTNAN( "modf(INFINITY)");
    errno = 0;
    d = modf(NAN, &e);
    TESTEDOM("modf(NAN)");
    TESTNAN( "modf(NAN)");
  END_RUN(11044)
END_TESTCASE(11044)

BEGIN_TESTCASE(11045, "scalbn")
  BEGIN_RUN(11045)
    double d;
    char buf[20];
    errno = 0;
    d = scalbn(1.024E+03, 5);
    TESTD("scalbn", 3.27680E+04);
    errno = 0;
    d = scalbn(0.0, 5);
    TESTD("scalbn(0,5)", 0.00000E+00);
    errno = 0;
    d = scalbn(DBL_MAX, 1);
    TESTERANGE("scalbn(DBL_MAX,1)");
    TESTNAN(   "scalbn(DBL_MAX,1)");
    errno = 0;
    d = scalbn(INFINITY, 1);
    TESTEDOM("scalbn(INFINITY,1)");
    TESTNAN( "scalbn(INFINITY,1)");
    errno = 0;
    d = scalbn(NAN, 1);
    TESTEDOM("scalbn(NAN, 1)");
    TESTNAN( "scalbn(NAN, 1)");
  END_RUN(11045)
END_TESTCASE(11045)

BEGIN_TESTCASE(11046, "scalbln")
  BEGIN_RUN(11046)
    /* not supported */
  END_RUN(11046)
END_TESTCASE(11046)

BEGIN_TESTCASE(11047, "cbrt")
  BEGIN_RUN(11047)
    double d;
    char buf[20];
    errno = 0;
    d = cbrt(27.0);
    TESTD("cbrt", 3.00000E+00);
    errno = 0;
    d = cbrt(INFINITY);
    TESTNOERROR("cbrt(INFINITY)");
    TESTPINF(   "cbrt(INFINITY)");
    errno = 0;
    d = cbrt(-INFINITY);
    TESTEDOM("cbrt(-INFINITY)");
    TESTNAN( "cbrt(-INFINITY)");
    errno = 0;
    d = cbrt(NAN);
    TESTEDOM("cbrt(NAN)");
    TESTNAN( "cbrt(NAN)");
  END_RUN(11047)
END_TESTCASE(11047)

BEGIN_TESTCASE(11048, "fabs")
  BEGIN_RUN(11048)
    double d;
    char buf[20];
    errno = 0;
    d = fabs(2.0);
    TESTD("fabs(x) | x > 0", 2.00000E+00);
    errno = 0;
    d = fabs(-2.0);
    TESTD("fabs(x) | x < 0", 2.00000E+00);
    errno = 0;
    d = fabs(INFINITY);
    TESTNOERROR("fabs(INFINITY)");
    TESTPINF(   "fabs(INFINITY)");
    errno = 0;
    d = fabs(-INFINITY);
    TESTNOERROR("fabs(-INFINITY)");
    TESTPINF(   "fabs(-INFINITY)");
    errno = 0;
    d = fabs(NAN);
    TESTEDOM("fabs(NAN)");
    TESTNAN( "fabs(NAN)");
  END_RUN(11048)
END_TESTCASE(11048)

BEGIN_TESTCASE(11049, "hypot")
  BEGIN_RUN(11049)
    double d;
    char buf[20];
    errno = 0;
    d = hypot(3.0, 4.0);
    TESTD("hypot", 5.00000E+00);
    errno = 0;
    d = hypot(DBL_MAX, 4.0);
    TESTERANGE("hypot(DBL_MAX,x)");
    TESTNAN(   "hypot(DBL_MAX,x)");
    errno = 0;
    d = hypot(INFINITY, 4.0);
    TESTNOERROR("hypot(INFINITY,x)");
    TESTPINF(   "hypot(INFINITY,x)");
    errno = 0;
    d = hypot(-INFINITY, 4.0);
    TESTNOERROR("hypot(-INFINITY,x)");
    TESTPINF(   "hypot(-INFINITY,x)");
    errno = 0;
    d = hypot(NAN, 4.0);
    TESTEDOM("hypot(NAN,x)");
    TESTNAN( "hypot(NAN,x)");
  END_RUN(11049)
END_TESTCASE(11049)

BEGIN_TESTCASE(11050, "pow")
  BEGIN_RUN(11050)
    double d;
    char buf[20];
    errno = 0;
    d = pow(3.0, 4.0);
    TESTD("pow", 8.10000E+01);
    errno = 0;
    d = pow(DBL_MAX,DBL_MAX);
    TESTERANGE("pow(DBL_MAX, DBL_MAX)");
    TESTNAN(   "pow(DBL_MAX, DBL_MAX)");
    errno = 0;
    d = pow(INFINITY,2.00000E+00);
    TESTNOERROR("pow(INFINITY,x) | x > 0");
    TESTPINF(   "pow(INFINITY,x) | x > 0");
    errno = 0;
    d = pow(-INFINITY,4.00000E+00);
    TESTNOERROR("pow(-INFINITY,x) | x > 0 AND x element of N AND x is even");
    TESTPINF(   "pow(-INFINITY,x) | x > 0 AND x element of N AND x is even");
    errno = 0;
    d = pow(-INFINITY,5.00000E+00);
    TESTNOERROR("pow(-INFINITY,x) | x > 0 AND x element of N AND x is odd");
    TESTNINF(   "pow(-INFINITY,x) | x > 0 AND x element of N AND x is odd");
    errno = 0;
    d = pow(-INFINITY,5.50000E+00);
    TESTEDOM("pow(-INFINITY,x) | x > 0 AND x not element of N");
    TESTNAN( "pow(-INFINITY,x) | x > 0 AND x not element of N");
    errno = 0;
    d = pow(INFINITY,-2.00000E+00);
    TESTD("pow(INFINITY,x) | x < 0", 0.00000E+00);
    errno = 0;
    d = pow(-INFINITY,-2.00000E+00);
    TESTD("pow(-INFINITY,x) | x < 0", 0.00000E+00);
    errno = 0;
    d = pow(INFINITY,0.00000E+00);
    TESTD("pow(INFINITY,0)", 1.00000E+00);
    errno = 0;
    d = pow(-INFINITY,0.00000E+00);
    TESTD("pow(-INFINITY,0)", 1.00000E+00);
    errno = 0;
    d = pow(INFINITY,INFINITY);
    TESTNOERROR("pow(INFINITY,INFINITY)");
    TESTPINF(   "pow(INFINITY,INFINITY)");
    errno = 0;
    d = pow(-INFINITY,INFINITY);
    TESTD("pow(-INFINITY,INFINITY)", 0.00000E+00);
    errno = 0;
    d = pow(INFINITY,-INFINITY);
    TESTD("pow(INFINITY,-INFINITY)", 0.00000E+00);
    errno = 0;
    d = pow(-INFINITY,-INFINITY);
    TESTD("pow(-INFINITY,-INFINITY)", 0.00000E+00);
    errno = 0;
    d = pow(-2.00000E+00,INFINITY);
    TESTEDOM("pow(x,INFINITY) | x < -1");
    TESTNAN( "pow(x,INFINITY) | x < -1");
    errno = 0;
    d = pow(-2.00000E+00,-INFINITY);
    TESTD("pow(x,-INFINITY) | x < -1", 0.00000E+00);
    errno = 0;
    d = pow(-5.00000E-01,INFINITY);
    TESTD("pow(x,INFINITY) | -1 < x < 0", 0.00000E+00);
    errno = 0;
    d = pow(-5.00000E-01,-INFINITY);
    TESTEDOM("pow(x,-INFINITY) | -1 < x < 0");
    TESTNAN( "pow(x,-INFINITY) | -1 < x < 0");
    errno = 0;
    d = pow(0.00000E+00,-INFINITY);
    TESTEDOM("pow(0,-INFINITY)");
    TESTNAN( "pow(0,-INFINITY)");
    errno = 0;
    d = pow(0.00000E+00,INFINITY);
    TESTD("pow(0,INFINITY)", 0.00000E+00);
    errno = 0;
    d = pow(5.00000E-01,INFINITY);
    TESTD("pow(x,INFINITY) | 0 < x < 1", 0.00000E+00);
    errno = 0;
    d = pow(5.00000E-01,-INFINITY);
    TESTNOERROR("pow(x,-INFINITY) | 0 < x < 1");
    TESTPINF(   "pow(x,-INFINITY) | 0 < x < 1");
    errno = 0;
    d = pow(1.00000E+00,INFINITY);
    TESTD("pow(1,INFINITY)", 1.00000E+00);
    errno = 0;
    d = pow(1.00000E+00,-INFINITY);
    TESTD("pow(1,-INFINITY)", 1.00000E+00);
    errno = 0;
    d = pow(2.00000E+00,INFINITY);
    TESTNOERROR("pow(x,INFINITY) | x > 1");
    TESTPINF(   "pow(x,INFINITY) | x > 1");
    errno = 0;
    d = pow(2.00000E+00,-INFINITY);
    TESTD("pow(x,-INFINITY) | x > 1", 0.00000E+00);
    errno = 0;
    d = pow(NAN,2.0);
    TESTEDOM("pow(NAN,x)");
    TESTNAN( "pow(NAN,x)");
    errno = 0;
    d = pow(2.0,NAN);
    TESTEDOM("pow(x,NAN)");
    TESTNAN( "pow(x,NAN)");
  END_RUN(11050)
END_TESTCASE(11050)

BEGIN_TESTCASE(11051, "sqrt")
  BEGIN_RUN(11051)
    double d;
    char buf[20];
    errno = 0;
    d = sqrt(3.30000E+01);
    TESTD("sqrt", 5.74456E+00);
    errno = 0;
    d = sqrt(DBL_MAX);
    TESTD("sqrt(DBL_MAX", 1.34078E+154);
    errno = 0;
    d = sqrt(INFINITY);
    TESTNOERROR("sqrt(INFINITY");
    TESTPINF(   "sqrt(INFINITY");
    errno = 0;
    d = sqrt(-INFINITY);
    TESTEDOM("sqrt(-INFINITY)");
    TESTNAN( "sqrt(-INFINITY)");
  END_RUN(11051)
END_TESTCASE(11051)

BEGIN_TESTCASE(11052, "erf")
  BEGIN_RUN(11052)
    /* not supported */
  END_RUN(11052)
END_TESTCASE(11052)

BEGIN_TESTCASE(11053, "erfc")
  BEGIN_RUN(11053)
    /* not supported */
  END_RUN(11053)
END_TESTCASE(11053)

BEGIN_TESTCASE(11054, "lgamma")
  BEGIN_RUN(11054)
    /* not supported */
  END_RUN(11054)
END_TESTCASE(11054)

BEGIN_TESTCASE(11055, "tgamma")
  BEGIN_RUN(11055)
    /* not supported */
  END_RUN(11055)
END_TESTCASE(11055)

BEGIN_TESTCASE(11056, "ceil")
  BEGIN_RUN(11056)
    double d;
    char buf[20];
    errno = 0;
    d = ceil(2.1);
    TESTD("ceil(x) | x > 0", 3.00000E+00);
    errno = 0;
    if ((d = ceil(32000000.5)) != 32000001) 
        FAILED("ceil(x) | x >>> 0 not functioning properly");
    errno = 0;
    if ((d = ceil(-32000000.5)) != -32000000 ) 
        FAILED("ceil(x) | x <<< 0 not functioning properly");
    errno = 0;
    d = ceil(-2.1);
    TESTD("ceil(x) | x < 0", -2.00000E+00);
    errno = 0;
    d = ceil(INFINITY);
    TESTNOERROR("ceil(INFINITY)");
    TESTPINF(   "ceil(INFINITY)");
    errno = 0;
    d = ceil(-INFINITY);
    TESTNOERROR("ceil(-INFINITY)");
    TESTNINF(   "ceil(-INFINITY)");
    errno = 0;
    d = ceil(NAN);
    TESTNOERROR("ceil(NAN)");
    TESTNAN(    "ceil(NAN)");
  END_RUN(11056)
END_TESTCASE(11056)

BEGIN_TESTCASE(11057, "floor")
  BEGIN_RUN(11057)
    double d;
    char buf[20];
    errno = 0;
    d = floor(2.9);
    TESTD("floor(x) | x > 0", 2.00000E+00);
    errno = 0;
    d = floor(-2.9);
    TESTD("floor(x) | x < 0", -3.00000E+00);
    errno = 0;
    if ((d = floor(32000000.5)) != 32000000) 
        FAILED("floor(x) | x >>> 0 not functioning properly");
    errno = 0;
    if ((d = floor(-32000000.5)) != -32000001 ) 
        FAILED("floor(x) | x <<< 0 not functioning properly");
    errno = 0;
    d = floor(INFINITY);
    TESTNOERROR("floor(INFINITY)");
    TESTPINF(   "floor(INFINITY)");
    errno = 0;
    d = floor(-INFINITY);
    TESTNOERROR("floor(-INFINITY)");
    TESTNINF(   "floor(-INFINITY)");
    errno = 0;
    d = floor(NAN);
    TESTNOERROR("floor(NAN)");
    TESTNAN(    "floor(NAN)");
  END_RUN(11057)
END_TESTCASE(11057)

BEGIN_TESTCASE(11058, "nearbyint")
  BEGIN_RUN(11058)
    double d;
    char buf[20];
    fesetround(FE_TONEAREST);
    errno = 0;
    d = nearbyint(2.1);
    TESTD("nearbyint(x) | x > 0 (#1)", 2.00000E+00);
    errno = 0;
    d = nearbyint(2.5);
    TESTD("nearbyint(x) | x > 0 (#2)", 2.00000E+00);
    errno = 0;
    d = nearbyint(2.9);
    TESTD("nearbyint(x) | x > 0 (#3)", 3.00000E+00);
    errno = 0;
    d = nearbyint(3.1);
    TESTD("nearbyint(x) | x > 0 (#4)", 3.00000E+00);
    errno = 0;
    d = nearbyint(3.5);
    TESTD("nearbyint(x) | x > 0 (#5)", 4.00000E+00);
    errno = 0;
    d = nearbyint(3.9);
    TESTD("nearbyint(x) | x > 0 (#6)", 4.00000E+00);
    errno = 0;
    d = nearbyint(-2.1);
    TESTD("nearbyint(x) | x < 0 (#1)", -2.00000E+00);
    errno = 0;
    d = nearbyint(-2.5);
    TESTD("nearbyint(x) | x < 0 (#2)", -2.00000E+00);
    errno = 0;
    d = nearbyint(-2.9);
    TESTD("nearbyint(x) | x < 0 (#3)", -3.00000E+00);
    errno = 0;
    d = nearbyint(-3.1);
    TESTD("nearbyint(x) | x < 0 (#4)", -3.00000E+00);
    errno = 0;
    d = nearbyint(-3.5);
    TESTD("nearbyint(x) | x < 0 (#5)", -4.00000E+00);
    errno = 0;
    d = nearbyint(-3.9);
    TESTD("nearbyint(x) | x < 0 (#6)", -4.00000E+00);
    errno = 0;
    if ((d = nearbyint(32000000.1)) != 32000000) 
        FAILED("nearbyint(x) | x >>> 0 (#1) not functioning properly");
    errno = 0;
    if ((d = nearbyint(32000000.5)) != 32000000) 
        FAILED("nearbyint(x) | x >>> 0 (#2) not functioning properly");
    errno = 0;
    if ((d = nearbyint(32000000.9)) != 32000001) 
        FAILED("nearbyint(x) | x >>> 0 (#3) not functioning properly");
    errno = 0;
    if ((d = nearbyint(32000001.1)) != 32000001) 
        FAILED("nearbyint(x) | x >>> 0 (#4) not functioning properly");
    errno = 0;
    if ((d = nearbyint(32000001.5)) != 32000002) 
        FAILED("nearbyint(x) | x >>> 0 (#5) not functioning properly");
    errno = 0;
    if ((d = nearbyint(32000001.9)) != 32000002) 
        FAILED("nearbyint(x) | x >>> 0 (#6) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000000.1)) != -32000000) 
        FAILED("nearbyint(x) | x <<< 0 (#1) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000000.5)) != -32000000) 
        FAILED("nearbyint(x) | x <<< 0 (#2) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000000.9)) != -32000001) 
        FAILED("nearbyint(x) | x <<< 0 (#3) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000001.1)) != -32000001) 
        FAILED("nearbyint(x) | x <<< 0 (#4) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000001.5)) != -32000002) 
        FAILED("nearbyint(x) | x <<< 0 (#5) not functioning properly");
    errno = 0;
    if ((d = nearbyint(-32000001.9)) != -32000002) 
        FAILED("nearbyint(x) | x <<< 0 (#6) not functioning properly");
    errno = 0;
    d = nearbyint(INFINITY);
    TESTNOERROR("nearbyint(INFINITY)");
    TESTPINF(   "nearbyint(INFINITY)");
    errno = 0;
    d = nearbyint(-INFINITY);
    TESTNOERROR("nearbyint(-INFINITY)");
    TESTNINF(   "nearbyint(-INFINITY)");
    errno = 0;
    d = nearbyint(NAN);
    TESTNOERROR("nearbyint(NAN)");
    TESTNAN(    "nearbyint(NAN)");
  END_RUN(11058)
END_TESTCASE(11058)
    
BEGIN_TESTCASE(11059, "rint")
  BEGIN_RUN(11059)
    /* Not supported */
  END_RUN(11059)
END_TESTCASE(11059)

BEGIN_TESTCASE(11060, "lrint")
  BEGIN_RUN(11060)
    long int li;
    errno = 0;
    li = lrint(4.3212E+02);
    TESTNOERROR("lrint(x)");
    TESTLI(     "lrint", 432);
    errno = 0;
    li = lrint(-2.147483648E+9);
    TESTNOERROR("lrint(x) | x = LONG_MIN");
    TESTLI(     "lrint(x) | x = LONG_MIN", -2147483648); /* gcc warning */
    errno = 0;
    li = lrint(-2.147483649E+9);
    TESTERANGE("lrint(x) | x < LONG_MIN");
    TESTLI(    "lrint(x) | x < LONG_MIN", 0);
    errno = 0;
    li = lrint(2.147483647E+9);
    TESTNOERROR("lrint(x) | x = LONG_MAX");
    TESTLI(     "lrint(x) | x = LONG_MAX", 2147483647);
    errno = 0;
    li = lrint(2.147483648E+9);
    TESTERANGE("lrint(x) | x > LONG_MAX");
    TESTLI(    "lrint(x) | x > LONG_MAX", 0);
    errno = 0;
    li = lrint(INFINITY);
    TESTERANGE("lrint(INFINITY)");
    TESTLI(    "lrint(INFINITY)", 0);
    errno = 0;
    li = lrint(NAN);
    TESTERANGE("lrint(NAN)");
    TESTLI(    "lrint(NAN)", 0);
  END_RUN(11060)
END_TESTCASE(11060)

BEGIN_TESTCASE(11061, "llrint")
  BEGIN_RUN(11061)
    __longlong lli;
    errno = 0;
    lli = llrint(4.3212E+02);
    TESTNOERROR("llrint(x)");
    TESTLLI(    "llrint", 432);
    errno = 0;
    lli = llrint(INFINITY);
    TESTERANGE("llrint(INFINITY)");
    TESTLLI(   "llrint(INFINITY)", 0);
    errno = 0;
    lli = llrint(NAN);
    TESTERANGE("llrint(NAN)");
    TESTLLI(   "llrint(NAN)", 0);
  END_RUN(11061)
END_TESTCASE(11061)

BEGIN_TESTCASE(11062, "round")
  BEGIN_RUN(11062)
    double d;
    char buf[20];
    errno = 0;
    d = round(4.3212E+02);
    TESTNOERROR("round(x)");
    TESTD(      "round", 4.32000E+02);
    errno = 0;
    d = round(-2.147483648E+9);
    TESTNOERROR("round(x) | x = INT_MIN");
    TESTD(      "round(x) | x = INT_MIN", -2.14748E+09);
    errno = 0;
    d = round(-2.147483649E+9);
    TESTNOERROR("round(x) | x < INT_MIN");
    TESTD(      "round(x) | x < INT_MIN", -2.14748E+09);
    errno = 0;
    d = round(2.147483647E+9);
    TESTNOERROR("round(x) | x = LONG_MAX");
    TESTD(      "round(x) | x = LONG_MAX", 2.14748E+09);
    errno = 0;
    d = round(2.147483648E+9);
    TESTNOERROR("round(x) | x > LONG_MAX");
    TESTD(      "round(x) | x > LONG_MAX", 2.14748E+09);
    errno = 0;
    d = round(INFINITY);
    TESTNOERROR("round(INFINITY)");
    TESTPINF("round(INFINITY)");
    errno = 0;
    d = round(NAN);
    TESTNOERROR("round(NAN)");
    TESTNAN("round(INFINITY)");
  END_RUN(11062)
END_TESTCASE(11062)

BEGIN_TESTCASE(11063, "lround")
  BEGIN_RUN(11063)
    long int li;
    errno = 0;
    li = lround(4.3212E+02);
    TESTNOERROR("lround(x)");
    TESTLI(     "lround", 432);
    errno = 0;
    li = lround(-2.147483648E+9);
    TESTNOERROR("lround(x) | x = LONG_MIN");
    TESTLI(     "lround(x) | x = LONG_MIN", -2147483648); /* gcc warning */
    errno = 0;
    li = lround(-2.147483649E+9);
    TESTERANGE("lround(x) | x < LONG_MIN");
    TESTLI(    "lround(x) | x < LONG_MIN", 0);
    errno = 0;
    li = lround(2.147483647E+9);
    TESTNOERROR("lround(x) | x = LONG_MAX");
    TESTLI(     "lround(x) | x = LONG_MAX", 2147483647);
    errno = 0;
    li = lround(2.147483648E+9);
    TESTERANGE("lround(x) | x > LONG_MAX");
    TESTLI(    "lround(x) | x > LONG_MAX", 0);
    errno = 0;
    li = lround(INFINITY);
    TESTERANGE("lround(INFINITY)");
    TESTLI(    "lround(INFINITY)", 0);
    errno = 0;
    li = lround(NAN);
    TESTERANGE("lround(NAN)");
    TESTLI(    "lround(NAN)", 0);
  END_RUN(11063)
END_TESTCASE(11063)

BEGIN_TESTCASE(11064, "llround")
  BEGIN_RUN(11064)
    __longlong lli;
    errno = 0;
    lli = llround(4.3212E+02);
    TESTNOERROR("llround(x)");
    TESTLLI(    "llround", 432);
    errno = 0;
    lli = llround(INFINITY);
    TESTERANGE("llround(INFINITY)");
    TESTLLI(   "llround(INFINITY)", 0);
    errno = 0;
    lli = llround(NAN);
    TESTERANGE("llround(NAN)");
    TESTLLI(   "llround(NAN)", 0);
  END_RUN(11064)
END_TESTCASE(11064)

BEGIN_TESTCASE(11065, "trunc")
  BEGIN_RUN(11065)
    double d;
    char buf[20];
    errno = 0;
    d = trunc(2.9);
    TESTD("trunc(x) | x > 0", 2.00000E+00);
    errno = 0;
    d = trunc(-2.9);
    TESTD("trunc(x) | x < 0", -2.00000E+00);
    errno = 0;
    if ((d = trunc(32000000.5)) != 32000000) 
        FAILED("trunc(x) | x >>> 0 not functioning properly");
    errno = 0;
    if ((d = trunc(-32000000.5)) != -32000000 ) 
        FAILED("trunc(x) | x <<< 0 not functioning properly");
    errno = 0;
    d = trunc(INFINITY);
    TESTNOERROR("trunc(INFINITY)");
    TESTPINF(   "trunc(INFINITY)");
    errno = 0;
    d = trunc(-INFINITY);
    TESTNOERROR("trunc(-INFINITY)");
    TESTNINF(   "trunc(-INFINITY)");
    errno = 0;
    d = trunc(NAN);
    TESTNOERROR("trunc(NAN)");
    TESTNAN(    "trunc(NAN)");
  END_RUN(11065)
END_TESTCASE(11065)

BEGIN_TESTCASE(11066, "fmod")
  BEGIN_RUN(11066)
    double d;
    char buf[20];
    errno = 0;
    d = fmod(9.0, 2.0);
    TESTD("fmod(9,2)", 1.00000E+00);
    errno = 0;
    d = fmod(INFINITY, 2.0);
    TESTEDOM("fmod(INFINITY,x)");
    TESTNAN( "fmod(INFINITY,x)");
    errno = 0;
    d = fmod(-INFINITY, 2.0);
    TESTEDOM("fmod(-INFINITY,x)");
    TESTNAN( "fmod(-INFINITY,x)");
    errno = 0;
    d = fmod(2.0, INFINITY);
    TESTD("fmod(x,INFINITY)", 2.00000E+00);
    errno = 0;
    d = fmod(2.0, -INFINITY);
    TESTD("fmod(x,-INFINITY)", 2.00000E+00);
    errno = 0;
    d = fmod(2.0,0.0);
    TESTEDOM("fmod(x,0.0)");
    TESTNAN( "fmod(x,0.0)");
  END_RUN(11066)
END_TESTCASE(11066)

BEGIN_TESTCASE(11067, "remainder")
  BEGIN_RUN(11067)
    double d;
    char buf[20];
    errno = 0;
    d = remainder(9.0, 5.0);
    TESTD("remainder(9,5)", -1.00000E+00);
    errno = 0;
    d = remainder(INFINITY, 2.0);
    TESTEDOM("remainder(INFINITY,x)");
    TESTNAN( "remainder(INFINITY,x)");
    errno = 0;
    d = remainder(-INFINITY, 2.0);
    TESTEDOM("remainder(-INFINITY,x)");
    TESTNAN( "remainder(-INFINITY,x)");
    errno = 0;
    d = remainder(2.0, INFINITY);
    TESTEDOM("remainder(x,INFINITY)");
    TESTNAN( "remainder(x,INFINITY)");
    errno = 0;
    d = remainder(2.0, -INFINITY);
    TESTEDOM("remainder(x,-INFINITY)");
    TESTNAN( "remainder(x,-INFINITY)");
    errno = 0;
    d = remainder(2.0,0.0);
    TESTEDOM("remainder(x,0.0)");
    TESTNAN( "remainder(x,0.0)");
  END_RUN(11067)
END_TESTCASE(11067)

BEGIN_TESTCASE(11068, "remquo")
  BEGIN_RUN(11068)
    int i;
    double d;
    char buf[20];
    errno = 0;
    d = remquo(9.0, 5.0, &i);
    TESTD("remquo(9,5)", -1.00000E+00);
    TESTI("remquo(9,5)", 2);
    errno = 0;
    d = remquo(INFINITY, 2.0,&i);
    TESTEDOM("remquo(INFINITY,x)");
    TESTNAN( "remquo(INFINITY,x)");
    errno = 0;
    d = remquo(-INFINITY, 2.0,&i);
    TESTEDOM("remquo(-INFINITY,x)");
    TESTNAN( "remquo(-INFINITY,x)");
    errno = 0;
    d = remquo(2.0, INFINITY,&i);
    TESTEDOM("remquo(x,INFINITY)");
    TESTNAN( "remquo(x,INFINITY)");
    errno = 0;
    d = remquo(2.0, -INFINITY,&i);
    TESTEDOM("remquo(x,-INFINITY)");
    TESTNAN( "remquo(x,-INFINITY)");
    errno = 0;
    d = remquo(2.0,0.0,&i);
    TESTEDOM("remquo(x,0.0)");
    TESTNAN( "remquo(x,0.0)");
  END_RUN(11068)
END_TESTCASE(11068)

BEGIN_TESTCASE(11069, "copysign")
  BEGIN_RUN(11069)
    double d;
    char buf[20];
    errno = 0;
    d = copysign(10.0, 1.0);
    TESTD("copysign(+x,+y)", 1.00000E+01);
    errno = 0;
    d = copysign(10.0, -1.0);
    TESTD("copysign(+x,-y)", -1.00000E+01);
    errno = 0;
    d = copysign(-10.0, 1.0);
    TESTD("copysign(-x,+y)", 1.00000E+01);
    errno = 0;
    d = copysign(-10.0, -1.0);
    TESTD("copysign(-x,-y)", -1.00000E+01);
    errno = 0;
    d = copysign(NAN, 1.0);
    TESTNAN("copysign(NaN,+y)");
    errno = 0;
    d = copysign(NAN, -1.0);
    TESTNAN("copysign(NaN,-y)");
    errno = 0;
    d = copysign(10.0, NAN);
    TESTD("copysign(x,NaN)", 1.00000E+01);
    errno = 0;
    d = copysign(10.0, -NAN);
    TESTD("copysign(x,-NaN)", -1.00000E+01);
  END_RUN(11069)
END_TESTCASE(11069)

BEGIN_TESTCASE(11070, "nan")
  BEGIN_RUN(11070)
    double d;
    errno = 0;
    d = nan("quiet");
    TESTNAN(nan("quiet"));
  END_RUN(11070)
END_TESTCASE(11070)

BEGIN_TESTCASE(11071, "nextafter")
  BEGIN_RUN(11071)
    double d;
    char buf[20];
    __ieee_64__ ieee64;
    errno = 0;
    d = nextafter(0.0, 1.0);
    TESTD("nextafter(0.0, 1.0)", 2.22507E-308);
    errno = 0;
    d = nextafter(nextafter(0.0, 1.0), -1.0);
    TESTD("nextafter(MIN_FLOAT, -1.0)", 0.00000E+00);
    errno = 0;
    d = nextafter(0.0, -1.0);
    TESTD("nextafter(0.0, -1.0)", -2.22507E-308);
    errno = 0;
    d = nextafter(nextafter(0.0, -1.0), 1.0);
    TESTD("nextafter(-MIN_FLOAT, 1.0)", 0.00000E+00);
    ieee64.highlow.hx = 0x7FEFFFFF;
    ieee64.highlow.lx = 0xFFFFFFFF;
    d = nextafter(ieee64.d, INFINITY);
    TESTERANGE("nextafter(MAX_FLOAT, INFINITY)");
    TESTNAN("nextafter(MAX_FLOAT, INFINITY)");
    d = nextafter(-ieee64.d, -INFINITY);
    TESTERANGE("nextafter(-MAX_FLOAT, -INFINITY)");
    TESTNAN("nextafter(-MAX_FLOAT, -INFINITY)");
  END_RUN(11071)
END_TESTCASE(11071)

BEGIN_TESTCASE(11072, "nexttoward")
  BEGIN_RUN(11072)
    /* Similar to nextafter */
  END_RUN(11072)
END_TESTCASE(11072)

BEGIN_TESTCASE(11073, "fdim")
  BEGIN_RUN(11073)
    double d;
    char buf[20];
    errno = 0;
    d = fdim(3.0, 5.0);
    TESTD("fdim(x,y) | x < y", 0.00000E+00);
    errno = 0;
    d = fdim(3.0, 3.0);
    TESTD("fdim(x,y) | x = y", 0.00000E+00);
    errno = 0;
    d = fdim(5.0, 3.0);
    TESTD("fdim(x,y) | x > y", 2.00000E+00);
    errno = 0;
    d = fdim(INFINITY, 3.0);
    TESTPINF("fdim(INFINITY,y)");
    errno = 0;
    d = fdim(-INFINITY, 3.0);
    TESTD("fdim(-INFINITY,y)", 0.00000E+00);
    errno = 0;
    d = fdim(3.0, INFINITY);
    TESTD("fdim(x,INFINITY)", 0.00000E+00);
    errno = 0;
    d = fdim(3.0, -INFINITY);
    TESTPINF("fdim(x,-INFINITY)");
  END_RUN(11073)
END_TESTCASE(11073)

BEGIN_TESTCASE(11074, "fmax")
  BEGIN_RUN(11074)
    double d;
    char buf[20];
    errno = 0;
    d = fmax(3.0, 5.0);
    TESTD("fmax(x,y) | x < y", 5.00000E+00);
    errno = 0;
    d = fmax(5.0, 3.0);
    TESTD("fdim(x,y) | x > y", 5.00000E+00);
    errno = 0;
    d = fmax(INFINITY, 3.0);
    TESTPINF("fmax(INFINITY,y)");
    errno = 0;
    d = fmax(-INFINITY, 3.0);
    TESTD("fmax(-INFINITY,y)", 3.00000E+00);
    errno = 0;
    d = fmax(3.0, INFINITY);
    TESTPINF("fmax(x,INFINITY)");
    errno = 0;
    d = fmax(3.0, -INFINITY);
    TESTD("fmax(x,-INFINITY)", 3.00000E+00);
    errno = 0;
    d = fmax(INFINITY, INFINITY);
    TESTPINF("fmax(INFINITY,INFINITY)");
    errno = 0;
    d = fmax(-INFINITY, INFINITY);
    TESTPINF("fmax(-INFINITY,INFINITY)");
    errno = 0;
    d = fmax(INFINITY, -INFINITY);
    TESTPINF("fmax(INFINITY,-INFINITY)");
    errno = 0;
    d = fmax(-INFINITY, -INFINITY);
    TESTNINF("fmax(-INFINITY,-INFINITY)");
  END_RUN(11074)
END_TESTCASE(11074)

BEGIN_TESTCASE(11075, "fmin")
  BEGIN_RUN(11075)
    double d;
    char buf[20];
    errno = 0;
    d = fmin(3.0, 5.0);
    TESTD("fmin(x,y) | x < y", 3.00000E+00);
    errno = 0;
    d = fmin(5.0, 3.0);
    TESTD("fdim(x,y) | x > y", 3.00000E+00);
    errno = 0;
    d = fmin(INFINITY, 3.0);
    TESTD("fmin(INFINITY,y)", 3.00000E+00);
    errno = 0;
    d = fmin(-INFINITY, 3.0);
    TESTNINF("fmin(-INFINITY,y)");
    errno = 0;
    d = fmin(3.0, INFINITY);
    TESTD("fmin(x,INFINITY)", 3.00000E+00);
    errno = 0;
    d = fmin(3.0, -INFINITY);
    TESTNINF("fmin(x,-INFINITY)");
    errno = 0;
    d = fmin(INFINITY, INFINITY);
    TESTPINF("fmin(INFINITY,INFINITY)");
    errno = 0;
    d = fmin(-INFINITY, INFINITY);
    TESTNINF("fmin(-INFINITY,INFINITY)");
    errno = 0;
    d = fmin(INFINITY, -INFINITY);
    TESTNINF("fmin(INFINITY,-INFINITY)");
    errno = 0;
    d = fmin(-INFINITY, -INFINITY);
    TESTNINF("fmin(-INFINITY,-INFINITY)");
  END_RUN(11075)
END_TESTCASE(11075)

BEGIN_TESTCASE(11076, "fma")
  BEGIN_RUN(11076)
    double d;
    char buf[20];
    errno = 0;
    d = fma(3.0, 4.0, 5.0);
    TESTD("fma(3.0,4.0,5.0)", 1.70000E+01);
  END_RUN(11076)
END_TESTCASE(11076)

BEGIN_TESTCASE(11077, "isgreater")
  BEGIN_RUN(11077)
    if (!isgreater(2.0, 1.0)) 
        FAILED("2 > 1 not working");
    if (isgreater(1.0, 2.0)) 
        FAILED("1 > 2 not working");
    if (isgreater(1.0, 1.0)) 
        FAILED("1 > 1 not working");
  END_RUN(11077)
END_TESTCASE(11077)

BEGIN_TESTCASE(11078, "acos")
  BEGIN_RUN(11078)
    if (!isgreaterequal(2.0, 1.0)) 
        FAILED("2 >= 1 not working");
    if (isgreaterequal(1.0, 2.0)) 
        FAILED("1 >= 2 not working");
    if (!isgreaterequal(1.0, 1.0)) 
        FAILED("1 >= 1 not working");
  END_RUN(11078)
END_TESTCASE(11078)

BEGIN_TESTCASE(11079, "isless")
  BEGIN_RUN(11079)
    if (isless(2.0, 1.0)) 
        FAILED("2 < 1 not working");
    if (!isless(1.0, 2.0)) 
        FAILED("1 < 2 not working");
    if (isless(1.0, 1.0)) 
        FAILED("1 < 1 not working");
  END_RUN(11079)
END_TESTCASE(11079)

BEGIN_TESTCASE(11080, "islessequal")
  BEGIN_RUN(11080)
    if (islessequal(2.0, 1.0)) 
        FAILED("2 <= 1 not working");
    if (!islessequal(1.0, 2.0)) 
        FAILED("1 <= 2 not working");
    if (!islessequal(1.0, 1.0)) 
        FAILED("1 <= 1 not working");
  END_RUN(11080)
END_TESTCASE(11080)

BEGIN_TESTCASE(11081, "islessgreater")
  BEGIN_RUN(11081)
    if (!islessgreater(2.0, 1.0)) 
        FAILED("2 <> 1 not working");
    if (!islessgreater(1.0, 2.0)) 
        FAILED("1 <> 2 not working");
    if (islessgreater(1.0, 1.0)) 
        FAILED("1 <> 1 not working");
  END_RUN(11081)
END_TESTCASE(11081)

BEGIN_TESTCASE(11082, "isunordered")
  BEGIN_RUN(11082)
    if (isunordered(2.0, 1.0)) 
        FAILED("2 - 0 not working");
    if (!isunordered(NAN, 2.0)) 
        FAILED("nan - 2 not working");
    if (!isunordered(1.0, NAN)) 
        FAILED("1 - nan not working");
    if (!isunordered(NAN, NAN)) 
        FAILED("nan - nan not working");
  END_RUN(11082)
END_TESTCASE(11082)

void
test_math(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(11000));
    TestSuiteAppend(ts, TESTCASE(11001));
    TestSuiteAppend(ts, TESTCASE(11002));
    TestSuiteAppend(ts, TESTCASE(11003));
    TestSuiteAppend(ts, TESTCASE(11004));
    TestSuiteAppend(ts, TESTCASE(11005));
    TestSuiteAppend(ts, TESTCASE(11006));
    TestSuiteAppend(ts, TESTCASE(11007));
    TestSuiteAppend(ts, TESTCASE(11008));
    TestSuiteAppend(ts, TESTCASE(11009));
    TestSuiteAppend(ts, TESTCASE(11010));
    TestSuiteAppend(ts, TESTCASE(11011));
    TestSuiteAppend(ts, TESTCASE(11012));
    TestSuiteAppend(ts, TESTCASE(11013));
    TestSuiteAppend(ts, TESTCASE(11014));
    TestSuiteAppend(ts, TESTCASE(11015));
    TestSuiteAppend(ts, TESTCASE(11016));
    TestSuiteAppend(ts, TESTCASE(11017));
    TestSuiteAppend(ts, TESTCASE(11018));
    TestSuiteAppend(ts, TESTCASE(11019));
    TestSuiteAppend(ts, TESTCASE(11020));
    TestSuiteAppend(ts, TESTCASE(11021));
    TestSuiteAppend(ts, TESTCASE(11022));
    TestSuiteAppend(ts, TESTCASE(11023));
    TestSuiteAppend(ts, TESTCASE(11024));
    TestSuiteAppend(ts, TESTCASE(11025));
    TestSuiteAppend(ts, TESTCASE(11026));
    TestSuiteAppend(ts, TESTCASE(11027));
    TestSuiteAppend(ts, TESTCASE(11028));
    TestSuiteAppend(ts, TESTCASE(11029));
    TestSuiteAppend(ts, TESTCASE(11030));
    TestSuiteAppend(ts, TESTCASE(11031));
    TestSuiteAppend(ts, TESTCASE(11032));
    TestSuiteAppend(ts, TESTCASE(11033));
    TestSuiteAppend(ts, TESTCASE(11034));
    TestSuiteAppend(ts, TESTCASE(11035));
    TestSuiteAppend(ts, TESTCASE(11036));
    TestSuiteAppend(ts, TESTCASE(11037));
    TestSuiteAppend(ts, TESTCASE(11038));
    TestSuiteAppend(ts, TESTCASE(11039));
    TestSuiteAppend(ts, TESTCASE(11040));
    TestSuiteAppend(ts, TESTCASE(11041));
    TestSuiteAppend(ts, TESTCASE(11042));
    TestSuiteAppend(ts, TESTCASE(11043));
    TestSuiteAppend(ts, TESTCASE(11044));
    TestSuiteAppend(ts, TESTCASE(11045));
    TestSuiteAppend(ts, TESTCASE(11046));
    TestSuiteAppend(ts, TESTCASE(11047));
    TestSuiteAppend(ts, TESTCASE(11048));
    TestSuiteAppend(ts, TESTCASE(11049));
    TestSuiteAppend(ts, TESTCASE(11050));
    TestSuiteAppend(ts, TESTCASE(11051));
    TestSuiteAppend(ts, TESTCASE(11052));
    TestSuiteAppend(ts, TESTCASE(11053));
    TestSuiteAppend(ts, TESTCASE(11054));
    TestSuiteAppend(ts, TESTCASE(11055));
    TestSuiteAppend(ts, TESTCASE(11056));
    TestSuiteAppend(ts, TESTCASE(11057));
    TestSuiteAppend(ts, TESTCASE(11058));
    TestSuiteAppend(ts, TESTCASE(11059));
    TestSuiteAppend(ts, TESTCASE(11060));
    TestSuiteAppend(ts, TESTCASE(11061));
    TestSuiteAppend(ts, TESTCASE(11062));
    TestSuiteAppend(ts, TESTCASE(11063));
    TestSuiteAppend(ts, TESTCASE(11064));
    TestSuiteAppend(ts, TESTCASE(11065));
    TestSuiteAppend(ts, TESTCASE(11066));
    TestSuiteAppend(ts, TESTCASE(11067));
    TestSuiteAppend(ts, TESTCASE(11068));
    TestSuiteAppend(ts, TESTCASE(11069));
    TestSuiteAppend(ts, TESTCASE(11070));
    TestSuiteAppend(ts, TESTCASE(11071));
    TestSuiteAppend(ts, TESTCASE(11072));
    TestSuiteAppend(ts, TESTCASE(11073));
    TestSuiteAppend(ts, TESTCASE(11074));
    TestSuiteAppend(ts, TESTCASE(11075));
    TestSuiteAppend(ts, TESTCASE(11076));
    TestSuiteAppend(ts, TESTCASE(11077));
    TestSuiteAppend(ts, TESTCASE(11078));
    TestSuiteAppend(ts, TESTCASE(11079));
    TestSuiteAppend(ts, TESTCASE(11080));
    TestSuiteAppend(ts, TESTCASE(11081));
    TestSuiteAppend(ts, TESTCASE(11082));
}

/* vi: set ai ts=4 expandtab: */

