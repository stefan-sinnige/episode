/*
 * stdlib.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.20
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

#ifndef __STDLIB_H__
#define __STDLIB_H__

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER)
    #undef  __attribute__
    #define __attribute__(ignore)
    #undef __longlong
    #define __longlong __int64
#else
    #define __longlong long long
#endif

#ifndef __size_t
#define __size_t
typedef unsigned int size_t;
#endif

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long int quot;
    long int rem;
} ldiv_t;

typedef struct {
    __longlong quot;
    __longlong rem;
} lldiv_t;

#ifndef NULL
#define NULL ((void*)0)
#endif

#define EXIT_FAILURE    1
#define EXIT_SUCCESS    0

#define RAND_MAX        0x7FFF

#define MB_CUR_MAX      ((size_t)1)

__declspec(dllexport) double atof(const char*);
__declspec(dllexport) int atoi(const char*);
__declspec(dllexport) long int atol(const char*);
__declspec(dllexport) __longlong atoll(const char*);
__declspec(dllexport) double strtod(const char*, char**);
__declspec(dllexport) float strtof(const char*, char**);
__declspec(dllexport) long double strtold(const char*, char**);
__declspec(dllexport) long strtol(const char*, char**, int);
__declspec(dllexport) __longlong strtoll(const char*, char**, int);
__declspec(dllexport) unsigned long strtoul(const char*, char**, int);
__declspec(dllexport) unsigned __longlong strtoull(const char*, char**, int);
__declspec(dllexport) int rand(void);
__declspec(dllexport) void srand(unsigned int);

__declspec(dllexport) void *calloc(size_t, size_t);
__declspec(dllexport) void free(void*);
__declspec(dllexport) void *malloc(size_t);
__declspec(dllexport) void abort() __attribute__((noreturn));
__declspec(dllexport) void exit(int) __attribute__((noreturn));
__declspec(dllexport) __longlong llabs(__longlong i);

/**** START 
double atof(const char*);
int atoi(const char*);
#define atol(nptr) ((long)atoi(nptr))
double strtod(const char*, char**);
#define strtof(nptr, endptr) ((float)strtod(nptr, endptr))
long strtol(const char*, char**, int);
unsigned long strtoul(const char*, char**, int);
int rand(void);
void srand(unsigned int);
void *calloc(size_t, size_t);
void free(void*);
void *malloc(size_t);
void *realloc(void*, size_t);
#define atexit _epoc32_atexit
int _epoc32_atexit(void (*func)(void));
char *getenv(const char*);
int system(const char*);
void *bsearch(const void*, const void *, size_t, size_t, int (*compar)(const void*, const void*));
void qsort(void*, size_t, size_t, int (*compar)(const void*, const void*));
int abs(int);
div_t div(int, int);
char *realpath(const char *, char *);
*** END */

#ifdef __cplusplus
}
#endif

#endif /* __STDLIB_H__ */

