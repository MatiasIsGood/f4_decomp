#include "f4_common.h"
#include <intrin.h>

extern uint32_t DAT_14384de60;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern "C" __declspec(dllimport) errno_t __stdcall memcpy_s(void* destination, size_t numberOfElements, const void* source, size_t count);

namespace BSCurrent {

class ActionArray {
public:
    ActionArray(__m128* apBuffer, unsigned int auiSize);

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};

// src: PC_PDB_2019 0x141ca9900
ActionArray::ActionArray(__m128* apBuffer, unsigned int auiSize)
{
    pBuffer = nullptr;

    unsigned int bufferSize = DAT_14384de60;
    bufferSize += auiSize;

    uiEffectiveSize = auiSize;
    uiCount = 0;
    uiBufferSize = bufferSize;

    unsigned int copyBytes = auiSize << 4;
    bufferSize <<= 4;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    pBuffer = (__m128*)FUN_141b0efd0(DAT_1438cc980, bufferSize, 16, true);
    memcpy_s(pBuffer, bufferSize, apBuffer, copyBytes);

    __m128* current = pBuffer;
    while (current)
    {
        ++uiCount;

        float actionValue = *(float*)((uint8_t*)current + 0x2c);
        int actionIndex = (int&)actionValue;
        __m128* next = current + (&DAT_14384de60)[actionIndex];
        __m128* limit = pBuffer + uiEffectiveSize;

        current = next < limit ? next : nullptr;
    }
}

}
