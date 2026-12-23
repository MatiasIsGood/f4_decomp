// src/f4staging/f4blk_141ce0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x141ce5610
namespace f4m_141ce5610 {
// src: PC_PDB_2019 0x141ce5610

class NiCamera;
class NiPSysModifier;
class NiTimeController;
class NiInterpolator;

class NiObjectNET {
public:
    virtual ~NiObjectNET();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    float fLastTime;
};

class BSMasterParticleSystem {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint16_t usNumEmitters;
};

class NiFloatInterpolator {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual bool Update(float afTime, NiObjectNET* apInterpTarget, float& arValue);
};

class NiUpdateData {
public:
    float fTime;
    uint32_t uiPad04;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
};

class NiPSysEmitterCtlr {
public:
    virtual ~NiPSysEmitterCtlr();
    virtual void Update(NiUpdateData& UpdateData);

    NiFloatInterpolator* GetBirthRateInterpolator() const;

    bool GetActive() const {
        return (static_cast<uint8_t>(usFlags >> 3) & 1) != 0;
    }

    bool GetForceUpdate() const {
        return (static_cast<uint8_t>(usFlags >> 7) & 1) != 0;
    }

    uint32_t uiRefCount;
    uint32_t uiPad0C;
    uint16_t usFlags;
    uint16_t usPad12;
    float fFrequency;
    float fPhase;
    float fLoKeyTime;
    float fHiKeyTime;
    float fStartTime;
    float fLastTime;
    float fWeightedLastTime;
    float fScaledTime;
    uint32_t uiPad34;
    NiObjectNET* pTarget;
    NiTimeController* pNext;
    NiInterpolator* pInterpolator;
    uint64_t kModifierName;
    NiPSysModifier* pModifier;
    uint64_t pVisibilityInterpolator;
    uint64_t pEmitterActiveInterpolator;
    float fLastScaledTime;
    uint32_t uiPad74;
    uint64_t unk78;
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    virtual void Update(NiUpdateData& UpdateData);

    BSMasterParticleSystem* pMasterParticleSystem;
    uint16_t usMaxFullEmitters;

protected:
    void EmitParticles(float afCurTime, float afStopTime, float afStartTime, float afEmitStart, float afEmitStop, float afBirthRate);
};

void BSPSysMultiTargetEmitterCtlr::Update(NiUpdateData& UpdateData) {
    if (pMasterParticleSystem->usNumEmitters == 0) {
        fLastTime = UpdateData.fTime;
        return;
    }

    if (UpdateData.fTime < fLastTime) {
        fLastScaledTime = -FLT_MAX;
    }

    if (!pTarget || !pModifier || !GetActive() || (fLastTime == UpdateData.fTime && !GetForceUpdate())) {
        return;
    }

    if (fStartTime == -FLT_MAX) {
        fStartTime = UpdateData.fTime;
    }

    float fDeltaTime;
    if (fLastTime == -FLT_MAX) {
        fDeltaTime = 0.0f;
    } else {
        fDeltaTime = UpdateData.fTime - fLastTime;
    }

    fWeightedLastTime += fDeltaTime * fFrequency;
    fScaledTime = fWeightedLastTime + fPhase;
    fLastTime = UpdateData.fTime;

    float fHi = fHiKeyTime;
    if (fHi != 0.0f) {
        fScaledTime = fmodf(fScaledTime, fHi);
        if (fScaledTime < 0.0f) {
            fScaledTime += fHi;
        }
    } else {
        fScaledTime = 0.0f;
    }

    if (fLastScaledTime == -FLT_MAX) {
        if (fScaledTime > 0.0f) {
            fLastScaledTime = 0.0f;
        } else {
            fLastScaledTime = fScaledTime;
            return;
        }
    }

    NiFloatInterpolator* pInterp = GetBirthRateInterpolator();
    float fTargetTime = pTarget->fLastTime;
    float fDelta;
    bool bLooped = false;
    if (fScaledTime > fLastScaledTime) {
        fDelta = fScaledTime - fLastScaledTime;
    } else {
        bLooped = true;
        fDelta = (fHiKeyTime - fLastScaledTime) + fScaledTime;
    }

    float fBirthRate;
    if (pInterp && pInterp->Update(0.0f, pTarget, fBirthRate)) {
        EmitParticles(fTargetTime + fDelta, bLooped ? fHiKeyTime : fScaledTime, fLastScaledTime, 0.0f, fHiKeyTime, fBirthRate);
    }

    fLastScaledTime = fScaledTime;
}
}   // namespace f4m_141ce5610

// @f4 0x141ce5c60
namespace f4m_141ce5c60 {
// Reasoned: sets a value (stored as float) and marks the set dirty (0x58) when it changes.
struct FUN_141ce5c60_Values
{
    void FUN_141ce5c60(uint32_t index, uint32_t value);

    uint8_t unk00[0x48];
    float*  values; // 0x48
    uint8_t unk50[8];
    bool    dirty;  // 0x58
};

void FUN_141ce5c60_Values::FUN_141ce5c60(uint32_t index, uint32_t value)
{
    float f = (float)value;
    if (f != values[index])
    {
        values[index] = f;
        dirty = true;
    }
}
}   // namespace f4m_141ce5c60
