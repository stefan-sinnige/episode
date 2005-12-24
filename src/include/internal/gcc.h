/*
 * gcc.h -- Internal GCC routines and structures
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

#ifndef __GCC_H_
#define __GCC_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __GNUC__

/* This is the exception handler context and is a direct copy of the
   definition in the GCC eh-common.h header file. The definition is
   required for the */

struct eh_context
{
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
};

/* These type definitiosn define various function pointers */

typedef void(*terminate_handler)(void);
typedef struct eh_context* (*eh_context_handler)(void);

/* These have been moved from libgcc2.c and use storage from the TLS */

extern void                __default_terminate (void);
extern void                __terminate (void);
extern terminate_handler   __set_terminate (terminate_handler);
extern void                __unexpected (void);
extern terminate_handler   __set_unexpected (terminate_handler);
extern struct eh_context*  __get_eh_context (void);
extern void                __set_eh_context (eh_context_handler);
extern struct eh_context* eh_context_static (void);

/* These are definitions that still exist in libgcc2.c and are required. */

extern struct eh_context* eh_context_initialize (void);

#endif /* __GNUC__ */

#ifdef __cplusplus
}
#endif

#endif /* __TLS_H_ */

/* vi: set ai ts=4 expandtab: */
