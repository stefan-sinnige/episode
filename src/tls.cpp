/*
 * tls.c  --  Thread Local Storage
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
 */

#include <tls.h>
#include <gcc.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

const static struct lconv lconv_init = 
{
    '.',  0x00,                                 /* decimal_point            */
    0x00, 0x00,                                 /* thousands_sep            */
    0x00, 0x00,                                 /* grouping                 */
    0x00, 0x00,                                 /* mon_decimal_point        */
    0x00, 0x00,                                 /* mon_thousands_sep        */
    0x00, 0x00,                                 /* positive_sign            */
    0x00, 0x00,                                 /* negative_sign            */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   /* currency_symbol          */
    0x00, 0x00,
    CHAR_MAX,                                   /* frac_digits              */
    CHAR_MAX,                                   /* p_cs_precedes            */
    CHAR_MAX,                                   /* n_cs_precedes            */
    CHAR_MAX,                                   /* p_sep_by_spaces          */
    CHAR_MAX,                                   /* n_sep_by_spaces          */
    CHAR_MAX,                                   /* p_sign_posn              */
    CHAR_MAX,                                   /* n_sign_posn              */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   /* int_curr_symbol          */
    0x00, 0x00,
    CHAR_MAX,                                   /* int_frac_digits          */
    CHAR_MAX,                                   /* int_p_cs_precedes        */
    CHAR_MAX,                                   /* int_n_cs_precedes        */
    CHAR_MAX,                                   /* int_p_sep_by_spaces      */
    CHAR_MAX,                                   /* int_n_sep_by_spaces      */
    CHAR_MAX,                                   /* int_p_sign_posn          */
    CHAR_MAX,                                   /* int_n_sign_posn          */
};

void
__tls_initialize(struct __tls* tls)
{
    int i;          /* Generic counter */

#ifdef __GNUC__
    /* Initialize the GCC part */

    tls->terminate_func_ = __default_terminate;
    tls->unexpected_func_ = __default_terminate;
    tls->eh_context_func_ = eh_context_initialize;
    tls->eh_context_static_ = 0;
#endif

    /* Initialize the libc part */

    tls->errno_               = 0;
    tls->fenv_.rounding_mode_ = 0;
    tls->console_             = 0;

    /* Initialize the locale similar to the "C" locale for all categories */

    tls->lconv_ = lconv_init;
    for (i=0; i<__LC_TOTAL; ++i)
    {
        tls->lconv_.locale[i] = "C";
    }

    /* Initialize the file descriptor array */

    for (i=0; i<FOPEN_MAX; ++i)
    {
        tls->fds_[i] = (FILE*)malloc(sizeof(FILE));
        tls->fds_[i]->flags_ = 0;
    }

    /* The first descriptor is stdin */

    tls->fds_[0]->fd_ = 0;
    tls->fds_[0]->flags_ |= __IOOPEN;
    tls->fds_[0]->flags_ |= __IORD;
    __setConsoleDevice(tls->fds_[0]);
    setvbuf(tls->fds_[0], 0, _IONBF, BUFSIZ);

    /* The second descriptor is stdout */

    tls->fds_[1]->fd_ = 1;
    tls->fds_[1]->flags_ |= __IOOPEN;
    tls->fds_[1]->flags_ |= __IOWR;
    __setConsoleDevice(tls->fds_[1]);
    setvbuf(tls->fds_[1], 0, _IOLBF, BUFSIZ);

    /* The third descriptor is stderr */

    tls->fds_[2]->fd_ = 2;
    tls->fds_[2]->flags_ |= __IOOPEN;
    tls->fds_[2]->flags_ |= __IOWR;
    __setConsoleDevice(tls->fds_[2]);
    setvbuf(tls->fds_[2], 0, _IONBF, BUFSIZ);

    /* Initialize the File Server session count */

    tls->fs_refcount_ = 0;

    /* Initialize the seed */

    tls->seed_ = 1;
}

void
__tls_destruct(struct __tls* tls)
{
    int i;          /* Generic counter */

    for(i = 0; i <FOPEN_MAX; ++i)
    {
        if (tls->fds_[i]->flags_ & __IOOPEN)
        {
            /* Close the physical device */

            tls->fds_[i]->_close(tls->fds_[i]);

            /* Free any locally owned buffer */

            if (tls->fds_[i]->flags_ & __IOBFO)
            {
                free(tls->fds_[i]->buf_);
            }
        }

        /* Free the FILE structure */

        free(tls->fds_[i]);
    }

    /* Close the File Server session if necessary */

    if (tls->fs_refcount_)
    {
        tls->fs_.Close();
    }
}

/* vi:set ai expandtab ts=4: */
