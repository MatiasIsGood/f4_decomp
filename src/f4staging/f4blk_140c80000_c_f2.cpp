// src/f4staging/f4blk_140c80000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140c8c5c0
namespace f4m_140c8c5c0 {
extern bool DAT_145a6b062;
extern unsigned __int64 DAT_1458e2a30;
extern const float DAT_1438457d0;
extern const float DAT_142c48f30;
extern float DAT_1437881f0;
extern float DAT_1437881f4;

float FUN_140fe3da0(void* vats, const void* reference);
float FUN_140fe3ab0(void* vats);
void* FUN_14082fc20();
void FUN_141aee0e0(void* handle, void* category);
void FUN_141aee370(void* handle, float frequency);
void FUN_140c903c0(float frequency);

namespace TESAudio
{
// src: PC_PDB_2019 0x140c8c5c0
void UpdateTimeSensitiveAudio()
{
    if (!DAT_145a6b062)
        return;

    float targetTimeScale = DAT_1438457d0;
    float targetMult = FUN_140fe3da0((void*)DAT_1458e2a30, nullptr) * targetTimeScale;
    float playerTimeScale = DAT_1438457d0;
    float playerMult = FUN_140fe3ab0((void*)DAT_1458e2a30) * playerTimeScale;
    void* masterCategory = FUN_14082fc20();

    if (fabsf(targetMult - DAT_1437881f0) > 0.001f)
    {
        void* hmasterCat;
        void* category = masterCategory ? (char*)masterCategory + 0x30 : nullptr;
        FUN_141aee0e0(&hmasterCat, category);
        FUN_141aee370(&hmasterCat, targetMult);
        DAT_1437881f0 = targetMult;
    }

    if (fabsf(playerMult - DAT_1437881f4) > 0.001f)
    {
        FUN_140c903c0(playerMult);
        DAT_1437881f4 = playerMult;
    }
}
}
}   // namespace f4m_140c8c5c0
