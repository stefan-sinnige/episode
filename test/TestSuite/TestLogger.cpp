/*
 * Copyright (C) 2004 Stefan Sinnige.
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

#include <TestLogger.h>
#include "../../src/include/epoc32/e32cons.h"
#include "../../src/include/epoc32/f32file.h"

static int   logInitialized_ = 0;
static RFs   logSession_;
static RFile logFile_;

static TBuf<1024> buf;

void TestLoggerOpen()
{
    if (!logInitialized_)
    {
    	TPtrC logFileName((TText8*)"episode.txt");
        logSession_.Connect();
	logFile_.Replace(logSession_, logFileName, EFileWrite|EFileStreamText);
	logInitialized_ = 1;
    }
}

void TestLoggerLog(const char* fmtmessage, ...)
{
    VA_LIST ap;
    VA_START(ap, fmtmessage);
    TPtrC fmt((TText8*)fmtmessage);
    buf.FormatList(fmt, ap);
    logFile_.Write(buf);
}

void TestLoggerClose()
{
    logFile_.Close();
    logSession_.Close();
}

/* vi: set ai ts=4 expandtab: */

