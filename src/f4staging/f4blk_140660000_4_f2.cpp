// src/f4staging/f4blk_140660000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140664840
namespace f4m_140664840 {
// addr: 0x140664840
// src: public symbols, PC_PDB_2019 0x140664840 GamePlayFormulas::GetHackingWordCount
extern uint32_t DAT_14372cd98;   // max hacking words setting
extern uint32_t DAT_14372cd80;   // min hacking words setting

uint32_t FUN_140664840(float afPlayerIntelligence) {
    uint32_t maxWords = DAT_14372cd98;
    uint32_t minWords = DAT_14372cd80;
    if (maxWords > 20) maxWords = 20;
    if (maxWords < minWords) minWords = maxWords;
    float lo = afPlayerIntelligence > 1.0f ? afPlayerIntelligence : 1.0f;
    float intel = lo < 10.0f ? lo : 10.0f;
    float t = (1.0f - (intel - 1.0f) * 0.11111111f) * (float)(maxWords - minWords);
    int whole = (int)t;
    float rounded = (float)(whole + ((t - (float)whole) >= 0.5f));
    return (uint32_t)rounded + minWords;
}
}   // namespace f4m_140664840

// @f4 0x140664b80
namespace f4m_140664b80 {
extern "C" void* FUN_14006b1f0();

extern "C" float DAT_142c48d60;
extern "C" uint8_t DAT_140000000[];

struct Cls_140664b80 {
    uint8_t unk00[8];
    float unk08;
};

extern "C" float FUN_140664b80(int a, int b, float c)
{
    float xmm7 = 0.0f;
    float xmm8 = c;
    if (xmm8 < xmm7) {
        Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
            DAT_140000000 + static_cast<int64_t>(a) * 8 + 0x372d270);
        if (p != nullptr) {
            xmm8 = p->unk08;
        }
    }
    void* r1 = FUN_14006b1f0();
    float xmm6 = DAT_142c48d60;
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r1) + 0xd0);
    void* r2 = FUN_14006b1f0();
    if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r2) + 0xd8)) {
        Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
            DAT_140000000 + static_cast<int64_t>(b) * 8 + 0x3729f50);
        xmm6 = p->unk08;
    } else {
        void* r3 = FUN_14006b1f0();
        if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r3) + 0xd0)) {
            Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
                DAT_140000000 + static_cast<int64_t>(b) * 8 + 0x3729f88);
            xmm6 = p->unk08;
        }
    }
    xmm6 = xmm6 * xmm8;
    if (xmm6 < xmm7) {
        return xmm7;
    }
    return xmm6;
}
}   // namespace f4m_140664b80

// @f4 0x140664d40
namespace f4m_140664d40 {
struct Item8 {
    uint8_t unk00[8];
    float val8;
};

extern "C" float DAT_142c48d60;
extern "C" Item8* DAT_14372a048[];
extern "C" Item8* DAT_143729ee0[];

// src: PC_PDB_2019 0x140664d40
void target_140664d40(int32_t idx, bool inv, float* out1, float* out2) {
    float one = DAT_142c48d60;
    float v1 = DAT_14372a048[idx]->val8;
    *out1 = (inv && v1 != 0.0f) ? (one / v1) : v1;
    float v2 = DAT_143729ee0[idx]->val8;
    *out2 = (inv && v2 != 0.0f) ? (one / v2) : v2;
}
}   // namespace f4m_140664d40
