/*
 * fake_memory.h
 *
 *  Created on: Dec 21, 2026
 *      Author: Aaron Fontaine
 *
 * Host stand-ins for the MCU's RAM and Memory-Mapped Register regions.
 *
 * The host has no memory-mapped peripherals, so the Front End macros that
 * record an address relative to RAM_BASE or SFR_BASE would otherwise see only
 * ordinary host variables. Instead, execution_tracer_conf.h points RAM_BASE
 * and SFR_BASE at these two arrays, and tests trace elements of them. The
 * expected address offset of an element is then a known constant, and a macro
 * that subtracts the wrong base produces a visibly wrong offset.
 *
 * A test that uses these regions must #include "fake_memory.h" directly so
 * that Ceedling links fake_memory.c.
 */

#ifndef TEST_SUPPORT_FAKE_MEMORY_H_
#define TEST_SUPPORT_FAKE_MEMORY_H_

#include <stdint.h>

#define FAKE_REGION_LENGTH_IN_WORDS     16

extern uint32_t fakeRamRegion[FAKE_REGION_LENGTH_IN_WORDS];
extern uint32_t fakeRegisterRegion[FAKE_REGION_LENGTH_IN_WORDS];

#endif /* TEST_SUPPORT_FAKE_MEMORY_H_ */
