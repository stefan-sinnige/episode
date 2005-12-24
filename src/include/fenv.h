/*
 * fenv.h  --  ISO/IEC 9899:1999(E)  --  Section 7.6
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

#ifndef __FENV_H__
#define __FENV_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __fenv_t    fenv_t;
typedef struct __fexcept_t fexcept_t;

struct __fenv_t
{
#ifdef INTERNAL
    unsigned char rounding_mode_;       /* The current rounding mode */
#else /* INTERNAL */
    unsigned char __dummy[1];
#endif /* INTERNAL */
};

struct __fexcept_t
{
    unsigned char __dummy[1];
};

#define FE_ALL_EXCEPT   0

#define FE_TONEAREST    0
#define FE_UPWARD       1
#define FE_DOWNWARD     2
#define FE_TOWARDZERO   3
#define FE_AWAYZERO     4

#define FE_DFL_ENV      ((fenv_t*)0)

__declspec(dllexport) void feclearexcept(int excepts);
__declspec(dllexport) void fegetexceptflag(fexcept_t *flagp, int excepts);
__declspec(dllexport) void feraiseexcept(int excepts);
__declspec(dllexport) void fesetexceptflag(const fexcept_t *flagp, int excepts);
__declspec(dllexport) int  fetestexcept(int excepts);
__declspec(dllexport) int  fegetround();
__declspec(dllexport) int  fesetround(int round);
__declspec(dllexport) void fegetenv(fenv_t *envp);
__declspec(dllexport) int  feholdexcept(fenv_t *envp);
__declspec(dllexport) void fesetenv(const fenv_t *envp);
__declspec(dllexport) void feupdateenv(const fenv_t *envp);

#ifdef __cplusplus
}
#endif

#endif __FENV_H__
