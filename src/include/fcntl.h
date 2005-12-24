/*
 * fcntl.h  --  IEEE Std 1003.1 - 2003
 *
 * Copyright (C) 2003 Stefan Sinnige.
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
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 */

#ifndef __FCNTL_H__
#define __FCNTL_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Creation flags */

#define O_CREAT     0x0001  /* Create a file if it does not exist   */
#define O_EXCL      0x0002  /* Exclusive use: file must not exist   */ 
#define O_NOCTTY    0x0004  /* No controlling terminal device       */
#define O_TRUNC     0x0008  /* Truncate file contents               */

/* File status flags */

#define O_APPEND    0x0010  /* Append mode                          */
#define O_DSYNC     0x0020  /* Synchronized write                   */
#define O_NONBLOCK  0x0030  /* Non-blocking mode                    */
#define O_RSYNC     0x0080  /* Synchronized read                    */
#define O_SYNC      (O_DSYNC|O_RSYNC)

/* File access modes */

#define O_ACCMODE   0x0300  /* Mask for the file access modes       */ 
#define O_RDONLY    0x0100  /* Read only                            */
#define O_WRONLY    0x0200  /* Write only                           */
#define O_RDWR      (O_RDONLY|O_WRONLY)

__declspec(dllexport) int open(const char *path, int oflag, ...);

#ifdef __cplusplus
}
#endif

#endif /* __FCNTL_H__ */

