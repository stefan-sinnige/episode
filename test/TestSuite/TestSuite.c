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

#include <TestSuite.h>
#include <TestLogger.h>

void *malloc(size_t);

const char* __notest         = "No test case functionality";
const char* __notimplemented = "Functionality has not been implemented";
const char* __refered        = "Tested by another test-case";

void TestSuiteAppend(struct TestSuite* ts, struct TestCase* tc)
{
    struct TestCaseNode *node = (struct TestCaseNode*)malloc(
                                    sizeof(struct TestCaseNode));
    node->tc = tc;
    node->next = 0;
    if (ts->end == 0)
    {
        ts->root = ts->end = node;
    }
    else
    {
        ts->end->next = node;
        ts->end = node;
    }
}

int TestCaseRun(struct TestCase* tc)
{
    /* First check if the prerequisites are allright */

    int tcResult = tc->setup(tc);
    switch (tcResult)
    {
        case TC_PREREQ:
            // Prerequisites are met.
            break;
        case TC_REFER:
            // Test case is referring to another test.
            break;
        case TC_NOTIMPL:
            // Testing not implemented functionality
            // TestLoggerLog("\nNOT IMPLEMENTED #%d\n", tc->number);
            // TestLoggerLog("    Name  : %s\n", tc->name);
            return tcResult;
        case TC_NOTEST:
            // No test case exists
            //TestLoggerLog("\nNO TESTCASE #%d\n", tc->number);
            //TestLoggerLog("    Name  : %s\n", tc->name);
            return tcResult;
    }

    /* Prerequisites are allright, run the test case */

    tcResult = tc->run(tc);
    tc->cleanup(tc);
    switch (tcResult)
    {
        case TC_SUCCEED:
            break;
        case TC_FAILED:
            TestLoggerLog("\nFAILED test-case #%d\n", tc->number);
            TestLoggerLog("    Name  : %s\n", tc->name);
            TestLoggerLog("    Reason: %s\n", tc->reason);
            break;
        default:
            // Should not occur.
            break;
    }
    return tcResult;
}

int TestSuiteRun(struct TestSuite* ts)
{
    int i;
    int result[TC_RESULTS];             /* The overall test suite results   */
    int tcNr;                           /* Total number of test cases run   */
    struct TestCaseNode *node;          /* The test case node               */

    /* Initialize */

    for (i = 0; i < TC_RESULTS; ++i)
    {
        result[i] = 0;
    }
    tcNr = 0;
    TestLoggerOpen();

    /* Display the header */

    TestLoggerLog("Test Suite - version 1.0\n");

    /* Run all the test cases */

    node = ts->root;
    while (node)
    {
        ++tcNr;
        result[TestCaseRun(node->tc)]++;
        node = node->next;
    }

    /* Generate a summary */

    TestLoggerLog("\nSummary:\n");
    TestLoggerLog("-------------------------------------------\n");
    TestLoggerLog("    Total number of test cases    : %d\n", tcNr);
    TestLoggerLog("    Succeeded test cases          : %d\n", 
            result[TC_SUCCEED]);
    TestLoggerLog("    Failed test cases             : %d\n", 
            result[TC_FAILED]);
    if (result[TC_REFER])
        TestLoggerLog("    Refered test cases            : %d\n", 
                result[TC_REFER]);
    if (result[TC_NOTIMPL])
        TestLoggerLog("    Not implemented functionality : %d\n", 
                result[TC_NOTIMPL]);
    if (result[TC_NOTEST])
        TestLoggerLog("    No test case functionality    : %d\n", 
                result[TC_NOTEST]);
    TestLoggerClose();
    return result[TC_FAILED];
}

/* vi: set ai expandtab ts=4: */

