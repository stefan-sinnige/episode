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

#include <netdb.h>

extern int printf(const char*, ...);

int
test_netdb()
{
    struct hostent *he;
    unsigned long addr = 0x0100007F;
    int errors = 0;
    
    printf("[test-inet]\n");
    he = gethostbyname("localhost");
    if (he == 0) {
        printf("gethostbyname not functioning");
        ++errors;
    }
    he = gethostbyaddr(&addr, sizeof(unsigned long), 2);
    if (he == 0) {
        printf("gethostbyname not functioning");
        ++errors;
    }
    return errors;
}

