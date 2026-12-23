// src/f4staging/f4blk_141c60000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x141c67750
namespace f4m_141c67750 {
// src: Gamebryo 2.6 CoreLibs/NiMain/NiRTTI.h
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;

    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }
};

// src: Gamebryo 2.6 CoreLibs/NiMain/NiObject.h, NiRTTI.h
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
};

class NiTimeController;
class NiCloningProcess;
class NiParticleSystem;

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    void* pExtra;

    NiTimeController* GetControllers() const { return m_spControllers; }
};

// src: PC_PDB_2019 NiUpdateData
class NiUpdateData
{
public:
    float fTime;
};

// src: PC_PDB_2019 NiTFlags<unsigned short,NiTimeController>, Gamebryo 2.6 CoreLibs/NiMain/NiFlags.h
template <class T, class Owner>
struct NiTFlags
{
    T Flags;
    void SetField(T uVal, T uMask, T uPos) { Flags = (Flags & ~uMask) | (uVal << uPos); }
    T GetField(T uMask, T uPos) const { return (Flags & uMask) >> uPos; }
    void SetBit(bool bVal, T uMask) { if (bVal) Flags |= uMask; else Flags &= ~uMask; }
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }
};

// src: PC_PDB_2019 NiTimeController, Gamebryo 2.6 CoreLibs/NiMain/NiTimeController.h, NiTimeController.inl
class NiTimeController : public NiObject
{
public:
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP,
        MAX_CYCLE_TYPES
    };

    enum
    {
        ANIMTYPE_MASK          = 0x0001,
        ANIMTYPE_POS           = 0,
        CYCLETYPE_MASK         = 0x0006,
        CYCLETYPE_POS          = 1,
        ACTIVE_MASK            = 0x0008,
        DIRECTION_MASK         = 0x0010,
        MANAGERCONTROLLED_MASK = 0x0020,
        COMPUTESCALEDTIME_MASK = 0x0040,
        FORCEUPDATE_MASK       = 0x0080
    };

    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData& UpdateData) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual bool TargetIsRequiredType() const = 0;

    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;

    NiTimeController* GetNext() const { return m_spNext; }
    CycleType GetCycleType() const { return (CycleType)m_uFlags.GetField(CYCLETYPE_MASK, CYCLETYPE_POS); }
    void SetCycleType(CycleType eType) { m_uFlags.SetField((unsigned short)eType, CYCLETYPE_MASK, CYCLETYPE_POS); }
    bool GetActive() const { return m_uFlags.GetBit(ACTIVE_MASK); }
    bool GetForceUpdate() const { return m_uFlags.GetBit(FORCEUPDATE_MASK); }
    void SetForceUpdate(bool bForceUpdate) { m_uFlags.SetBit(bForceUpdate, FORCEUPDATE_MASK); }
    bool GetComputeScaledTime() const { return m_uFlags.GetBit(COMPUTESCALEDTIME_MASK); }

    bool DontDoUpdate(float fTime)
    {
        if (!GetActive() || (m_fLastTime == fTime && !GetForceUpdate()))
            return true;

        if (GetComputeScaledTime())
        {
            float fScaledTime = ComputeScaledTime(fTime);
            if (m_fScaledTime == fScaledTime && !GetForceUpdate())
                return true;

            m_fScaledTime = fScaledTime;
        }

        SetForceUpdate(false);
        return false;
    }
};

// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

// src: PC_PDB_2019 NiPSysEmitter
class NiPSysEmitter : public NiPSysModifier
{
public:
    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    float m_kInitialColor[4];
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;

    float GetLifeSpan() const { return m_fLifeSpan; }
};

// src: PC_PDB_2019 NiPSysEmitterCtlr
class NiPSysEmitterCtlr : public NiTimeController
{
public:
    void* m_spInterpolator;
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;

    NiPSysModifier* GetModifier() const { return m_pkModifier; }
};

// src: PC_PDB_2019 NiParticleSystem
class NiParticleSystem : public NiObjectNET
{
public:
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void UpdateSystem(float fTime);
};

extern const NiRTTI DAT_145c0bdb8;  // NiPSysEmitterCtlr::ms_RTTI

// src: PC_PDB_2019 0x141c67750
class NiPSysUpdateCtlr : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c67750, Gamebryo 2.6 CoreLibs/NiParticle/_Deprecated/NiPSysUpdateCtlr.cpp:28, fnv_decomp src/gamebryo2.2/corelibs/niparticle/nipsysupdatectlr.cpp:516
void NiPSysUpdateCtlr::Update(NiUpdateData& UpdateData)
{
    m_fLoKeyTime = -FLT_MAX;
    m_fHiKeyTime = FLT_MAX;
    SetCycleType(CLAMP);

    NiPSysEmitterCtlr* pemitterCtlr = 0;
    NiPSysEmitter* pemitter = 0;
    for (NiTimeController* ptc = m_pkTarget->GetControllers(); ptc; ptc = ptc->GetNext())
    {
        if (NiObject::IsKindOf(&DAT_145c0bdb8, ptc))
        {
            pemitterCtlr = static_cast<NiPSysEmitterCtlr*>(ptc);
            pemitter = static_cast<NiPSysEmitter*>(pemitterCtlr->GetModifier());
            break;
        }
    }

    if (m_fLastTime != -FLT_MAX && pemitterCtlr && pemitterCtlr->GetCycleType() == LOOP)
    {
        if (UpdateData.fTime - m_fLastTime > pemitter->GetLifeSpan())
        {
            m_fLastTime = UpdateData.fTime;
        }
    }

    bool bDontDoUpdate = DontDoUpdate(UpdateData.fTime);
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;

    NiParticleSystem* pparticleSystem = static_cast<NiParticleSystem*>(m_pkTarget);
    if (pparticleSystem && !bDontDoUpdate)
    {
        pparticleSystem->UpdateSystem(m_fScaledTime);
    }
}
}   // namespace f4m_141c67750

// @f4 0x141c67d30
namespace f4m_141c67d30 {
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x141c67d30
void FUN_141c67d30(void* self, float fValue) {
    void* rax = *(void**)((char*)self + 0x58);
    float zero = 0.0f;
    float value = fValue;
    if (value < zero) {
        value = zero;
    } else {
        float maxv = DAT_142c48d60;
        if (value > maxv)
            value = maxv;
    }
    *(float*)((char*)rax + 0x78) = value;
}
}   // namespace f4m_141c67d30

// @f4 0x141c67e10
namespace f4m_141c67e10 {
extern float DAT_142c48d60;

struct Object_141c67e10
{
    char pad00[0x78];
    float value;                // 0x78

    void FUN_141c67e10(float v);
};

void Object_141c67e10::FUN_141c67e10(float v)
{
    float lo = 0.0f;
    if (v < lo)
        v = lo;
    else if (v > DAT_142c48d60)
        v = DAT_142c48d60;
    value = v;
}
}   // namespace f4m_141c67e10
