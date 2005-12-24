/*
 * stdarg.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.15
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

#ifndef __STDARG_H__
#define __STDARG_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __va_list
#define __va_list
typedef char* va_list;
#endif

#define va_arg(AP,TYPE)    (AP += sizeof(TYPE),(*(TYPE *)(AP - sizeof(TYPE))))
#define va_copy(DST,SRC)   (DST) = (SRC)
#define va_start(AP,TYPE)  (AP  = (va_list)&TYPE + sizeof(TYPE),(void)0)
#define va_end(AP)         (AP  = 0, (void)0)

#ifdef __cplusplus
}
#endif

#endif /* __STDARG_H__ */

