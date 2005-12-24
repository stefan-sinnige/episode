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

#include <tgmath.h>

extern int sprintf(char*, const char*, ...);
extern int  printf(const char*, ...);

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
	++s1, ++s2;
    return (*s1 == *s2);
}

#define MTEST1(func,x,value)                                            \
    d = func(x);                                                        \
    sprintf(buf, "%10.5E", d);                                          \
    if (strequal(buf, #value) != 0) {                                   \
        printf("%s not functioning properly\n", #func);                 \
        printf("  %s != %s\n", #value, buf);                            \
        ++errors;                                                       \
    }
#define MTEST2(func,x,y,value)                                          \
    d = func(x,y);                                                      \
    sprintf(buf, "%10.5E", d);                                          \
    if (strequal(buf, #value) != 0) {                                   \
        printf("%s not functioning properly\n", #func);                 \
        printf("  %s != %s\n", #value, buf);                            \
        ++errors;                                                       \
    }
#define MTEST3(func,x,value1,value2)                                    \
    d = func(x, &e);                                                    \
    sprintf(buf, "%10.5E", d);                                          \
    if (strequal(buf, #value1) != 0) {                                  \
        printf("%s not functioning properly\n", #func);                 \
        printf("  %s != %s\n", #value1, buf);                           \
        ++errors;                                                       \
    }                                                                   \
    sprintf(buf, "%10.5E", e);                                          \
    if (strequal(buf, #value2) != 0) {                                  \
        printf("%s not functioning properly\n", #func);                 \
        printf("  %s != %s\n", #value2, buf);                           \
        ++errors;                                                       \
    }
#define MTEST4(func,x,value,exact)                                      \
    d = func(x, &i);                                                    \
    sprintf(buf, "%10.5E", d);                                          \
    if (strequal(buf, #value) != 0) {                                   \
        printf("%s not functioning properly\n", #func);                 \
        printf("  %s != %s\n", #value, buf);                            \
        ++errors;                                                       \
    }
        
#define CTEST1(func,R,I)                                                \
    w = func(z);                                                        \
    sprintf(rbuf, "%10.5E", __real__ w);                                \
    sprintf(ibuf, "%10.5E", __imag__ w);                                \
    if ((strequal(rbuf, #R) != 0) || (strequal(ibuf, #I) != 0)) {       \
        printf("%sf not functioning properly\n", #func);                \
        printf("(%s,%s)\n", rbuf, ibuf);                                \
        ++errors;                                                       \
    }
    
#define CTEST2(func,R)                                                  \
    d = func(z);                                                        \
    sprintf(rbuf, "%10.5E", d);                                         \
    if (strequal(rbuf, #R) != 0) {                                      \
        printf("%s not functioning properly\n", #func);                 \
        printf("\"%s\" \"%s\"\n", rbuf, #R);                                           \
        ++errors;                                                       \
    }

#define CTEST3(func,R,I)                                                \
    w = func(z,y);                                                      \
    sprintf(rbuf, "%10.5E", __real__ w);                                \
    sprintf(ibuf, "%10.5E", __imag__ w);                                \
    if ((strequal(rbuf, #R) != 0) || (strequal(ibuf, #I) != 0)) {       \
        printf("%s not functioning properly\n", #func);                 \
        printf("(%s,%s)\n", rbuf, ibuf);                                \
        ++errors;                                                       \
    }

int
test_tgmath()
{
    int i;
    double d, e;
    double complex w;
    double complex y = 4 + 5i;
    double complex z = 2 + 3i;
    char rbuf[20], ibuf[20];
    char buf[20];
    int errors = 0;
    
    printf("[tgmath.h]\n");

    MTEST1(acos,     5.00000E-01,  1.04720E+00);
    CTEST1(acos,     1.00014E+00, -1.98339E+00);
    MTEST1(asin,     5.00000E-01,  5.23599E-01);
    CTEST1(asin,     5.70653E-01,  1.98339E+00);
    MTEST1(atan,     5.00000E-01,  4.63648E-01);
    CTEST1(atan,     1.40992E+00,  2.29073E-01);
    CTEST1(acosh,    1.98339E+00,  1.00014E+00);
    CTEST1(asinh,    1.96864E+00,  9.64659E-01);
    CTEST1(atanh,    1.46947E-01,  1.33897E+00);
    MTEST1(cos,      5.00000E-01,  8.77583E-01);
    CTEST1(cos,     -4.18963E+00, -9.10923E+00);
    MTEST1(sin,      5.00000E-01,  4.79426E-01);
    CTEST1(sin,      9.15450E+00, -4.16891E+00);
    MTEST1(tan,      5.00000E-01,  5.46302E-01);
    CTEST1(tan,     -3.76403E-03,  1.00324E+00);
    MTEST1(cosh,     5.00000E-01,  1.12763E+00);
    CTEST1(cosh,    -3.72455E+00,  5.11823E-01);
    MTEST1(sinh,     5.00000E-01,  5.21095E-01);
    CTEST1(sinh,    -3.59056E+00,  5.30921E-01);
    MTEST1(tanh,     5.00000E-01,  4.62117E-01);
    CTEST1(tanh,     9.65386E-01, -9.88438E-03);
    MTEST1(exp,      5.00000E-01,  1.64872E+00);
    CTEST1(exp,     -7.31511E+00,  1.04274E+00);
    MTEST1(log,      2.00000E+00,  6.93147E-01);
    CTEST1(log,      5.56976E-01,  4.26822E-01);
    MTEST2(pow,      3.00000E+00,  3.00000E+00, 2.70000E+01);
    CTEST3(pow,     -7.53046E-01, -9.86429E-01);
    MTEST1(sqrt,     3.30000E+01,  5.74456E+00);
    CTEST1(sqrt,     1.67415E+00,  8.95977E-01);
    MTEST1(fabs,    -5.00000E-01,  5.00000E-01);
    CTEST2(fabs,     3.60555E+00);
    
    MTEST2(atan2,    1.00000E+00,  2.00000E+00, 4.63648E-01);
    MTEST1(expm1,    5.00000E-01,  6.48721E-01);
    MTEST1(log10,    2.00000E+00,  3.01030E-01);
    MTEST3(modf,     2.08172E+00,  8.17200E-02, 2.00000E+00);
    MTEST1(ceil,     3.50000E+00,  4.00000E+00);
    MTEST1(floor,    3.50000E+00,  3.00000E+00);
    MTEST1(rint,     3.20000E+00,  3.00000E+00);
    MTEST2(fmod,     9.00000E+00,  2.00000E+00, 1.00000E+00);
    MTEST2(copysign, 5.00000E-01, -2.00000E+00,-5.00000E-01);
    
    CTEST2(carg,     9.82794E-01);
    CTEST2(creal,    2.00000E+00);
    CTEST1(conj,     2.00000E+00, -3.00000E+00);
    CTEST2(cimag,    3.00000E+00);

    return errors;
}
