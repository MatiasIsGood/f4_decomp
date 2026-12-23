// src/f4staging/f4blk_140620000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140621840
namespace f4m_140621840 {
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

// One slot of the forced-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct ForcedAliasEntry {
    const TESTopicInfo* key;
    uint32_t value;
    ForcedAliasEntry* next;
};

// A hash table from topic info to forced alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ForcedAliasMap {
    ForcedAliasEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ForcedAliasEntry* entry = &entries[hash & (capacity - 1)];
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
    ForcedAliasEntry* sentinel;
    uint64_t pad20;
    ForcedAliasEntry* entries;
};

// The forced alias of each topic info.  src: reasoned (read by GetForcedAlias)
extern ForcedAliasMap DAT_143717c18;
// The lock of the forced alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db510;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetForcedAlias() const;
};

// The forced alias of this topic info, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetForcedAlias() const
{
    BSAutoReadLock locker(DAT_1459db510);
    uint32_t result = 0xFFFFFFFF;
    ForcedAliasEntry* entry = DAT_143717c18.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140621840

// @f4 0x140621a60
namespace f4m_140621a60 {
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

// One slot of the challenge-level hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChallengeLevelEntry {
    const TESTopicInfo* key;
    uint32_t value;
    ChallengeLevelEntry* next;
};

// A hash table from topic info to challenge level.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChallengeLevelMap {
    ChallengeLevelEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChallengeLevelEntry* entry = &entries[hash & (capacity - 1)];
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
    ChallengeLevelEntry* sentinel;
    uint64_t pad20;
    ChallengeLevelEntry* entries;
};

// The challenge level of each topic info.  src: reasoned (read by GetChallengeLevel)
extern ChallengeLevelMap DAT_143717c48;
// The lock of the challenge level table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db510;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetChallengeLevel() const;
};

// The challenge level of this topic info.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetChallengeLevel() const
{
    BSAutoReadLock locker(DAT_1459db510);
    uint32_t result = 0;
    ChallengeLevelEntry* entry = DAT_143717c48.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140621a60

// @f4 0x140621cb0
namespace f4m_140621cb0 {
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

// One slot of the success-level hash table.  src: reasoned (key, value, next: 24 bytes)
struct SuccessLevelEntry {
    const TESTopicInfo* key;
    uint32_t value;
    SuccessLevelEntry* next;
};

// A hash table from topic info to success level.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SuccessLevelMap {
    SuccessLevelEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SuccessLevelEntry* entry = &entries[hash & (capacity - 1)];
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
    SuccessLevelEntry* sentinel;
    uint64_t pad20;
    SuccessLevelEntry* entries;
};

// The success level of each topic info.  src: reasoned (read by GetSuccessLevel)
extern SuccessLevelMap DAT_143717b88;
// The lock of the success level table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459db510;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetSuccessLevel() const;
};

// The success level of this topic info, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetSuccessLevel() const
{
    BSAutoReadLock locker(DAT_1459db510);
    uint32_t result = 0xFFFFFFFF;
    SuccessLevelEntry* entry = DAT_143717b88.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140621cb0

// @f4 0x140621f00
namespace f4m_140621f00 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);

private:
    const char* data;
};

class BGSLocalizedString {
public:
    BGSLocalizedString();
    const char* QString() const;

private:
    BSFixedStringCS data;
};

class TESTopicInfo {
public:
    const char* GetPrompt() const;
    TESTopicInfo* GetParentInfoGroup() const;
};

struct PromptEntry {
    const TESTopicInfo* info;
    BGSLocalizedString prompt;
    const PromptEntry* next;
};

extern BSReadWriteLock DAT_1459db510;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

struct PromptMap {
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const PromptEntry* sentinel;
    void* allocatorState;
    const PromptEntry* entries;

    const PromptEntry* Find(const PromptEntry* storage, unsigned int crc, const TESTopicInfo* const& info) const {
        const PromptEntry* match = nullptr;
        if (storage) {
            const PromptEntry* entry = storage + ((capacity - 1) & crc);
            if (entry && entry->next) {
                do {
                    if (entry->info == info) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }

    bool GetAt(const TESTopicInfo* const& info, BGSLocalizedString& prompt) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(info), 0);
        const PromptEntry* storage = entries;
        const PromptEntry* entry = Find(storage, crc, info);
        const bool found = entry != nullptr;
        if (found)
            prompt = entry->prompt;
        return found;
    }
};

extern PromptMap DAT_143717aa0;

// src: PC_PDB_2019 0x140621f00
const char* TESTopicInfo::GetPrompt() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(DAT_1459db510);
    const char* retval = "";
    BGSLocalizedString prompt;
    if (DAT_143717aa0.GetAt(this, prompt)) {
        retval = prompt.QString();
    } else if (TESTopicInfo* parent = GetParentInfoGroup()) {
        retval = parent->GetPrompt();
    }
    return retval;
}
}   // namespace f4m_140621f00
