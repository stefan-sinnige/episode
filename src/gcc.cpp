/*
 * gcc.c  --  GCC required routines and structures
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
#include <stdlib.h>
#include <string.h>

void 
__default_terminate ()
{
    abort ();
}

void
__terminate ()
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    (*(tls->terminate_func_))();
}

terminate_handler
__set_terminate (terminate_handler new_func)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    void (*old_func)(void) = tls->terminate_func_;
    tls->terminate_func_ = new_func;
    return old_func;
}

void
__unexpected ()
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    (*(tls->unexpected_func_))();
}

terminate_handler
__set_unexpected (terminate_handler new_func)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    void (*old_func)(void) = tls->unexpected_func_;
    tls->unexpected_func_ = new_func;
    return old_func;
}

struct eh_context*  
__get_eh_context (void)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    return (*(tls->eh_context_func_))();
}

void
__set_eh_context (eh_context_handler new_func)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    tls->eh_context_func_ = new_func;
}

struct eh_context *
eh_context_static ()
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    if (!tls->eh_context_static_)
    {
        tls->eh_context_static_ = (struct eh_context*) malloc (
                sizeof (struct eh_context));
        memset(tls->eh_context_static_, 0, sizeof(struct eh_context));
        tls->eh_context_static_->dynamic_handler_chain = (void**) calloc (
                2, sizeof (void*));
    }
    return tls->eh_context_static_;
}

/* vi: set ai ts=4 expandtab: */
