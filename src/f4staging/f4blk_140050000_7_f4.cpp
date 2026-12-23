// src/f4staging/f4blk_140050000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140057080
namespace f4m_140057080 {
struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();
};

// Holds a read lock for the scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock() {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

struct ExtraEntry;
struct ExtraPart;
struct ExtraOwner;

struct ExtraList {
    uint64_t unk00;
    uint8_t data[0x18];
    BSReadWriteLock lock;
};

ExtraEntry* FUN_140080680(void* data, uint8_t type);
ExtraPart* FUN_140044b40(ExtraEntry* entry, uint32_t kind);
uint32_t FUN_1400590e0(ExtraPart* part, ExtraOwner* owner);
void FUN_140044cb0(ExtraOwner* owner, ExtraPart* part);

struct ExtraOwner {
    uint32_t FUN_140057080();

    uint8_t unk00[0x100];
    ExtraList* extra;
};

// Applies the owner's type-0x16 extra data, or returns 5 when there is none.
uint32_t ExtraOwner::FUN_140057080() {
    ExtraList* list = extra;
    ExtraEntry* entry;
    {
        BSAutoReadLock guard(&list->lock);
        entry = FUN_140080680(list->data, 0x16);
    }
    if (entry) {
        ExtraPart* part = FUN_140044b40(entry, 2);
        if (part) {
            uint32_t result = FUN_1400590e0(part, this);
            FUN_140044cb0(this, part);
            return result;
        }
    }
    return 5;
}
}   // namespace f4m_140057080

// @f4 0x140057120
namespace f4m_140057120 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0057120 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* FUN_140080680(void* sub, uint8_t key);
extern void* FUN_140044b40(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140057120
bool fn_140057120(Obj0057120* self) {
    Inner100* inner = self->inner100;
    void* s = nullptr;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x16);
    }
    if (e) {
        s = FUN_140044b40(e, 2);
    }
    return s != nullptr;
}
}   // namespace f4m_140057120

// @f4 0x140057380
namespace f4m_140057380 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Sub30 {
    uint8_t unk00[0x30];
    uint8_t b30;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0057380 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* FUN_140080680(void* sub, uint8_t key);
extern Sub30* FUN_140044b40(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140057380
bool fn_140057380(Obj0057380* self) {
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x16);
    }
    if (e) {
        Sub30* s = FUN_140044b40(e, 2);
        if (s && s->b30 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140057380

// @f4 0x1400578f0
namespace f4m_1400578f0 {
class hknpSurfaceVelocity;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x140fd08f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    hknpBSWorld* FUN_141d7f880() const;   // AccessWorld
};

namespace BGSConveyorBelt
{
    class ConveyorBelt
    {
    public:
        void SetSurfaceVelocity(hknpBSWorld& arWorld, const bhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVelocity);

        uint8_t pad00[0x10];
        hknpSurfaceVelocity* pSurfaceVelocity;   // 10
        uint8_t pad18[0x30 - 0x18];
        bool bEnabled;                           // 30
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

// Stand-in for <lambda_35216c8d724d3d94cbef3f88da84fd32> (BGSConveyorBelt.cpp): captures the belt; visits each collision object.
struct ApplySurfaceVelocityLambda
{
    BSVisit::BSVisitControl FUN_1400578f0(bhkNPCollisionObject* apColObj) const;

    BGSConveyorBelt::ConveyorBelt* pBelt;
};

// src: PC_PDB_2019 0x1400578f0 (<lambda_35216c8d724d3d94cbef3f88da84fd32>::operator())
BSVisit::BSVisitControl ApplySurfaceVelocityLambda::FUN_1400578f0(bhkNPCollisionObject* apColObj) const
{
    bhkWorldLock lock(apColObj->FUN_141d7f880(), bhkWorldLock::kWrite);
    if (hknpBSWorld* pWorld = apColObj->FUN_141d7f880())
    {
        if (pBelt->bEnabled)
            pBelt->SetSurfaceVelocity(*pWorld, *apColObj, pBelt->pSurfaceVelocity);
        else
            pBelt->SetSurfaceVelocity(*pWorld, *apColObj, 0);
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1400578f0

// @f4 0x1400579b0
namespace f4m_1400579b0 {
struct BSReadWriteLock_1400579b0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1400579b0
{
    explicit BSAutoWriteLock_1400579b0(BSReadWriteLock_1400579b0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1400579b0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1400579b0* lock;
};

struct Result_1400579b0;

struct Table_1400579b0
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_1400579b0 lock;     // 0x20
};

struct Found_1400579b0;
Found_1400579b0* FUN_140080680(void* entries, uint8_t kind);
Result_1400579b0* FUN_140044b40(Found_1400579b0* found, int arg);

struct Owner_1400579b0
{
    char pad00[0x100];
    Table_1400579b0* table;     // 0x100

    Result_1400579b0* FUN_1400579b0();
};

Result_1400579b0* Owner_1400579b0::FUN_1400579b0()
{
    Table_1400579b0* t = table;
    Found_1400579b0* found;
    {
        BSAutoWriteLock_1400579b0 guard(&t->lock);
        found = FUN_140080680(t->entries, 0x16);
    }
    if (found)
        return FUN_140044b40(found, 2);
    return 0;
}
}   // namespace f4m_1400579b0
