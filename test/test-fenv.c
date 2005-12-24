/*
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

#include <fenv.h>
#include <TestSuite.h>

#if defined(_MSC_VER)
#pragma warning(disable:4100 4127)
#endif

fenv_t saved_env;

BEGIN_TESTCASE(5000,"FE_ALL_EXCEPT")
  BEGIN_RUN(5000)
    if (FE_ALL_EXCEPT != 0)
        FAILED("Should be equal to 0");
  END_RUN(5000)
END_TESTCASE(5000)

BEGIN_TESTCASE(5001,"feclearexcept")
  BEGIN_RUN(5001)
    feclearexcept(FE_ALL_EXCEPT);
  END_RUN(5001)
END_TESTCASE(5001)

BEGIN_TESTCASE(5002,"fegetexceptflag")
  BEGIN_RUN(5002)
    fexcept_t except;
    fegetexceptflag(&except, FE_ALL_EXCEPT);
  END_RUN(5002)
END_TESTCASE(5002)

BEGIN_TESTCASE(5003,"fegetexceptflag")
  BEGIN_RUN(5003)
    feraiseexcept(FE_ALL_EXCEPT);
  END_RUN(5003)
END_TESTCASE(5003)

BEGIN_TESTCASE(5004,"fesetexceptflag")
  BEGIN_RUN(5004)
    fexcept_t except;
    fesetexceptflag(&except, FE_ALL_EXCEPT);
  END_RUN(5004)
END_TESTCASE(5004)

BEGIN_TESTCASE(5005,"fetestexcept")
  BEGIN_RUN(5005)
    fetestexcept(FE_ALL_EXCEPT);
  END_RUN(5005)
END_TESTCASE(5005)

BEGIN_TESTCASE(5006,"Default rounding mode")
  BEGIN_RUN(5006)
    if (fegetround() != FE_TONEAREST)
        FAILED("Default rounding mode should be FE_TONEAREST");
  END_RUN(5006)
END_TESTCASE(5006)

BEGIN_TESTCASE(5007,"fesetround / fegetround on FE_UPWARD")
  BEGIN_RUN(5007)
    if (fesetround(FE_UPWARD) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_UPWARD)
        FAILED("Rounding mode returned differs");
  END_RUN(5007)
END_TESTCASE(5007)

BEGIN_TESTCASE(5008,"fesetround / fegetround on FE_DOWNWARD")
  BEGIN_RUN(5008)
    if (fesetround(FE_DOWNWARD) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_DOWNWARD)
        FAILED("Rounding mode returned differs");
  END_RUN(5008)
END_TESTCASE(5008)

BEGIN_TESTCASE(5009,"fesetround / fegetround on FE_TOWARDZERO")
  BEGIN_RUN(5009)
    if (fesetround(FE_TOWARDZERO) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_TOWARDZERO)
        FAILED("Rounding mode returned differs");
  END_RUN(5009)
END_TESTCASE(5009)

BEGIN_TESTCASE(5010,"fesetround / fegetround on FE_TONEAREST")
  BEGIN_RUN(5010)
    if (fesetround(FE_TONEAREST) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_TONEAREST)
        FAILED("Rounding mode returned differs");
  END_RUN(5010)
END_TESTCASE(5010)

BEGIN_TESTCASE(5011,"fesetround / fegetround on FE_AWAYZERO (non-ISO mode)")
  BEGIN_RUN(5011)
    if (fesetround(FE_AWAYZERO) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_AWAYZERO)
        FAILED("Rounding mode returned differs");
  END_RUN(5011)
END_TESTCASE(5011)

BEGIN_TESTCASE(5012, "fegetenv")
  BEGIN_SETUP(5012)
    DEP(5011);
    if (fesetround(FE_AWAYZERO) != 0)
        FAILED("Unable to set rounding mode");
  END_SETUP(5012)
  BEGIN_RUN(5012)
    fegetenv(&saved_env);
    if (saved_env.__dummy[0] != FE_AWAYZERO)
        FAILED("Saved environment did not get last rounding mode");
  END_RUN(5012)
END_TESTCASE(5012)

BEGIN_TESTCASE(5013, "feholdexcept")
  BEGIN_SETUP(5013)
    DEP(5011);
    if (fesetround(FE_AWAYZERO) != 0)
        FAILED("Unable to set rounding mode");
  END_SETUP(5013)
  BEGIN_RUN(5013)
    feholdexcept(&saved_env);
    if (saved_env.__dummy[0] != FE_AWAYZERO)
        FAILED("Saved environment did not get last rounding mode");
  END_RUN(5013)
END_TESTCASE(5013)

BEGIN_TESTCASE(5014, "fesetenv")
  BEGIN_SETUP(5014)
    DEP(5009);DEP(5011);DEP(5012);
    /* Set the rounding mode to FE_TOWARDZERO and save this environment */
    if (fesetround(FE_TOWARDZERO) != 0)
        FAILED("Unable to set rounding mode");
    fegetenv(&saved_env);
    if (saved_env.__dummy[0] != FE_TOWARDZERO)
        FAILED("Saved environment did not get last rounding mode");
    /* Set the rounding mode to FE_AWAYZERO */
    if (fesetround(FE_AWAYZERO) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_AWAYZERO)
        FAILED("New rounding mode not set properly");
  END_SETUP(5014)
  BEGIN_RUN(5014)
    /* Restore the rounding mode to FE_TOWARDZERO as it was saved */
    fesetenv(&saved_env);
    /* Check if it was saved */
    if (fegetround() != FE_TOWARDZERO)
        FAILED("Saved environment did not get last rounding mode");
  END_RUN(5014)
END_TESTCASE(5014)

BEGIN_TESTCASE(5015, "feupdateenv")
  BEGIN_SETUP(5015)
    DEP(5009);DEP(5011);DEP(5012);
    /* Set the rounding mode to FE_TOWARDZERO and save this environment */
    if (fesetround(FE_TOWARDZERO) != 0)
        FAILED("Unable to set rounding mode");
    fegetenv(&saved_env);
    if (saved_env.__dummy[0] != FE_TOWARDZERO)
        FAILED("Saved environment did not get last rounding mode");
    /* Set the rounding mode to FE_AWAYZERO */
    if (fesetround(FE_AWAYZERO) != 0)
        FAILED("Unable to set rounding mode");
    if (fegetround() != FE_AWAYZERO)
        FAILED("New rounding mode not set properly");
  END_SETUP(5015)
  BEGIN_RUN(5015)
    /* Restore the rounding mode to FE_TOWARDZERO as it was saved */
    feupdateenv(&saved_env);
    /* Check if it was saved */
    if (fegetround() != FE_TOWARDZERO)
        FAILED("Saved environment did not get last rounding mode");
  END_RUN(5015)
END_TESTCASE(5015)

BEGIN_TESTCASE(5016, "Default FE_DFL_ENV")
  BEGIN_RUN(5016)
    if (FE_DFL_ENV != (const fenv_t*)0) 
        FAILED("The default should be a null-pointer");
  END_RUN(5016)
END_TESTCASE(5016)

BEGIN_TESTCASE(5017, "Setting environment to FE_DFL_ENV")
  BEGIN_SETUP(5017)
    DEP(5009);
    if (fesetround(FE_TOWARDZERO) != 0)
        FAILED("Setting rounding mode to FE_TOWARDZERO failed");
    if (fegetround() != FE_TOWARDZERO)
        FAILED("Verification of current rounding mode failed");
  BEGIN_RUN(5017)
    fesetenv(FE_DFL_ENV);
    if (fegetround() != FE_TONEAREST)
        FAILED("Setting environment to default value failed");
  END_RUN(5017)
END_TESTCASE(5017)

void
test_fenv(struct TestSuite* ts)
{
    TestSuiteAppend(ts, TESTCASE(5000));
    TestSuiteAppend(ts, TESTCASE(5001));
    TestSuiteAppend(ts, TESTCASE(5002));
    TestSuiteAppend(ts, TESTCASE(5003));
    TestSuiteAppend(ts, TESTCASE(5004));
    TestSuiteAppend(ts, TESTCASE(5005));
    TestSuiteAppend(ts, TESTCASE(5006));
    TestSuiteAppend(ts, TESTCASE(5007));
    TestSuiteAppend(ts, TESTCASE(5008));
    TestSuiteAppend(ts, TESTCASE(5009));
    TestSuiteAppend(ts, TESTCASE(5010));
    TestSuiteAppend(ts, TESTCASE(5011));
    TestSuiteAppend(ts, TESTCASE(5012));
    TestSuiteAppend(ts, TESTCASE(5013));
    TestSuiteAppend(ts, TESTCASE(5014));
    TestSuiteAppend(ts, TESTCASE(5015));
    TestSuiteAppend(ts, TESTCASE(5016));
    TestSuiteAppend(ts, TESTCASE(5017));
}

/* vi: set ai ts=4 expandtab: */

