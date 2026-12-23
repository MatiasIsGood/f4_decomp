// src/f4staging/f4blk_140070000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140075ba0
namespace f4m_140075ba0 {
struct OutInfo {
    uint64_t unk00;
    void* ptr;
    float val;
};

struct Obj {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B();
    virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V5A(); virtual void V5B();
    virtual void V5C(); virtual void V5D(); virtual void V5E(); virtual void V5F();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V6A(); virtual void V6B();
    virtual void V6C(); virtual void V6D(); virtual void V6E(); virtual void V6F();
    virtual void V70();
    virtual bool IsInvalid();
    bool FUN_140075ba0(OutInfo* out);
};

struct SingletonObj {
    uint64_t u00, u08, u10, u18, u20;
    void* unk28;
};

extern "C" {
extern float DAT_1436cfe20;
extern float DAT_142c4b1f0;
extern float DAT_1436cfe60;
SingletonObj* FUN_14006b1f0();
float FUN_140078da0(Obj* self, uint32_t arg);
}

bool Obj::FUN_140075ba0(OutInfo* out) {
    if (!IsInvalid()) {
        out->ptr = FUN_14006b1f0()->unk28;
        float scale = DAT_1436cfe20;
        if (scale == DAT_142c4b1f0) {
            scale = DAT_1436cfe60;
        }
        out->val = FUN_140078da0(this, 0) * scale;
        return true;
    }
    return false;
}
}   // namespace f4m_140075ba0

// @f4 0x140075c40
namespace f4m_140075c40 {
extern float DAT_1436cfe20;
extern float DAT_1436cfe60;

// src: the fallback setting is named fDefaultIngredientSkillUseModifier.
float GetIngredientSkillUseModifier()
{
    float modifier = DAT_1436cfe20;
    if (modifier == -1.0f)
        modifier = DAT_1436cfe60;
    return modifier;
}
}   // namespace f4m_140075c40
