/*
 * Copyright (C) 2002, Stefan Sinnige.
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

#include <stdio.h>
#include <f32file.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
  #pragma warning(disable:4100 4127 4702)
  #define longlong __int64
#else
  #define longlong long long
#endif

float 
infinity()
{
    unsigned long value = 0x7F800000;
    return *((float*)&value);
}

float 
nan()
{
    unsigned long value = 0x7FFFFFFF;
    return *((float*)&value);
}

int
double_equal(double d1, double d2)
{
    /* check if d1 is 'around' d2 within a certain error-margin */
    double ERRORMARGIN = 1.0E-5;
    return ((d1 >= (d2 - ERRORMARGIN)) && 
            (d1 <= (d2 + ERRORMARGIN)));
}

int
string_equal(const char* s1, const char* s2, int n)
{
    int i;
    for (i = 0; i < n; ++i)
    {
        if (s1[i] != s2[i])
            return 0;
    }
    return 1;
}

/*
 * Printf test matrix
 */

struct {
    const char*  testname;
    const char*  format;
    longlong     arg;
    const char*  expected;
} printf_ints[] = 
{
        /* Basic conversion specifiers */

    {"integer conversion with 'd'", "%d", -100,      "-100"},
    {"integer conversion with 'i'", "%i", -100,      "-100"},
    {"integer conversion with 'o'", "%o",  100,      "144"},
    {"integer conversion with 'u'", "%u",  100,      "100"},
    {"integer conversion with 'x'", "%x",  106,      "6a"},
    {"integer conversion with 'X'", "%X",  106,      "6A"},
    {"integer conversion with 'c'", "%c",   65,      "A"},
    {"pointer to void conversion",  "%p",  0x123456, "0x00123456"},
    {"percentage character",        "%%",    0,      "%"},

        /* Length modifiers */

    {"signed/unsigned char modifier",      "%hhu",    1000,  "232"},
    {"signed/unsigned short modifier",     "%ho",     1000,  "1750"},
    {"signed/unsigned long modifier",      "%lx",     1000,  "3e8"},
    {"signed/unsigned long long modifier", "%llX",    1000,  "3E8"},
    {"intmax_t/uintmax_t modifier",        "%ju",     1000,  "1000"},
    {"size_t modifier",                    "%zu",     1000,  "1000"},
    {"ptrdiff_t modifier",                 "%tu",     1000,  "1000"},

        /* Precision */

    {"integer precision - more than min.", "%.3d",    1000,  "1000"},
    {"integer precision - less than min.", "%.3d",    10,    "010"},
    {"integer precision - none",           "%.d",     10,    "10"},

        /* Field width and field modifiers */

    {"integer field width",                  "%5d",     10,    "   10"},
    {"integer field width - left-justified", "%-5d",    10,    "10   "},
    {"integer field width - padded zero",    "%05d",    10,    "00010"},

        /* Flags */

    {"integer sign flag - positive number",       "%+d",     10,    "+10"},
    {"integer sign flag - negative number",       "%+d",    -10,    "-10"},
    {"integer sign flag on unsigned specifier",   "%+u",     10,    "10"},
    {"integer space flag - positive number",      "% d",     10,    " 10"},
    {"integer space flag - negative number",      "% d",    -10,    "-10"},
    {"integer space flag on unsigned specifier",  "% u",     10,    "10"},
    {"integer alternative form with 'o'",         "%#o",    100,    "0144"},
    {"integer alternative form with 'x'",         "%#x",   1000,    "0x3e8"},
    {"integer alternative form with 'X'",         "%#X",   1000,    "0X3E8"},
    {"integer alternative form with 'x' of zero", "%#x",      0,    "0"},

        /* End */

    {0, 0, 0, 0}
};

struct {
    const char*  testname;
    const char*  format;
    double       arg;
    const char*  expected;
} printf_double[] = 
{
        /* Basic conversion specifiers */

    {"double conversion with 'f'",          "%f", 10.3,      "10.300000"},
    {"double conversion with 'F'",          "%F", 10.3,      "10.300000"},
    {"double conversion with 'e'",          "%e", 10.3,      "1.030000e+01"},
    {"double conversion with 'E'",          "%E", 10.3,      "1.030000E+01"},
    {"double conversion with 'e' on inf",   "%e", infinity(),"inf"},
    {"double conversion with 'E' on nan",   "%E", nan(),     "NAN"},
    {"double conversion with 'g' like 'f'", "%g", 1.03,      "1.03"},
    {"double conversion with 'G' like 'f'", "%G", 1.03,      "1.03"},
    {"double conversion with 'g' like 'e'", "%g", 0.0000104, "1.04e-05"},
    {"double conversion with 'G' like 'E'", "%G", 0.0000104, "1.04E-05"},
    {"double conversion with 'g' on inf",   "%g", infinity(),"inf"},
    {"double conversion with 'G' on nan",   "%G", nan(),     "NAN"},
    {"double conversion with 'f' on inf",   "%f", infinity(),"inf"},
    {"double conversion with 'F' on nan",   "%F", nan(),     "NAN"},
    {"double conversion with 'a'",          "%a", 3.0,       "0x1.8p+1"},
    {"double conversion with 'A'",          "%A", 3.0,       "0X1.8P+1"},
    {"double conversion with 'a' on inf",   "%a", infinity(),"inf"},
    {"double conversion with 'A' on nan",   "%A", nan(),     "NAN"},

        /* Length modifiers */

    {"l (double) modifier",      "%lf", 10.3, "10.300000"},
    {"L (long double) modifier", "%Lf", 10.3, "10.300000"},

        /* Precision */

    {"double precision of 0 decimals with 'f'",    "%.0f", 10.3, "10"},
    {"double precision of 4 decimals with 'f'",    "%.4f", 10.3, "10.3000"},
    {"double precision of 0 sig. digits with 'g'", "%.0g", 10.3, "1e+01"},
    {"double precision of 1 sig. digit with 'g'",  "%.1g", 10.3, "1e+01"},
    {"double precision of 2 sig. digits with 'g'", "%.2g", 10.3, "10"},
    {"double precision of 3 sig. digits with 'g'", "%.3g", 10.3, "10.3"},
    {"double precision of 4 sig. digits with 'g'", "%.4g", 10.3, "10.3"},

        /* Field width and field modifiers */

    {"double field width",                  "%11f",  10.3, "  10.300000"},
    {"double field width - left-justified", "%-11f", 10.3, "10.300000  "},
    {"double field width - padded zero",    "%011f", 10.3, "0010.300000"},

        /* Flags */

    {"double sign flag - positive number",  "%+f",    10.3, "+10.300000"},
    {"double sign flag - negative number",  "%+f",   -10.3, "-10.300000"},
    {"double space flag - positive number", "% f",    10.3, " 10.300000"},
    {"double space flag - negative number", "% f",   -10.3, "-10.300000"},
    {"double always decimal point",         "%#.0f",  10.3, "10."},
    {"double trailing zeros flag",          "%#.5g",  10.3, "10.300"},

        /* End */

    {0, 0, 0, 0}
};

struct {
    const char*  testname;
    const char*  format;
    const char*  arg;
    const char*  expected;
} printf_string[] = 
{
        /* Basic conversion specifiers */

    {"string conversion", "%s", "Hello World", "Hello World"},

        /* Length modifiers */

        /* Precision */

    {"string precision - less than length", "%.2s", "Hello", "He"},
    {"string precision - more than length", "%.8s", "Hello", "Hello"},

        /* Field width and field modifiers */

    {"string field width",                  "%8s",  "Hello", "   Hello"},
    {"string field width - left-justified", "%-8s", "Hello", "Hello   "},

        /* Flags */
        /* End */

    {0, 0, 0, 0}
};

struct {
    const char*  testname;
    const char*  format;
    const char*  buffer;
    int          nrbytes;
    longlong     expected;
    longlong     arg;
} scanf_ints[] = 
{
        /* Basic conversion specifiers */

    {"integer conversion with 'd'", "%d", "-100",     4, -100},
    {"integer conversion with 'i'", "%i", "-100",     4, -100},
    {"integer conversion with 'o'", "%o", "144",      4, 100},
    {"integer conversion with 'u'", "%u", "100",      4, 100},
    {"integer conversion with 'x'", "%x", "6a",       4, 106},
    {"integer conversion with 'X'", "%X", "6A",       4, 106},
    {"pointer to void conversion",  "%p", "0x123456", 4, 1193046},

        /* Length modifiers */

    {"signed/unsigned char modifier",      "%hhu",    "232",  1, 1000},
    {"signed/unsigned short modifier",     "%ho",     "1750", 2, 1000},
    {"signed/unsigned long modifier",      "%lx",     "3e8",  4, 1000},
    {"signed/unsigned long long modifier", "%llX",    "3E8",  8, 1000},
    {"intmax_t/uintmax_t modifier",        "%ju",     "1000", 8, 1000},
    {"size_t modifier",                    "%zu",     "1000", 4, 1000},
    {"ptrdiff_t modifier",                 "%tu",     "1000", 4, 1000},

        /* Field width */

    {"integer field width", "%2d", "1234", 4, 12},

        /* End */

    {0, 0, 0, 0, 0}
};

struct {
    const char*  testname;
    const char*  format;
    const char*  buffer;
    int          nrbytes;
    double       expected;
    double       arg;
} scanf_double[] = 
{
        /* Basic conversion specifiers */

    {"float conversion with 'f'", "%f", "10.3",     4, 10.3},
    {"float conversion with 'e'", "%e", "1.03E+01", 4, 10.3},
    {"float conversion with 'g'", "%g", "10.3",     4, 10.3},
    {"float conversion with 'a'", "%a", "0x1.8p+1", 4, 3.0},

        /* Length modifiers */

    {"double modifier",      "%lf", "10.3", 8, 10.3},
    {"long double modifier", "%Lf", "10.3", 8, 10.3},

        /* Field width */

    {"float field width", "%5f", "123456.7", 4, 12345.0},

        /* End */

    {0, 0, 0, 0, 0}
};

struct {
    const char*  testname;
    const char*  format;
    const char*  buffer;
    int          nrbytes;
    const char*  expected;
    char         arg[80];
} scanf_string[] = 
{
        /* Basic conversion specifiers */

    {"string conversion with 'c'",      "%c",      "abcd",  1, "a"},
    {"string conversion with 's'",      "%s",      "ab d",  3, "ab"},
    {"string conversion with '[a-z]'",  "%[a-z]",  "ab-1",  3, "ab"},
    {"string conversion with '[-a-z]'", "%[-a-z]", "ab-1",  3, "ab-"},
    {"string conversion with '[^1-9]'", "%[^1-9]", "ab-1",  3, "ab-"},
    {"string conversion with '[][ab]'", "%[][ab]", "ab[]1", 3, "ab[]"},

        /* Field width */

    {"field width with 'c'", "%2c", " bcd", 2, " b"},
    {"field width with 's'", "%2s", "abcd", 3, "ab"},

        /* End */

    {0, 0, 0, 0, 0}
};

/*
 * Helper functions 
 */

int
createFile(const char *name)
{
    int result = 1, res;
    RFs fsSession;
    RFile rf;
    TPtrC fName((const TText*) name);
    if (fsSession.Connect() != 0) 
    {
        result = 0;
    }
    if ((res = rf.Create(fsSession, fName, 
                         EFileShareAny|EFileStream|EFileWrite)) != 0)
    {
        result = 0;
    }
    rf.Close();
    fsSession.Close();
    return result;
}

int
deleteFile(const char* name)
{
    int result = 0, res;
    RFs fsSession;
    TPtrC fName((const TText*) name);
    if (fsSession.Connect() != 0) 
    {
        result = 1;
    }
    if ((res = fsSession.Delete(fName)) != 0)
    {
        result = 1;
    }
    fsSession.Close();
    return result;
}

int
fileExists(const char* name)
{
    int result = 0;
    RFs fsSession;
    RFile rf;
    TPtrC fName((const TText*) name);
    if (fsSession.Connect() != 0) 
    {
        result = 0;
    }
    if (rf.Open(fsSession, fName, EFileShareAny|EFileStream|EFileRead) == 0)
    {
        result = 1;
    }
    rf.Close();
    fsSession.Close();
    return result;
}

int
writeFile(const char* name, const char* buf)
{
    int result = 1, res;
    RFs fsSession;
    RFile rf;
    TPtrC fNameDesc((const TText*) name);
    TPtrC bufDesc((const TText*) buf);
    if (fsSession.Connect() != 0) 
    {
        result = 0;
    }
    if ((res = rf.Create(fsSession, fNameDesc, 
                         EFileShareAny|EFileStream|EFileWrite)) != 0)
    {
        result = 0;
    }
    if (result && (res = rf.Write(bufDesc)) != 0)
    {
        result = 0;
    }
    rf.Close();
    fsSession.Close();
    return result;
}

int
fileContentsMatch(const char* name, const char* contents)
{
    int result = 0, res;
    RFs fsSession;
    RFile rf;
    TPtrC fNameDesc((const TText*) name);
    TPtrC contentsDesc((const TText*) contents);
    TBuf<80>  bufDesc;
    if (fsSession.Connect() != 0) 
    {
        result = 0;
    }
    if ((res = rf.Open(fsSession, fNameDesc, 
                       EFileShareAny|EFileStream|EFileRead)) != 0)
    {
        result = 0;
    }
    if ((res = rf.Read(bufDesc)) != 0)
    {
        result = 0;
    }
    if (bufDesc == contentsDesc)
    {
        result = 1;
    }
    rf.Close();
    fsSession.Close();
    return result;
}

static int
strequal(const char* s1, const char* s2)
{
    while (*s1 && (*s1== *s2))
        ++s1, ++s2;
    return (*s1 == *s2);
}

/* 
 * Helper macros
 */

#define PRINTF(format,arg,expected)                                         \
    sprintf(buf, format, arg);                                              \
    if (!strequal(buf, expected))                                           \
    {                                                                       \
        ++errors;                                                           \
    }

/* 
 * The actual tests
 */

struct TestStruct
{
    int d;
    char c[4];
};

BEGIN_TESTCASE(18000,"size_t")
  BEGIN_RUN(18000)
    if (sizeof(size_t) != sizeof(sizeof(char))) 
        FAILED("Differences in size");
  END_RUN(18000)
END_TESTCASE(18000)

BEGIN_TESTCASE(18001,"fpos_t")
  BEGIN_RUN(18001)
    if (sizeof(fpos_t) != sizeof(long)) 
        FAILED("Differences in size");
  END_RUN(18001)
END_TESTCASE(18001)

BEGIN_TESTCASE(18002,"NULL")
  BEGIN_RUN(18002)
    if (NULL != ((void*)0)) 
        FAILED("Wrong value, should be (void*)0");
  END_RUN(18002)
END_TESTCASE(18002)

BEGIN_TESTCASE(18003,"_IOFBF")
  BEGIN_RUN(18003)
    if (_IOFBF != 2) 
        FAILED("Wrong value");
  END_RUN(18003)
END_TESTCASE(18003)

BEGIN_TESTCASE(18004,"_IOLBF")
  BEGIN_RUN(18004)
    if (_IOLBF != 1) 
        FAILED("Wrong value");
  END_RUN(18004)
END_TESTCASE(18004)

BEGIN_TESTCASE(18005,"_IONBF")
  BEGIN_RUN(18005)
    if (_IONBF != 0) 
        FAILED("Wrong value");
  END_RUN(18005)
END_TESTCASE(18005)

BEGIN_TESTCASE(18006,"BUFSIZ")
  BEGIN_RUN(18006)
    if (BUFSIZ != 1024) 
        FAILED("Wrong value, should be 1024");
  END_RUN(18006)
END_TESTCASE(18006)

BEGIN_TESTCASE(18007,"EOF")
  BEGIN_RUN(18007)
    if (EOF != (int)-1) 
        FAILED("Wrong value, should be -1");
  END_RUN(18007)
END_TESTCASE(18007)

BEGIN_TESTCASE(18008,"FOPEN_MAX")
  BEGIN_RUN(18008)
    if (FOPEN_MAX != 20) 
        FAILED("Wrong value, should be 20");
  END_RUN(18008)
END_TESTCASE(18008)

BEGIN_TESTCASE(18009,"FILENAME_MAX")
  BEGIN_RUN(18009)
    if (FILENAME_MAX != 256) 
        FAILED("Wrong value, should be 256");
  END_RUN(18009)
END_TESTCASE(18009)

BEGIN_TESTCASE(18010,"L_tmpnam")
  BEGIN_RUN(18010)
    if (L_tmpnam != 34) 
        FAILED("Wrong value, should be 34");
  END_RUN(18010)
END_TESTCASE(18010)

BEGIN_TESTCASE(18011,"SEEK_CUR")
  BEGIN_RUN(18011)
    if (SEEK_CUR != 1) 
        FAILED("Wrong value");
  END_RUN(18011)
END_TESTCASE(18011)

BEGIN_TESTCASE(18012,"SEEK_END")
  BEGIN_RUN(18012)
    if (SEEK_END != 2) 
        FAILED("Wrong value");
  END_RUN(18012)
END_TESTCASE(18012)

BEGIN_TESTCASE(18013,"SEEK_SET")
  BEGIN_RUN(18013)
    if (SEEK_SET != 0) 
        FAILED("Wrong value");
  END_RUN(18013)
END_TESTCASE(18013)

BEGIN_TESTCASE(18014,"TMP_MAX")
  BEGIN_RUN(18014)
    if (TMP_MAX != 26) 
        FAILED("Wrong value");
  END_RUN(18014)
END_TESTCASE(18014)

BEGIN_TESTCASE(18015,"stderr")
  BEGIN_RUN(18015)
    if (sizeof(stderr) != sizeof(FILE*)) 
        FAILED("Wrong size");
  END_RUN(18015)
END_TESTCASE(18015)

BEGIN_TESTCASE(18016,"stdout")
  BEGIN_RUN(18016)
    if (sizeof(stdout) != sizeof(FILE*)) 
        FAILED("Wrong size");
  END_RUN(18016)
END_TESTCASE(18016)

BEGIN_TESTCASE(18017,"stdin")
  BEGIN_RUN(18017)
    if (sizeof(stdin) != sizeof(FILE*)) 
        FAILED("Wrong size");
  END_RUN(18017)
END_TESTCASE(18017)

BEGIN_TESTCASE(18018,"remove")
  BEGIN_SETUP(18018)
    (void) deleteFile("scratch");
    if (!createFile("scratch"))
        FAILED("Could not create file");
  END_SETUP(18018)
  BEGIN_RUN(18018)
    if (remove("nonexistingfile") != 1) 
        FAILED("not working on non-existing file");
    if (remove("scratch") != 0) 
        FAILED("not working on existing file");
    if (fileExists("scratch")) 
        FAILED("not working on existing file that has just been removed");
  END_RUN(18018)
  BEGIN_CLEANUP(18018)
    (void) deleteFile("scratch");
  END_CLEANUP(18018)
END_TESTCASE(18018)

BEGIN_TESTCASE(18019,"rename")
  BEGIN_SETUP(18019)
    (void) deleteFile("scratch");
    if (!createFile("scratch"))
        FAILED("Could not create file");
  END_SETUP(18019)
  BEGIN_RUN(18019)
    if (rename("nonexistingfile", "nonexistingfilenew") != 1) 
        FAILED("not working on non-existing file");
    if (rename("scratch", "scratchnew") != 0) 
        FAILED("not working on existing file");
    if (fileExists("scratch")) 
        FAILED("not working, original file still exists");
    if (!fileExists("scratchnew")) 
        FAILED("not working, renamed file does not exist");
  END_RUN(18019)
  BEGIN_CLEANUP(18019)
    (void) deleteFile("scratch");
    (void) deleteFile("scratchnew");
  END_CLEANUP(18019)
END_TESTCASE(18019)

BEGIN_TESTCASE(18020,"tmpnam")
  BEGIN_RUN(18020)
    char buf[BUFSIZ];
    if (tmpnam(buf) == NULL)
        FAILED("should return non-NULL");
  END_RUN(18020)
END_TESTCASE(18020)

FILE *fp, *fp1, *fp2;
char tmpfilename[BUFSIZ];
struct TestStruct structs[3];

BEGIN_TESTCASE(18021,"tmpfile")
  BEGIN_SETUP(18021)
    DEP(18020); DEP(18028);
    if (tmpnam(tmpfilename) == NULL)
        FAILED("Unable to get temporary file name");
  END_SETUP(18021)
  BEGIN_RUN(18021)
    fp = tmpfile();
    if (fp == NULL)
        FAILED("Unable to create temporary file");
    if (!fileExists(tmpfilename))
        FAILED("File not created or mismatch tmpnam/tmpfile");
    fclose(fp);
    if (fileExists(tmpfilename))
        FAILED("temporary file not removed after closing");
  END_RUN(18021)
  BEGIN_CLEANUP(18021)
    fclose(fp);
    (void) deleteFile(tmpfilename);
  END_CLEANUP(18021)
END_TESTCASE(18021)

BEGIN_TESTCASE(18022, "fflush")
  BEGIN_SETUP(18022)
    NOTEST
  END_SETUP(18022)
  BEGIN_RUN(18022)
  END_RUN(18022)
END_TESTCASE(18022)

BEGIN_TESTCASE(18023, "fopen [creating new file]")
  BEGIN_SETUP(18023)
    DEP(18028); /* DEP(); fputc */
    (void) deleteFile("scratch");
  END_SETUP(18023)
  BEGIN_RUN(18023)
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (!fileExists("scratch"))
        FAILED("File is not created");
    if (fputc('a', fp) != 'a')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "a"))
        FAILED("Contents of file is not what is expected");
  END_RUN(18023)
  BEGIN_CLEANUP(18023)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18023)
END_TESTCASE(18023)

BEGIN_TESTCASE(18024, "fopen [truncate file]")
  BEGIN_SETUP(18024)
    DEP(18023); DEP(18028); /* DEP(); fputc, */ 
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (fputc('a', fp) != 'a')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "a"))
        FAILED("Contents of file is not what is expected");
  END_SETUP(18024)
  BEGIN_RUN(18024)
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (!fileExists("scratch"))
        FAILED("File is not existing");
    if (fputc('b', fp) != 'b')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "b"))
        FAILED("Contents of file is not what is expected");
  END_RUN(18024)
  BEGIN_CLEANUP(18024)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18024)
END_TESTCASE(18024)

BEGIN_TESTCASE(18025, "fopen [append file]")
  BEGIN_SETUP(18025)
    DEP(18023); DEP(18028); /* DEP(); fputc */ 
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (fputc('a', fp) != 'a')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "a"))
        FAILED("Contents of file is not what is expected");
  END_SETUP(18025)
  BEGIN_RUN(18025)
    fp = fopen("scratch", "a");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (!fileExists("scratch"))
        FAILED("File is not existing");
    if (fputc('b', fp) != 'b')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "ab"))
        FAILED("Contents of file is not what is expected");
  END_RUN(18025)
  BEGIN_CLEANUP(18025)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18025)
END_TESTCASE(18025)
    
BEGIN_TESTCASE(18026, "fopen [read file]")
  BEGIN_SETUP(18026)
    DEP(18023); DEP(18028); /* DEP(); fgetc */ 
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (fputc('a', fp) != 'a')
        FAILED("Unable to write character to file");
    fclose(fp);
    if (!fileContentsMatch("scratch", "a"))
        FAILED("Contents of file is not what is expected");
  END_SETUP(18026)
  BEGIN_RUN(18026)
    fp = fopen("scratch", "r");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    if (fgetc(fp) != 'a')
        FAILED("Unable to read character from file");
    if (fgetc(fp) != EOF)
        FAILED("Unable to EOF from file");
    fclose(fp);
  END_RUN(18026)
  BEGIN_CLEANUP(18026)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18026)
END_TESTCASE(18026)
    
BEGIN_TESTCASE(18027, "fopen [file in use]") 
  BEGIN_SETUP(18027)
    DEP(18023); DEP(18028); 
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*) NULL)
        FAILED("Returned a NULL");
    fclose(fp);
    if (!fileExists("scratch"))
        FAILED("File is not created");
  END_SETUP(18027)
  BEGIN_RUN(18027)
    fp1 = fopen("scratch", "w");
    if (fp1 == (FILE*) NULL)
        FAILED("Returned a NULL");
    fp2 = fopen("scratch", "r");
    if (fp2 != (FILE*) NULL) 
        FAILED("Should return file-in-use");
  END_RUN(18027)
  BEGIN_CLEANUP(18027)
    fclose(fp1);
    fclose(fp2);
    (void) deleteFile("scratch");
  END_CLEANUP(18027)
END_TESTCASE(18027)

BEGIN_TESTCASE(18028, "fclose")
  BEGIN_SETUP(18028)
    (void) deleteFile("scratch");
    if (!createFile("scratch"))
        FAILED("Could not create file");
    fp1 = fopen("scratch", "w");
    if (fp1 == (FILE*) NULL)
        FAILED("Returned a NULL");
    fp2 = fopen("scratch", "r");
    if (fp2 != (FILE*) NULL) 
        FAILED("Should return NULL");
  END_SETUP(18028)
  BEGIN_RUN(18028)
    if (fclose((FILE*)NULL) != EOF)
        FAILED("Closing of NULL file should be an error");
    if (fclose(fp1) == EOF)
        FAILED("should return 0");
    if (fclose(fp1) == EOF)
        FAILED("closing an already closed file is not an error");
    fp2 = fopen("scratch", "r");
    if (fp2 == (FILE*) NULL) 
        FAILED("Should have been able to open closed file");
  END_RUN(18028)
  BEGIN_CLEANUP(18028)
    fclose(fp1);
    fclose(fp2);
    (void) deleteFile("scratch");
  END_CLEANUP(18028)
END_TESTCASE(18028)

BEGIN_TESTCASE(18029, "freopen")
  BEGIN_SETUP(18029)
    DEP(18028); /* DEP() fputc */
    (void) deleteFile("scratch");
  END_SETUP(18029);
  BEGIN_RUN(18029)
    fp = freopen("scratch", "w", stderr);
    if (fp == (FILE*)NULL)
        FAILED("Should not return NULL");
    if (fputc('a', stderr) != 'a')
        FAILED("Unable to print character to stderr/file");
    fclose(stderr);
    if (!fileContentsMatch("scratch", "a"))
        FAILED("Contents of file is not what is expected");
  END_RUN(18029)
  BEGIN_CLEANUP(18029)
    (void) deleteFile("scratch");
  END_CLEANUP(18029)
END_TESTCASE(18029)

BEGIN_TESTCASE(18030, "setbuf")
  BEGIN_SETUP(18030)
    NOTEST
  END_SETUP(18030)
  BEGIN_RUN(18030)
  END_RUN(18030)
END_TESTCASE(18030)

BEGIN_TESTCASE(18031, "setvbuf")
  BEGIN_SETUP(18031)
    NOTEST
  END_SETUP(18031)
  BEGIN_RUN(18031)
  END_RUN(18031)
END_TESTCASE(18031)

/* NOTE: AT THIS POINT, WE CANNOT USE stderr ANYMORE ! */

BEGIN_TESTCASE(18032, "fprintf [simple string write to file]")
  BEGIN_SETUP(18032)
    DEP(18028); DEP(18039);
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*)NULL)
        FAILED("Unable to open file");
  END_SETUP(18032);
  BEGIN_RUN(18032)
    if (fprintf(fp, "Hello World") != 11)
        FAILED("Return value");
    fclose(fp);
    if (!fileContentsMatch("scratch", "Hello World"))
        FAILED("Contents of file is not what is expected");
  END_RUN(18032)
  BEGIN_CLEANUP(18032)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18032)
END_TESTCASE(18032)

BEGIN_TESTCASE(18033, "fscanf [simple string read from file]")
  BEGIN_SETUP(18033)
    DEP(18028); /* DEP() vfscanf */
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "Hello World"))
        FAILED("Unable to set-up file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Unable to open file");
  END_SETUP(18033)
  BEGIN_RUN(18033)
    char buf[80];
    if (fscanf(fp, "%s", buf) != 1)
        FAILED("Return value");
    if (!strequal(buf, "Hello"))
        FAILED("Scanned string differs from what is expected");
    fclose(fp);
  END_RUN(18033)
  BEGIN_CLEANUP(18033)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18033)
END_TESTCASE(18033)

BEGIN_TESTCASE(18034, "printf")
  BEGIN_SETUP(18034)
    NOTEST
  END_SETUP(18034)
  BEGIN_RUN(18034)
  END_RUN(18034)
END_TESTCASE(18034)

BEGIN_TESTCASE(18035, "scanf")
  BEGIN_SETUP(18035)
    NOTEST
  END_SETUP(18035)
  BEGIN_RUN(18035)
  END_RUN(18035)
END_TESTCASE(18035)

BEGIN_TESTCASE(18036, "snprintf")
  BEGIN_SETUP(18036)
    DEP(18039); 
  END_SETUP(18036)
  BEGIN_RUN(18036)
    char buf[3];
    if (snprintf(buf, 3, "%d", 1234) != 4)
        FAILED("Return value should be 4");
    buf[0] = '1'; buf[1] = '2'; buf[2]=0;
    if (!strequal(buf, "12"))
        FAILED("Buffer contents differs from what is expected");
  END_RUN(18036)
END_TESTCASE(18036)

BEGIN_TESTCASE(18037, "sprintf")
  BEGIN_SETUP(18037)
    DEP(18039);
  END_SETUP(18037)
  BEGIN_RUN(18037)
    char buf[20];
    if (sprintf(buf, "%d", 1234) != 4)
        FAILED("Return value should be 4");
    if (!strequal(buf, "1234"))
        FAILED("Buffer contents differs from what is expected");
  END_RUN(18037)
END_TESTCASE(18037)

BEGIN_TESTCASE(18038, "sscanf")
  BEGIN_SETUP(18038)
    DEP(18039);
  END_SETUP(18038)
  BEGIN_RUN(18038)
    char *buf = "1234";
    int i;
    if (sscanf(buf, "%d", &i) != 1)
        FAILED("Return value should be 1");
    if (i != 1234)
        FAILED("Scanned decimal differs from what is expected");
  END_RUN(18038)
END_TESTCASE(18038)

BEGIN_TESTCASE(18039, "vfprintf")
  BEGIN_SETUP(18039)
    NOTEST
  END_SETUP(18039)
  BEGIN_RUN(18039)
  END_RUN(18039)
END_TESTCASE(18039)

BEGIN_TESTCASE(18040, "vfscanf")
  BEGIN_SETUP(18040)
    NOTEST
  END_SETUP(18040)
  BEGIN_RUN(18040)
  END_RUN(18040)
END_TESTCASE(18040)

BEGIN_TESTCASE(18041, "vprintf")
  BEGIN_SETUP(18041)
    NOTEST
  END_SETUP(18041)
  BEGIN_RUN(18041)
  END_RUN(18041)
END_TESTCASE(18041)

BEGIN_TESTCASE(18042, "vscanf")
  BEGIN_SETUP(18042)
    NOTEST
  END_SETUP(18042)
  BEGIN_RUN(18042)
  END_RUN(18042)
END_TESTCASE(18042)

BEGIN_TESTCASE(18043, "vsnprintf")
  BEGIN_SETUP(18043)
    NOTEST
  END_SETUP(18043)
  BEGIN_RUN(18043)
  END_RUN(18043)
END_TESTCASE(18043)

BEGIN_TESTCASE(18044, "printf formatting")
  BEGIN_SETUP(18044)
    DEP(18037);
  END_SETUP(18044)
  BEGIN_RUN(18044)
    char buf[BUFSIZ];
    int c;
    c = 0;
    while (printf_ints[c].format != 0)
    {
        sprintf(buf, printf_ints[c].format, printf_ints[c].arg);
        if (!strequal(buf, printf_ints[c].expected))
            FAILED(printf_ints[c].testname);
        ++c;
    }
    c = 0;
    while (printf_double[c].format != 0)
    {
        sprintf(buf, printf_double[c].format, printf_double[c].arg);
        if (!strequal(buf, printf_double[c].expected))
            FAILED(printf_double[c].testname);
        ++c;
    }
    c = 0;
    while (printf_string[c].format != 0)
    {
        sprintf(buf, printf_string[c].format, printf_string[c].arg);
        if (!strequal(buf, printf_string[c].expected))
            FAILED(printf_string[c].testname);
        ++c;
    }
  END_RUN(18044)
END_TESTCASE(18044)

BEGIN_TESTCASE(18045, "scanf formatting")
  BEGIN_SETUP(18045)
    DEP(18038);
  END_SETUP(18045)
  BEGIN_RUN(18045)
    int c;
    c = 0;
    while (scanf_ints[c].format != 0)
    {
        int result = 0;
        sscanf(scanf_ints[c].buffer, scanf_ints[c].format, &scanf_ints[c].arg);
        switch (scanf_ints[c].nrbytes)
        {
            case 1:
                result = ((signed char) scanf_ints[c].arg ==
                          (signed char) scanf_ints[c].expected);
                break;
            case 2:
                result = ((signed short int) scanf_ints[c].arg ==
                          (signed short int) scanf_ints[c].expected);
                break;
            case 4:
                result = ((signed int) scanf_ints[c].arg ==
                          (signed int) scanf_ints[c].expected);
                break;
            case 8:
                result = ((signed longlong) scanf_ints[c].arg ==
                          (signed longlong) scanf_ints[c].expected);
                break;
        }
        if (!result)
            FAILED(scanf_ints[c].testname);
        ++c;
    }
    c = 0;
    while (scanf_double[c].format != 0)
    {
        double d = 0.0;
        int result = 0;
        result = sscanf(scanf_double[c].buffer, scanf_double[c].format, 
               &scanf_double[c].arg);
        switch (scanf_double[c].nrbytes)
        {
            case 4:
                d = *((float*)&scanf_double[c].arg);
                result = double_equal(d, scanf_double[c].expected);
                break;
            case 8:
                d = scanf_double[c].arg;
                result = double_equal(scanf_double[c].arg, 
                                      scanf_double[c].expected);
                break;
        }
        if (!result)
            FAILED(scanf_double[c].testname);
        ++c;
    }
    c = 0;
    while (scanf_string[c].format != 0)
    {
        int result = 0;
        result = sscanf(scanf_string[c].buffer, scanf_string[c].format, 
               &scanf_string[c].arg);
        if (!string_equal(scanf_string[c].expected, scanf_string[c].arg,
                    scanf_string[c].nrbytes))
            FAILED(scanf_string[c].testname);
        ++c;
    }
  END_RUN(18045)
END_TESTCASE(18045)

BEGIN_TESTCASE(18046, "fgetc")
  BEGIN_SETUP(18046)
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "ab"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Open scratch file");
  END_SETUP(18046)
  BEGIN_RUN(18046)
    int c;
    c = fgetc(fp);
    if (c != 'a')
        FAILED("Reading first character");
    c = fgetc(fp);
    if (c != 'b')
        FAILED("Reading second character");
    c = fgetc(fp);
    if (c != EOF)
        FAILED("Reading EOF");
  END_RUN(18046)
  BEGIN_CLEANUP(18046)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18046)
END_TESTCASE(18046)

BEGIN_TESTCASE(18047, "fgets")
  BEGIN_SETUP(18047)
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "ab\ncd\nef"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Open scratch file");
  END_SETUP(18047)
  BEGIN_RUN(18047)
    char buf[BUFSIZ];
    if (fgets(buf, BUFSIZ, fp) != buf)
        FAILED("not working on [ab\\n] return value");
    if (!strequal("ab\n", buf))
        FAILED("not working on [ab\\n] contents");
    if (fgets(buf, BUFSIZ, fp) != buf)
        FAILED("not working on [cd\\n] return value");
    if (!strequal("cd\n", buf))
        FAILED("not working on [cd\\n] contents");
    if (fgets(buf, BUFSIZ, fp) != buf)
        FAILED("not working on [ef] return value");
    if (!strequal("ef", buf))
        FAILED("not working on [ef] contents");
    if (fgets(buf, BUFSIZ, fp) != 0)
        FAILED("not working on [EOF] return value");
    if (!strequal("ef", buf))
        FAILED("not working on [EOF] contents should remain unchanged");
  END_RUN(18047)
  BEGIN_CLEANUP(18047)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18047)
END_TESTCASE(18047)

BEGIN_TESTCASE(18048, "fputc")
  BEGIN_SETUP(18048)
    DEP(18028);
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*)NULL)
        FAILED("Creating file");
  END_SETUP(18048)
  BEGIN_RUN(18048)
    if (fputc('c', fp) != 'c')
        FAILED("writing first character not working");
    if (fputc('d', fp) != 'd')
        FAILED("writing second character not working");
    fclose(fp);
    if (!fileContentsMatch("scratch", "cd"))
        FAILED("not working, file contents mismatch");
  END_RUN(18048)
  BEGIN_CLEANUP(18048)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18048)
END_TESTCASE(18048)

BEGIN_TESTCASE(18049, "fputs")
  BEGIN_SETUP(18049)
    DEP(18028);
    (void) deleteFile("scratch");
    fp = fopen("scratch", "w");
    if (fp == (FILE*)NULL)
        FAILED("Creating file");
  END_SETUP(18049)
  BEGIN_RUN(18049)
    if (fputs("ab\ncd", fp) == EOF)
        FAILED("not working on writing");
    fclose(fp);
    if (!fileContentsMatch("scratch", "ab\ncd"))
        FAILED("not working, file contents mismatch");
  END_RUN(18049)
  BEGIN_CLEANUP(18049)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18049)
END_TESTCASE(18049)

BEGIN_TESTCASE(18050, "getc")
  BEGIN_SETUP(18050)
    REFER(18046)
  END_SETUP(18050)
  BEGIN_RUN(18050)
  END_RUN(18050)
END_TESTCASE(18050)

BEGIN_TESTCASE(18051, "getchar")
  BEGIN_SETUP(18051)
    REFER(18050)
  END_SETUP(18051)
  BEGIN_RUN(18051)
  END_RUN(18051)
END_TESTCASE(18051)

BEGIN_TESTCASE(18052, "gets")
  BEGIN_SETUP(18052)
    REFER(18047)
  END_SETUP(18052)
  BEGIN_RUN(18052)
  END_RUN(18052)
END_TESTCASE(18052)

BEGIN_TESTCASE(18053, "putc")
  BEGIN_SETUP(18053)
    REFER(18048)
  END_SETUP(18053)
  BEGIN_RUN(18053)
  END_RUN(18053)
END_TESTCASE(18053)

BEGIN_TESTCASE(18054, "putchar")
  BEGIN_SETUP(18054)
    REFER(18053)
  END_SETUP(18054)
  BEGIN_RUN(18054)
  END_RUN(18054)
END_TESTCASE(18054)

BEGIN_TESTCASE(18055, "puts")
  BEGIN_SETUP(18055)
    REFER(18049)
  END_SETUP(18055)
  BEGIN_RUN(18055)
  END_RUN(18055)
END_TESTCASE(18055)

BEGIN_TESTCASE(18056, "ungetc")
  BEGIN_SETUP(18056)
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "ab"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Open scratch file");
  END_SETUP(18056)
  BEGIN_RUN(18056)
    int c;
    c = fgetc(fp);
    if (c != 'a')
        FAILED("not working on reading 'a'");
    if (ungetc('c', fp) != 'c')
        FAILED("not working on return value");
    c = fgetc(fp);
    if (c != 'c')
        FAILED("not working on reading pushed character");
    c = fgetc(fp);
    if (c != 'b')
        FAILED("not working on reading 'b'");
    c = fgetc(fp);
    if (c != EOF)
        FAILED("not working on reading EOF");
  END_RUN(18056)
  BEGIN_CLEANUP(18056)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18056)
END_TESTCASE(18056)

BEGIN_TESTCASE(18057, "fread")
  BEGIN_SETUP(18057)
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "\x44\x33\x22\x11""abcd"
                              "\x88\x77\x66\x55""efgh"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "rb");
    if (fp == (FILE*)NULL)
        FAILED("Opening scratch file");
  END_SETUP(18057)
  BEGIN_RUN(18057)
    structs[0].d = structs[1].d = structs[2].d = 0;
    structs[0].c[0] = structs[1].c[0] = structs[2].c[0] = 0;
    if (fread(structs, sizeof(struct TestStruct), 3, fp) != 2)
        FAILED("Return value");
    if ((structs[0].d != 0x11223344) || 
        (structs[0].c[0] != 'a') || (structs[0].c[3] != 'd') ||
        (structs[1].d != 0x55667788) || 
        (structs[1].c[0] != 'e') || (structs[1].c[3] != 'h'))
        FAILED("Structure contents not as expected");
  END_RUN(18057)
  BEGIN_CLEANUP(18057)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18057)
END_TESTCASE(18057)

BEGIN_TESTCASE(18058, "fwrite")
  BEGIN_SETUP(18058)
    DEP(18028);
    (void) deleteFile("scratch");
    structs[0].d = 0x11223344;
    structs[0].c[0] = 'a'; structs[0].c[1] = 'b';
    structs[0].c[2] = 'c'; structs[0].c[3] = 'd';
    structs[1].d = 0x55667788;
    structs[1].c[0] = 'e'; structs[1].c[1] = 'f';
    structs[1].c[2] = 'g'; structs[1].c[3] = 'h';
    fp = fopen("scratch", "wb");
    if (fp == (FILE*)NULL)
        FAILED("Opening scratch file");
  END_SETUP(18058)
  BEGIN_RUN(18058)
    if (fwrite(structs, sizeof(struct TestStruct), 2, fp) != 2)
        FAILED("Return value");
    fclose(fp);
    if (!fileContentsMatch("scratch", "\x44\x33\x22\x11""abcd"
                                      "\x88\x77\x66\x55""efgh"))
        FAILED("Contents written to file not as expected");
  END_RUN(18058)
  BEGIN_CLEANUP(18058)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18058)
END_TESTCASE(18058)

BEGIN_TESTCASE(18059, "fgetpos")
  BEGIN_SETUP(18059)
    DEP(18046);
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "abcdefghijklmnopqrstuvwxyz"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "rb");
    if (fp == (FILE*)NULL)
        FAILED("Opening scratch file");
  END_SETUP(18059)
  BEGIN_RUN(18059)
    fpos_t pos;
    int c;
    if (fgetpos(fp, &pos) != 0)
        FAILED("not working on return value #1");
    if (pos != 0)
        FAILED("not working on returned position #1");
    if ((c = fgetc(fp)) == EOF)
        FAILED("not working [prerequisites-fgetc], tests aborted");
    if (fgetpos(fp, &pos) != 0)
        FAILED("not working on return value #2");
    if (pos != 1)
        FAILED("not working on returned position #2");
  END_RUN(18059)
  BEGIN_CLEANUP(18059)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18059)
END_TESTCASE(18059)

BEGIN_TESTCASE(18060, "fseek")
  BEGIN_SETUP(18060)
    REFER(18061)
  END_SETUP(18060)
  BEGIN_RUN(18060)
  END_RUN(18060)
END_TESTCASE(18060)

BEGIN_TESTCASE(18061, "fsetpos")
  BEGIN_SETUP(18061)
    DEP(18046);
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "abcdefghijklmnopqrstuvwxyz"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "rb");
    if (fp == (FILE*)NULL)
        FAILED("Opening scratch file");
  END_SETUP(18061)
  BEGIN_RUN(18061)
    fpos_t pos;
    int c;
    pos = 3;
    if (fsetpos(fp, &pos) != 0)
        FAILED("not working on return value #1");
    if ((c = fgetc(fp)) != 'd')
        FAILED("not working on reading character #1");
  END_RUN(18061)
  BEGIN_CLEANUP(18061)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18061)
END_TESTCASE(18061)

BEGIN_TESTCASE(18062, "ftell")
  BEGIN_SETUP(18062)
    REFER(18059)
  END_SETUP(18062)
  BEGIN_RUN(18062)
  END_RUN(18062)
END_TESTCASE(18062)

BEGIN_TESTCASE(18063, "rewind")
  BEGIN_SETUP(18063)
    REFER(18060)
  END_SETUP(18063)
  BEGIN_RUN(18063)
  END_RUN(18063)
END_TESTCASE(18063)

BEGIN_TESTCASE(18064, "clearerr")
  BEGIN_SETUP(18064)
    int c;
    DEP(18065);
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "ab"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Open scratch file");
    c = fgetc(fp); c = fgetc(fp); c = fgetc(fp);
    if (!feof(fp))
        FAILED("End-of-file indicator is not set");
  END_SETUP(18064)
  BEGIN_RUN(18064)
    clearerr(fp);
    if (feof(fp))
        FAILED("End-of-file indicator is not cleared");
  END_RUN(18064)
  BEGIN_CLEANUP(18064)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18064)
END_TESTCASE(18064)

BEGIN_TESTCASE(18065, "feof")
  BEGIN_SETUP(18065)
    (void) deleteFile("scratch");
    if (!writeFile("scratch", "ab"))
        FAILED("Writing scratch file");
    fp = fopen("scratch", "r");
    if (fp == (FILE*)NULL)
        FAILED("Open scratch file");
  END_SETUP(18065)
  BEGIN_RUN(18065)
    int c;
    c = fgetc(fp); c = fgetc(fp); c = fgetc(fp);
    if (!feof(fp))
        FAILED("End-of-file indicator is not set");
  END_RUN(18065)
  BEGIN_CLEANUP(18065)
    fclose(fp);
    (void) deleteFile("scratch");
  END_CLEANUP(18065)
END_TESTCASE(18065)

BEGIN_TESTCASE(18066, "ferror")
  BEGIN_SETUP(18066)
    NOTEST
  END_SETUP(18066)
  BEGIN_RUN(18066)
  END_RUN(18066)
END_TESTCASE(18066)

BEGIN_TESTCASE(18067, "perror")
  BEGIN_SETUP(18067)
    NOTIMPL
  END_SETUP(18067)
  BEGIN_RUN(18067)
  END_RUN(18067)
END_TESTCASE(18067)

extern "C" void
test_stdio(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(18000));
    TestSuiteAppend(ts, TESTCASE(18001));
    TestSuiteAppend(ts, TESTCASE(18002));
    TestSuiteAppend(ts, TESTCASE(18003));
    TestSuiteAppend(ts, TESTCASE(18004));
    TestSuiteAppend(ts, TESTCASE(18005));
    TestSuiteAppend(ts, TESTCASE(18006));
    TestSuiteAppend(ts, TESTCASE(18007));
    TestSuiteAppend(ts, TESTCASE(18008));
    TestSuiteAppend(ts, TESTCASE(18009));
    TestSuiteAppend(ts, TESTCASE(18010));
    TestSuiteAppend(ts, TESTCASE(18011));
    TestSuiteAppend(ts, TESTCASE(18012));
    TestSuiteAppend(ts, TESTCASE(18013));
    TestSuiteAppend(ts, TESTCASE(18014));
    TestSuiteAppend(ts, TESTCASE(18015));
    TestSuiteAppend(ts, TESTCASE(18016));
    TestSuiteAppend(ts, TESTCASE(18017));
    TestSuiteAppend(ts, TESTCASE(18018));
    TestSuiteAppend(ts, TESTCASE(18019));
    TestSuiteAppend(ts, TESTCASE(18020));
    TestSuiteAppend(ts, TESTCASE(18021));
    TestSuiteAppend(ts, TESTCASE(18022));
    TestSuiteAppend(ts, TESTCASE(18023));
    TestSuiteAppend(ts, TESTCASE(18024));
    TestSuiteAppend(ts, TESTCASE(18025));
    TestSuiteAppend(ts, TESTCASE(18026));
    TestSuiteAppend(ts, TESTCASE(18027));
    TestSuiteAppend(ts, TESTCASE(18028));
    TestSuiteAppend(ts, TESTCASE(18029));
    TestSuiteAppend(ts, TESTCASE(18030));
    TestSuiteAppend(ts, TESTCASE(18031));
    TestSuiteAppend(ts, TESTCASE(18032));
    TestSuiteAppend(ts, TESTCASE(18033));
    TestSuiteAppend(ts, TESTCASE(18034));
    TestSuiteAppend(ts, TESTCASE(18035));
    TestSuiteAppend(ts, TESTCASE(18036));
    TestSuiteAppend(ts, TESTCASE(18037));
    TestSuiteAppend(ts, TESTCASE(18038));
    TestSuiteAppend(ts, TESTCASE(18039));
    TestSuiteAppend(ts, TESTCASE(18040));
    TestSuiteAppend(ts, TESTCASE(18041));
    TestSuiteAppend(ts, TESTCASE(18042));
    TestSuiteAppend(ts, TESTCASE(18043));
    TestSuiteAppend(ts, TESTCASE(18044));
    TestSuiteAppend(ts, TESTCASE(18045));
    TestSuiteAppend(ts, TESTCASE(18046));
    TestSuiteAppend(ts, TESTCASE(18047));
    TestSuiteAppend(ts, TESTCASE(18048));
    TestSuiteAppend(ts, TESTCASE(18049));
    TestSuiteAppend(ts, TESTCASE(18050));
    TestSuiteAppend(ts, TESTCASE(18051));
    TestSuiteAppend(ts, TESTCASE(18052));
    TestSuiteAppend(ts, TESTCASE(18053));
    TestSuiteAppend(ts, TESTCASE(18054));
    TestSuiteAppend(ts, TESTCASE(18055));
    TestSuiteAppend(ts, TESTCASE(18056));
    TestSuiteAppend(ts, TESTCASE(18057));
    TestSuiteAppend(ts, TESTCASE(18058));
    TestSuiteAppend(ts, TESTCASE(18059));
    TestSuiteAppend(ts, TESTCASE(18060));
    TestSuiteAppend(ts, TESTCASE(18061));
    TestSuiteAppend(ts, TESTCASE(18062));
    TestSuiteAppend(ts, TESTCASE(18063));
    TestSuiteAppend(ts, TESTCASE(18064));
    TestSuiteAppend(ts, TESTCASE(18065));
    TestSuiteAppend(ts, TESTCASE(18066));
}

/* vi: set ai ts=4 expandtab: */
