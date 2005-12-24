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

#ifndef _TESTCASE_H_
#define _TESTCASE_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
        TC_SKIPPED,             /* Not run (yet)                            */
        TC_NOTEST,              /* No test case has been constructed        */
        TC_NOTIMPL,             /* Not implemented functionality            */
        TC_REFER,               /* Tested by a refered test-case            */
        TC_PREREQ,              /* Prerequisites passed                     */
        TC_SUCCEED,             /* Succeeded                                */
        TC_FAILED,              /* Failed                                   */
        TC_RESULTS              /* Total number of test-case result fields  */
} TestCaseResult;

struct TestCase
{
    unsigned long number;                       /* Test case number         */
    const char* name;                           /* Test case name           */
    TestCaseResult (*setup)(struct TestCase*);  /* Setup function           */
    TestCaseResult (*run)(struct TestCase*);    /* Run function             */
    void (*cleanup)(struct TestCase*);          /* Cleanup function         */
    TestCaseResult result;                      /* Test case result         */
    const char* reason;                         /* Reason for failure       */
};

struct TestCaseNode
{
    struct TestCase *tc;                        /* Pointer to test-case     */
    struct TestCaseNode *next;                  /* Pointer to next node     */
};

extern const char* __notest;
extern const char* __notimplemented;
extern const char* __refered;

// =========================================================================
// Test Case macros
//
// This set of macros simplify the process of writing test case classes. 
//
// =========================================================================

#define BEGIN_TESTCASE(NUMBER,NAME)                                     \
TestCaseResult _TC_ ## NUMBER ## _setup(struct TestCase*);              \
TestCaseResult _TC_ ## NUMBER ## _run(struct TestCase*);                \
void _TC_ ## NUMBER ## _cleanup(struct TestCase*);                      \
struct TestCase _TC_ ## NUMBER = {                                      \
    NUMBER,                                                             \
    NAME,                                                               \
    & _TC_ ## NUMBER ## _setup,                                         \
    & _TC_ ## NUMBER ## _run,                                           \
    & _TC_ ## NUMBER ## _cleanup,                                       \
    TC_SKIPPED,                                                         \
    0};                                                                 \
TestCaseResult _TC_ ## NUMBER ## _setup(struct TestCase* tc) {          

#define BEGIN_SETUP(NUMBER)
#define DEP(NUMBER)
#define NOTEST                                                          \
{   tc->reason = __notest;                                              \
    return (tc->result = TC_NOTEST); }
#define NOTIMPL                                                         \
{   tc->reason = __notimplemented;                                      \
    return (tc->result = TC_NOTIMPL); }
#define REFER(NUMBER)                                                   \
{   tc->reason = __refered;                                             \
    return (tc->result = TC_REFER); }
#define END_SETUP(NUMBER)

#define BEGIN_RUN(NUMBER)                                               \
    return (tc->result = TC_PREREQ);                                    \
}                                                                       \
TestCaseResult _TC_ ## NUMBER ## _run(struct TestCase* tc) {            

#define END_RUN(NUMBER)                                                 \
    return (tc->result = TC_SUCCEED);                                   \
}                                                                       \
void _TC_ ## NUMBER ## _cleanup(struct TestCase* tc) {                  \

#define BEGIN_CLEANUP(NUMBER)
#define END_CLEANUP(NUMBER)

#define END_TESTCASE(NUMBER)                                            \
}

#define TESTCASE(NUMBER)                                                \
& _TC_ ## NUMBER

#define FAILED(REASON)                                                  \
{ tc->result = TC_FAILED; tc->reason = REASON; return tc->result; }

#ifdef __cplusplus
}
#endif

#endif /* _TESTCASE_H_ */

/* vi: set ai expandtab ts=4: */

