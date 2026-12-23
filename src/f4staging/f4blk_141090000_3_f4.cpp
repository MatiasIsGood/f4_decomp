// src/f4staging/f4blk_141090000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x141093d10
namespace f4m_141093d10 {
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class CombatObject : public NiRefObject
{
};

class CombatTargetLocation : public CombatObject
{
};

class CombatTargetLocationSearch : public CombatObject
{
public:
    unsigned char pad10[0x60];
    BSSpinLock Lock;
};

class CombatTargetLocationSearchResult : public CombatObject
{
public:
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    NiPointer<CombatTargetLocation> spTargetLocation;

    bool GetResult(NiPointer<CombatTargetLocation>& arspTargetLocation);
};

// src: PC_PDB_2019 0x141093d10
bool CombatTargetLocationSearchResult::GetResult(NiPointer<CombatTargetLocation>& arspTargetLocation)
{
    arspTargetLocation = 0;
    if (spTargetLocation)
    {
        BSAutoLock<BSSpinLock> lock(spTargetLocationSearch->Lock);
        arspTargetLocation = spTargetLocation;
        spTargetLocation = 0;
    }
    return true;
}
}   // namespace f4m_141093d10
