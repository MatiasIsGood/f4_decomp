// src/f4staging/f4blk_140820000_d_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x14082dbe0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14082dbe0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    NiPoint3 kLocalTranslate;   // 0x60
};

template <class T>
class NiTObjectArray {
public:
    T GetAt(unsigned int auiIndex) const
    {
        if (m_usSize <= auiIndex)
            return 0;
        return m_pBase[auiIndex];
    }

    void* pVtable;                // 0x0
    T* m_pBase;                   // 0x8
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject {
public:
    uint64_t uiUnk70[22];         // 0x70
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

struct CameraShakeData {
    uint64_t uiUnk00;                 // 0x0
    uint64_t uiUnk08;                 // 0x8
    NiPointer<NiRefObject> spShake;   // 0x10
};

template <class T>
struct GlobalPtr {
    operator T*() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

extern CameraShakeData* DAT_145a589e0;
extern GlobalPtr<NiNode> DAT_145aa4358;
extern float DAT_145a589d0;   // current shake strength
extern float DAT_145a589d4;   // current shake time
extern const float DAT_142c48d60;   // 1.0f
extern SettingT<GameSettingCollection> fCameraShakeTime;
extern SettingT<GameSettingCollection> fCameraShakeMultMin;
extern SettingT<GameSettingCollection> fCameraShakeDistMin;
extern SettingT<GameSettingCollection> fCameraShakeDistFadeStart;
extern SettingT<GameSettingCollection> fCameraShakeDistFadeDelta;

// src: PC_PDB_2019 0x14082dbe0
void ShakeCamera(float afMult, const NiPoint3& arPos, float afDuration, float afDistanceMult)
{
    NiRefObject* pShake = DAT_145a589e0->spShake.m_pObject;
    if (pShake) {
        pShake->IncRefCount();
        if (afMult > 0.0f) {
            const NiAVObject* pCamera;
            if (DAT_145aa4358->m_kChildren.m_usSize <= 0)
                pCamera = 0;
            else
                pCamera = DAT_145aa4358->m_kChildren.m_pBase[0];
            const NiPoint3 kCameraPos = pCamera->kLocalTranslate;
            const float fDistance = (kCameraPos - arPos).Length();
            float fFadeStart = fCameraShakeDistFadeStart.uValue.f * afMult;
            float fFadeDelta = fCameraShakeDistFadeDelta.uValue.f * afMult;
            if (fFadeStart < fCameraShakeDistMin.uValue.f)
                fFadeStart = fCameraShakeDistMin.uValue.f;
            if (afDistanceMult != DAT_142c48d60) {
                fFadeStart *= afDistanceMult;
                fFadeDelta *= afDistanceMult;
            }
            if (fDistance < fFadeDelta + fFadeStart) {
                if (fDistance > fFadeStart)
                    afMult *= DAT_142c48d60 - (fDistance - fFadeStart) / fFadeDelta;
                if (afMult > DAT_142c48d60)
                    afMult = DAT_142c48d60;
                else if (afMult < fCameraShakeMultMin.uValue.f)
                    afMult = fCameraShakeMultMin.uValue.f;
                DAT_145a589d0 = afMult;
                if (afDuration > 0.0f)
                    DAT_145a589d4 = afDuration;
                else
                    DAT_145a589d4 = fCameraShakeTime.uValue.f;
            }
        }
        pShake->DecRefCount();
    }
}
}   // namespace f4m_14082dbe0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
