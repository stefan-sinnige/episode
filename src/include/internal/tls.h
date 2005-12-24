/*
 * tls.h -- Thread Local Storage.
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

#ifndef __TLS_H_
#define __TLS_H_

#include <fenv.h>
#include <locale.h>
#include <stdio.h>
#include <f32file.h>

#ifdef __cplusplus
extern "C" {
#endif

struct __tls
{
#ifdef __GNUC__
    /* Writable data structures required for libgcc.a */

    void (*terminate_func_)(void);
    void (*unexpected_func_)(void);
    struct eh_context* (*eh_context_func_)(void);
    struct eh_context* eh_context_static_;
#endif __GNUC__

    /* Writable data structures required for libc.a */

    int errno_;                 /* The error number */
    fenv_t fenv_;               /* Floating-point environment */
    struct lconv lconv_;        /* The current locale */
    void* console_;             /* The console for stdout/stderr */
    FILE* fds_[FOPEN_MAX];      /* The file descriptors */
    RFs fs_;                    /* The shared file server session */
    int fs_refcount_;           /* The reference count used by fs_ */
    char tmpnam_[L_tmpnam+1];	/* The temporary file name buffer */
    unsigned int seed_;		/* The random number generator seed */
};

extern int  __new_FILE(struct __tls*);
extern void __delete_FILE(int fds, struct __tls*);
extern void __tls_initialize(struct __tls*);
extern void __tls_destruct(struct __tls*);

#ifdef __cplusplus
}
#endif

#endif /* __TLS_H_ */

