/*
 * unistd.cpp  --  IEEE 1003.1 - 2003
 *
 * Copyright (C) 2002-2003, Stefan Sinnige.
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

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <tls.h>

extern RFs* increase_FS_count();
extern void decrease_FS_count();

int
close(int fd)
{
    int result;                         /* Generic result                   */
    FILE *fp;                           /* The associated FILE structure    */
    struct __tls* tls = (struct __tls*)(Dll::Tls());

    /* TODO: Check fd against <0 and FOPEN_MAX and return EBADF on error. */

    /* Only close it if the file descriptor is not open. */

    fp = tls->fds_[fd];
    if (fp->flags_ & __IOOPEN)
    {
        /* Close the actual device and free the buffer if it is owned by the 
         * library. */

        fp->_close(fp);
        if (fp->flags_ & __IOBFO)
        {
            free(fp->buf_);
            fp->buf_ = 0;
        }

        /* In case of a file system file, decrease the file session count and 
         * reset the flags. */

        if (fp->type_ == __IOFILE)
        {
            decrease_FS_count();
        }
        fp->flags_ = 0;
    }

    return 0;
}

/* vi: set ts=4 ai expandtab: */
