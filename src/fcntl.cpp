/*
 * fcntl.cpp  --  IEEE 1003.1 - 2003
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

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <tls.h>

extern RFs* increase_FS_count();
extern void decrease_FS_count();

int
open(const char *path, int oflag, ...)
{
    unsigned int fileMode;              /* The EPOC32 file mode             */
    TPtrC fileName((const TText*)path); /* The EPOC32 file name descriptor  */
    RFs *session;                       /* The EPOC32 file server session   */
    int result;                         /* Generic result                   */
    int fd;                             /* Allocated file descriptor index  */
    struct __tls* tls = (struct __tls*)(Dll::Tls());

    /* Note: The third parameter (the 'mode_t') is not used as EPOC does
     * not have a notion of users and groups. */

    /* Try to get a free FILE descriptor */

    fd = 0;
    for (int i = 0; i < FOPEN_MAX; ++i)
    {
        if (!(tls->fds_[i]->flags_ & __IOOPEN))
        {
            fd = i;
            break;
        }
    }
    if (fd == 0)
    {
        return -1;
    }

    /* Initialize the file descriptor's data */
    
    tls->fds_[fd]->fd_ = fd;
    tls->fds_[fd]->flags_ = 0;
    tls->fds_[fd]->flags_ |= __IOOPEN;
    tls->fds_[fd]->flags_ |= (oflag & O_WRONLY ? __IOWR : 0);
    tls->fds_[fd]->flags_ |= (oflag & O_RDONLY ? __IORD : 0);
    __setFileDevice(tls->fds_[fd]);
    setvbuf(tls->fds_[fd], 0, _IOFBF, BUFSIZ);

    /* Create the EPOC file mode based on the file access mode flags. Assume
     * that the file is always opened in binary mode. Although EPOC does not
     * have a write-only files access (O_WRONLY), it will be enforced by the 
     * higher level read/write functions (i.e. O_WRONLY). Synchronised I/O
     * (O_DSYNC, O_RSYNC and O_SYNC), controlling terminals (O_NCTTY) and
     * non=blocking modes (O_NONBLOCK) are not supported. */

    if (oflag & O_WRONLY)
    {
        fileMode = EFileWrite | EFileShareAny | EFileStream;
    }
    else
    {
        fileMode = EFileRead | EFileShareReadersOnly;
    }

    /* Try to open the file using the EPOC file-server based on the creation 
     * and status modes. */ 

    session = increase_FS_count();
    tls->fds_[fd]->device_.file_.fsfile_ = new RFile;
    tls->fds_[fd]->device_.file_.name_ = (char*)malloc(strlen(path)+1);
    strcpy(tls->fds_[fd]->device_.file_.name_, path);
    tls->fds_[fd]->device_.file_.flags_ = 0;
    tls->fds_[fd]->device_.file_.pos_ = 0;
    if ((oflag & O_CREAT) && (oflag & O_EXCL))
    {
        result = tls->fds_[fd]->device_.file_.fsfile_->Create(*session, 
                fileName, fileMode); 
    }
    else
    {
        if (oflag & O_TRUNC)
        {
             result = tls->fds_[fd]->device_.file_.fsfile_->Replace(*session, 
                    fileName, fileMode);
        }
        else
        {
            result = tls->fds_[fd]->device_.file_.fsfile_->Open(*session, 
                    fileName, fileMode);
            if (oflag & O_APPEND)
            {
                int i = 0;
                result = tls->fds_[fd]->device_.file_.fsfile_->Seek(ESeekEnd, 
                        i);
                /* TODO: set device_.file_.pos_ correctly */
            }
        }
        if ((result != KErrNone) && (oflag & O_CREAT))
        {
            result = tls->fds_[fd]->device_.file_.fsfile_->Create(*session, 
                     fileName, fileMode); 
        }
    }

    /*
     * If there is an error, close the stream which will release the
     * file descriptor and decrease the file session count. 
     */

    if (result != KErrNone)
    {
        close(fd);
        return -1;
    }
    return fd;
}

/* vi: set ts=4 ai expandtab: */
