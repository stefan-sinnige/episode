/*
 * epoc32/errno.h - EPOC32 related error numbers
 *
 * Copyright (C) 2002 Stefan Sinnige.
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
 * 
 */

#ifndef _EPOC32_ERRNO_H_
#define _EPOC32_ERRNO_H_

#ifdef __cplusplus
extern "C" {
#endif

#define	ENOTBLK         15  /* Block device required */
#define	ECHRNG          37  /* Channel number out of range */
#define	EL2NSYNC        38  /* Level 2 not synchronized */
#define	EL3HLT          39  /* Level 3 halted */
#define	EL3RST          40  /* Level 3 reset */
#define	ELNRNG          41  /* Link number out of range */
#define	EUNATCH         42  /* Protocol driver not attached */
#define	ENOCSI          43  /* No CSI structure available */
#define	EL2HLT          44  /* Level 2 halted */
#define ENONET          64  /* Machine is not on the network */
#define ENOPKG          65  /* Package not installed */
#define EREMOTE         66  /* The object is remote */
#define EADV            68  /* Advertise error */
#define ESRMNT          69  /* Srmount error */
#define	ECOMM           70  /* Communication error on send */
#define	ELBIN           75  /* Inode is remote (not really error) */
#define	EDOTDOT         76  /* Cross mount point (not really error) */
#define ENOTUNIQ        80  /* Given log. name not unique */
#define EBADFD          81  /* f.d. invalid for this operation */
#define EREMCHG         82  /* Remote address changed */
#define ELIBACC         83  /* Can't access a needed shared lib */
#define ELIBBAD         84  /* Accessing a corrupted shared lib */
#define ELIBSCN         85  /* .lib section in a.out corrupted */
#define ELIBMAX         86  /* Attempting to link in too many libs */
#define ELIBEXEC        87  /* Attempting to exec a shared library */
#define ENMFILE         89  /* No more files */
#define __ELASTERROR  2000  /* Users can add values starting here */

#ifdef __cplusplus
}
#endif

#endif /* _EPOC32_ERRNO_H */
