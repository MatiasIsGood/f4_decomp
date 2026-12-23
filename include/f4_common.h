// f4_common.h: the shared base header every Fallout 4 unit includes. It holds only standard declarations; the game's
// own types arrive in include/ as the shared headers are built (standards Q4/Q5). Fixed-width integer types come from
// the compiler's <stdint.h> (Visual C++ 2012 ships it).
#pragma once
// The game calls the CRT functions Visual C++ marks deprecated (it imports strncpy, sprintf, sscanf, _snprintf, strncat,
// fopen, ...), so its build did not warn about them. This only removes those warnings (Q11); it changes no code.
// Include f4_common.h first, before any CRT header (22 Nov 2026).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stddef.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
// Visual C++ 2008 (the nvapi.lib route, 2 Dec 2026) has no <stdint.h>: the same fixed-width types, from its own built-in types
typedef signed char int8_t; typedef short int16_t; typedef int int32_t; typedef __int64 int64_t;
typedef unsigned char uint8_t; typedef unsigned short uint16_t; typedef unsigned int uint32_t; typedef unsigned __int64 uint64_t;
#define INT8_MIN (-127 - 1)
#define INT16_MIN (-32767 - 1)
#define INT32_MIN (-2147483647 - 1)
#define INT64_MIN (-9223372036854775807i64 - 1)
#define INT8_MAX 127
#define INT16_MAX 32767
#define INT32_MAX 2147483647
#define INT64_MAX 9223372036854775807i64
#define UINT8_MAX 0xffu
#define UINT16_MAX 0xffffu
#define UINT32_MAX 0xffffffffu
#define UINT64_MAX 0xffffffffffffffffui64
#else
#include <stdint.h>
#endif
#include <string.h>
