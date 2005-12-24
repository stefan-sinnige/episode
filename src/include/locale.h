/*
 * locale.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.11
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

#ifndef __LOCALE_H__
#define __LOCALE_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

#define LC_ALL      0
#define LC_COLLATE  1
#define LC_CTYPE    2
#define LC_MONETARY 3
#define LC_NUMERIC  4
#define LC_TIME     5
#ifdef INTERNAL
#define __LC_TOTAL  6
#endif /* INTERNAL */

struct lconv
{
    char  decimal_point[2];
    char  thousands_sep[2];
    char  grouping[2];
    char  mon_decimal_point[2];
    char  mon_thousands_sep[2];
    char  mon_grouping[2];
    char  positive_sign[2];
    char  negative_sign[2];
    char  currency_symbol[9];
    char  frac_digits;
    char  p_cs_precedes;
    char  n_cs_precedes;
    char  p_sep_by_space;
    char  n_sep_by_space;
    char  p_sign_posn;
    char  n_sign_posn;
    char  int_curr_symbol[9];
    char  int_frac_digits;
    char  int_p_cs_precedes;
    char  int_n_cs_precedes;
    char  int_p_sep_by_space;
    char  int_n_sep_by_space;
    char  int_p_sign_posn;
    char  int_n_sign_posn;
#ifdef INTERNAL 
    char *locale[__LC_TOTAL];
#endif /* INTERNAL */
};

__declspec(dllexport) char *setlocale(int category, const char *locale);
__declspec(dllexport) struct lconv *localeconv(void);

#ifdef __cplusplus
}
#endif

#endif /* __LOCALE_H__ */
