// src/f4staging/f4blk_141fc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141fc4350
namespace f4m_141fc4350 {
__m128* FUN_141fc0a10(void* object, __m128* out, const void* other);
float FUN_141fc0b60(const void* vector);

// Returns the length (FUN_141fc0b60) of the vector FUN_141fc0a10 builds from the second and the first argument.
float FUN_141fc4350(const void* first, void* second)
{
    __m128 difference;
    return FUN_141fc0b60(FUN_141fc0a10(second, &difference, first));
}
}   // namespace f4m_141fc4350
