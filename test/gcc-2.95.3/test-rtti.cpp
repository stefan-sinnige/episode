/*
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

#include <cstdio>
#ifdef _MSC_VER
#include <msvc/typeinfo>
#else
#include <typeinfo>
#endif

class Base
{
};

int
test_rtti()
{
    int errors = 0;

    std::printf("[test-rtti]\n");
    Base b;
    if (typeid(b) != typeid(Base))
    {
        std::printf("type_id not functioning properly\n");
        ++errors;
    }
    std::printf("Type name of Base is \"%s\"\n", typeid(Base).name());
    std::printf("Type name of b is \"%s\"\n", typeid(b).name());
    return errors;
}

/* vi: set ai ts=4 expandtab: */
