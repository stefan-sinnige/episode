/*
 * math.cpp  --  ISO/IEC 9899:1999 (E)  -- Section 7.12
 *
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

#include <math.h>
#include <errno.h>
#include <fenv.h>
#include <limits.h>
#include <stdlib.h>
#include <e32math.h>

#define F_SIGN_MASK     0x80000000
#define F_EXPO_MASK     0x7F800000
#define F_MANT_MASK     0x007FFFFF

#define D_SIGN_MASK     0x80000000
#define D_EXPO_MASK     0x7FF00000
#define D_MANT_MASK     0x000FFFFF
#define D_EXPO_1022     0x3FE00000

float 
__nan()
{
  __ieee_32__ ieee_32_nan = {0x7FFFFFFF};
  return ieee_32_nan.f;
}

float 
__infinity()
{
  __ieee_32__ ieee_32_infinity = {0x7F800000};
  return ieee_32_infinity.f;
}

int 
__fpclassifyf(float x)
{
    __ieee_32__ fp;
    fp.f = x;
    
    /* Clear the sign bit */
    fp.x &= ~F_SIGN_MASK;
    
    /* Check for all zeros */
    if (fp.x == 0)
        return FP_ZERO;
    
    /* Check for denormalized */
    if ((fp.x & F_EXPO_MASK) == 0)
        return FP_SUBNORMAL;

    /* Check for infinity or NaN */
    if ((fp.x & F_EXPO_MASK) == F_EXPO_MASK) {
        if (fp.x & F_MANT_MASK)
            return FP_NAN;
        else
            return FP_INFINITE;
    }

    /* Otherwise normalized */
    return FP_NORMAL;
}

int 
__fpclassifyd(double x)
{
    __ieee_64__ fp;
    fp.d = x;

    /* Clear the sign bit */
    fp.highlow.hx &= ~D_SIGN_MASK;

    /* Check for zero */
    if (fp.x == 0)
        return FP_ZERO;

    /* Check for denormalized */
    if ((fp.highlow.hx & D_EXPO_MASK) == 0)
        return FP_SUBNORMAL;
    
    /* Check for infinity or NaN */
    if ((fp.highlow.hx & D_EXPO_MASK) == D_EXPO_MASK) {
        if ((fp.highlow.hx & D_MANT_MASK) | fp.highlow.lx)
            return FP_NAN;
        else
            return FP_INFINITE;
    }

    /* Otherwise normalized */
    return FP_NORMAL;
}

int 
__signbitf(float x)
{
    __ieee_32__ fp;
    fp.f = x;
    return (fp.x & F_SIGN_MASK) != 0;
}

int 
__signbitd(double x)
{
    __ieee_64__ fp;
    fp.d = x;
    return (fp.highlow.hx & D_SIGN_MASK) != 0;
}

double
__round (int mode, double x)
{
    __ieee_64__ fp; /* The floating-point number union                      */
    int32_t i0;     /* The sign bit, exponent and high part of the mantisse */
    int32_t i1;     /* The low part of the mantisse                         */
    int32_t j0;     /* The unbiased exponent                                */
    uint32_t i;     /* Variable to hold any mask for the mantisse           */
    uint32_t j;

    /*
     * Get the high and low part of the floating-point as unsigned longs. The
     * exponent is retrieved and the bias is stripped off to reveal the 'true'
     * exponent value. The bias for double values is 1023 (0x3ff). */

    fp.d = x;
    i0 = fp.highlow.hx;
    i1 = fp.highlow.lx;
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;

    /*
     * If the exponent is smaller than 20, then that means that the mantisse
     * in i0 contains the decimal point. We can ignore the rest of the
     * mantisse in i1 completely.
     */

    if (j0 < 20)
    {
        /* 
         * If the exponent is smaller than 0, we have a value of |x| < 1. In
         * these cases we have to decide what to round to. Based on the sign
         * of the number and the mode it can only be -1.0, 0.0 or +1.0. The
         * sign of the number is determined by examining the high bit of the
         * exponent (which equals to the high bit of i0).
         */

        if (j0 < 0)
        {
            switch (mode)
            {
                case FE_TONEAREST:
                    /* Test if the fractional part is between 0 and 0.5 or
                     * between 0.5 and 1.0 by examining the exponent. */
                    if (j0 == -1)
                    {
                        /* 0.5 <= |x| < 1.0 evaluates to +/- 1 only if the
                         * values is not exactly 0.5 */
                        if (i0 & 0x000FFFFF)
                        {
                            i0 = 0x3FF00000 | (i0 & 0x80000000);
                        }
                        else
                        {
                            i0 &= 0x80000000;
                        }
                    }
                    else
                    {
                        /* 0 <= |x| < 0.5 evaluates to +/- 0 */
                        i0 &= 0x80000000;
                    }
                    break;
                case FE_UPWARD:
                    if (i0 & 0x80000000)
                    {
                        /* Negative number -1 < x <= -0 evaluates to -0 */
                        i0 = 0x80000000;
                    }
                    else
                    {
                        /* Positive number +0 <= x < 1 evaluates to 1 but
                         * only if x is not equal to zero! */
                        if (i0 != 0)
                        {
                            i0 = 0x3FF00000;
                        }
                    }
                    break;
                case FE_DOWNWARD:
                    if (i0 & 0x80000000)
                    {
                        /* Negative number -1 < x <= -0 evaluates to -1 but
                         * only if x is not equal to zero! */

                        if ((i0 & 0x7FFFFFFF) != 0)
                        {
                            i0 = 0xBFF00000;
                        }
                    }
                    else
                    {
                        /* Positive number +0 <= x < 1 evaluates to +0 */
                        i0 = 0;
                    }
                    break;
                case FE_TOWARDZERO:
                    /* -1 < x <= -0 or +0 <= x < 1 evaluates to +/-0 */
                    i0 &= 0x80000000;
                    break;
                case FE_AWAYZERO:
                    /* Test if the fractional part is between 0 and 0.5 or
                     * between 0.5 and 1.0 by examining the exponent. */
                    if (j0 == -1)
                    {
                        /* 0.5 <= |x| < 1.0 evaluates to +/- 1 */
                        i0 = 0x3FF00000 | (i0 & 0x80000000);
                    }
                    else
                    {
                        /* 0 <= |x| < 0.5 evaluates to +/- 0 */
                        i0 &= 0x80000000;
                    }
                    break;
            }
            i1 = 0;
        }

        /* 
         * If the exponent is between 0 (inclusive) and 20, then we have
         * a value |x| > 1 whose decimal point is still in the high part
         * of the mantisse. 
         */

        else
        {
            /*
             * Mask off the fractional part by shifting the mantisse mask 
             * j0'th times to the right. The inverse of this mask (~i) is
             * used later to clear out the fractional part to zeros.
             */

            i = (0x000FFFFF) >> j0;

            /*
             * If the fractional part is zero (including the low part of
             * the mantisse), then the number is already an integral one!
             */

            if (((i0 & i) | i1) == 0)
            {
                /* x is an integral value, just return it. */
                return x;
            }

            switch (mode)
            {
                case FE_TONEAREST:
                    /* Test the first bit of the fractional part to determine
                     * if the fraction is smaller or larger than .5 */
                    j = (0x00080000) >> j0;
                    if (i0 & j)
                    {
                        /* The bit is set, meaning that the fractional part
                         * is between 0.5 (inclusive) and 1.0. Check if the
                         * fractional part is 0.5 exactly. */
                        
                        if (!((i0 & (i >> 1)) | i1))
                        {
                            /* The fractional part is exactly 0.5, round to
                             * the nearest even number by increasing it with
                             * 1 only if the number is odd. */
                            if (i0 & (j << 1))
                            {
                                i0 += (j << 1);
                            }
                        }
                        else
                        {
                            /* Not exactly 0.5, increase the integral by 1. */
                            i0 += (j << 1);
                        }
                    }
                    break;
                case FE_UPWARD:
                    if ((i0 & 0x80000000) == 0)
                    {
                        /* Positive numbers are added with 1 at the least
                         * significant bit of the integral part. */
                        i0 += (0x00100000) >> j0;
                    }
                    break;
                case FE_DOWNWARD:
                    if (i0 & 0x80000000)
                    {
                        /* Negative numbers are added with 1 at the least
                         * significant bit of the integral part. */
                        i0 += (0x00100000) >> j0;
                    }
                    break;
                case FE_TOWARDZERO:
                    /* Truncation */
                    break;
                case FE_AWAYZERO:
                    /* Test the first bit of the fractional part to determine
                     * if the fraction is smaller or larger than .5 */
                    j = (0x00080000) >> j0;
                    if (i0 & j)
                    {
                        /* The bit is set, meaning that the fractional part
                         * is between 0.5 (inclusive) and 1.0. Always add
                         * 1 to the number to round it away from zero. */
                        i0 += (j << 1);
                    }
                    break;
            }

            /* Truncation of fractional part for both posistive as
             * negative numbers. */

            i0 &= (~i);
            i1 = 0;
        }
    }

    /*
     * If the exponent is larger than the number of bits of the mantisse (51)
     * then the number is representing an integral number. If we want to, we
     * can watch out for NaN, Infinity and Indeterminate, which also fall into
     * this category. These can be determined by examining the exponent (all 
     * bits are set to 1, in which case the unbiased exponent is 0x7FF - 0x3FF 
     * = 0x400). But in all cases we just return the value as is.
     */

    else if (j0 > 51)
    {
        /* x is integral, NaN, Infinity or Indeterminate. */
        return x;
    }

    /* 
     * If the exponent between 20 (inclusive) and 51 (inclusive), then the
     * decimal point is in the low part of the mantisse, in which case we
     * do not have to look at the high part, except in case of a carry bit.
     */

    else
    {
        uint8_t carry = 0;      /* Set to 1 if we have a carry bit.         */ 

        /*
         * Mask off the fractional part of the low part by shifting the 
         * mantisse mask (j0-20)'th times to the right (the first 20 bits are
         * part of the high part). The inverse of this mask (~i) is used 
         * later to clear out the fractional part to zeros.
         */

        i = ((uint32_t) (0xffffffff)) >> (j0 - 20);

        /*
         * If the fractional part is zero, then the number is already an 
         * integral one!
         */

        if ((i1 & i) == 0)
        {
            /* x is integral */
            return x;
        }

        switch (mode)
        {
            case FE_TONEAREST:
                /* Test the first bit of the fractional part to determine
                 * if the fraction is smaller or larger than .5 */

                j = (0x80000000) >> (j0-20);
                if (i1 & j)
                {
                    /* The bit is set, meaning that the fractional part
                     * is between 0.5 (inclusive) and 1.0. Check if the
                     * fractional part is 0.5 exactly. */

                    if (!(i1 & (i >> 1)))
                    {
                        /* The fractional part is exactly 0.5, round to
                         * the nearest even number by increasing it with
                         * 1 only if the number is odd. */

                        if (j == 20)
                        {
                            /* The entire i1 is the fractional part. The 
                             * least significant bit in i0 is the last bit
                             * of the integral. */
                            if (i0 & 1)
                            {
                                carry = 1;
                            }
                        }
                        else
                        {
                            j = (0x80000000) >> (j0 - 21);
                            if (j & i1)
                            {
                                i1 += j;
                                if (i1 < j)
                                {
                                    carry = 1;
                                }
                            }
                        }
                    }
                    else
                    {
                        /* Not exactly 0.5, increase the integral by 1. */

                        if (j == 20)
                        {
                            /* The entire i1 is the fractional part. The 
                             * least significant bit in i0 is the last bit
                             * of the integral. */
                            if (i0 & 1)
                            {
                                carry = 1;
                            }
                        }
                        else
                        {
                            j = (0x80000000) >> (j0 - 21);
                            i1 += j;
                            if (i1 < j)
                            {
                                carry = 1;
                            }
                        }
                    }
                }
                break;
            case FE_UPWARD:
                if ((i0 & 0x80000000) == 0)
                {
                    /* Positive numbers are added with 1 at the least
                     * significant bit of the integral part. If the exponent
                     * equals to 20, the entire low part is the fractional 
                     * part so the integral is added to the high part with
                     * the carry. */
       
                    if (j0 == 20)
                    {
                        carry = 1;
                    }
                    else
                    {
                        j = (0x80000000) >> (j0 - 21);
                        i1 += j;
                        if (i1 < j)
                        {
                            carry = 1;
                        }
                    }
                }
                break;
            case FE_DOWNWARD:
                if (i0 & 0x80000000)
                {
                    /* Negative numbers are added with 1 at the least
                     * significant bit of the integral part. If the exponent
                     * equals to 20, the entire low part is the fractional 
                     * part so the integral is added to the high part with
                     * the carry. */
       
                    if (j0 == 20)
                    {
                        carry = 1;
                    }
                    else
                    {
                        j = (0x80000000) >> (j0 - 21);
                        i1 += j;
                        if (i1 < j)
                        {
                            carry = 1;
                        }
                    }
                }
                break;
            case FE_TOWARDZERO:
                /* Truncation */
                break;
            case FE_AWAYZERO:
                /* Test the first bit of the fractional part to determine
                 * if the fraction is smaller or larger than .5 */

                j = (0x80000000) >> (j0-20);
                if (i1 & j)
                {
                    /* The bit is set, meaning that the fractional part
                     * is between 0.5 (inclusive) and 1.0. Always add 1
                     * to the number to round it away from zero. */

                    if (j == 20)
                    {
                        /* The entire i1 is the fractional part so add one
                         * to i0 by setting the carry. */
                        carry = 1;
                    }
                    else
                    {
                        j = (0x80000000) >> (j0 - 21);
                        i1 += j;
                        if (i1 < j)
                        {
                            carry = 1;
                        }
                    }
                }
                break;
        }    

        /*
         * If we have a carry bit, then bring it over to the high part.
         */

        if (carry)
        {
            i0++;
        }

        /* Truncation of fractional part for both posistive as
         * negative numbers by using the inverse of the mask. */

        i1 &= (~i);
    }

    /*
     * The i0 and i1 now contain the rounded value.
     */

    fp.highlow.hx = i0;
    fp.highlow.lx = i1;
    return fp.d;
}

double
acos(double x)
{
    double y;
    if (Math::ACos(y, x) != KErrNone)
    {
        if (isnan(x) || (x < -1.0) || (x > 1.0))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
asin(double x)
{
    double y;
    if (Math::ASin(y, x) != KErrNone)
    {
        if (isnan(x) || (x < -1.0) || (x > 1.0))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
atan(double x)
{
    double y;
    if (Math::ATan(y, x) != KErrNone)
    {
        if (isnan(x))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
atan2(double x, double y)
{
    double z;
    switch (__fpclassifyd(y))
    {
        case FP_ZERO:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            switch(__fpclassifyd(x))
            {
                case FP_INFINITE:
                    errno = EDOM;
                    return NAN;
            }
            return 0.0;
    }
    if (Math::ATan(z, x, y) != KErrNone)
    {
        if (isnan(x) || isnan(y))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return z;
}

double
cos(double x)
{
    double y;
    if (Math::Cos(y, x) != KErrNone)
    {
        if (isnan(x))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
sin(double x)
{
    double y;
    if (Math::Sin(y, x) != KErrNone)
    {
        if (isnan(x))
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
tan(double x)
{
    double y;
    if (Math::Tan(y, x) != KErrNone)
    {
        if (isnan(x))
        {
            errno = EDOM;
            return NAN;
        }
        y =  modf(x,&y);
        if ((y >= 0.570796326794) &&
            (y <= 0.570796326796))
        {
            /* (pi/2)+n is not in the domain */
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
acosh(double x)
{
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return x;
    }
    if (x <= 1.0)
    {
        errno = EDOM;
        return NAN;
    }
    x = log(x + sqrt((x - 1.0) * (x + 1.0)));
    if (isinf(x))
    {
        /* This cannot happen, unless we have an internal overflow or
          underflow (because the maximum result cannot exceed 
          acosh(DBL_MAX)=710.476 and acosh(INFINITY) is already handled. */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
asinh(double x)
{
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return x;
    }
    x = log(x + sqrt(1.0 + x * x));
    if (isinf(x))
    {
        /* This cannot happen, unless we have an internal overflow
          or underflow (because the maximum result cannot exceed
          asinh(DBL_MAX)=710.476 and asinh(INFINITY) is already handled. */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
atanh(double x)
{
    if ((x <= -1.0) || (x >= 1.0))
    {
        errno = ((x == -1.0) || (x == 1.0)) ? ERANGE : EDOM;
        return NAN;
    }
    x = 0.5 * log((1.0 + x) / (1.0 - x));
    if (isinf(x))
    {
        /* Internal overflow/underflow */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
cosh(double x)
{
    if (isinf(x))
    {
        return INFINITY;
    }
    x = 0.5 * (exp (x) + exp (-x));
    if (isinf(x))
    {
        /* Internal overflow/underflow */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
sinh(double x)
{
    if (isinf(x))
    {
        return x;
    }
    x = 0.5 * (exp (x) - exp (-x));
    if (isinf(x))
    {
        /* Internal overflow/underflow */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
tanh(double x)
{
    if (isinf(x)) 
    {
        return copysign(1.0, x);
    }
    x = 1.0 - 2.0/(exp(2.0*x) + 1.0);
    if ((x == 1.0) || (x == -1))
    {
        /* Internal overflow/underflow */
        errno = ERANGE;
        return NAN;
    }
    return x;
}

double
exp(double x)
{
    double y;
    switch(__fpclassifyd(x))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return signbit(x) ? 0.0 : x;
    }
    if (Math::Exp(y, x) != KErrNone)
    {    
        /* Internal overflow/underflow */
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
exp2(double x)
{
    return pow(2.0, x);
}

double
expm1(double x)
{
    return exp(x) - 1.0;
}

double
frexp(double value, int* exp)
{
    __ieee_64__ fp;

    if (exp == NULL)
    {
        return 0.0;
    }
    switch (__fpclassifyd(value))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = EDOM;
            return NAN;
        case FP_ZERO:
            *exp = 0;
            return 0.0;
    }
    fp.d = value;
    *exp = ((fp.highlow.hx & D_EXPO_MASK) >> 20) - 1022;
    fp.highlow.hx = (fp.highlow.hx & (D_SIGN_MASK | D_MANT_MASK)) 
                    | D_EXPO_1022;
    return fp.d;
}

int
ilogb(double x)
{
    switch(__fpclassifyd(x))
    {
        case FP_ZERO:
            errno = ERANGE;
            return FP_ILOGB0;
        case FP_INFINITE:
            return INT_MAX;
        case FP_NAN:
            return FP_ILOGBNAN;
        default: 
            {
                __ieee_64__ fp;
                fp.d = x;
                return ((fp.highlow.hx & D_EXPO_MASK) >> 20) - 1023;
            }
    }
}

double
ldexp(double x, int y)
{
    switch(__fpclassifyd(x))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return x;
    }
    return x * pow(2.0, y);
}

double
log(double x)
{
    double y;
    if (Math::Ln(y, x) != KErrNone)
    {
        switch (__fpclassifyd(x))
        {
            case FP_NAN:
                errno = EDOM;
                return NAN;
            case FP_INFINITE:
                if (signbit(x))
                {
                    errno = EDOM;
                    return NAN;
                }
                return x;
        }
        if (x < 0)
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
log10(double x)
{
    double y;
    if (Math::Log(y, x) != KErrNone)
    {
        switch (__fpclassifyd(x))
        {
            case FP_NAN:
                errno = EDOM;
                return NAN;
            case FP_INFINITE:
                if (signbit(x))
                {
                    errno = EDOM;
                    return NAN;
                }
                return x;
        }
        if (x < 0)
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
log1p(double x)
{
    return log(1.0 + x);
}

double
log2(double x)
{
    return log(x)/log(2);
}

double
logb(double x)
{
    __ieee_64__ fp;
    int32_t expo;

    switch(__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
        case FP_ZERO:
            errno = EDOM;
            return NAN;
    }
    fp.d = x;
    expo = ((fp.highlow.hx & D_EXPO_MASK) >> 20) - 1023;
    return expo;
}

double
modf(double x, double* y)
{
    double z;
    switch(__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = EDOM;
            return NAN;
    }
    if (Math::Int(z, x) != KErrNone)
    {
        errno = ERANGE;
        return NAN;
    }
    *y = z;
    if (Math::Frac(z, x) != KErrNone)
    {
        errno = ERANGE;
        return NAN;
    }
    return z;
}

double
scalbn(double x, int n)
{
    __ieee_64__ fp;
    int64_t expo;

    switch(__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = EDOM;
            return NAN;
        case FP_ZERO:
            return 0.0;
    }
    fp.d = x;
    expo = ((fp.highlow.hx & D_EXPO_MASK) >> 20);
    expo += n;
    if (expo <= 0 || expo >= 0x7FF)
    {
        errno = ERANGE;
        return NAN;
    }
    fp.highlow.hx &= ~D_EXPO_MASK;
    fp.highlow.hx |= expo << 20;
    return fp.d;
}

double
scalbln(double x, long int n)
{
    return scalbn(x, (int)n);
}

double 
cbrt(double x)
{
    return pow(x, (1.0/3.0));
}

double
fabs(double x)
{
    __ieee_64__ fp;
    if (isnan(x))
    {
        errno = EDOM;
        return NAN;
    }
    fp.d = x;
    fp.highlow.hx &= ~D_SIGN_MASK;
    return fp.d;
}

double
hypot(double x, double y)
{
    double z;
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return INFINITY;
    }
    switch (__fpclassifyd(y))
    {
        case FP_NAN:
            errno = EDOM;
            return NAN;
        case FP_INFINITE:
            return INFINITY;
    }
    z = sqrt(x*x + y*y);
    switch (__fpclassifyd(z))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = ERANGE;
            return NAN;
    }
    return z;
}

double
pow(double x, double y)
{
    double z;
    if (Math::Pow(z, x, y) != KErrNone)
    {
        if (isnan(x) || isnan(y))
        {
            errno = EDOM;
            return NAN;
        }
        switch(__fpclassifyd(x))
        {
            case FP_INFINITE:
                if (isinf(y))
                {
                    return signbit(x) ? 0.0 : INFINITY;
                }
                else
                {
                    switch(__fpclassifyd(z))
                    {
                        case FP_NAN:
                            errno = EDOM;
                            return NAN;
                        case FP_INFINITE:
                            return signbit(x) ? z : INFINITY;
                    }
                }
        }
        switch(__fpclassifyd(y))
        {
            case FP_INFINITE:
                if (x < 0.0)
                {
                    errno = EDOM;
                    return NAN;
                }
                if (x == 0.0)
                {
                    if (signbit(y))
                    {
                        errno = EDOM;
                        return NAN;
                    }
                    else
                    {
                        return 1.0;
                    }
                }
                if (x < 1)
                {
                    return signbit(y) ? INFINITY : 0.0;
                }
                if (x > 1)
                {
                    return INFINITY;
                }
        }
        errno = ERANGE;
        return NAN;
    }
    return z;
}

double
sqrt(double x)
{
    double y;
    if (Math::Sqrt(y, x) != KErrNone)
    {
        switch(__fpclassifyd(x))
        {
            case FP_NAN:
                errno = EDOM;
                return NAN;
            case FP_INFINITE:
                if (signbit(x))
                {
                    errno = EDOM;
                    return NAN;
                }
                else
                {
                    return INFINITY;
                }
        }
        if (x < 0.0)
        {
            errno = EDOM;
            return NAN;
        }
        errno = ERANGE;
        return NAN;
    }
    return y;
}

double
ceil(double x)
{
    return __round(FE_UPWARD, x);
}

double
floor(double x)
{
    return __round(FE_DOWNWARD, x);
}

double
nearbyint(double x)
{
    return __round(fegetround(), x);
}

double
rint(double x)
{
    return __round(fegetround(), x);
}

long int
lrint(double x)
{
    x = nearbyint(x);
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = ERANGE;
            return 0;
    }
    if ((x < LONG_MIN) || (x > LONG_MAX))
    {
        errno = ERANGE;
        return 0;
    }
    return (long int)x;
}

__longlong
llrint(double x)
{
    x = nearbyint(x);
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = ERANGE;
            return 0;
    }
    if ((x < LLONG_MIN) || (x > LLONG_MAX))
    {
        errno = ERANGE;
        return 0;
    }
    return (__longlong)x;
}

double
round(double x)
{
    return __round(FE_AWAYZERO, x);
}

long int
lround(double x)
{
    x = round(x);
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = ERANGE;
            return 0;
    }
    if ((x < LONG_MIN) || (x > LONG_MAX))
    {
        errno = ERANGE;
        return 0;
    }
    return (long int)x;
}

__longlong 
llround(double x)
{
    x = round(x);
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = ERANGE;
            return 0;
    }
    if ((x < LLONG_MIN) || (x > LLONG_MAX))
    {
        errno = ERANGE;
        return 0;
    }
    return (__longlong)x;
}

double
trunc(double x)
{
    return __round(FE_TOWARDZERO, x);
}

double
fmod(double x, double y)
{
    double z;
    if (Math::Mod(z, x, y) != KErrNone)
    {
        errno = EDOM;
        return NAN;
    }
    return z;
}

double
remainder(double x, double y)
{
    return remquo(x, y, 0);
}

double
remquo(double x, double y, int *quo)
{
    __ieee_64__ fp; /* The floating-point number union                      */
    int32_t hx;     /* The high part of the x variable                      */
    int32_t hy;     /* The high part of the y variable                      */
    uint32_t lx;    /* The low part of the x variable                       */
    uint32_t ly;    /* The low part of the y variable                       */
    uint32_t sx;    
    int cquo, qs;

    /* Check unusual input */

    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = EDOM;
            return NAN;
        case FP_ZERO:
            *quo = 0;
            return 0.0;
        default:
            switch (__fpclassifyd(y))
            {
                case FP_NAN:
                case FP_INFINITE:
                case FP_ZERO:
                    errno = EDOM;
                    return NAN;
            }
            break;
    }
   
    fp.d = x;
    hx = fp.highlow.hx;
    lx = fp.highlow.lx;
    fp.d = y;
    hy = fp.highlow.hx;
    ly = fp.highlow.lx;

    /* Get the sign of the quotient and strip off the sign bit from
     * the x and y. */

    sx = hx & 0x80000000;
    qs = sx ^ (hy & 0x80000000);
    hx &= 0x7FFFFFFF;    
    hy &= 0x7FFFFFFF;    

    /* If both are equal, we either return +1 or -1, based on the sign
     * of x/y. */

    if ((hx == hy) && (lx == ly))
    {
        if (quo != 0)
        {
            *quo = qs ? -1 : 1;
        }
        return 0.0;
    }

    /* If y can still be multiplied by 8 without running into overflow,
     * then we set x to be x module 8*y such that x < 8*y */

    if (hy <= 0x7FBFFFFF)
    {
        x = fmod (x, 8 * y);
    }

    x  = fabs (x);
    y  = fabs (y);
    cquo = 0;

    /* Calculate the remainder (in x) and the quotient module 2^3 */
    
    if (x >= 4 * y)
    {
        x -= 4 * y;
        cquo += 4;
    }
    if (x >= 2 * y)
    {
        x -= 2 * y;
        cquo += 2;
    }
    if (hy < 0x00200000)
    {
        if (x + x > y)
        {
            x -= y;
            ++cquo;
            if (x + x >= y)
            {
                x -= y;
                ++cquo;
            }
        }
    }
    else
    {
        double y_half = 0.5 * y;
        if (x > y_half)
        {
            x -= y;
            ++cquo;
            if (x >= y_half)
            {
                x -= y;
                ++cquo;
            }
        }
    }

    /* Set the sign of the quotient and remainder properly. */

    if (quo)
    {
        *quo = qs ? -cquo : cquo;
    }

    if (sx)
    {
        x = -x;
    }

    return x;
}

double
copysign(double x, double y)
{
    __ieee_64__ fp_x, fp_y;
    fp_x.d = x;
    fp_y.d = y;
    fp_x.highlow.hx &= ~D_SIGN_MASK;
    fp_x.highlow.hx |= fp_y.highlow.hx & D_SIGN_MASK;
    return fp_x.d;
}

double
nan(const char* tagp)
{
    return __nan();
}

double
nextafter(double x, double y)
{
    __ieee_64__ fp;
    
    switch (__fpclassifyd(x))
    {
        case FP_NAN:
        case FP_INFINITE:
            errno = EDOM;
            return NAN;
        default:
            switch (__fpclassifyd(y))
            {
                case FP_NAN:
                    errno = EDOM;
                    return NAN;
            }
    }

    /* If x and y are equal, return y. */

    if (x == y)
    {
        return y;
    }
    
    /* Special case for 0. Subnormals are not used, so the next value if the
     * either +/- the smallest normalized number. */

    if (x == 0)
    {
        fp.highlow.hx = 0x00100000;
        fp.highlow.lx = 0x00000000;
        if (x > y)
        {
            fp.highlow.hx |= 0x80000000;
        }
        return fp.d;
    }
    
    /* In case we have the smallest number, we can go to +/-0, depending on the
     * value of y */

    fp.d = x;
    if (((fp.highlow.hx & 0x7FFFFFFF) == 0x00100000) &&
         (fp.highlow.lx == 0x00000000))
    {
        if (((x < y) && ((fp.highlow.hx & 0x80000000) == 0x80000000)) ||
            ((x > y) && ((fp.highlow.hx & 0x80000000) != 0x80000000)))
        {
            return copysign(0.0, x);
        }
    }

    /* In case we have the biggest number, we can raise a range error, 
     * depending on the value of y */

    if (((fp.highlow.hx & 0x7FEFFFFF) == 0x7FEFFFFF) &&
         (fp.highlow.lx == 0xFFFFFFFF))
    {
        if (isinf(y) && (__signbitd(x) == __signbitd(y)))
        {
            errno = ERANGE;
            return NAN;
        }
    }

    /* In all other cases, either add or subtract to the least significant
     * mantisse bit while watching out for carry bits */

    if (x < y)
    {
        ++fp.highlow.lx;
        if (fp.highlow.lx == 0)
        {
            ++fp.highlow.hx;
        }
    }
    else
    {
        if (fp.highlow.lx == 0)
        {
            --fp.highlow.hx;
        }
        --fp.highlow.lx;
    }
    return fp.d;
}

double
nexttoward(double x, long double y)
{
    return nextafter(x, (double)y);
}

double
fdim(double x, double y)
{
    int classx = __fpclassifyd(x);
    int classy = __fpclassifyd(y);

    if (((classx == FP_NAN) || (classy == FP_NAN)) ||
        ((classx == FP_INFINITE) && (classy == FP_INFINITE)))
    {
        errno = ERANGE;
        return NAN;
    }

    return (x <= y) ? 0.0 : x - y;
}

double
fmax(double x, double y)
{
    if (isnan(x))
    {
        return y;
    }
    if (isnan(y))
    {
        return x;
    }

    return (x > y) ? x : y;
}

double
fmin(double x, double y)
{
    if (isnan(x))
    {
        return y;
    }
    if (isnan(y))
    {
        return x;
    }
    return (x < y) ? x : y;
}

double
fma(double x, double y, double z)
{
    return (x*y) + z;
}
