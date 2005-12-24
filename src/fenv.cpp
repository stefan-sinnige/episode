/*
 * fenv.c  --  ISO/IEC 9899:1999 (E)  -- Section 7.6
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

#include <fenv.h>
#include <tls.h>
#include <e32std.h>

void
feclearexcept(int /* excepts */)
{
}

void
fegetexceptflag(fexcept_t * /* flagp */, int /* excepts */)
{
}

void
feraiseexcept(int /* excepts */)
{
}

void
fesetexceptflag(const fexcept_t * /* flagp */, int /* excepts */)
{
}

int
fetestexcept(int /* excepts */)
{
    return 0;
}

int 
fegetround(void)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    return tls->fenv_.rounding_mode_;
}

int 
fesetround(int round)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    if ((round < 0) || (round > 4))
    {
        return -1;
    }
    tls->fenv_.rounding_mode_ = round;
    return 0;
}

void
fegetenv(fenv_t * envp)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    if (envp)
    {
        *envp = tls->fenv_;
    }
}

int
feholdexcept(fenv_t * envp)
{
    fegetenv(envp);
    return 0;
}

void
fesetenv(const fenv_t * envp)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    if (envp)
    {
        tls->fenv_ = *envp;
    }
    else
    {
        /* Set it to default */
        tls->fenv_.rounding_mode_ = 0;
    }
}

void
feupdateenv(const fenv_t * envp)
{
    fesetenv(envp);
}

