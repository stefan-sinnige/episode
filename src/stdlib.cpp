/* 
 * stdlib.cpp -- ISO/IEC 9899:1999 (E) -- Section 7.20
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

#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <string.h>
#include <tls.h>

/* ======================================================================
 * Internal functions
 * ====================================================================== */

unsigned __longlong
__strtoull(
    const char         *nptr, 
    char              **endptr, 
    int                 base,
    unsigned __longlong llong_max,
    unsigned __longlong llong_min,
    int                *error)
{
    unsigned char       c;
    char                sign  = '+';
    const char         *cp    = nptr;
    unsigned __longlong  value = 0;
    unsigned __longlong  max_div, max_mod;

    /* By default, set the endptr to nptr which is needed in case of a
     * conversion error. This is a short-cut such that we do not have to
     * do this all the time we leave the function in case of an error. If
     * conversion is successful, the endptr will be changed accordingly. */

    *error = 0;
    if (endptr) 
    {
        *endptr = (char*)nptr;
    }

    /* Check the arguments */

    if (nptr == 0 || (base != 0 && (base == 1 || base > 36))) 
    {
        return 0;
    }

    /* Skip over white space */
    
    while (isspace(*cp)) ++cp;
    
    /* Check the sign */

    if (*cp == '-' || *cp == '+')
    {
        sign = *cp++;
    }

    /* Skip over white space */
    
    while (isspace(*cp)) ++cp;
    
    /* Special condition is base is 0: check for 0<octal> or 0[xX]<hex>. We
     * also handle the optional 0[xX] if base is predefined to be 16. */

    if (base == 0 || base == 16)
    {
        if (*cp == '0' && (*(cp+1) == 'x' || *(cp+1) == 'X'))
        {
            base = 16;
            cp += 2;
        }
        else
        {
            if (base == 0)
            {
                base = ((*cp == '0') ? 8 : 10);
            }
        }
    }

    /* Skip over leading 0's */

    while (*cp == '0') ++cp;

    /* Setup the maximum value, that is, LLONG_MAX/LLONG_MIN divided by base
     * and modulo base. */

    if (sign == '+' || (llong_max == llong_min))
    {
        max_div = llong_max / base;
        max_mod = llong_max % base;
    }
    else
    {
        max_div = llabs(((__longlong)llong_min) / base);
        max_mod = llabs(((__longlong)llong_min) % base);
    }

    /* Get the integer */

    for(;;++cp)
    {
        /* Check the character [0-9a-zA-Z] and get its associated value */

        c = *cp;
        if (isdigit(c))
        {
            c -= '0';
        }
        else
        if (c >= 'a' && c <= 'z')
        {
            c -= 'a' - 10;
        }
        else
        if (c >= 'A' && c <= 'Z')
        {
            c -= 'A' - 10;
        }
        else
        {
            break;
        }

        /* If the character is larger than the base, then we're done. Other-
         * wise, the value is processed. */
        
        if (c >= base)
        {
            break;
        }

        /* Check against out-of-range errors. If this occurs, the value
         * will be equal to the maximum/minimum value. */

        if (value > max_div || (value == max_div && c > max_mod))
        {
            if (llong_max != llong_min)
            {
                value = (sign == '+' ? llong_max : llong_min);
            }
            else
            {
                value = llong_max;
            }
            *error = ERANGE;
            break;
        }

        /* All checks allright, we can safely process this character. */

        value *= base;
        value += c;
    }

    /* If we come here, the conversion is allright (or might have been cut
     * off to the maximum/minimum value). */

    if (!(*error) && endptr)
    {
        *endptr = (char*)cp;
    }
    if (sign == '-')
    {
        /* In case of ERANGE error, the sign is already correct */
        value = (!(*error)) ? -(__longlong)value : value;
    }
    return value;
}

long double 
__strtold(
    const char* nptr, 
    char **endptr,
    int    max10exp,
    int    min10exp,
    int    max2exp,
    int    min2exp,
    double huge_val,
    int   *error)
{
    char        isign = '+';    /* Integral/fractional sign */
    char        esign = '+';    /* Exponential sign */
    const char *cp    = nptr;
    long double integral;
    long double fractional;
    int         exponent;
    long double multiplier;
    long double value; 

    /* By default, set the endptr to nptr which is needed in case of a
     * conversion error. This is a short-cut such that we do not have to
     * do this all the time we leave the function in case of an error. If
     * conversion is successful, the endptr will be changed accordingly. */

    *error = 0;
    if (endptr) 
    {
        *endptr = (char*)nptr;
    }

    /* Check the arguments */

    if (nptr == 0)
    {
        return 0;
    }

    /* Skip over white space */
    
    while (isspace(*cp)) ++cp;
    
    /* Check the sign */

    if (*cp == '-' || *cp == '+')
    {
        isign = *cp++;

        /* Skip over white space */
    
        while (isspace(*cp)) ++cp;
    }

    /* Check if we have NaN  */

    if (tolower(* cp  )  == 'n' && 
        tolower(*(cp+1)) == 'a' && 
        tolower(*(cp+2)) == 'n')
    {
        cp += 3;

        /* Check for NAN(...) */

        if (*cp == '(')
        {
            while (*cp != ')')
            {
                if (*cp == 0)
                {
                    *error = ERANGE;
                    return (isign == '+' ? huge_val : -huge_val);
                }
                ++cp;
            }
            ++cp;
        }
        
        value = NAN;
    }

    /* Check if we have Infinity  */

    else
    if (tolower(* cp  )  == 'i' && 
        tolower(*(cp+1)) == 'n' && 
        tolower(*(cp+2)) == 'f')
    {
        cp += 3;

        /* We can have 'infinity' */

        if (tolower(* cp  )  == 'i' &&
            tolower(*(cp+1)) == 'n' &&
            tolower(*(cp+2)) == 'i' &&
            tolower(*(cp+3)) == 't' &&
            tolower(*(cp+4)) == 'y')
        {
            cp += 5;
        }
        value = INFINITY;
    }

    /* Get a hexadecimal floating point */

    else
    if (*cp == '0' && tolower(*(cp+1)) == 'x')
    {
        signed char   shift;
        uint64_t      x;
        __ieee_64__   val;

        #define SIGN_MASK  0x80000000
        #define EXPO_MASK  0x7FF00000

        /* Accept the 0[xX] */

        cp += 2;
        /* Set the sign bit */

        val.highlow.hx = val.highlow.lx = 0;
        if (isign == '-') {
            val.highlow.hx |= SIGN_MASK;
        }

        /* Get the mantisse. We can only work with normalized values, so we
         * expect a '1.' now */
        
        if (*cp != '1' || *(cp+1) != '.')
        {
            *error = ERANGE;
            return (isign == '+' ? huge_val : -huge_val);
        }
        cp += 2;
        
        shift=16;
        for(;isxdigit(*cp) && shift >= 0; shift -=4, ++cp)
        {
            x = (*cp <= '9') ? *cp - '0' : tolower(*cp) - 'a' + 10;
            val.highlow.hx |= x << shift;
        }
        shift=32; 
        for(;isxdigit(*cp) && shift >= 0; shift -=4, ++cp)
        {
            x = (*cp <= '9') ? *cp - '0' : tolower(*cp) - 'a' + 10;
            val.highlow.lx |= x << shift;
        }
        
        /* Get the exponent */

        exponent = 0;
        if (tolower(*cp++) != 'p')
        {
            *error = ERANGE;
            return (isign == '+' ? huge_val : -huge_val);
        }
        esign = '+';
        if (*cp == '-' || *cp == '+')
        {
            esign = *cp++;
        }
        while (isdigit(*cp))
        {
            exponent = exponent * 10 + (*cp++ - '0');
        }
        if (esign == '-')
        {
            exponent = -exponent;
        }
        if (exponent > max2exp || exponent < min2exp)
        {
            *error = ERANGE;
            return (isign == '+' ? huge_val : -huge_val);
        }
        exponent += 1023;
        val.highlow.hx |= ((uint64_t)exponent << 20) & EXPO_MASK;
        value = val.d;
    }

    /* Otherwise get decimal floating number. */

    else
    {
        /* Get the integral part */
        
        integral = 0;
        while (isdigit(*cp))
        {
            integral = integral * 10 + (*cp - '0');
            ++cp;
        }

        /* Get the fractional part */

        fractional = 0;
        multiplier = 0.1;
        if (*cp == '.')
        {
            ++cp;
            while (isdigit(*cp))
            {
                fractional  = fractional + (*cp - '0') * multiplier;
                multiplier *= 0.1;
                ++cp;
            }
        }

        /* Get the exponent */

        exponent = 0;
        if (*cp == 'e' || *cp == 'E')
        {
            ++cp;
            if (*cp == '-' || *cp == '+')
            {
                esign = *cp++;
            }
            while(isdigit(*cp))
            {
                exponent = exponent*10 + (*cp - '0');
                ++cp;
            }
            if (esign == '-')
            {
                exponent = -exponent;
            }
            if (exponent > max10exp || exponent < min10exp)
            {
                *error = ERANGE;
                return (isign == '+' ? huge_val : -huge_val);
            }
        }

        /* Add it all together */

        value = integral + fractional;
        if (isign == '-')
        {
            value = -value;
        }
        value *= pow(10,exponent);
    }

    /* If the conversion went allright, we end up here */

    if (!(*error) && endptr)
    {
        *endptr = (char*)cp;
    }
    return value;
}
/* ======================================================================
 * Exported functions
 * ====================================================================== */

double
atof(const char* nptr)
{
    int error;          /* Errors will be ignored */
    return (double)__strtold(nptr, (char**)NULL, DBL_MAX_10_EXP, DBL_MIN_10_EXP,
                    DBL_MAX_EXP, DBL_MIN_EXP, HUGE_VAL, &error);
}

int
atoi(const char* nptr)
{
    int error;          /* Errors will be ignored */
    return (int)__strtoull(nptr, (char**)NULL, 10, INT_MAX, INT_MIN, &error);
}

long
atol(const char* nptr)
{
    int error;          /* Errors will be ignored */
    return (long)__strtoull(nptr, (char**)NULL, 10, LONG_MAX, LONG_MIN, &error);
}

__longlong
atoll(const char* nptr)
{
    int error;          /* Errors will be ignored */
    return (__longlong)__strtoull(nptr, (char**)NULL, 10, LLONG_MAX, LLONG_MIN, 
            &error);
}

float
strtof(const char* nptr, char** endptr)
{
    float result;
    int error;

    result = (float) __strtold(nptr, endptr, FLT_MAX_10_EXP, FLT_MIN_10_EXP,
                    FLT_MAX_EXP, FLT_MIN_EXP, HUGE_VALF, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}
    
double
strtod(const char* nptr, char** endptr)
{
    double result;
    int error;

    result = (double)__strtold(nptr, endptr, DBL_MAX_10_EXP, DBL_MIN_10_EXP,
                    DBL_MAX_EXP, DBL_MIN_EXP, HUGE_VAL, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}
    
long double
strtold(const char* nptr, char** endptr)
{
    long double result;
    int error;

    result = __strtold(nptr, endptr, LDBL_MAX_10_EXP, LDBL_MIN_10_EXP,
                    LDBL_MAX_EXP, LDBL_MIN_EXP, HUGE_VALL, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}
    
__longlong
strtoll(const char* nptr, char **endptr, int base)
{
    __longlong result;
    int error;

    result = __strtoull(nptr, endptr, base, LLONG_MAX, LLONG_MIN, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}

long
strtol(const char* nptr, char **endptr, int base)
{
    long result;
    int error;

    result = (long)__strtoull(nptr, endptr, base, LONG_MAX, LONG_MIN, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}

unsigned __longlong
strtoull(const char* nptr, char **endptr, int base)
{
    unsigned __longlong result;
    int error;

    result = __strtoull(nptr, endptr, base, ULLONG_MAX, ULLONG_MAX, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}

unsigned long
strtoul(const char* nptr, char **endptr, int base)
{
    unsigned long result;
    int error;

    result =  (unsigned long)__strtoull(nptr, endptr, base, ULONG_MAX, 
            ULONG_MAX, &error);
    if (error)
    {
        __seterrno(error);
    }
    return result;
}

int
rand(void)
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    tls->seed_ = tls->seed_ * 1103515245 + 12345;
    return (tls->seed_ & RAND_MAX);
}

void
srand(unsigned int seed)
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    tls->seed_ = seed;
}

void*
calloc(size_t nmemb, size_t size)
{
    size_t sz = nmemb * size;
    void *space = malloc(sz);
    if (space)
    {
        memset(space, 0, sz);
    }
    return space;
}

void*
malloc(size_t size)
{
    return User::Alloc(size);
}

void
free(void* mem)
{
    User::Free(mem);
}

void
abort()
{
    User::Abort();
}

void
exit(int reason)
{
    User::Exit(reason);
}

__longlong
llabs(__longlong i)
{
    return (i < 0 ? -i : i);
}

/* vi: set ai ts=4 expandtab: */

