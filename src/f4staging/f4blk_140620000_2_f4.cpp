// src/f4staging/f4blk_140620000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406221e0
namespace f4m_1406221e0 {
// src: RTTI (class key)
class TESNPC;
// src: RTTI (class key)
class TESTopicInfo;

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

// One slot of the speaker hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpeakerEntry {
    const TESTopicInfo* key;
    TESNPC* value;
    SpeakerEntry* next;
};

// A hash table from topic info to speaker.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpeakerMap {
    SpeakerEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpeakerEntry* entry = &entries[hash & (capacity - 1)];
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
    SpeakerEntry* sentinel;
    uint64_t pad20;
    SpeakerEntry* entries;
};

// The speaker of each topic info.  src: reasoned (read by GetSpeaker)
extern SpeakerMap DAT_143717ac8;
// The lock of the speaker table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db510;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    TESNPC* GetSpeaker() const;
};

// The actor base that speaks this topic info, or none.  src: modding community (Buffout 4 PDB)
TESNPC* TESTopicInfo::GetSpeaker() const
{
    BSAutoReadLock locker(DAT_1459db510);
    TESNPC* result = 0;
    SpeakerEntry* entry = DAT_143717ac8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1406221e0

// @f4 0x140622400
namespace f4m_140622400 {
// src: RTTI (class key)
class TESTopicInfo;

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

// One slot of the greet-distance hash table.  src: reasoned (key, value, next: 24 bytes)
struct GreetDistanceEntry {
    const TESTopicInfo* key;
    uint32_t value;
    GreetDistanceEntry* next;
};

// A hash table from topic info to greet distance.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct GreetDistanceMap {
    GreetDistanceEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        GreetDistanceEntry* entry = &entries[hash & (capacity - 1)];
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
    GreetDistanceEntry* sentinel;
    uint64_t pad20;
    GreetDistanceEntry* entries;
};

// The greet distance of each topic info.  src: reasoned (read by GetGreetDistance)
extern GreetDistanceMap DAT_143717b28;
// The lock of the greet distance table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db510;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetGreetDistance() const;
};

// The greet distance of this topic info.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetGreetDistance() const
{
    BSAutoReadLock locker(DAT_1459db510);
    uint32_t result = 0;
    GreetDistanceEntry* entry = DAT_143717b28.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140622400
