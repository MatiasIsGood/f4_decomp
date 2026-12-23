// src/f4staging/f4blk_140730000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140734bf0
namespace f4m_140734bf0 {
// src: PC_PDB_2019 0x140734bf0
// BSTempEffectParticle::GetControllerLifetime (Shared/TempEffects/BSTempEffectParticle.cpp): the longest controller
// key range on an object and, recursively, on all of its children.

class NiNode;
class NiAVObject;

// src: Gamebryo (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTimeController, reduced)
class NiTimeController : public NiRefObject
{
public:
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }
    NiTimeController* GetNext() const { return m_spNext; }

    unsigned short m_uFlags;                // 10
    float m_fFrequency;                     // 14
    float m_fPhase;                         // 18
    float m_fLoKeyTime;                     // 1C
    float m_fHiKeyTime;                     // 20
    float m_fStartTime;                     // 24
    float m_fLastTime;                      // 28
    float m_fWeightedLastTime;              // 2C
    float m_fScaledTime;                    // 30
    void* m_pkTarget;                       // 38
    NiPointer<NiTimeController> m_spNext;   // 40
};

// src: PC_PDB_2019 (NiAVObject, reduced: NiObjectNET fields and the NiObject vtable head)
class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void VirtualSlot03();
    virtual NiNode* IsNode();   // 04

    NiTimeController* GetControllers() const { return m_spControllers; }

    const char* m_kName;                            // 10
    NiPointer<NiTimeController> m_spControllers;    // 18
};

// src: PC_PDB_2019 (NiNode, reduced: m_kChildren is a NiTObjectArray<NiPointer<NiAVObject>> at 0x120)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return (*reinterpret_cast<NiPointer<NiAVObject>* const*>(reinterpret_cast<const char*>(this) + 0x128))[i]; }
    unsigned short GetArrayCount() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x132); }
};

// src: PC_PDB_2019 (BSTempEffectParticle, reduced)
class BSTempEffectParticle
{
public:
    float GetControllerLifetime(NiAVObject* apAVObject);
};

float BSTempEffectParticle::GetControllerLifetime(NiAVObject* apAVObject)
{
    float fLifetime = -1.0f;
    for (NiTimeController* pController = apAVObject->GetControllers(); pController; pController = pController->GetNext())
    {
        float fControllerLifetime = pController->GetEndKeyTime() - pController->GetBeginKeyTime();
        if (fLifetime <= fControllerLifetime)
            fLifetime = fControllerLifetime;
    }

    NiNode* pNode = apAVObject->IsNode();
    if (pNode)
    {
        unsigned int uiCount = pNode->GetArrayCount();
        for (unsigned int i = 0; i < uiCount; i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if (pChild)
            {
                float fChildLifetime = GetControllerLifetime(pChild);
                if (fLifetime <= fChildLifetime)
                    fLifetime = fChildLifetime;
            }
        }
    }
    return fLifetime;
}
}   // namespace f4m_140734bf0
