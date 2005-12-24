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

#include <sys/stat.h>

extern int printf(const char*, ...);
extern int open(const char*, int, ...);
extern int unlink(const char*);
extern int rmdir(const char*);

int
test_stat()
{
    int fd;
    struct stat s;
    int errors = 0;

    printf("[test-stat]\n");
    if (mkdir("test", S_IRWXU) == -1) {
        printf("mkdir (test) not functioning properly\n");
        ++errors;
    }
    fd = open("test/tst", 0x0601, 0);
    if (fstat(fd, &s) == -1) {
        printf("fstat not functioning properly\n");
        ++errors;
    }
    if (stat("test/tst", &s) == -1) {
        printf("stat not functioning properly\n");
        ++errors;
    }
    unlink("test/tst");
    rmdir("test");
    return errors;
}

