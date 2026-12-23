// src/f4staging/f4blk_141030000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x14103bd40
namespace f4m_14103bd40 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCluster, 160 bytes)
class CombatCluster : public CombatObject
{
};

// src: PC_PDB_2019 (CombatActor, 16 bytes: the actor handle at 0x8, its flags at 0xe)
class CombatActor
{
public:
    void* pVTable;
    unsigned int uiActorHandle;
    unsigned short usPad0C;
    unsigned char bActive : 1;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes)
class CombatMember : public CombatActor
{
public:
    const CombatCluster* QActiveCluster() const;

    NiPointer<CombatCluster> spCluster;
};

// The member's cluster while the member is active.
// src: PC_PDB_2019 0x14103bd40
const CombatCluster* CombatMember::QActiveCluster() const
{
    return bActive ? spCluster : NiPointer<CombatCluster>();
}
}   // namespace f4m_14103bd40
