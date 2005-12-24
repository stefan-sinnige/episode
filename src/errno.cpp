/*
 * errno.c  --  ISO/IEC 9899:1999 (E)  -- Section 7.5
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

#include <errno.h>
#include <tls.h>
#include <e32std.h>

int*
__errno()
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    return &(tls->errno_);
}

void
__seterrno(int e)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    tls->errno_ = e;
}
