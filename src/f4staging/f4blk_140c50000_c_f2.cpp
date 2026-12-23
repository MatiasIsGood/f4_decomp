// src/f4staging/f4blk_140c50000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c5cdc0
namespace f4m_140c5cdc0 {
class ActorValueInfo;

// src: PC_PDB_2019 (class name).  Reasoned layout: the health value's info.
class ActorValue {
public:
    char pad000[0xd8];
    ActorValueInfo* pHealth;  // D8
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class EffectSetting {
public:
    enum { kNoDualCastModificationsBit = 10 };

    bool NoDualCastModifications() const { return ((uiFlags >> kNoDualCastModificationsBit) & 1) != 0; }

    char pad000[0x70];
    unsigned int uiFlags;  // 70
};

// src: PC_PDB_2019 (class names).  Reasoned layouts: only the members this function reads.
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual bool CheckDealsDamage();                     // E8
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual const ActorValueInfo* GetSecondaryActorValue() const;  // 110
    virtual float GetSecondaryAVWeight() const;                      // 118

    float GetMagnitude() const;
    EffectSetting* QEffectSetting() const;

    char pad008[0x98 - 0x08];
    const ActorValueInfo* pActorValue;  // 98
};

class ValueModifierEffect : public ActiveEffect {
public:
    char pad0a0[0xa8 - 0xa0];
};

// src: PC_PDB_2019 (class and member names, layout)
class DualValueModifierEffect : public ValueModifierEffect {
public:
    virtual bool IsCausingHealthDamage();

    const ActorValueInfo* pSecondaryActorValue;  // A8
    float fSecondaryAVWeight;                    // B0
};

// src: PC_PDB_2019 0x140c5cdc0
bool DualValueModifierEffect::IsCausingHealthDamage()
{
    bool bHealth = false;
    if (GetMagnitude() < 0.0f && pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth) {
        bHealth = true;
    } else if (!QEffectSetting()->NoDualCastModifications() && GetSecondaryAVWeight() * GetMagnitude() < 0.0f) {
        const ActorValueInfo* pHealthInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
        if (GetSecondaryActorValue() == pHealthInfo)
            bHealth = true;
    }
    return bHealth && CheckDealsDamage();
}
}   // namespace f4m_140c5cdc0

// @f4 0x140c5ce90
namespace f4m_140c5ce90 {
struct Object_140c5ce90
{
    uint8_t unk00[0x1d0];          
    void* currentActorValue;       
};

struct Record_140c5ce90
{
    uint8_t unk00[0x70];           
    uint32_t flags;                
};

struct Block_140c5ce90
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual bool baseIsCausingRadDamage() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void* getSecondaryActorValue() = 0;
    virtual float getSecondaryAVWeight() = 0;

    uint8_t pad08[0x90];           
    void* primaryActorValue;       
    uint8_t pada0[8];              
    void* secondaryActorValue;     
    float secondaryAVWeight;       
    uint8_t padb4[4];              
};

Object_140c5ce90& FUN_14006b1f0();
float FUN_140c4eb90(Block_140c5ce90* effect);
Record_140c5ce90* FUN_140c4eb80(Block_140c5ce90* effect);

// src: PC_PDB_2019 0x140c5ce90
bool FUN_140c5ce90(Block_140c5ce90* effect)
{
    if (FUN_140c4eb90(effect) > 0.0f) {
        Object_140c5ce90& av = FUN_14006b1f0();
        if (effect->primaryActorValue == av.currentActorValue)
            goto checkBase;
    }

    Record_140c5ce90* setting = FUN_140c4eb80(effect);
    if (((uint8_t)(setting->flags >> 10) & 1) == 0) {
        float weight = effect->getSecondaryAVWeight() * FUN_140c4eb90(effect);
        if (weight <= 0.0f)
            goto fail;
    }

    Object_140c5ce90& av2 = FUN_14006b1f0();
    void* current = av2.currentActorValue;
    if (effect->getSecondaryActorValue() != current)
        goto fail;

checkBase:
    if (!effect->baseIsCausingRadDamage())
        goto fail;
    return true;

fail:
    return false;
}
}   // namespace f4m_140c5ce90
