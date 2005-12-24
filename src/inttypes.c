/*
 * inttypes.c  --  ISO/IEC 9899:1999 (E)  -- Section 7.8
 *
 * Copyright (C) 2002-2003, Stefan Sinnige.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "include/inttypes.h"
#include "include/stdlib.h"

intmax_t 
imaxabs(intmax_t j)
{
    return j < 0 ? -j : j;
}

imaxdiv_t 
imaxdiv(intmax_t numer, intmax_t denom)
{
    imaxdiv_t d;
    d.quot = numer / denom;
    d.rem  = numer % denom;
    return d;
}

intmax_t
strtoimax(const char* nptr, char** endptr, int base)
{
    return strtoll(nptr, endptr, base);
}

uintmax_t
strtouimax(const char* nptr, char** endptr, int base)
{
    return strtoull(nptr, endptr, base);
}


