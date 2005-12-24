/*
 * ctype.c  --  ISO/IEC 9899:1999 (E)  -- Section 7.4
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

#include "include/ctype.h"
#include "include/stdint.h"

/*
 * The character classification array for each character (0-255). This
 * array is 'const' to ensure it exists in the .rdata section which
 * is allowed for ARM DLL's. Each entry is a bitmask of OR-ed
 * classification types.
 * Although we loose a little bit in size because of the array, we gain
 * in fast and easy computable 'isxxx' functions.
 */

#define ALNUM       0x0001
#define ALPHA       0x0002
#define LOWER       0x0004
#define UPPER       0x0008
#define DIGIT       0x0010
#define XDIGT       0x0020
#define SPACE       0x0040
#define PUNCT       0x0080
#define PRINT       0x0100
#define GRAPH       0x0200
#define CNTRL       0x0400
#define BLANK       0x0800

const uint16_t __ctype[256] = {
  /* 000 */ CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
  /* 008 */ CNTRL,
            SPACE | CNTRL | BLANK,
            SPACE | CNTRL,
            SPACE | CNTRL,
            SPACE | CNTRL,
            SPACE | CNTRL,
            CNTRL,
            CNTRL,
  /* 016 */ SPACE | CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
  /* 024 */ CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
            CNTRL,
  /* 032 */ SPACE | PRINT | BLANK,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 040 */ PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 048 */ ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
  /* 056 */ ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            ALNUM | DIGIT | XDIGT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 064 */ PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 072 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 080 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 088 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 096 */ PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | XDIGT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 104 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 112 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 120 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            CNTRL,
  /* 128 */ PUNCT | PRINT | GRAPH,
            CNTRL,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 136 */ PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            CNTRL,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            CNTRL,
  /* 144 */ CNTRL,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 152 */ PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            CNTRL,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 160 */ CNTRL,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 168 */ PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 176*/  PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 184 */ PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 192 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 200 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
  /* 208 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 216 */ ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | UPPER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 224 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 232 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
  /* 240 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            PUNCT | PRINT | GRAPH,
  /* 248 */ ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH,
            ALNUM | ALPHA | LOWER | PRINT | GRAPH
};

int isalnum(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & ALNUM;
}

int isalpha(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & ALPHA;
}

int isblank(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & BLANK;
}

int iscntrl(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & CNTRL;
}

int isdigit(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & DIGIT;
}

int isgraph(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & GRAPH;
}

int islower(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & LOWER;
}

int isprint(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & PRINT;
}

int ispunct(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & PUNCT;
}

int isspace(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & SPACE;
}

int isupper(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & UPPER;
}

int isxdigit(int c)
{
    return (c < 0 || c > 255) ? 0 : __ctype[c] & XDIGT;
}

int tolower(int c)
{
    if (isupper(c))
    {
        if (c <= 90) {
            return (c + 32);
        }
        if (c <= 142) {
            return (c - 16);
        }
        return c + 32;
    }
    return c;
}


int toupper(int c)
{
    if (islower(c))
    {
        if (c <= 122) {
            return (c - 32);
        }
        if ( c <= 158) {
            return (c + 16);
        }
        return c - 32;
    }
    return 1;
}

