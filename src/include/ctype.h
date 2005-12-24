/*
 * ctype.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.4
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

#ifndef __CTYPE_H__
#define __CTYPE_H__

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllexport) int isalnum(int c);
__declspec(dllexport) int isalpha(int c);
__declspec(dllexport) int iscntrl(int c);
__declspec(dllexport) int isblank(int c);
__declspec(dllexport) int isdigit(int c);
__declspec(dllexport) int isgraph(int c);
__declspec(dllexport) int islower(int c);
__declspec(dllexport) int isprint(int c);
__declspec(dllexport) int ispunct(int c);
__declspec(dllexport) int isspace(int c);
__declspec(dllexport) int isupper(int c);
__declspec(dllexport) int isxdigit(int c);
__declspec(dllexport) int tolower(int c);
__declspec(dllexport) int toupper(int c);

#ifdef __cplusplus
}
#endif

#endif /* __CTYPE_H__ */
