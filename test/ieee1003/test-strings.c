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

#include <strings.h>

extern int printf(const char*, ...);

int
test_strings()
{
    char *test = "Hello World";
    int errors = 0;

    printf("[test-strings]\n");
    if (index(test, 'o') != test+4) {
        printf("index not functioning properly\n");
        ++errors;
    }
    if (rindex(test, 'o') != test+7) {
        printf("rindex not functioning properly\n");
        ++errors;
    }
    if (strcasecmp(test, "hello world") != 0) {
        printf("strcasecmp not functioning properly\n");
        ++errors;
    }
    if (strncasecmp(test, "hello", 5) != 0) {
        printf("strncasecmp not functioning properly\n");
        ++errors;
    }
    return errors;
}

