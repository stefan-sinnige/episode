/*
 * stddef.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.17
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

#ifndef __STDDEF_H__
#define __STDDEF_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef long ptrdiff_t;

#ifndef __size_t
#define __size_t
typedef unsigned int size_t;
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif
#define offsetof(TYPE,MEMBER) ((size_t) &((TYPE *)0)->MEMBER)

#ifdef __cplusplus
}
#endif

#endif /* __STDDEF_H__ */

