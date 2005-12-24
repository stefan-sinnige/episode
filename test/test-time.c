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

#include <string.h>
#include <time.h>

extern int printf(const char*, ...);
extern int sprintf(char*, const char*, ...);
extern int strequal(const char*, const char*);

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
	++s1, ++s2;
    return (*s1 == *s2);
}

int
test_time()
{
    clock_t cl;
    time_t t0;
    time_t t1;
    struct tm t;
    char buf[25];
    int errors = 0;

    printf("[time.h]\n");
    cl = clock();
    t.tm_sec = 0;
    t.tm_min = 30;
    t.tm_hour = 15;
    t.tm_mday = 4;
    t.tm_mon = 3;
    t.tm_year = 2002 - 1900;
    t.tm_isdst = 1;
    t0 = mktime(&t);
    if (t0 == ((time_t)-1)) {
        printf("mktime not functioning properly\n");
        ++errors;
    }
    t.tm_hour = 16;
    t1 = mktime(&t);
    if (t1 == ((time_t)-1)) {
        printf("mktime not functioning properly\n");
        ++errors;
    }
    sprintf(buf, "%10.5E", difftime(t1, t0));
    if (strequal(buf, "3.60000E-03") != 0) {
        printf("difftime not functioning properly\n");
        ++errors;
    }
    t1 = time((time_t*)NULL);
    if (t1 == ((time_t)-1)) {
        printf("time not functioning properly\n");
        ++errors;
    }
    return errors;
}

