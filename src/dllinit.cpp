/*
 * dllinit.cpp -- DLL initialization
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

#include <stdlib.h>
#include <tls.h>
#include <e32std.h>

_LIT(KPressAnyKey,"[Press any key]");

__declspec(dllexport) int
E32Dll(TDllReason reason) {
    struct __tls *tls = 0;
    switch (reason)
    {
#if defined(__MARM__)
        case EDllThreadAttach:
#elif defined(__WINS__)
        case EDllProcessAttach:
#endif 
            tls = (struct __tls*)malloc(sizeof(struct __tls));
            __tls_initialize(tls);
            Dll::SetTls(tls);
            break;
#if defined(__MARM__)
        case EDllThreadDetach:
            tls = (struct __tls*) Dll::Tls();
            __tls_destruct(tls);
            free(tls);
            Dll::SetTls(0);
            break;
#endif 
    }
    return 0;
}

