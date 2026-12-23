// src/f4staging/f4blk_141d80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141d85010
namespace f4m_141d85010 {
void FUN_141b94a90();

void FUN_141d85010(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141d85010

// @f4 0x141d85020
namespace f4m_141d85020 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the base class of bhkRagdollSystem; its constructor is FUN_141b94ee0.
class RagdollSystemBase_FUN_141b94ee0
{
public:
    RagdollSystemBase_FUN_141b94ee0() throw();
    virtual ~RagdollSystemBase_FUN_141b94ee0();

    char pad08[0x10 - 0x8];
};

struct RefPtr_141d85020
{
    RefPtr_141d85020() : ptr(0) {}
    void* ptr;
};
struct RagdollLinks_141d85020
{
    RefPtr_141d85020 first;    // 0x10
    RefPtr_141d85020 second;   // 0x18
};

// src: RTTI (class name)
class bhkRagdollSystem : public RagdollSystemBase_FUN_141b94ee0, public RagdollLinks_141d85020
{
public:
    bhkRagdollSystem() throw() : flag(false) {}
    virtual ~bhkRagdollSystem();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    bool flag;      // 0x20
};

bhkRagdollSystem* FUN_141d85020()
{
    return new bhkRagdollSystem;
}
}   // namespace f4m_141d85020

// @f4 0x141d85ca0
namespace f4m_141d85ca0 {
// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: Havok (hknpPhysicsSystemData / hknpRagdollData, layout only)
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpRagdollData : public hknpPhysicsSystemData
{
};

class hknpPhysicsSystem;

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
public:
    virtual ~NiObject();

protected:
    NiObject();

    unsigned int m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem : public NiObject
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData* apSystemData)
        : spSystemData(apSystemData)
    {
    }
    virtual ~bhkPhysicsSystem();

    hkRefPtr<hknpPhysicsSystemData> spSystemData;   // 10
    hkRefPtr<hknpPhysicsSystem> spSystem;           // 18
};

// src: PC_PDB_2019 (bhkRagdollSystem)
class bhkRagdollSystem : public bhkPhysicsSystem
{
public:
    bhkRagdollSystem(hknpRagdollData& arSystemData);
    virtual ~bhkRagdollSystem();

    bool bAdded;   // 20
};

// src: PC_PDB_2019 0x141d85ca0
bhkRagdollSystem::bhkRagdollSystem(hknpRagdollData& arSystemData)
    : bhkPhysicsSystem(&arSystemData), bAdded(false)
{
}
}   // namespace f4m_141d85ca0

// @f4 0x141d85da0
namespace f4m_141d85da0 {
// Returns the pointer at +0x40 of the object's primary owner (+0x18) or else the one at +0x78 of its secondary owner
// (+0x10); null without either.
void* FUN_141d85da0(const char* object)
{
    const char* primary = *reinterpret_cast<const char* const*>(object + 0x18);
    if (primary) {
        return *reinterpret_cast<void* const*>(primary + 0x40);
    }
    const char* secondary = *reinterpret_cast<const char* const*>(object + 0x10);
    if (secondary) {
        return *reinterpret_cast<void* const*>(secondary + 0x78);
    }
    return 0;
}
}   // namespace f4m_141d85da0

// @f4 0x141d85dd0
namespace f4m_141d85dd0 {
void** FUN_1418bd7f0(void* source);
void FUN_1418dc0c0(void* target, void* value);

// Hands the value FUN_1418bd7f0 finds for the source to the object's owner (+0x18) with FUN_1418dc0c0; answers whether
// there was an owner.
bool FUN_141d85dd0(const char* object, void* source)
{
    void* owner = *reinterpret_cast<void* const*>(object + 0x18);
    if (owner) {
        FUN_1418dc0c0(owner, *FUN_1418bd7f0(source));
        return true;
    }
    return false;
}
}   // namespace f4m_141d85dd0

// @f4 0x141d85e10
namespace f4m_141d85e10 {
void FUN_141d84090();

void FUN_141d85e10(void)
{
    FUN_141d84090();
    return;
}
}   // namespace f4m_141d85e10

// @f4 0x141d85e20
namespace f4m_141d85e20 {
void FUN_141d84cc0();

void FUN_141d85e20(void)
{
    FUN_141d84cc0();
    return;
}
}   // namespace f4m_141d85e20

// @f4 0x141d85e30
namespace f4m_141d85e30 {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void FUN_141d72770(unsigned __int64, void*);
void FUN_141d85e30(Obj* self, unsigned __int64 a) { FUN_141d72770(a, self->m_v); }
}   // namespace f4m_141d85e30
