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

#include <dirent.h>

extern int printf(const char*, ...);

int
test_dirent()
{
    DIR *dir;
    struct dirent *dp;
    long off;
    int errors = 0;

    printf("[test-dirent]\n");
    if ((dir = opendir(".")) == 0) {
        printf("opendir not functioning properly\n");
        ++errors;
        return errors;
    }
    if ((dp = readdir(dir)) == 0) {
        printf("readdir not functioning properly\n");
        ++errors;
    }
    off = telldir(dir);
    seekdir(dir, off);
    if (closedir(dir) != 0) {
        printf("closedir not functioning properly\n");
        ++errors;
    }
    return errors;
}

