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

extern int test_dirent(void);
extern int test_fcntl(void);
extern int test_stat(void);
extern int test_strings(void);
extern int test_time(void);
extern int test_unistd(void);

extern int printf(const char*, ...);

int
main(int argc, char** argv)
{
    int errors = 0;
    errors += test_dirent();
    errors += test_fcntl();
    errors += test_stat();
    errors += test_strings();
    errors += test_time();
    errors += test_unistd();
    if (errors == 0) {
        printf ("All tests passed\n");
    }
    return errors;
}

