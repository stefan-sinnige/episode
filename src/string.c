/*
 * string.c -- ISO/IEC 9899:1999 (E) -- Section 7.21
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

#include <string.h>

void 
*memcpy(void* s1, const void* s2, size_t n)
{
    while (n--)
    {
        *((unsigned char*)s1)++ = *((unsigned char*)s2)++;
    }
}

char*
strcpy(char *s1, const char* s2)
{
    if (s1 && s2)
    {
        while (*s1++ = *s2++);
    }
    return s1;
}

char*
strncpy(char* s1, const char* s2, size_t n)
{
    if (s1 && s2 && n)
    {
        for(;n && *s2; --n) *s1++ = *s2++;
        for(;n       ; --n) *s1++ = 0;
    }
    return s1;
}

int
strcmp(const char* s1, const char* s2)
{
    while (*s1 != 0 && *s1 == *s2)
    {
        ++s1;
        ++s2;
    }
    return *((unsigned char*) s1) - *((unsigned char*) s2);
}

char*
strchr(const char* s, int c)
{
    while (*s && *s != (char)c) ++s;
    return (*s == 0) ? NULL : (char*)s;
}

char*
strrchr(const char* s, int c)
{
    char *last = NULL;
    while (*s)
    {
        if (*s == (char) c)
        {
            last = (char*)s;
        }
        ++s;
    }
    return last;
}

size_t
strlen(const char* s)
{
    size_t len = 0;
    while (*s++) ++len;
    return len;
}

void*
memset(void *s, int c, size_t n)
{
    while (n-- > 0)
    {
        *((unsigned char*)s)++ = (unsigned char)c;
    }
}

