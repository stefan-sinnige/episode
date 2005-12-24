/*
 * math.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.12
 *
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

#ifndef __MATH_H__
#define __MATH_H__

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER)
    #define __longlong __int64
#else
    #define __longlong long long
#endif

typedef float  float_t;
typedef double double_t;

#define HUGE_VAL    ((double)__infinity())
#define HUGE_VALF   __infinity()
#define HUGE_VALL   ((long double)__infinity())

#ifdef INTERNAL
#include <stdint.h>
typedef union
{
    uint32_t x;
    float f;
} __ieee_32__;

typedef union
{
    uint64_t x;
    double d;
    struct {
#if defined(_MSC_VER)
        uint32_t lx;    /* Low part, containing the mantisse */
        uint32_t hx;    /* High part, containing sign, exponent and mantisse */
#else
        uint32_t hx;    /* High part, containing sign, exponent and mantisse */
        uint32_t lx;    /* Low part, containing the mantisse */
#endif
    } highlow;
} __ieee_64__;
#endif /* INTERNAL */

__declspec(dllexport) float __infinity();
__declspec(dllexport) float __nan();
#define INFINITY   __infinity()
#define NAN        __nan()

enum
{
    FP_NAN,
    FP_INFINITE,
    FP_ZERO,
    FP_SUBNORMAL,
    FP_NORMAL
};

#define FP_ILOGB0   (-2147483647-1)     /* INT_MIN */
#define FP_ILOGBNAN   2147483647        /* INT_MAX */

#define MATH_ERRNO       1
#define MATH_ERREXCEPT   2
#define math_errhandling ((int)MATH_ERRNO)

__declspec(dllexport) int __fpclassifyf(float);
__declspec(dllexport) int __fpclassifyd(double);

#define fpclassify(x) \
        (sizeof(x) == sizeof(float)  ? __fpclassifyf(x) \
                                     : __fpclassifyd(x))

#define isfinite(x) (fpclassify(x) != FP_INFINITE && fpclassify(x) != FP_NAN)
#define isinf(x)    (fpclassify(x) == FP_INFINITE)
#define isnan(x)    (fpclassify(x) == FP_NAN)
#define isnormal(x) (fpclassify(x) == FP_NORMAL)

__declspec(dllexport) int __signbitf(float);
__declspec(dllexport) int __signbitd(double);

#define signbit(x) \
        (sizeof(x) == sizeof(float)  ? __signbitf(x) \
                                     : __signbitd(x))

__declspec(dllexport) double acos (double x);
__declspec(dllexport) double asin (double x);
__declspec(dllexport) double atan (double x);
__declspec(dllexport) double atan2 (double x, double y);
__declspec(dllexport) double cos (double x);
__declspec(dllexport) double sin (double x);
__declspec(dllexport) double tan (double x);
__declspec(dllexport) double acosh (double x);
__declspec(dllexport) double asinh (double x);
__declspec(dllexport) double atanh (double x);
__declspec(dllexport) double cosh (double x);
__declspec(dllexport) double sinh (double x);
__declspec(dllexport) double tanh (double x);
__declspec(dllexport) double exp (double x);
__declspec(dllexport) double exp2 (double x);
__declspec(dllexport) double expm1 (double x);
__declspec(dllexport) double frexp (double x, int* y);
__declspec(dllexport) int ilogb (double x);
__declspec(dllexport) double ldexp (double x, int y);
__declspec(dllexport) double log (double x);
__declspec(dllexport) double log10 (double x);
__declspec(dllexport) double log1p (double x);
__declspec(dllexport) double log2 (double x);
__declspec(dllexport) double logb (double x);
__declspec(dllexport) double modf (double x, double* y);
__declspec(dllexport) double scalbn (double, int y);
__declspec(dllexport) double scalbln (double, long int y);
__declspec(dllexport) double cbrt (double x);
__declspec(dllexport) double fabs (double x);
__declspec(dllexport) double hypot (double x, double y);
__declspec(dllexport) double pow (double x, double y);
__declspec(dllexport) double sqrt (double x);
__declspec(dllexport) double ceil (double x);
__declspec(dllexport) double floor (double x);
__declspec(dllexport) double nearbyint (double x);
__declspec(dllexport) double rint (double x);
__declspec(dllexport) long lrint (double x);
__declspec(dllexport) __longlong llrint (double x);
__declspec(dllexport) double round (double x);
__declspec(dllexport) long lround (double x);
__declspec(dllexport) __longlong llround (double x);
__declspec(dllexport) double trunc (double x);
__declspec(dllexport) double fmod (double x, double y);
__declspec(dllexport) double remainder (double x, double y);
__declspec(dllexport) double remquo (double x, double y, int *quo);
__declspec(dllexport) double copysign (double x, double y);
__declspec(dllexport) double nan (const char* tagp);
__declspec(dllexport) double nextafter (double x, double y);
__declspec(dllexport) double nexttoward (double x, long double y);
__declspec(dllexport) double fdim (double x, double y);
__declspec(dllexport) double fmax (double x, double y);
__declspec(dllexport) double fmin (double x, double y);
__declspec(dllexport) double fma (double x, double y, double z);

#define isgreater(x,y)      ((x) > (y))
#define isgreaterequal(x,y) ((x) >= (y))
#define isless(x,y)         ((x) < (y))
#define islessequal(x,y)    ((x) <= (y))
#define islessgreater(x,y)  (((x) < (y)) || ((x) > (y)))
#define isunordered(x,y)    (isnan(x) || isnan(y))

#ifdef __cplusplus
}
#endif

#endif /* _MATH_H */
