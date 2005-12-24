/*
 * locale.cpp  --  ISO/IEC 9899:1999 (E)  -- Section 7.11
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

#include <locale.h>
#include <limits.h>
#include <tls.h>
#include <string.h>
#include <e32std.h>

#if defined(_MSC_VER)
    #pragma warning(disable:4244)
#endif

char *
setlocale(int category, const char* locale)
{
    unsigned int cloc = (strcmp(locale, "C") == 0);     /* True if "C"      */
    struct __tls * tls = (struct __tls*) Dll::Tls();    /* Thread local st. */
    
    /* Check the arguments */

    if (locale)
    {
        if ((strcmp(locale, "C") != 0) && (strcmp(locale,"") != 0))
        {
            return (char*)NULL;
        }
    }
    if (category < LC_ALL || category > LC_TIME)
    {
        return (char*)NULL;
    }

    /* Load the machine's locale environment. */

    if (locale)
    {
        TLocale tl;
        if ((category == LC_ALL) || (category == LC_NUMERIC))
        {
            tls->lconv_.decimal_point[0] = 
                    cloc ? '.' 
                         : (int)tl.DecimalSeparator();
            tls->lconv_.decimal_point[1] = 0;
            tls->lconv_.thousands_sep[0] = 
                    cloc ?  0  
                         : (int)tl.ThousandsSeparator();
            tls->lconv_.thousands_sep[1] = 0;
        }
        if ((category == LC_ALL)  || (category == LC_MONETARY))
        {
            TCurrencySymbol symbol;
            symbol.Set();
            tls->lconv_.grouping[0] = 
                    cloc ? 0 
                         : (tl.CurrencyTriadsAllowed() ? '\3'
                                                       : 0);
            tls->lconv_.grouping[1] = 0;
            tls->lconv_.mon_decimal_point[0] = 
                    cloc ? 0
                         : (int)tl.DecimalSeparator();
            tls->lconv_.mon_decimal_point[1] = 0;
            tls->lconv_.mon_thousands_sep[0] = 
                    cloc ?  0  
                         : (int)tl.ThousandsSeparator();
            tls->lconv_.mon_thousands_sep[1] = 0;
            tls->lconv_.mon_grouping[0]  = tls->lconv_.grouping[0]; 
            tls->lconv_.mon_grouping[1]  = tls->lconv_.grouping[1]; 
            tls->lconv_.positive_sign[0] = 
                    cloc ? 0 
                         : '+';
            tls->lconv_.positive_sign[1] = 0;
            tls->lconv_.negative_sign[0] = 
                    cloc ? 0 
                         : '-';
            tls->lconv_.negative_sign[1] = 0;
            if (cloc)
            {
                tls->lconv_.currency_symbol[0] = 0;
            }
            else
            {
                int length = symbol.Length();       /* Currency symbol size */
                if (length > 8)                     /* ... which can be at  */
                    length = 8;                     /* ... most 8.          */
                strncpy(tls->lconv_.currency_symbol, 
                        (const char*)symbol.Ptr(), length);
                tls->lconv_.currency_symbol[length] = 0;
            }
            tls->lconv_.frac_digits = 
                    cloc ? CHAR_MAX 
                         : tl.CurrencyDecimalPlaces();
            tls->lconv_.p_cs_precedes = 
                    cloc ? CHAR_MAX
                         : (tl.CurrencySymbolPosition() == ELocaleBefore ? 1
                                                                         : 0);
            tls->lconv_.n_cs_precedes = tls->lconv_.p_cs_precedes;
            tls->lconv_.p_sep_by_space =
                    cloc ? CHAR_MAX
                         : (tl.CurrencySpaceBetween() ? 1 
                                                      : 0);
            tls->lconv_.n_sep_by_space = tls->lconv_.p_sep_by_space;
            tls->lconv_.p_sign_posn = 
                    cloc ? CHAR_MAX 
                         : 3;
            tls->lconv_.n_sign_posn = 
                    cloc ? CHAR_MAX
                         : (tl.CurrencyNegativeInBrackets() ? 0
                                                            : 3);
            strcpy(tls->lconv_.int_curr_symbol, tls->lconv_.currency_symbol);
            tls->lconv_.int_frac_digits    = tls->lconv_.frac_digits;
            tls->lconv_.int_p_cs_precedes  = tls->lconv_.p_cs_precedes;
            tls->lconv_.int_n_cs_precedes  = tls->lconv_.n_cs_precedes;
            tls->lconv_.int_p_sep_by_space = tls->lconv_.p_sep_by_space;
            tls->lconv_.int_n_sep_by_space = tls->lconv_.n_sep_by_space;
            tls->lconv_.int_p_sign_posn    = tls->lconv_.p_sign_posn;
            tls->lconv_.int_n_sign_posn    = tls->lconv_.n_sign_posn;
        }
    }
    return tls->lconv_.locale[category];
}

struct lconv*
localeconv(void)
{
    struct __tls * tls = (struct __tls*) Dll::Tls();
    return &(tls->lconv_);
}


