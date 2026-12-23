// src/f4staging/f4blk_141090000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1410952d0
namespace f4m_1410952d0 {
extern void* DAT_145ad8390;
extern char DAT_1437c9a28[];

// BSSpinLock constructed out of line (FUN_141b10910).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 1)
struct Obj_1410952d0
{
    Obj_1410952d0* FUN_1410952d0();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t a1c;           // 0x1c
    const void* table;      // 0x20
    char pad28[8];
    uint64_t a30;           // 0x30
    BSSpinLock_FUN_141b10910 lock;  // 0x38
};
#pragma pack(pop)

Obj_1410952d0* Obj_1410952d0::FUN_1410952d0()
{
    DAT_145ad8390 = this;
    a14 = 0;
    a1c = 0;
    table = DAT_1437c9a28;
    a30 = 0;
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    return this;
}
}   // namespace f4m_1410952d0

// @f4 0x141095320
namespace f4m_141095320 {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct ClearedListOwner {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void FUN_141098380(void* list, void** removed, void* extra);   // takes from the list
void FUN_14109a7f0(void* list);                                // then finishes it
extern void* DAT_145ad8390;                                     // cleared afterwards

// src: the function's name is not known. Runs FUN_141098380 (into a local) and FUN_14109a7f0 on the +0x10 list, then clears
// DAT_145ad8390.
void FUN_141095320(ClearedListOwner* owner)
{
    void* list = owner->list;
    void* removed;
    FUN_141098380(list, &removed, 0);
    FUN_14109a7f0(list);
    DAT_145ad8390 = 0;
}
}   // namespace f4m_141095320

// @f4 0x141095a70
namespace f4m_141095a70 {
class Actor;

template <uint32_t Bits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) {
        this->handle = rhs.handle;
    }
};

class CombatTargetLocationAngle {
public:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

class CombatTargetReservation {
public:
    bool GetReservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiData, uint32_t auiInit);
}

class BSReadWriteLock {
public:
    uint32_t writerThread;
    volatile uint32_t lockValue;

    void LockForRead();
    void UnlockRead();
};

struct ReservationEntry {
    uint32_t key;
    CombatTargetReservation* value;
    ReservationEntry* next;
};

struct ReservationScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    ReservationEntry* sentinel;
    uint64_t unk20;
    ReservationEntry* entries;

    ReservationEntry* Find(uint32_t key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!entries) {
            return 0;
        }
        ReservationEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
};

class CombatTargetMap {
public:
    uint64_t unk00;
    ReservationScatterTable ReservationMap;
    mutable BSReadWriteLock Lock;

    bool GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    void Enter(BSReadWriteLock& lock) { pLock = &lock; pLock->LockForRead(); }
    void Leave() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x141095a70
bool CombatTargetMap::GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const {
    BSAutoReadLock autoLock;
    autoLock.Enter(Lock);

    bool result;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, auiTargetID, 0);
    ReservationEntry* found = 0;
    if (ReservationMap.entries) {
        ReservationEntry* entry = &ReservationMap.entries[hash & (ReservationMap.capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == auiTargetID) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ReservationMap.sentinel);
        }
    }
    CombatTargetReservation* reservation = 0;
    if (found) {
        reservation = found->value;
    }
    if (reservation) {
        result = reservation->GetReservedAngle(ahActor, arAngle);
    } else {
        result = false;
    }

    autoLock.Leave();
    return result;
}
}   // namespace f4m_141095a70

// @f4 0x141095ce0
namespace f4m_141095ce0 {
// addr: 0x141095ce0
// src: public symbol PC_PDB_2019 0x141095ce0
// CombatTargetMap::GetReservedTargetLocation(auiTargetID, ahActor)

class Actor_141095ce0;
class CombatTargetLocation_141095ce0;
class CombatTargetReservation_141095ce0;
class BSReadWriteLock_141095ce0;

template <int ID, int Version>
class BSUntypedPointerHandle_141095ce0
{
public:
    uint32_t iHandle;
};

template <class T>
class BSPointerHandle_141095ce0 : public BSUntypedPointerHandle_141095ce0<21, 5>
{
public:
    BSPointerHandle_141095ce0() throw() {}
    BSPointerHandle_141095ce0(const BSPointerHandle_141095ce0& other) throw() { iHandle = other.iHandle; }
};

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void FUN_141b10930(BSReadWriteLock_141095ce0* self) throw();
extern void FUN_141b10bf0(BSReadWriteLock_141095ce0* self) throw();
extern void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed) throw();
// CombatTargetReservation::GetReservedTargetLocation
extern CombatTargetLocation_141095ce0* FUN_141094ee0(const CombatTargetReservation_141095ce0* self, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) throw();

class BSReadWriteLock_141095ce0
{
public:
    void LockForRead() throw() { FUN_141b10930(this); }
    void UnlockRead() throw() { FUN_141b10bf0(this); }

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock_141095ce0
{
public:
    explicit BSAutoReadLock_141095ce0(BSReadWriteLock_141095ce0* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_141095ce0() throw() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_141095ce0* lock;
};

struct BSTTuple_141095ce0
{
    uint32_t key;                                   // 0x00
    CombatTargetReservation_141095ce0* value;       // 0x08
};

struct BSTScatterTableEntry_141095ce0 : public BSTTuple_141095ce0
{
    BSTScatterTableEntry_141095ce0* next;           // 0x10
};

struct BSTScatterTableIterator_141095ce0
{
    BSTScatterTableIterator_141095ce0(BSTScatterTableEntry_141095ce0* e) throw() : entry(e) {}
    bool operator!=(const BSTScatterTableIterator_141095ce0& rhs) const throw() { return entry != rhs.entry; }
    BSTScatterTableEntry_141095ce0* operator->() const throw() { return entry; }
    BSTScatterTableEntry_141095ce0* entry;
};

class CombatTargetMap_141095ce0
{
public:
    BSTScatterTableEntry_141095ce0* FindEntry(unsigned int key, uint32_t hash) const throw()
    {
        if (!entries)
            return 0;
        BSTScatterTableEntry_141095ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    CombatTargetLocation_141095ce0* FUN_141095ce0(unsigned int auiTargetID, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) const;

    char pad00[0x14];
    uint32_t capacity;                              // 0x14
    char pad18[8];
    BSTScatterTableEntry_141095ce0* sentinel;       // 0x20
    char pad28[8];
    BSTScatterTableEntry_141095ce0* entries;        // 0x30
    BSReadWriteLock_141095ce0 Lock;                 // 0x38
};

CombatTargetLocation_141095ce0* CombatTargetMap_141095ce0::FUN_141095ce0(unsigned int auiTargetID, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) const
{
    BSAutoReadLock_141095ce0 guard(const_cast<BSReadWriteLock_141095ce0*>(&Lock));
    uint32_t hash;
    FUN_141b107a0(hash, auiTargetID, 0);
    BSTScatterTableIterator_141095ce0 it(FindEntry(auiTargetID, hash));
    if (it != BSTScatterTableIterator_141095ce0(0) && it->value)
        return FUN_141094ee0(it->value, ahActor);
    return 0;
}
}   // namespace f4m_141095ce0
