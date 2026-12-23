// src/f4staging/f4blk_140340000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14034c910
namespace f4m_14034c910 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton
// The default iron-sight field of view: no zoom data is made just to hold it.
extern const float DAT_142c745e4;

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

// src: PC_PDB_2019
class TESForm
{
public:
    void SetTemporary() throw();
};

// src: PC_PDB_2019
class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    char m_pad[0x20];
    float fFOVMult;                         // +0x20
    int iOverlay;                           // +0x24
    uint32_t uiImageSpaceModFormID;         // +0x28
    float fCameraOffset[3];                 // +0x2c
    void* pImageSpaceModifier;              // +0x38
};

// src: PC_PDB_2019
class TESObjectWEAP
{
public:
    void SetIronSightFOV(float afVal);

    char m_pad[0x228];
    BGSZoomData* pZoomData;  // +0x228 (WeaponData +0x90)
};

// src: PC_PDB_2019 0x14034c910
void TESObjectWEAP::SetIronSightFOV(float afVal)
{
    if (afVal != DAT_142c745e4 && !pZoomData)
    {
        MemoryContextScope scope(0x62);
        pZoomData = new BGSZoomData;
        pZoomData->SetTemporary();
    }
    if (pZoomData)
        pZoomData->fFOVMult = afVal;
}
}   // namespace f4m_14034c910

// @f4 0x14034ca00
namespace f4m_14034ca00 {
extern float DAT_142c745e4;     // "unset" sentinel
extern float DAT_1436e56d4;
extern float DAT_142c4b1a0;
extern float DAT_142c49180;
extern float DAT_1436e56d0;

struct Reference_14034ca00
{
    char pad00[0x20];
    float scale;                // 0x20
};

struct Target_14034ca00
{
    char pad00[0x90];
    Reference_14034ca00* reference;      // 0x90
};

struct Camera_14034ca00
{
    char pad00[0x228];
    Reference_14034ca00* fallback;      // 0x228

    float FUN_14034ca00(float value, Target_14034ca00* target);
};

float Camera_14034ca00::FUN_14034ca00(float value, Target_14034ca00* target)
{
    float sentinel = DAT_142c745e4;
    float scale = sentinel;
    Reference_14034ca00* reference = 0;
    if (target)
        reference = target->reference;
    if (!reference)
        reference = fallback;
    if (reference)
        scale = reference->scale;
    if (scale > 0.0f && value != sentinel)
        return atanf(tanf(DAT_1436e56d4 * value * DAT_142c4b1a0) / scale) * DAT_142c49180 * DAT_1436e56d0;
    return value;
}
}   // namespace f4m_14034ca00
