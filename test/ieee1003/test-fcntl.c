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

#include <fcntl.h>

extern int printf(const char*, ...);
int unlink(const char*);
int close(int);

int
test_fcntl()
{
    char *name = "test-fcntl";
    int fd;
    struct flock fl;
    int errors = 0;

    printf("[test-fcntl]\n");
    fd = creat(name,0);
    if (fd == -1) {
        printf("creat not functioning properly\n");
        ++errors;
    }
    (void) close(fd);
    fd = open(name,O_RDONLY);
    if (fd == -1) {
        printf("open not functioning properly\n");
        ++errors;
    }
    (void) close(fd);
    (void) unlink(name);
    return errors;
}

