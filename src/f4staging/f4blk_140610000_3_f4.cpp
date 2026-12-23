// src/f4staging/f4blk_140610000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140613180
namespace f4m_140613180 {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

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

// One slot of the camera-location-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct CameraLocationAliasEntry {
    const TESResponse* key;
    uint32_t value;
    CameraLocationAliasEntry* next;
};

// A hash table from response to camera location alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CameraLocationAliasMap {
    CameraLocationAliasEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CameraLocationAliasEntry* entry = &entries[hash & (capacity - 1)];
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
    CameraLocationAliasEntry* sentinel;
    uint64_t pad20;
    CameraLocationAliasEntry* entries;
};

// The camera location alias of each response.  src: reasoned (read by GetCameraLocationAlias)
extern CameraLocationAliasMap DAT_1437162d8;
// The lock of the camera location alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db438;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    uint32_t GetCameraLocationAlias() const;
};

// The camera location alias of this response, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESResponse::GetCameraLocationAlias() const
{
    BSAutoReadLock locker(DAT_1459db438);
    uint32_t result = 0xFFFFFFFF;
    CameraLocationAliasEntry* entry = DAT_1437162d8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140613180

// @f4 0x1406133a0
namespace f4m_1406133a0 {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse;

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

// One slot of the stop-on-scene-end hash table.  src: reasoned (key, value, next: 24 bytes)
struct StopOnSceneEndEntry {
    const TESResponse* key;
    bool value;
    StopOnSceneEndEntry* next;
};

// A hash table from response to stop on scene end.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct StopOnSceneEndMap {
    StopOnSceneEndEntry* Find(const TESResponse* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        StopOnSceneEndEntry* entry = &entries[hash & (capacity - 1)];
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
    StopOnSceneEndEntry* sentinel;
    uint64_t pad20;
    StopOnSceneEndEntry* entries;
};

// The stop on scene end of each response.  src: reasoned (read by GetStopOnSceneEnd)
extern StopOnSceneEndMap DAT_143716278;
// The lock of the stop on scene end table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db428;

// One line of dialogue.  src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class TESResponse {
public:
    bool GetStopOnSceneEnd() const;
};

// The stop on scene end of this response.  src: modding community (Buffout 4 PDB)
bool TESResponse::GetStopOnSceneEnd() const
{
    BSAutoReadLock locker(DAT_1459db428);
    bool result = false;
    StopOnSceneEndEntry* entry = DAT_143716278.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1406133a0
