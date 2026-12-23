// src/f4staging/f4blk_140890000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14089b500
namespace f4m_14089b500 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A registered member handler: knows the offset of its member inside the owner.
class MemberHandler
{
public:
    virtual ~MemberHandler();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* member);

    uint64_t unk08;
    uint32_t offset;
};

struct MemberHandlerArray
{
    MemberHandler** data;
    uint64_t unk08;
    uint32_t size;
};

MemberHandlerArray* FUN_14089c270();

class CombatProjectileAimController : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* current = m_pObject;
        if (current)
        {
            long count = _InterlockedDecrement(&current->refCount);
            if (count == 0)
                current->DeleteThis();
        }
    }

    T* m_pObject;
};

class TESObjectWEAP;

// Instance data of a weapon; deleted through its virtual destructor when the last reference goes.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* current = instanceData;
        if (current)
        {
            long count = _InterlockedDecrement(&current->refCount);
            if (count == 0)
                delete current;
        }
    }

    T* object;
    TBO_InstanceData* instanceData;
};

struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct AITimeStamp
{
    float fTime;
};

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        MemberHandlerArray* handlers = FUN_14089c270();
        if (handlers->size)
        {
            for (uint32_t i = 0; i < handlers->size; ++i)
            {
                MemberHandler* handler = handlers->data[i];
                handler->Destroy(reinterpret_cast<char*>(this) + handler->offset);
            }
        }
    }
};

// src: PC_PDB_2019 0x14089b500 (layout)
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    ~CombatBehaviorContextThrow();

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1C
};

// src: PC_PDB_2019 0x14089b500
CombatBehaviorContextThrow::~CombatBehaviorContextThrow()
{
}
}   // namespace f4m_14089b500
