// src/f4staging/f4blk_140e10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140e11000
namespace f4m_140e11000 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct RefStrObj {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefStr {
    void* str;
    RefStrObj* obj;
    ~RefStr() {
        RefStrObj* c = obj;
        if (c && _InterlockedDecrement(&c->refCount) == 0) {
            c->Release(1);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct ObjE11000 {
    uint8_t unk00[0xf8];
    InnerF8* innerF8;
};

struct ArgsE11000 {
    RefStr s;
    uint32_t id;
    uint32_t unk14;
    void* res;
    void* fn;
};

struct HandleE11000 {
    uint32_t id;
};

extern void DAT_140e16220();
extern void FUN_140dffd00(ObjE11000* self, RefStr* out, HandleE11000 a);
extern void* FUN_1403fe4f0(ObjE11000* self, HandleE11000 a);
extern uint32_t FUN_14013f710(RefStr* s, void* p);
extern void FUN_1402f7bf0(RefStr* dst, RefStr* src);
extern void FUN_140e179e0(void* sub58, ArgsE11000** ppArgs);

// src: PC_PDB_2019 0x140e11000
void* fn_140e11000(ObjE11000* self, HandleE11000 a) {
    RefStr s1;
    FUN_140dffd00(self, &s1, a);
    void* p = FUN_1403fe4f0(self, a);
    uint32_t id = FUN_14013f710(&s1, p);
    ArgsE11000 args;
    FUN_1402f7bf0(&args.s, &s1);
    InnerF8* inner = self->innerF8;
    args.id = id;
    args.res = 0;
    args.fn = (void*)&DAT_140e16220;
    if (inner) {
        ArgsE11000* pArgs = &args;
        ScopedReadLock guard(&inner->lock78);
        FUN_140e179e0(inner->sub58, &pArgs);
    }
    return args.res;
}
}   // namespace f4m_140e11000

// @f4 0x140e11630
namespace f4m_140e11630 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's current work context

// Sets the thread's work context for the scope and puts the previous one back after.
class ScopedThreadContext
{
public:
    explicit ScopedThreadContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
        CS_RIGHT_HAND = 1,
        CS_OTHER = 2,
        CS_INSTANT = 3,
        CS_COUNT = 4
    };
}

class Actor;

// src: PC_PDB_2019 (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
};

// src: PC_PDB_2019 (ActorMagicCaster, 0x100 bytes)
class ActorMagicCaster : public MagicCaster
{
public:
    ActorMagicCaster(Actor* apActor, MagicSystem::CastingSource aeSource);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cData08[0x100 - 8];
};

// src: PC_PDB_2019 (Actor: its magic casters by casting source at 0x3c8)
class Actor
{
public:
    virtual ~Actor();
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);

    char cData08[0x3c8 - 8];
    MagicCaster* pMagicCastersA[MagicSystem::CS_COUNT];   // 0x3c8 (ActorMagicCaster objects)
};

// The actor's caster for the casting source, made on first use.
// src: PC_PDB_2019 0x140e11630
MagicCaster* Actor::GetMagicCaster(MagicSystem::CastingSource aeSource)
{
    ScopedThreadContext kContext(0x5c);
    MagicCaster* pCaster;
    if (aeSource != MagicSystem::CS_COUNT)
    {
        pCaster = pMagicCastersA[aeSource];
        if (!pCaster)
        {
            pCaster = new ActorMagicCaster(this, aeSource);
            pMagicCastersA[aeSource] = pCaster;
        }
    }
    else
        pCaster = pMagicCastersA[0];
    return pCaster;
}
}   // namespace f4m_140e11630

// @f4 0x140e11750
namespace f4m_140e11750 {
// addr: 0x140e11750
// src: public symbol Actor::ClearMagicCasters, PC_PDB_2019 0x140e11750

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140e11750 {
public:
    explicit ScopedMemoryContext_140e11750(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_140e11750() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class MagicCaster_140e11750 {
public:
    virtual ~MagicCaster_140e11750();
};

class Actor_140e11750 {
public:
    void FUN_140e11750();

    char pad000[0x3c8];
    MagicCaster_140e11750* pMagicCasters[4];
};

// Actor::ClearMagicCasters
void Actor_140e11750::FUN_140e11750() {
    ScopedMemoryContext_140e11750 memoryContext(0x5c);
    for (int i = 0; i < 4; ++i) {
        if (pMagicCasters[i]) {
            delete pMagicCasters[i];
            pMagicCasters[i] = nullptr;
        }
    }
}
}   // namespace f4m_140e11750

// @f4 0x140e11810
namespace f4m_140e11810 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class SpellItem;

// One power the actor can cast, in a singly linked list.
struct CastPowerItem {
    SpellItem* pPower;
    unsigned char unknown8[0x8];
    CastPowerItem* pNext;   // 0x10
};

class Actor {
public:
    void RemoveCastPower(SpellItem* apPower);

    unsigned char unknown0[0x408];
    CastPowerItem* pCastPowerItems;   // 0x408
};

// src: PC_PDB_2019 0x140e11810
// Takes apPower out of the actor's castable powers and frees its list item (memory context 92).
void Actor::RemoveCastPower(SpellItem* apPower)
{
    MemoryContextScope kContext(92);
    CastPowerItem* pPrevious = 0;
    for (CastPowerItem* pItem = pCastPowerItems; pItem; pItem = pItem->pNext)
    {
        if (pItem->pPower == apPower)
        {
            if (pPrevious)
                pPrevious->pNext = pItem->pNext;
            else
                pCastPowerItems = pItem->pNext;
            MemoryManager::Instance().Deallocate(pItem, false);
            return;
        }
        pPrevious = pItem;
    }
}
}   // namespace f4m_140e11810

// @f4 0x140e11ac0
namespace f4m_140e11ac0 {
// src: PC_PDB_2019 0x140e11ac0

// Scoped override of the thread's allocation context while the power is added.
struct ContextGuard {
    uint32_t old;
    ContextGuard() : old(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5c; }
    ~ContextGuard() { DAT_146a8c9c0 = old; }
};

class SpellItem;

// An entry in the actor's active cast-power list.
struct CastPowerItem {
    SpellItem* pPower;
    float fTimeRemaining;
    CastPowerItem* pNext;
};

class Actor;

class MemoryManager {
    friend class Actor;
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aClear);
protected:
    static void UpdateInitState(char* aBuffer, unsigned int* aFence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class Actor {
protected:
    void AddCastPower(SpellItem* apPower, float afTimeRemaining);

    char padding[0x408];
    CastPowerItem* pCastPowerItems;
};

void Actor::AddCastPower(SpellItem* apPower, float afTimeRemaining)
{
    ContextGuard guard;

    if (apPower)
    {
        bool found = false;
        for (CastPowerItem* item = pCastPowerItems; item; item = item->pNext)
        {
            if (found)
                break;
            found = (item->pPower == apPower);
        }

        if (!found)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

            CastPowerItem* added = static_cast<CastPowerItem*>(DAT_1438cc980.Allocate(0x18, 0, false));
            CastPowerItem* entry = nullptr;
            if (added)
            {
                entry = added;
                entry->pPower = nullptr;
                entry->fTimeRemaining = 0.0f;
                entry->pNext = nullptr;
            }
            else
                entry = added;
            entry->fTimeRemaining = afTimeRemaining;
            entry->pPower = apPower;
            entry->pNext = pCastPowerItems;
            pCastPowerItems = entry;
        }
    }
}
}   // namespace f4m_140e11ac0
