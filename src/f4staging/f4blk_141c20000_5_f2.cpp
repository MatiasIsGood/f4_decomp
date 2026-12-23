// src/f4staging/f4blk_141c20000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <float.h>

// @f4 0x141c25010
namespace f4m_141c25010 {
extern float DAT_142e1ee7c;

uint8_t FUN_141c25010(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (!((value1 & 1) == 0)) {
        const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
        *reinterpret_cast<uint32_t*>(arg2) = value61;
    }
    const float value111 = DAT_142e1ee7c;
    const float value191 = *reinterpret_cast<const float*>(arg2);
    if (!(value111 != value191)) {
        return 0;
    } else {
        return 1;
    }
}
}   // namespace f4m_141c25010

// @f4 0x141c25030
namespace f4m_141c25030 {
extern float DAT_142e1ee7c;

uint8_t FUN_141c25030(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const float value91 = *reinterpret_cast<const float*>(arg3 + 0xc);
        if (!(_mm_cvtss_f32(_mm_setzero_ps()) == value91)) {
            const uint8_t value161 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
            if (!((value161 & 1) == 0)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
                *reinterpret_cast<uint32_t*>(arg2) = value221;
            }
            const float value281 = DAT_142e1ee7c;
            const float value361 = *reinterpret_cast<const float*>(arg2);
            if (!(value281 == value361)) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_141c25030

// @f4 0x141c252a0
namespace f4m_141c252a0 {
// Two float blend interpolators are equal when they are equal as blend interpolators and have the same value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool FUN_141c29f70(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    bool FUN_141c252a0(NiObject* object);

    float value;
};

bool NiBlendFloatInterpolator::FUN_141c252a0(NiObject* object)
{
    if (!NiBlendInterpolator::FUN_141c29f70(object))
        return false;
    NiBlendFloatInterpolator* other = static_cast<NiBlendFloatInterpolator*>(object);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace f4m_141c252a0

// @f4 0x141c254d0
namespace f4m_141c254d0 {
extern float DAT_142e1ee7c;
extern float DAT_142e1f30c;

class ValueEvaluator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual bool Evaluate(float value, void* context, float* result);
};

struct EvaluatedValue {
    uint8_t unk00[0x18];
    uint8_t flags;
    uint8_t unk19[0xf];
    ValueEvaluator* evaluator;
    uint32_t unk30;
    float overrideValue;
    uint8_t unk38[0x10];
    float result;

    bool FUN_141c254d0(float value, void* context, float* out);
};

// Evaluates value (or the override when flag 1 is set); on failure stores the fallback result.
bool EvaluatedValue::FUN_141c254d0(float value, void* context, float* out) {
    if (flags & 1) {
        value = overrideValue;
    }
    if (value == DAT_142e1ee7c) {
        return false;
    }
    if (evaluator->Evaluate(value, context, &result)) {
        *out = result;
        return true;
    }
    result = DAT_142e1f30c;
    *out = DAT_142e1f30c;
    return false;
}
}   // namespace f4m_141c254d0

// @f4 0x141c25560
namespace f4m_141c25560 {
// NiBlendInterpolator::INVALID_TIME and the float interpolator's INVALID_FLOAT (both -FLT_MAX, unnamed data)
extern const float DAT_142e1ee7c;
extern const float DAT_142e1f30c;

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    bool operator==(T* pkObject) const { return m_pObject == pkObject; }
    bool operator!=(T* pkObject) const { return m_pObject != pkObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
};

class NiObjectNET;

// src: PC_PDB_2019 (class and member names)
class NiInterpolator : public NiObject {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);   // slot 44

    float m_fLastTime;
};

// src: PC_PDB_2019 (class name)
template <class T, class OWNER>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }

    T m_uFlags;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendInterpolator : public NiInterpolator {
public:
    enum {
        INVALID_INDEX = 0xff,
        INVALID_PRIORITY = -128
    };

    // src: PC_PDB_2019 (class name).  Reasoned member names (Gamebryo).
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetManagerControlled() const { return (m_uFlags.m_uFlags & 1) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem)
    {
        NiInterpolator* pkInterpolator = kItem.m_spInterpolator;
        if (pkInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
            if (GetManagerControlled()) {
                fTime = kItem.m_fUpdateTime;
            }
            if (fTime == DAT_142e1ee7c) {
                return false;
            }
            return true;
        }
        return false;
    }

    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }
    void SetComputeNormalizedWeights(bool bCompute)
    {
        m_uFlags.SetBit(bCompute, 4);
    }
    void ComputeHighPriorities();

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendFloatInterpolator : public NiBlendInterpolator {
public:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue);

    float m_fFloatValue;
};

// src: PC_PDB_2019 0x141c25560
bool NiBlendFloatInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    float fTotalNormalizedWeight = 1.0f;
    bool bModified = false;
    m_fFloatValue = 0.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
        if (m_pkInterpArray[uc].m_spInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f) {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc])) {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
                continue;
            }

            float fInterpValue;
            if (m_pkInterpArray[uc].m_spInterpolator->Update(fUpdateTime, pkInterpTarget, fInterpValue)) {
                bModified = true;
                m_fFloatValue += fInterpValue * m_pkInterpArray[uc].m_fNormalizedWeight;
            } else {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
            }
        }
    }

    m_fFloatValue /= fTotalNormalizedWeight;
    if (!bModified) {
        fValue = DAT_142e1f30c;
        m_fFloatValue = DAT_142e1f30c;
        return false;
    }
    fValue = m_fFloatValue;
    return true;
}
}   // namespace f4m_141c25560

// @f4 0x141c25c70
namespace f4m_141c25c70 {
class NiObjectNET;

class NiObject {
public:
    virtual ~NiObject();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45();
    virtual float ComputeScaledTime(float fTime);

    uint64_t pad08;
};

class NiTimeController : public NiObject {
public:
    bool DontDoUpdate(float fTime);

    uint16_t m_uFlags;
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
};

// src: PC_PDB_2019 0x141c25c70
bool NiTimeController::DontDoUpdate(float fTime) {
    if ((uint8_t)(m_uFlags >> 3) & 1) {
        if (fTime != m_fLastTime || ((uint8_t)(m_uFlags >> 7) & 1)) {
            if ((uint8_t)(m_uFlags >> 6) & 1) {
                float fScaledTime = ComputeScaledTime(fTime);
                if (fScaledTime == m_fScaledTime && !((uint8_t)(m_uFlags >> 7) & 1)) {
                    return true;
                }
                m_fScaledTime = fScaledTime;
            }
            m_uFlags &= static_cast<uint16_t>(~0x0080);
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c25c70
