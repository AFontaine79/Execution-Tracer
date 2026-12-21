/*
 * test_trace_functions.c
 *
 *  Created on: Dec 22, 2022
 *      Author: AFont
 */

#include <stdio.h>

#include "unity.h"
#include "execution_tracer.h"
#include "helper_functions.h"
#include "fake_memory.h"

#define TRACE_MODULE        1

#define FAKE_RCC_CSR_VALUE      0x20000000                      /* IWDG reset on ST MCU */
#define RESET_TEST_VALUE        (FAKE_RCC_CSR_VALUE >> 24)      /* Reset flags use the top 8 bits of RCC->CSR */

#define TEST_VALUE_A            0xAAAAAAAA
#define TEST_VALUE_B            0xBBBBBBBB

void tracedFunction(void)
{
    TRACE_FunctionEntry(tracedFunction);
    TRACE_FunctionExit(tracedFunction);
}

#define FIRST_TRACED_LINE       34
#define SECOND_TRACED_LINE      35
void tracedLines(void)
{
    _Static_assert(__LINE__ == 33, "Adjust FIRST_TRACED_LINE, SECOND_TRACED_LINE and this check");
    TRACE_Line(TRACE_MODULE);
    TRACE_Line(TRACE_MODULE);
}

void setUp(void)
{
    TRACE_Clear();
}

void tearDown(void)
{
}


void test_TraceExecTracerVersion(void)
{
    TRACE_ExecTracerVersion();
    helper_VerifyExecTracerVersionTrace();
}

void test_TraceProcessorReset(void)
{
    TRACE_ProcessorReset(RESET_TEST_VALUE);
    helper_VerifyProcessorResetTrace(RESET_TEST_VALUE);
}

void test_TraceFunctionEntryAndExit(void)
{
    uint32_t entryValue;
    uint32_t exitValue;

    /* If the host OS pointer value is larger than TRACE_DATA_Msk, we can't do anything about that.
     * Instead, we just ensure that the truncated value matches. On a target system, pointer values
     * will not be truncated. */
    tracedFunction();
    entryValue = TRACE_Get();
    TEST_ASSERT_EQUAL_UINT8(TRACE_IDCODE_FUNC_ENTRY, (uint8_t)((entryValue >> 28) & 0xF));
    exitValue = TRACE_Get();
    TEST_ASSERT_EQUAL_UINT8(TRACE_IDCODE_FUNC_EXIT, (uint8_t)((exitValue >> 28) & 0xF));
    entryValue >>= TRACE_DATA_Pos;
    entryValue &= TRACE_DATA_Msk;
    exitValue >>= TRACE_DATA_Pos;
    exitValue &= TRACE_DATA_Msk;
    TEST_ASSERT_EQUAL(entryValue, exitValue);
    printf("Verify in the map file that tracedFunction() is at 0x%08X", (entryValue + FLASH_BASE));
}

void test_TraceLine(void)
{
    tracedLines();
    helper_VerifyLineTrace(TRACE_MODULE, FIRST_TRACED_LINE);
    helper_VerifyLineTrace(TRACE_MODULE, SECOND_TRACED_LINE);
}

/* Test variables live in the fake RAM and register regions (see fake_memory.h),
 * so each one's address offset is a known constant. The register is written
 * the way CMSIS device headers define memory-mapped registers. */
#define FAKE_VARIABLE_INDEX         3
#define FAKE_VARIABLE_OFFSET        0x0C        /* FAKE_VARIABLE_INDEX words */
#define FAKE_VARIABLE               (fakeRamRegion[FAKE_VARIABLE_INDEX])

#define FAKE_REGISTER_INDEX         4
#define FAKE_REGISTER_OFFSET        0x10        /* FAKE_REGISTER_INDEX words */
#define FAKE_REGISTER               (*(volatile uint32_t *)&fakeRegisterRegion[FAKE_REGISTER_INDEX])

void test_TraceVariable(void)
{
    FAKE_VARIABLE = TEST_VALUE_A;
    TRACE_VariableValue(FAKE_VARIABLE);
    helper_VerifyVariableTrace(FAKE_VARIABLE_OFFSET, TEST_VALUE_A);
}

void test_TraceSFR(void)
{
    FAKE_REGISTER = TEST_VALUE_B;
    TRACE_SFRValue(FAKE_REGISTER);
    helper_VerifySFRTrace(FAKE_REGISTER_OFFSET, TEST_VALUE_B);
}
