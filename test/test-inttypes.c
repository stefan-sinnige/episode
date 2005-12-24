/*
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

#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable:4100 4146 4702)
#endif


/*
 * Helper test functions 
 */

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1 == *s2))
        ++s1, ++s2;
    return (*s1 == *s2);
}

#define TEST(var,val,pri,scn,exp)                                       \
    var = 0;                                                            \
    sprintf(buf, "%" pri, val);                                         \
    if (!strequal(buf, exp)) {                                          \
        FAILED("sprintf with %" pri " not working");                    \
    }                                                                   \
    sscanf(exp, "%" scn, & var);                                        \
    if (var != val) {                                                   \
        FAILED("sscanf with %" scn " not working");                     \
    }

BEGIN_TESTCASE(7000, "PRIxx and SCNxx")
  BEGIN_RUN(7000)
    int8_t i8;
    uint8_t ui8;
    int16_t i16;
    uint16_t ui16;
    int32_t i32;
    uint32_t ui32;
    int64_t i64;
    uint64_t ui64;
    char buf[255];

    TEST(  i8,   CHAR_MIN, PRId8,       SCNd8,       "-128");
    TEST(  i8,   CHAR_MAX, PRId8,       SCNd8,       "127");
    TEST(  i8,   CHAR_MAX, PRId8,       SCNd8,       "127");
    TEST(  i8,   CHAR_MIN, PRIdLEAST8,  SCNdLEAST8,  "-128");
    TEST(  i8,   CHAR_MAX, PRIdLEAST8,  SCNdLEAST8,  "127");
    TEST(  i8,   CHAR_MIN, PRIdFAST8,   SCNdFAST8,   "-128");
    TEST(  i8,   CHAR_MAX, PRIdFAST8,   SCNdFAST8,   "127");
    TEST( i16,   SHRT_MIN, PRId16,      SCNd16,      "-32768");
    TEST( i16,   SHRT_MAX, PRId16,      SCNd16,      "32767");
    TEST( i16,   SHRT_MIN, PRIdLEAST16, SCNdLEAST16, "-32768");
    TEST( i16,   SHRT_MAX, PRIdLEAST16, SCNdLEAST16, "32767");
    TEST( i16,   SHRT_MIN, PRIdFAST16,  SCNdFAST16,  "-32768");
    TEST( i16,   SHRT_MAX, PRIdFAST16,  SCNdFAST16,  "32767");
    TEST( i32,    INT_MIN, PRId32,      SCNd32,      "-2147483648");
    TEST( i32,    INT_MAX, PRId32,      SCNd32,      "2147483647");
    TEST( i32,    INT_MIN, PRIdLEAST32, SCNdLEAST32, "-2147483648");
    TEST( i32,    INT_MAX, PRIdLEAST32, SCNdLEAST32, "2147483647");
    TEST( i32,    INT_MIN, PRIdFAST32,  SCNdFAST32,  "-2147483648");
    TEST( i32,    INT_MAX, PRIdFAST32,  SCNdFAST32,  "2147483647");
    TEST( i64,  LLONG_MIN, PRId64,      SCNd64,      "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRId64,      SCNd64,      "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIdLEAST64, SCNdLEAST64, "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIdLEAST64, SCNdLEAST64, "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIdFAST64,  SCNdFAST64,  "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIdFAST64,  SCNdFAST64,  "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIdMAX,     SCNdMAX,     "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIdMAX,     SCNdMAX,     "9223372036854775807");
    TEST( i32,    INT_MIN, PRIdPTR,     SCNdPTR,     "-2147483648");
    TEST( i32,    INT_MAX, PRIdPTR,     SCNdPTR,     "2147483647");
    TEST(  i8,   CHAR_MIN, PRIi8,       SCNi8,       "-128");
    TEST(  i8,   CHAR_MAX, PRIi8,       SCNi8,       "127");
    TEST(  i8,   CHAR_MIN, PRIiLEAST8,  SCNiLEAST8,  "-128");
    TEST(  i8,   CHAR_MAX, PRIiLEAST8,  SCNiLEAST8,  "127");
    TEST(  i8,   CHAR_MIN, PRIiFAST8,   SCNiFAST8,   "-128");
    TEST(  i8,   CHAR_MAX, PRIiFAST8,   SCNiFAST8,   "127");
    TEST( i16,   SHRT_MIN, PRIi16,      SCNi16,      "-32768");
    TEST( i16,   SHRT_MAX, PRIi16,      SCNi16,      "32767");
    TEST( i16,   SHRT_MIN, PRIiLEAST16, SCNiLEAST16, "-32768");
    TEST( i16,   SHRT_MAX, PRIiLEAST16, SCNiLEAST16, "32767");
    TEST( i16,   SHRT_MIN, PRIiFAST16,  SCNiFAST16,  "-32768");
    TEST( i16,   SHRT_MAX, PRIiFAST16,  SCNiFAST16,  "32767");
    TEST( i32,    INT_MIN, PRIi32,      SCNi32,      "-2147483648");
    TEST( i32,    INT_MAX, PRIi32,      SCNi32,      "2147483647");
    TEST( i32,    INT_MIN, PRIiLEAST32, SCNiLEAST32, "-2147483648");
    TEST( i32,    INT_MAX, PRIiLEAST32, SCNiLEAST32, "2147483647");
    TEST( i32,    INT_MIN, PRIiFAST32,  SCNiFAST32,  "-2147483648");
    TEST( i32,    INT_MAX, PRIiFAST32,  SCNiFAST32,  "2147483647");
    TEST( i64,  LLONG_MIN, PRIi64,      SCNi64,      "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIi64,      SCNi64,      "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIiLEAST64, SCNiLEAST64, "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIiLEAST64, SCNiLEAST64, "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIiFAST64,  SCNiFAST64,  "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIiFAST64,  SCNiFAST64,  "9223372036854775807");
    TEST( i64,  LLONG_MIN, PRIiMAX,     SCNiMAX,     "-9223372036854775808");
    TEST( i64,  LLONG_MAX, PRIiMAX,     SCNiMAX,     "9223372036854775807");
    TEST( i32,    INT_MIN, PRIiPTR,     SCNiPTR,     "-2147483648");
    TEST( i32,    INT_MAX, PRIiPTR,     SCNiPTR,     "2147483647");
    TEST( ui8,  UCHAR_MAX, PRIo8,       SCNo8,       "377");
    TEST( ui8,  UCHAR_MAX, PRIoLEAST8,  SCNoLEAST8,  "377");
    TEST( ui8,  UCHAR_MAX, PRIoFAST8,   SCNoFAST8,   "377");
    TEST(ui16,  USHRT_MAX, PRIo16,      SCNo16,      "177777");
    TEST(ui16,  USHRT_MAX, PRIoLEAST16, SCNoLEAST16, "177777");
    TEST(ui16,  USHRT_MAX, PRIoFAST16,  SCNoFAST16,  "177777");
    TEST(ui32,   UINT_MAX, PRIo32,      SCNo32,      "37777777777");
    TEST(ui32,   UINT_MAX, PRIoLEAST32, SCNoLEAST32, "37777777777");
    TEST(ui32,   UINT_MAX, PRIoFAST32,  SCNoFAST32,  "37777777777");
    TEST(ui64, ULLONG_MAX, PRIo64,      SCNo64,      "1777777777777777777777");
    TEST(ui64, ULLONG_MAX, PRIoLEAST64, SCNoLEAST64, "1777777777777777777777");
    TEST(ui64, ULLONG_MAX, PRIoFAST64,  SCNoFAST64,  "1777777777777777777777");
    TEST(ui64, ULLONG_MAX, PRIoMAX,     SCNoMAX,     "1777777777777777777777");
    TEST(ui32,   UINT_MAX, PRIoPTR,     SCNoPTR,     "37777777777");
    TEST( ui8,  UCHAR_MAX, PRIu8,       SCNu8,       "255");
    TEST( ui8,  UCHAR_MAX, PRIuLEAST8,  SCNuLEAST8,  "255");
    TEST( ui8,  UCHAR_MAX, PRIuFAST8,   SCNuFAST8,   "255");
    TEST(ui16,  USHRT_MAX, PRIu16,      SCNu16,      "65535");
    TEST(ui16,  USHRT_MAX, PRIuLEAST16, SCNuLEAST16, "65535");
    TEST(ui16,  USHRT_MAX, PRIuFAST16,  SCNuFAST16,  "65535");
    TEST(ui32,   UINT_MAX, PRIu32,      SCNu32,      "4294967295");
    TEST(ui32,   UINT_MAX, PRIuLEAST32, SCNuLEAST32, "4294967295");
    TEST(ui32,   UINT_MAX, PRIuFAST32,  SCNuFAST32,  "4294967295");
    TEST(ui64, ULLONG_MAX, PRIu64,      SCNu64,      "18446744073709551615");
    TEST(ui64, ULLONG_MAX, PRIuLEAST64, SCNuLEAST64, "18446744073709551615");
    TEST(ui64, ULLONG_MAX, PRIuFAST64,  SCNuFAST64,  "18446744073709551615");
    TEST(ui64, ULLONG_MAX, PRIuMAX,     SCNuMAX,     "18446744073709551615");
    TEST(ui32,   UINT_MAX, PRIuPTR,     SCNuPTR,     "4294967295");
    TEST( ui8,  UCHAR_MAX, PRIx8,       SCNx8,       "ff");
    TEST( ui8,  UCHAR_MAX, PRIxLEAST8,  SCNxLEAST8,  "ff");
    TEST( ui8,  UCHAR_MAX, PRIxFAST8,   SCNxFAST8,   "ff");
    TEST(ui16,  USHRT_MAX, PRIx16,      SCNx16,      "ffff");
    TEST(ui16,  USHRT_MAX, PRIxLEAST16, SCNxLEAST16, "ffff");
    TEST(ui16,  USHRT_MAX, PRIxFAST16,  SCNxFAST16,  "ffff");
    TEST(ui32,   UINT_MAX, PRIx32,      SCNx32,      "ffffffff");
    TEST(ui32,   UINT_MAX, PRIxLEAST32, SCNxLEAST32, "ffffffff");
    TEST(ui32,   UINT_MAX, PRIxFAST32,  SCNxFAST32,  "ffffffff");
    TEST(ui64, ULLONG_MAX, PRIx64,      SCNx64,      "ffffffffffffffff");
    TEST(ui64, ULLONG_MAX, PRIxLEAST64, SCNxLEAST64, "ffffffffffffffff");
    TEST(ui64, ULLONG_MAX, PRIxFAST64,  SCNxFAST64,  "ffffffffffffffff");
    TEST(ui64, ULLONG_MAX, PRIxMAX,     SCNxMAX,     "ffffffffffffffff");
    TEST(ui32,   UINT_MAX, PRIxPTR,     SCNxPTR,     "ffffffff");
    TEST( ui8,  UCHAR_MAX, PRIX8,       SCNx8,       "FF");
    TEST( ui8,  UCHAR_MAX, PRIXLEAST8,  SCNxLEAST8,  "FF");
    TEST( ui8,  UCHAR_MAX, PRIXFAST8,   SCNxFAST8,   "FF");
    TEST(ui16,  USHRT_MAX, PRIX16,      SCNx16,      "FFFF");
    TEST(ui16,  USHRT_MAX, PRIXLEAST16, SCNxLEAST16, "FFFF");
    TEST(ui16,  USHRT_MAX, PRIXFAST16,  SCNxFAST16,  "FFFF");
    TEST(ui32,   UINT_MAX, PRIX32,      SCNx32,      "FFFFFFFF");
    TEST(ui32,   UINT_MAX, PRIXLEAST32, SCNxLEAST32, "FFFFFFFF");
    TEST(ui32,   UINT_MAX, PRIXFAST32,  SCNxFAST32,  "FFFFFFFF");
    TEST(ui64, ULLONG_MAX, PRIX64,      SCNx64,      "FFFFFFFFFFFFFFFF");
    TEST(ui64, ULLONG_MAX, PRIXLEAST64, SCNxLEAST64, "FFFFFFFFFFFFFFFF");
    TEST(ui64, ULLONG_MAX, PRIXFAST64,  SCNxFAST64,  "FFFFFFFFFFFFFFFF");
    TEST(ui64, ULLONG_MAX, PRIXMAX,     SCNxMAX,     "FFFFFFFFFFFFFFFF");
    TEST(ui32,   UINT_MAX, PRIXPTR,     SCNxPTR,     "FFFFFFFF");
  END_RUN(7000)
END_TESTCASE(7000)

BEGIN_TESTCASE(7001, "imaxabs")
  BEGIN_RUN(7001)
    if (imaxabs(-9223372036854775807L) != 9223372036854775807L) 
        FAILED("imaxabs with LLONG_MIN+1 not working");
    if (imaxabs(9223372036854775807L) != 9223372036854775807L) 
        FAILED("imaxabs with LLONG_MAX not working");
  END_RUN(7001)
END_TESTCASE(7001)

BEGIN_TESTCASE(7002, "imaxdiv")
  BEGIN_RUN(7002)
    imaxdiv_t md;
    md = imaxdiv(9223372036854775807L, 4611686018427387903L);
    if (md.quot != 2) 
        FAILED("Quotient not working");
    if(md.rem != 1)
        FAILED("Remainder not working");
  END_RUN(7002)
END_TESTCASE(7002)

BEGIN_TESTCASE(7003, "strtoimax")
  BEGIN_RUN(7003)
    intmax_t im;
    im = strtoimax("-9223372036854775808", (char**)0, 10);
    if (im != -9223372036854775808L) 
        FAILED("Not working on LLONG_MIN input");
    im = strtoimax("9223372036854775807", (char**)0, 10);
    if (im != 9223372036854775807L) 
        FAILED("Not working on LLONG_MAX input");
  END_RUN(7003)
END_TESTCASE(7003)

BEGIN_TESTCASE(7004, "strtouimax")
  BEGIN_RUN(7004)
    uintmax_t uim;
    uim = strtouimax("18446744073709551615", (char**)0, 10);
    if (uim != 18446744073709551615UL) 
        FAILED("Not working on ULLONG_MAX input");
  END_RUN(7004)
END_TESTCASE(7004)

BEGIN_TESTCASE(7005, "wcstoimax")
  BEGIN_SETUP(7005)
    NOTIMPL
  END_SETUP(7005)
  BEGIN_RUN(7005)
  END_RUN(7005)
END_TESTCASE(7005)

BEGIN_TESTCASE(7006, "wcstoumax")
  BEGIN_SETUP(7006)
    NOTIMPL
  END_SETUP(7006)
  BEGIN_RUN(7006)
  END_RUN(7006)
END_TESTCASE(7006)

void 
test_inttypes(struct TestSuite *ts)
{
    TestSuiteAppend(ts, TESTCASE(7000));
    TestSuiteAppend(ts, TESTCASE(7001));
    TestSuiteAppend(ts, TESTCASE(7002));
    TestSuiteAppend(ts, TESTCASE(7003));
    TestSuiteAppend(ts, TESTCASE(7004));
    TestSuiteAppend(ts, TESTCASE(7005));
    TestSuiteAppend(ts, TESTCASE(7006));
}

/* vi: set ai ts=4 expandtab: */

