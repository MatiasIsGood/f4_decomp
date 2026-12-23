#include "f4_common.h"

// Private stand-in for the part of this parameter class this function touches.
struct ImageSpaceShaderParam1401e0c80 {
    uint8_t unk00[0x30];
    float* pfVertexConstantGroup;   // +0x30
    int iVSize;                     // +0x38
    uint8_t unk3c[4];
    float* pfPixelConstantGroup;    // +0x40
    int iPSize;                     // +0x48
};

struct MemoryManager1401e0c80 { uint8_t unk00[0x100]; };
extern "C" MemoryManager1401e0c80 DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern "C" void FUN_141b0f450(void* manager, void* initFence);
extern "C" void FUN_141b0f2e0(void* manager, void* ptr, bool value);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, int alignment, bool value);

inline bool NeedsInitState1401e0c80() { return DAT_1438cce00 != 2; }
inline void UpdateInitState1401e0c80()
{
    if (NeedsInitState1401e0c80())
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}
inline void Deallocate1401e0c80(void* ptr)
{
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
inline void* operator new[](size_t size)
{
    UpdateInitState1401e0c80();
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct TlsScope1401e0c80 {
    uint32_t saved;
    TlsScope1401e0c80() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x1f; }
    ~TlsScope1401e0c80() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x1401e0c80
void FUN_1401e0c80(ImageSpaceShaderParam1401e0c80* param, int aiVSize, int aiPSize)
{
    TlsScope1401e0c80 scope;

    void* oldVertex = param->pfVertexConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldVertex);

    void* oldPixel = param->pfPixelConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldPixel);

    if (aiVSize > 0) {
        float* newPtr = new float[aiVSize * 4];
        param->iVSize = aiVSize;
        param->pfVertexConstantGroup = newPtr;
    }

    if (aiPSize > 0) {
        float* newPtr = new float[aiPSize * 4];
        param->iPSize = aiPSize;
        param->pfPixelConstantGroup = newPtr;
    }

}
