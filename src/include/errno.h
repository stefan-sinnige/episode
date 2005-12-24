/*
 * errno.h -- ISO/IEC 9899:1999 (E) - Section 7.5
 *
 * Copyright (C) 2002-2003 Stefan Sinnige.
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

#ifndef __ERRNO_H__
#define __ERRNO_H__

#include <epoc32/errno.h>

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllexport) int *__errno(void);

#define errno (*__errno())
#ifdef INTERNAL
extern void __seterrno(int);
#endif /* INTERNAL */

/*
 * ISO/IEC 9899:1999 Error macro definitions
 */

#define EDOM             1  /* Numerical argument out of domain */
#define ERANGE           2  /* Numerical result out of range */

/*
 * IEEE 1003 Error macro definitions
 */


#define	E2BIG            7  /* Argument list too long */
#define	EACCES          13  /* Permission denied */
#define EADDRINUSE      55  /* Address in use */
#define EADDRNOTAVAIL   51  /* Address not available */
#define EAFNOSUPPORT    52  /* Address family not supported */
#define	EAGAIN          11  /* Resource unavailable, try again */
#define	EBADF            9  /* Bad file descriptor */
#define EBADMSG         77  /* Bad message */
#define	EBUSY           16  /* Device or resource busy */
#define	ECHILD          10  /* No child processes */
#define ECONNREFUSED    54  /* Connection refused */
#define	EDEADLK         45  /* Resource deadlock would occur */
#define	EEXIST          17  /* File exists */
#define	EFAULT          14  /* Bad address */
#define	EFBIG           27  /* File too large */
#define	EIDRM           36  /* Identifier removed */
#define	EINTR            4  /* Interrupted function */
#define	EINVAL          22  /* Invalid argument */
#define	EIO              5  /* I/O error */
#define EISCONN         53  /* Socket is connected */
#define	EISDIR          21  /* Is a directory */
#define	EMFILE          24  /* Too many open files */
#define	EMLINK          31  /* Too many links */
#define	EMULTIHOP       74  /* Multihop attempted */
#define ENAMETOOLONG    91  /* File or path name too long */
#define	ENFILE          23  /* Too many files open in system */
#define ENODATA         61  /* No message available on the stream read queue */
#define	ENODEV          19  /* No such device */
#define	ENOENT           2  /* No such file or directory */
#define	ENOEXEC          8  /* Exececutable file format error */
#define	ENOLCK          46  /* No locks available */
#define ENOLINK         67  /* Reserved */
#define	ENOMEM          12  /* Not enough space */
#define	ENOMSG          35  /* No message of desired type */
#define	ENOSPC          28  /* No space left on device */
#define ENOSR           63  /* No stream resources */
#define ENOSTR          60  /* Not a stream */
#define ENOSYS          88  /* Function not supported */
#define	ENOTDIR         20  /* Not a directory */
#define ENOTEMPTY       90  /* Directory not empty */
#define ENOTSOCK        50  /* Not a socket */
#define	ENOTTY          25  /* Inappropriate I/O control operation */
#define	ENXIO            6  /* No such device or address */
#define	EPERM            1  /* Operation not permitted */
#define	EPIPE           32  /* Broken pipe */
#define EPROTO          71  /* Protocol error */
#define	EROFS           30  /* Read-only file system */
#define	ESPIPE          29  /* Invalid seek */
#define	ESRCH            3  /* No such process */
#define ETIME           62  /* Stream timeout */
#define ETIMEDOUT       56  /* Connection timed out */
#define	ETXTBSY         26  /* Text file busy */
#define	EXDEV           18  /* Cross-device link */

#ifdef __cplusplus
}
#endif

#endif /* __ERRNO_H__ */
