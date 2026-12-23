// src/f4staging/f4blk_141880000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418872c0
namespace f4m_1418872c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 DAT_143828480;

struct hkaSkeleton
{
    uint8_t unknown000[0x18];
    int16_t* parentIndices;
};

struct hkQsTransformf
{
    uint8_t unknown000[0x20];
    __m128 scale;
};

struct hkVector4f
{
    __m128 value;
};

void FUN_1418872c0(hkaSkeleton const& skeleton, hkQsTransformf const* transforms, int boneIndex, hkVector4f& result)
{
    __m128 scale = DAT_143828480;
    if (boneIndex != -1)
    {
        int16_t const* parents = skeleton.parentIndices;
        int current = boneIndex;
        do
        {
            int parent = parents[current];
            scale = _mm_mul_ps(scale, transforms[current].scale);
            current = parent;
        } while (current != -1);
    }
    result.value = scale;
}
}   // namespace f4m_1418872c0

// @f4 0x141887d40
namespace f4m_141887d40 {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141887d40 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void FUN_141887d40(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace f4m_141887d40

// @f4 0x141887e30
namespace f4m_141887e30 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141887e30 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_141887e30(int count)
{
    hkLifoAllocator_141887e30* stack = (hkLifoAllocator_141887e30*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count);
}
}   // namespace f4m_141887e30

// @f4 0x141887e80
namespace f4m_141887e80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;

struct hkBool {
    char m_bool;
};

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void FUN_141507190(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141887e80
void FUN_141887e80(hkBool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(DAT_145b02960));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<char*>(ptr) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        FUN_141507190(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_141887e80
