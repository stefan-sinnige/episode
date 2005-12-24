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

#if defined (_MSC_VER)
    #pragma warning(disable:4514)
#endif

#include <complex.h>
#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#if defined (_MSC_VER)
    #pragma warning(disable:4514)
#endif

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
        ++s1, ++s2;
    return (*s1 == *s2);
}

#define TESTRI(func,R,I)                                                \
    sprintf(rbuf, "%10.5E", creal(w));                                  \
    sprintf(ibuf, "%10.5E", cimag(w));                                  \
    if (errno != 0) {                                                   \
        printf("%s returned an unexpected error\n", func);              \
        ++errors;                                                       \
    }                                                                   \
    else                                                                \
    if ((strequal(rbuf, #R) != 0) || (strequal(ibuf, #I) != 0)) {       \
        printf("%s not functioning properly\n", func);                  \
        printf("(%s,%s) != (%s,%s)\n", rbuf, ibuf, R, I);               \
        ++errors;                                                       \
    }
    
#define TESTR(func,R)                                                   \
    sprintf(rbuf, "%10.5E", d);                                         \
    if (errno != 0) {                                                   \
        printf("%s returned an unexpected error\n", func);              \
        ++errors;                                                       \
    }                                                                   \
    else                                                                \
    if (strequal(rbuf, #R) != 0) {                                      \
        printf("%s not functioning properly\n", func);                  \
        printf("\"%s\" != \"%s\"\n", rbuf, #R);                         \
        ++errors;                                                       \
    }

#define TESTI(func,I)                                                   \
    sprintf(ibuf, "%10.5E", d);                                         \
    if (errno != 0) {                                                   \
        printf("%s returned an unexpected error\n", func);              \
        ++errors;                                                       \
    }                                                                   \
    else                                                                \
    if (strequal(ibuf, #I) != 0) {                                      \
        printf("%s not functioning properly\n", func);                  \
        printf("\"%s\" != \"%s\"\n", ibuf, #I);                         \
        ++errors;                                                       \
    }

#define TESTNANR(func)                                                  \
    if (!isnan(creal(w))) {                                             \
        printf("%s (real) should return NAN\n", func);                  \
        ++errors;                                                       \
    }

#define TESTNANI(func)                                                  \
    if (!isnan(cimag(w))) {                                             \
        printf("%s (imag) should return NAN\n", func);                  \
        ++errors;                                                       \
    }

#define TESTNOERROR(func)                                               \
    if (errno != 0) {                                                   \
        printf("%s should return no error\n", func);                    \
        ++errors;                                                       \
    }

#define TESTEDOM(func)                                                  \
    if (errno != EDOM) {                                                \
        printf("%s should return EDOM but returned %d\n", func, errno); \
        ++errors;                                                       \
    }

#define TESTERANGE(func)                                                \
    if (errno != ERANGE) {                                              \
        printf("%s should return ERANGE but returned %d\n", func,       \
                                                            errno);     \
        ++errors;                                                       \
    }

#if defined (_MSC_VER)
extern "C" int
#else
extern int
#endif
test_complex()
{
    int errors = 0;
    double d;
    __DOUBLE_COMPLEX w, z;
    __DOUBLE_COMPLEX ur =  2 + 3*I;
    __DOUBLE_COMPLEX ul = -2 + 3*I;
    __DOUBLE_COMPLEX ll = -2 - 3*I;
    __DOUBLE_COMPLEX lr =  2 - 3*I;
    char rbuf[20], ibuf[20];

    printf("[complex.h]\n");

    /* ===================================================================
     * CACOS 
     * =================================================================== */

    /*
     * Basic quadrant
     */

    errno= 0;
    w = cacos(ur);
    TESTRI("cacos (upper right plane)  ",  1.00014E+00, -1.98338E+00);
    errno= 0;
    w = cacos(ul);
    TESTRI("cacos (upper left plane)   ",  2.14144E+00, -1.98338E+00);
    errno= 0;
    w = cacos(ll);
    TESTRI("cacos (lower left plane)   ",  2.14144E+00,  1.98338E+00);
    errno= 0;
    w = cacos(lr);
    TESTRI("cacos (lower right plane)  ",  1.00014E+00,  1.98338E+00);

    /* 
     * Branch cuts
     */

    errno= 0;
    z = 2 + 0*I; 
    w = cacos(z);
    TESTRI("cacos (branch cut #1)      ",  0.00000E+00,  1.31695E+00);
    errno= 0;
    z = -2 + 0*I; 
    w = cacos(z);
    TESTRI("cacos (branch cut #2)      ",  3.14159E+00, -1.31695E+00);

    /*
     * Appendix G
     */

    errno= 0;
    z = 0 + 0*I;
    w = cacos(z);
    TESTRI("cacos (0+i0)",  1.57079E+00,  0.00000E+00);
    errno= 0;
    z = -0 + 0*I;
    w = cacos(z);
    TESTRI("cacos (-0+i0)",  1.57079E+00,  0.00000E+00);
    errno = 0;
#ifdef _MSC_VER
    z = __complex__(0,NAN);
#else
    z = 0 + NAN*I;
#endif
    w = cacos(z);
    TESTR("cacos (0+iNaN)",  1.57079E+00);
    TESTNANI("cacos (0+iNaN)");
    errno = 0;
    z = 1 + NAN*I;
    w = cacos(z);
    TESTEDOM("cacos(x+iNaN)");
    TESTNANR("cacos (x+iNaN)");
    TESTNANI("cacos (x+iNaN)");
    
#if 0
    /* CASIN */

    errno= 0;
    w = casin(ur);
    TESTRI("casin (upper right plane)  ",  5.70652E-01,  1.98338E+00);
    errno= 0;
    w = casin(ul);
    TESTRI("casin (upper left plane)   ", -5.70652E-01,  1.98338E+00);
    errno= 0;
    w = casin(ll);
    TESTRI("casin (lower left plane)   ", -5.70652E-01, -1.98338E+00);
    errno= 0;
    w = casin(lr);
    TESTRI("casin (lower right plane)  ",  5.70652E-01, -1.98338E+00);
    errno= 0;
    z = 2 + 0 * I;
    w = casin(z);
    /* This should be the result:
     * TESTRI("casin (branch cut #1)      ",  1.57079E+00, -1.31695E+00);
     */
    TESTEDOM("casin (branch cut #1)");
    TESTNAN( "casin (branch cut #1)");
    errno= 0;
    z = -2 + 0 * I;
    w = casin(z);
    /* This should be the result:
     * TESTRI("casin (branch cut #2)      ", -1.57079E+00,  1.31695E+00);
     */
    TESTEDOM("casin (branch cut #2)");
    TESTNAN( "casin (branch cut #2)");
    errno= 0;
    z = 0.1 + 0*I;
    w = casin(z);
    TESTRI("casin (between branch cuts)",  1.00167E-01,  0.00000E+00);

    /* CATAN */

    errno= 0;
    w = catan(ur);
    TESTRI("catan (upper right plane)  ",  1.40992E+00,  2.29072E-01);
    errno= 0;
    w = catan(ul);
    TESTRI("catan (upper left plane)   ", -1.40992E+00,  2.29072E-01);
    errno= 0;
    w = catan(ll);
    TESTRI("catan (lower left plane)   ", -1.40992E+00, -2.29072E-01);
    errno= 0;
    w = catan(lr);
    TESTRI("catan (lower right plane)  ",  1.40992E+00, -2.29072E-01);
    errno= 0;
    z = 0 + 2 * I;
    w = catan(z);
    TESTRI("catan (branch cut #1)      ",  1.57079E+00,  5.49306E-01);
    errno= 0;
    z = 0 - 2 * I;
    w = catan(z);
    TESTRI("catan (branch cut #2)      ", -1.57079E+00, -5.49306E-01);
    errno= 0;
    z = 0.5 + 0*I;
    w = catan(z);
    TESTRI("catan (between branch cuts)",  4.63647E-01,  0.00000E+00);

    /* CCOS */
    
    errno= 0;
    w = ccos(ur);
    TESTRI("ccos (upper right plane)",  -4.18962E+00, -9.10922E+00);
    errno= 0;
    w = ccos(ul);
    TESTRI("ccos (upper left plane) ",  -4.18962E+00,  9.10922E+00);
    errno= 0;
    w = ccos(ll);
    TESTRI("ccos (lower left plane) ",  -4.18962E+00, -9.10922E+00);
    errno= 0;
    w = ccos(lr);
    TESTRI("ccos (lower right plane)",  -4.18962E+00,  9.10922E+00);

    /* CSIN */

    errno= 0;
    w = csin(ur);
    TESTRI("csin (upper right plane)",   9.15449E+00, -4.16890E+00);
    errno= 0;
    w = csin(ul);
    TESTRI("csin (upper left plane) ",  -9.15449E+00, -4.16890E+00);
    errno= 0;
    w = csin(ll);
    TESTRI("csin (lower left plane) ",  -9.15449E+00,  4.16890E+00);
    errno= 0;
    w = csin(lr);
    TESTRI("csin (lower right plane)",   9.15449E+00,  4.16890E+00);

    /* CTAN */

    errno= 0;
    w = ctan(ur);
    TESTRI("ctan (upper right plane)",  -3.76402E-03,  1.00323E+00);
    errno= 0;
    w = ctan(ul);
    TESTRI("ctan (upper left plane) ",   3.76402E-03,  1.00323E+00);
    errno= 0;
    w = ctan(ll);
    TESTRI("ctan (lower left plane) ",   3.76402E-03, -1.00323E+00);
    errno= 0;
    w = ctan(lr);
    TESTRI("ctan (lower right plane)",  -3.76402E-03, -1.00323E+00);

    /* CACOSH */

    errno= 0;
    w = cacosh(ur);
    TESTRI("cacosh (upper right plane) ",  1.98338E+00,  1.00014E+00);
    errno= 0;
    w = cacosh(ul);
    TESTRI("cacosh (upper left plane)  ",  1.98338E+00,  2.14144E+00);
    errno= 0;
    w = cacosh(ll);
    TESTRI("cacosh (lower left plane)  ",  1.98338E+00, -2.14144E+00);
    errno= 0;
    w = cacosh(lr);
    TESTRI("cacosh (lower right plane) ",  1.98338E+00, -1.00014E+00);
    errno= 0;
    z = -2 + 0 * I;
    w = cacosh(z);
    TESTRI("cacosh (branch cut #1)     ",  1.31695E+00,  3.14159E+00);
    errno= 0;
    z =  2 + 0 * I;
    w = cacosh(z);
    TESTRI("cacosh (outside branch cut)",  1.31695E+00,  0.00000E+00);

    /* CASINH */

    errno= 0;
    w = casinh(ur);
    TESTRI("casinh (upper right plane)  ",  1.96863E+00,  9.64658E-01);
    errno= 0;
    w = casinh(ul);
    TESTRI("casinh (upper left plane)   ", -1.96863E+00,  9.64658E-01);
    errno= 0;
    w = casinh(ll);
    TESTRI("casinh (lower left plane)   ", -1.96863E+00, -9.64658E-01);
    errno= 0;
    w = casinh(lr);
    TESTRI("casinh (lower right plane)  ",  1.96863E+00, -9.64658E-01);
    errno= 0;
    z = 0 - 2 * I;
    w = casinh(z);
    /* This should be the result:
     * TESTRI("casinh (branch cut #1)      ", -1.31695E+00, -1.57079E+00);
     */
    TESTNAN( "casinh (branch cut #1)");
    TESTEDOM("casinh (branch cut #1)");
    errno= 0;
    z = 0 + 2 * I;
    w = casinh(z);
    /* This should be the result:
     * TESTRI("casinh (branch cut #2)      ",  1.31695E+00,  1.57079E+00);
     */
    TESTNAN( "casinh (branch cut #2)");
    TESTEDOM("casinh (branch cut #2)");
    errno= 0;
    z = 0 + 0.5*I;
    w = casinh(z);
    TESTRI("casinh (between branch cuts)",  0.00000E+00,  5.23598E-01);

    /* CATANH */

    errno= 0;
    w = catanh(ur);
    TESTRI("catanh (upper right plane)  ",  1.46946E-01,  1.33897E+00);
    errno= 0;
    w = catanh(ul);
    TESTRI("catanh (upper left plane)   ", -1.46946E-01,  1.33897E+00);
    errno= 0;
    w = catanh(ll);
    TESTRI("catanh (lower left plane)   ", -1.46946E-01, -1.33897E+00);
    errno= 0;
    w = catanh(lr);
    TESTRI("catanh (lower right plane)  ",  1.46946E-01, -1.33897E+00);
    errno= 0;
    z = -2  + 0 * I;
    w = catanh(z);
    TESTRI("catanh (branch cut #1)      ", -5.49306E-01,  1.57079E+00);
    errno= 0;
    z =  2  + 0 * I;
    w = catanh(z);
    TESTRI("catanh (branch cut #2)      ",  5.49306E-01, -1.57079E+00);
    errno= 0;
    z = 0.5 + 0 * I;
    w = catanh(z);
    TESTRI("catanh (between branch cuts)",  5.49306E-01,  0.00000E+00);

    /* CCOSH */

    errno= 0;
    w = ccosh(ur);
    TESTRI("ccosh (upper right plane)  ", -3.72454E+00,  5.11822E-01);
    errno= 0;
    w = ccosh(ul);
    TESTRI("ccosh (upper left plane)   ", -3.72454E+00, -5.11822E-01);
    errno= 0;
    w = ccosh(ll);
    TESTRI("ccosh (lower left plane)   ", -3.72454E+00,  5.11822E-01);
    errno= 0;
    w = ccosh(lr);
    TESTRI("ccosh (lower right plane)  ", -3.72454E+00, -5.11822E-01);

    /* CSINH*/

    errno= 0;
    w = csinh(ur);
    TESTRI("csinh (upper right plane)  ", -3.59056E+00,  5.30921E-01);
    errno= 0;
    w = csinh(ul);
    TESTRI("csinh (upper left plane)   ",  3.59056E+00,  5.30921E-01);
    errno= 0;
    w = csinh(ll);
    TESTRI("csinh (lower left plane)   ",  3.59056E+00, -5.30921E-01);
    errno= 0;
    w = csinh(lr);
    TESTRI("csinh (lower right plane)  ", -3.59056E+00, -5.30921E-01);

    /* CTANH*/

    errno= 0;
    w = ctanh(ur);
    TESTRI("ctanh (upper right plane)  ",  9.65385E-01, -9.88437E-03);
    errno= 0;
    w = ctanh(ul);
    TESTRI("ctanh (upper left plane)   ", -9.65385E-01, -9.88437E-03);
    errno= 0;
    w = ctanh(ll);
    TESTRI("ctanh (lower left plane)   ", -9.65385E-01,  9.88437E-03);
    errno= 0;
    w = ctanh(lr);
    TESTRI("ctanh (lower right plane)  ",  9.65385E-01,  9.88437E-03);

    /* CEXP */

    errno= 0;
    w = cexp(ur);
    TESTRI("cexp (upper right plane ",  -7.31511E+00,  1.04274E+00);
    errno= 0;
    w = cexp(ul);
    TESTRI("cexp (upper left plane) ",  -1.33980E-01,  1.90985E-02);
    errno= 0;
    w = cexp(ll);
    TESTRI("cexp (lower left plane) ",  -1.33980E-01, -1.90985E-02);
    errno= 0;
    w = cexp(lr);
    TESTRI("cexp (lower right plane)",  -7.31511E+00, -1.04274E+00);

    /* CLOG */

    errno= 0;
    w = clog(ur);
    TESTRI("clog (upper right plane  ",   1.28247E+00,  9.82793E-01);
    errno= 0;
    w = clog(ul);
    TESTRI("clog (upper left plane)  ",   1.28247E+00,  2.15879E+00);
    errno= 0;
    w = clog(ll);
    TESTRI("clog (lower left plane)  ",   1.28247E+00, -2.15879E+00);
    errno= 0;
    w = clog(lr);
    TESTRI("clog (lower right plane) ",   1.28247E+00, -9.82793E-01);
    errno= 0;
    z = -2 + 0 * I;
    w = clog(z);
    TESTRI("clog (branch cut)        ",   6.93147E-01,  3.14159E+00);
    errno= 0;
    z = 2 + 0 * I;
    w = clog(z);
    TESTRI("clog (outside branch cut)",  6.93147E-01,  0.00000E+00);

    /* CABS */
    
    errno= 0;
    d = cabs(ur);
    TEST2("cabs (upper right plane)",   3.60555E+00);
    errno= 0;
    d = cabs(ul);
    TEST2("cabs (upper left plane) ",   3.60555E+00);
    errno= 0;
    d = cabs(ll);
    TEST2("cabs (lower left plane) ",   3.60555E+00);
    errno= 0;
    d = cabs(lr);
    TEST2("cabs (lower right plane)",   3.60555E+00);

    /* CPOW */

    errno= 0;
    w = cpow(ur, 4+5*I);
    TESTRI("cpow (upper right plane #1)",  -7.53045E-01, -9.86428E-01);
    errno= 0;
    w = cpow(ul, 4+5*I);
    TESTRI("cpow (upper left plane #1) ",  -2.73907E-03,  2.12754E-03);
    errno= 0;
    w = cpow(ll, 4+5*I);
    TESTRI("cpow (lower left plane #1) ",  -4.99692E+06, -6.54557E+06);
    errno= 0;
    w = cpow(lr, 4+5*I);
    TESTRI("cpow (lower right plane #1)",  -1.81754E+04,  1.41175E+04);
    errno= 0;
    w = cpow(4+5*I,ur);
    TESTRI("cpow (upper right plane #2)",   1.31593E+00,  2.45815E+00);
    errno= 0;
    w = cpow(4+5*I,ul);
    TESTRI("cpow (upper left plane #2) ",  -1.33371E-03, -9.86094E-04);
    errno= 0;
    w = cpow(4+5*I,ll);
    TESTRI("cpow (lower left plane #2) ",   1.69268E-01, -3.16193E-01);
    errno= 0;
    w = cpow(4+5*I,lr);
    TESTRI("cpow (lower right plane #2)",  -4.84778E+02,  3.58424E+02);

    /* CSQRT */
    
    errno= 0;
    w = csqrt(ur);
    TESTRI("csqrt (upper right plane) ",  1.67414E+00,  8.95977E-01);
    errno= 0;
    w = csqrt(ul);
    TESTRI("csqrt (upper left plane)  ",   8.95977E-01,  1.67414E+00);
    errno= 0;
    w = csqrt(ll);
    TESTRI("csqrt (lower left plane)  ",   8.95977E-01, -1.67414E+00);
    errno= 0;
    w = csqrt(lr);
    TESTRI("csqrt (lower right plane) ",  1.67414E+00, -8.95977E-01);
    errno= 0;
    z = -2 + 0 * I;
    w = csqrt(z);
    TESTRI("csqrt (branch cut)        ",  0.00000E+00, 1.41421E+00);
    errno= 0;
    z = 2 + 0 * I;
    w = csqrt(z);
    TESTRI("csqrt (outside branch cut)",  1.41421E+00,  0.00000E+00);

    /* CARG */

    errno= 0;
    d = carg(ur);
    TEST2("carg (upper right plane) ",  9.82793E-01);
    errno= 0;
    d = carg(ul);
    TEST2("carg (upper left plane)  ",  2.15879E+00);
    errno= 0;
    d = carg(ll);
    TEST2("carg (lower left plane)  ", -2.15879E+00);
    errno= 0;
    d = carg(lr);
    TEST2("carg (lower right plane) ", -9.82793E-01);
    errno= 0;
    z = -2 + 0 * I;
    d = carg(z);
    TEST2("carg (branch cut)        ",  3.14159E+00);
    errno= 0;
    z = 2 + 0 * I;
    d = carg(z);
    TEST2("carg (outside branch cut)",  0.00000E+00);

    /* CPROJ */

    errno= 0;
    w = cproj(ur);
    TESTRI("cproj (upper right plane) ",  2.85714E-01,  4.28571E-01);
    errno= 0;
    w = cproj(ul);
    TESTRI("cproj (upper left plane)  ", -2.85714E-01,  4.28571E-01);
    errno= 0;
    w = cproj(lr);
    TESTRI("cproj (lower left plane)  ",  2.85714E-01, -4.28571E-01);
    errno= 0;
    w = cproj(ll);
    TESTRI("cproj (lower right plane) ", -2.85714E-01, -4.28571E-01);
    errno= 0;

    /* CIMAG */

    errno= 0;
    d = cimag(ur);
    TEST2("cimag (upper right plane) ",  3.00000E+00);
    errno= 0;
    d = cimag(ul);
    TEST2("cimag (uppr left plane)   ",  3.00000E+00);
    errno= 0;
    d = cimag(ll);
    TEST2("cimag (lower left plane)  ", -3.00000E+00);
    errno= 0;
    d = cimag(lr);
    TEST2("cimag (lower right plane) ", -3.00000E+00);

    /* CONJ */

    errno= 0;
    w = conj(ur);
    TESTRI("conj (upper right plane)",   2.00000E+00, -3.00000E+00);
    errno= 0;
    w = conj(ul);
    TESTRI("conj (upper left plane) ",  -2.00000E+00, -3.00000E+00);
    errno= 0;
    w = conj(ll);
    TESTRI("conj (lower left plane) ",  -2.00000E+00,  3.00000E+00);
    errno= 0;
    w = conj(lr);
    TESTRI("conj (lower right plane)",   2.00000E+00,  3.00000E+00);

    /* CREAL */

    errno= 0;
    d = creal(ur);
    TEST2("creal (upper right plane)",  2.00000E+00);
    errno= 0;
    d = creal(ul);
    TEST2("creal (upper left plane) ", -2.00000E+00);
    errno= 0;
    d = creal(ll);
    TEST2("creal (lower left plane) ", -2.00000E+00);
    errno= 0;
    d = creal(lr);
    TEST2("creal (lower right plane)",  2.00000E+00);
#endif
    return errors;
}

#ifdef MAIN
int 
main(int argc, char**argv)
{
    return test_complex();
}
#endif

/* vi: set ai ts=4 expandtab: */
