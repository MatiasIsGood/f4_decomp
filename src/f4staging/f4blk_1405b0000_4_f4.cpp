// src/f4staging/f4blk_1405b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405b4000
namespace f4m_1405b4000 {
// src: RTTI (class key)
class Actor;
// src: RTTI (class key)
class TESNPC;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void FUN_141b10930();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void FUN_141b10bf0();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.FUN_141b10930(); }
    ~BSAutoReadLock() { lock.FUN_141b10bf0(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the unique-actor hash table.  src: reasoned (key, value, next: 24 bytes)
struct UniqueActorEntry {
    const TESNPC* key;
    Actor* value;
    UniqueActorEntry* next;
};

// A hash table from actor base to its unique actor.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct UniqueActorMap {
    UniqueActorEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        UniqueActorEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    UniqueActorEntry* sentinel;
    uint64_t pad20;
    UniqueActorEntry* entries;
};

// The actor of each unique actor base.  src: reasoned (read by GetUniqueActor)
extern UniqueActorMap DAT_1437154a0;
// The lock of the unique actor table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459dae90;

// An actor base.  src: RTTI
class TESNPC {
public:
    static Actor* GetUniqueActor(TESNPC* npc);
};

// The one actor made from a unique actor base, or none.  src: modding community (Buffout 4 PDB)
Actor* TESNPC::GetUniqueActor(TESNPC* npc)
{
    Actor* result = 0;
    if (npc) {
        BSAutoReadLock locker(DAT_1459dae90);
        UniqueActorEntry* entry = DAT_1437154a0.Find(npc);
        if (entry) {
            result = entry->value;
        }
    }
    return result;
}
}   // namespace f4m_1405b4000
