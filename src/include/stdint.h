/*
 * stdint.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.18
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

#ifndef __STDINT_H__
#define __STDINT_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef   signed char       int8_t;
typedef unsigned char      uint8_t;
typedef   signed short      int16_t;
typedef unsigned short     uint16_t;
typedef   signed long       int32_t;
typedef unsigned long      uint32_t;
#if defined(_MSC_VER)
typedef           __int64   int64_t;
typedef unsigned  __int64  uint64_t;
#else
typedef   signed long long  int64_t;
typedef unsigned long long uint64_t;
#endif
typedef   signed char         int_least8_t;
typedef unsigned char        uint_least8_t;
typedef   signed short        int_least16_t;
typedef unsigned short       uint_least16_t;
typedef   signed long         int_least32_t;
typedef unsigned long        uint_least32_t;
#if defined(_MSC_VER)
    typedef         __int64   int_least64_t;
  typedef unsigned  __int64  uint_least64_t;
#else
  typedef   signed long long  int_least64_t;
  typedef unsigned long long uint_least64_t;
#endif

typedef   signed char         int_fast8_t;
typedef unsigned char        uint_fast8_t;
typedef   signed short        int_fast16_t;
typedef unsigned short       uint_fast16_t;
typedef   signed long         int_fast32_t;
typedef unsigned long        uint_fast32_t;
#if defined(_MSC_VER)
  typedef           __int64   int_fast64_t;
  typedef unsigned  __int64  uint_fast64_t;
#else
  typedef   signed long long  int_fast64_t;
  typedef unsigned long long uint_fast64_t;
#endif

typedef   signed long         intptr_t;
typedef unsigned long        uintptr_t;

#if defined(_MSC_VER)
  typedef           __int64   intmax_t;
  typedef unsigned  __int64  uintmax_t;
#else
  typedef   signed long long  intmax_t;
  typedef unsigned long long uintmax_t;
#endif

#define INT8_MIN            (-128)
#define INT8_MAX            127
#define UINT8_MAX           255
#define INT16_MIN           (-32768)
#define INT16_MAX           32767
#define UINT16_MAX          65535
#define INT32_MIN           (-INT32_MAX-1)
#define INT32_MAX           2147483647
#define UINT32_MAX          4294967295U
#if defined(_MSC_VER)
  #define INT64_MIN         (-INT64_MAX-1L)
  #define INT64_MAX         9223372036854775807L
  #define UINT64_MAX        18446744073709551615UL
#else
  #define INT64_MIN         (-INT64_MAX-1LL)
  #define INT64_MAX         9223372036854775807LL
  #define UINT64_MAX        18446744073709551615ULL
#endif

#define INT_LEAST8_MIN      (-128)
#define INT_LEAST8_MAX      127
#define UINT_LEAST8_MAX     255
#define INT_LEAST16_MIN     (-32768)
#define INT_LEAST16_MAX     32767
#define UINT_LEAST16_MAX    65535
#define INT_LEAST32_MIN     (-INT_LEAST32_MAX-1)
#define INT_LEAST32_MAX     2147483647
#define UINT_LEAST32_MAX    4294967295U
#if defined(_MSC_VER)
  #define INT_LEAST64_MIN   (-INT_LEAST64_MAX-1L)
  #define INT_LEAST64_MAX   9223372036854775807L
  #define UINT_LEAST64_MAX  18446744073709551615UL
#else
  #define INT_LEAST64_MIN   (-INT_LEAST64_MAX-1LL)
  #define INT_LEAST64_MAX   9223372036854775807LL
  #define UINT_LEAST64_MAX  18446744073709551615ULL
#endif

#define INT_FAST8_MIN       (-128)
#define INT_FAST8_MAX       127
#define UINT_FAST8_MAX      255
#define INT_FAST16_MIN      (-32768)
#define INT_FAST16_MAX      32767
#define UINT_FAST16_MAX     65535
#define INT_FAST32_MIN      (-INT_FAST32_MAX-1)
#define INT_FAST32_MAX      2147483647
#define UINT_FAST32_MAX     4294967295U
#if defined(_MSC_VER)
  #define INT_FAST64_MIN    (-INT_FAST64_MAX-1L)
  #define INT_FAST64_MAX    9223372036854775807L
  #define UINT_FAST64_MAX   18446744073709551615UL
#else
  #define INT_FAST64_MIN    (-INT_FAST64_MAX-1LL)
  #define INT_FAST64_MAX    9223372036854775807LL
  #define UINT_FAST64_MAX   18446744073709551615ULL
#endif

#define INTPTR_MIN          (-32768)
#define INTPTR_MAX          32767
#define UINTPTR_MAX         65535

#if defined(_MSC_VER)
  #define INTMAX_MIN        (-INTMAX_MAX-1L)
  #define INTMAX_MAX        9223372036854775807L
  #define UINTMAX_MAX       18446744073709551615UL
#else
  #define INTMAX_MIN        (-INTMAX_MAX-1LL)
  #define INTMAX_MAX        9223372036854775807LL
  #define UINTMAX_MAX       18446744073709551615ULL
#endif

#define PTRDIFF_MIN         (-65535)
#define PTRDIFF_MAX         65535

#define SIZE_MAX            4294967295U

#define INT8_C(value)       ((int_least8_t)value)
#define INT16_C(value)      ((int_least16_t)value)
#define INT32_C(value)      ((int_least32_t)value)
#if defined (_MSC_VER)
  #define INT64_C(value)    ((int_least64_t)value ## L)
#else
  #define INT64_C(value)    ((int_least64_t)value ## LL)
#endif

#define UINT8_C(value)      ((uint_least8_t)value ## U)
#define UINT16_C(value)     ((uint_least16_t)value ## U)
#define UINT32_C(value)     ((uint_least32_t)value ## UL)
#if defined (_MSC_VER)
  #define UINT64_C(value)   ((uint_least64_t)value ## UL)
#else
  #define UINT64_C(value)   ((uint_least64_t)value ## ULL)
#endif

#if defined (_MSC_VER)
  #define INTMAX_C(value)   ((intmax_t)value ## L)
  #define UINTMAX_C(value)  ((uintmax_t)value ## UL)
#else
  #define INTMAX_C(value)   ((intmax_t)value ## LL)
  #define UINTMAX_C(value)  ((uintmax_t)value ## ULL)
#endif

#ifdef __cplusplus
}
#endif

#endif /* __STDINT_H__ */

