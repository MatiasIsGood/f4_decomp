// src/f4staging/f4blk_1410e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "AITimeStamp.h"

// @f4 0x1410e4c40
namespace f4m_1410e4c40 {
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1,
    };
}

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    static unsigned int GenerateClassType(const char* apName);
};

class CombatThreat : public CombatObjectBase
{
public:
    unsigned int unk10;
    unsigned int unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    AITimeStamp kStartTimeStamp;

    AITimeStamp GetStartTime() const { return kStartTimeStamp; }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    static unsigned int GetClassTypeStatic()
    {
        unsigned int uiGuard = DAT_145ad87a4;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87a4 = uiGuard | 1;
            DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return DAT_145ad87a0;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
    }

    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
        {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        if (pOld != arPointer.m_pObject)
        {
            if (arPointer.m_pObject)
            {
                arPointer.m_pObject->IncRefCount();
            }
            m_pObject = arPointer.m_pObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Q14: stand-in for AITimeStamp::operator float() const, which AITimeStamp.h does not declare
static inline float ToFloat(const AITimeStamp& arTimeStamp)
{
    return arTimeStamp.fTimeStamp;
}

struct lambda_627558ed2f36f2814ba651d21ffb7052
{
    NiPointer<CombatThreat>& rspTarget;
    const AITimeStamp& rkTimeStamp;

    BSContainer::ForEachResult operator()(const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410e4c40
BSContainer::ForEachResult lambda_627558ed2f36f2814ba651d21ffb7052::operator()(const NiPointer<CombatThreat>& arspThreat) const
{
    rspTarget = (arspThreat->GetClassType() == CombatThreatExplosion::GetClassTypeStatic() &&
                 !(ToFloat(arspThreat->GetStartTime()) > rkTimeStamp.fTimeStamp))
                    ? NiPointer<CombatThreat>()
                    : arspThreat;
    return rspTarget ? BSContainer::kAbort : BSContainer::kContinue;
}
}   // namespace f4m_1410e4c40
