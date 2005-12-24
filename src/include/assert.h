/*
 * assert.h  --  ISO/IEC 9899:1999(E)  --  Section 7.2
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

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NDEBUG

    #undef  assert
    #define assert(ignore) ((void)0)

#else /* not NDEBUG */

    #ifndef __ASSERT_H__
    #define __ASSERT_H__
    
    #ifdef _MSC_VER 
        #undef  __attribute__
        #define __attribute__(ignore)
        #undef __func__
        #define __func__ ""
    #endif
    
    __declspec(dllexport) void __assert(
            const char* filename, 
            int linenr, 
            const char* function, 
            const char* exp) __attribute__((noreturn));
    
    #endif /*_ASSERT_H__ */
    
    #undef  assert
    #define assert(e) ((e) ? (void)0 : __assert(__FILE__,__LINE__,__func__,#e))

#endif /* NDEBUG */

#ifdef __cplusplus
}
#endif


