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

#if defined(_MSC_VER)
#pragma warning(disable:4100)
#endif

#include "../src/include/epoc32/e32cons.h"
#include "../src/include/epoc32/f32file.h"
#include <TestSuite.h>

extern "C" void test_ctype(struct TestSuite*);
extern "C" void test_errno(struct TestSuite*);
extern "C" void test_fenv(struct TestSuite*);
extern "C" void test_float(struct TestSuite*);
extern "C" void test_inttypes(struct TestSuite*);
extern "C" void test_iso646(struct TestSuite*);
extern "C" void test_limits(struct TestSuite*);
extern "C" void test_locale(struct TestSuite*);
extern "C" void test_math(struct TestSuite*);
extern "C" void test_setjmp(struct TestSuite*);
extern "C" void test_stdarg(struct TestSuite*);
extern "C" void test_stdbool(struct TestSuite*);
extern "C" void test_stddef(struct TestSuite*);
extern "C" void test_stdint(struct TestSuite*);
extern "C" void test_stdio(struct TestSuite*);
extern "C" void test_stdlib(struct TestSuite*);

/*
 * Direct EPOC32 console handling
*/

static int    consoleInitialized_ = 0;
CConsoleBase* console_ = 0;

static TBuf<1024> buf;

static void
openConsole()
{
    if (!consoleInitialized_)
    {
        _LIT(KTxtConsole, "Episode Test"); 
        console_ = Console::NewL(
                KTxtConsole,
                TSize(KConsFullScreen, KConsFullScreen));
        consoleInitialized_ = 1;
    }
}

void 
writeConsole(const char* fmtmessage, ...)
{
    VA_LIST ap;
    VA_START(ap, fmtmessage);
    TPtrC fmt((TText8*)fmtmessage);
    buf.FormatList(fmt, ap);
    openConsole();
    console_->Write(buf);
}

int
readConsoleChar()
{
    openConsole();
    return console_->Getch();
}

/*
 * Initialize the test suite and run it.
 */

int
main(int argc, char** argv)
{
    int result = 0;
    writeConsole("Starting test.\n");

    /* Create the test suite */

    struct TestSuite ts = {0,0};
    test_ctype(&ts);
    test_errno(&ts);
    test_fenv(&ts);
    test_float(&ts);
    test_inttypes(&ts);
    test_iso646(&ts);
    test_limits(&ts);
    test_locale(&ts);
    test_math(&ts);
    test_setjmp(&ts);
    test_stdarg(&ts);
    test_stdbool(&ts);
    test_stddef(&ts);
    test_stdint(&ts);
    test_stdio(&ts);
    test_stdlib(&ts);

    /* Run the test suite */

    result = TestSuiteRun(&ts);
    if (result == 0) {
        writeConsole ("All tests passed\n");
    } else {
        writeConsole ("*** SOME TESTS FAILED - SEE EPISODE.TXT\n");
    }
    writeConsole("[Press any key]");
    (void) readConsoleChar();
    return result;

}

/* vi: set ai ts=4 expandtab: */

