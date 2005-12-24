/*
 * complex.c  --  ISO/IEC 9899:1999 (E)  -- Section 7.3
 *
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

#include "include/math.h"
#include "include/complex.h"

#ifdef _MSC_VER
    #pragma warning(disable:4514)
#endif

#define PI   3.14159265358979323846
#define PI_2 1.57079632679489661923

__DOUBLE_COMPLEX cacos(__DOUBLE_COMPLEX z)
{
    return PI_2 + I*clog(z*I + csqrt(1-z*z));
}

__DOUBLE_COMPLEX casin(__DOUBLE_COMPLEX z)
{
    return -1.0 * I * clog(z*I + csqrt(1 - z*z));
}

__DOUBLE_COMPLEX catan(__DOUBLE_COMPLEX z)
{
    return 0.5 * I * (clog(1.0 - z*I) - clog(z*I + 1.0));
}

__DOUBLE_COMPLEX ccos(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return (cos(x) * cosh(y) - I * sin(x) * sinh(y));
}

__DOUBLE_COMPLEX csin(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return (sin(x)*cosh(y) + I * cos(x) * sinh(y));
}

__DOUBLE_COMPLEX ctan(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return ((sin(2*x) + I * sinh(2*y)) / (cos(2*x) + cosh(2*y)));
}

__DOUBLE_COMPLEX cacosh(__DOUBLE_COMPLEX z)
{
    return clog(z + csqrt(z - 1.0)*csqrt(z + 1.0));
}

__DOUBLE_COMPLEX casinh(__DOUBLE_COMPLEX z)
{
    return clog(z + csqrt(z*z+1));
}

__DOUBLE_COMPLEX catanh(__DOUBLE_COMPLEX z)
{
    return 0.5*(clog(1+z)-clog(1-z));
}

__DOUBLE_COMPLEX ccosh(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return (cosh(x) * cos(y) + I * sinh(x) * sin(y));
}

__DOUBLE_COMPLEX csinh(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return (sinh(x) * cos(y) + I * cosh(x) * sin(y));
}

__DOUBLE_COMPLEX ctanh(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return ((sinh(2*x) + I * sin(2*y)) / (cosh(2*x) + cos(2*y)));
}

__DOUBLE_COMPLEX cexp(__DOUBLE_COMPLEX z)
{
    double ex = exp(creal(z));
    return ex * cos(cimag(z)) + I * sin(cimag(z));
}

__DOUBLE_COMPLEX clog(__DOUBLE_COMPLEX z)
{
    if (cimag(z) == 0 && creal(z) < 0)
    {
        return log(-creal(z))+PI*I;
    }
    else
    {
        return log(cabs(z)) + I*carg(z);
    }
}

double cabs(__DOUBLE_COMPLEX z)
{
    double x, y;
    x = creal(z);
    y = cimag(z);
    return sqrt(x*x + y*y);
}

__DOUBLE_COMPLEX cpow(__DOUBLE_COMPLEX x, __DOUBLE_COMPLEX y)
{
    return cexp(y * clog(x));
}

__DOUBLE_COMPLEX csqrt(__DOUBLE_COMPLEX z)
{
    return cpow(z,0.5);
}

double carg(__DOUBLE_COMPLEX z)
{
    return atan2(cimag(z), creal(z));
}

double cimag(__DOUBLE_COMPLEX z)
{
#if defined(_MSC_VER)
    return z.imag();
#elif defined(__GNUC__)
    return __imag__ z;
#endif
}

__DOUBLE_COMPLEX cproj(__DOUBLE_COMPLEX z)
{
    if (isinf((float)creal(z)) || isinf((float)cimag(z)))
    {
        return INFINITY + I * copysign(0.0, cimag(z));
    }
    else
    {
        double d = creal(z)*creal(z) + cimag(z)*cimag(z) + 1.0;
        return (2.0 * creal(z))/d + I * ((2.0 * cimag(z))/d);
    }
}

__DOUBLE_COMPLEX conj(__DOUBLE_COMPLEX z)
{
#if defined(_MSC_VER)
    return __DOUBLE_COMPLEX(z.real(), -z.imag());
#elif defined(__GNUC__)
    return ~z;
#endif
}

double creal(__DOUBLE_COMPLEX z)
{
#if defined(_MSC_VER)
    return z.real();
#elif defined(__GNUC__)
    return __real__ z;
#endif
}
