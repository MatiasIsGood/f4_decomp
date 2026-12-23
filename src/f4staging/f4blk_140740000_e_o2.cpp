// src/f4staging/f4blk_140740000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14074ec50
namespace f4m_14074ec50 {
class TESFile;
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;   // 0x00
};

class NavMeshInfo : public BSNavmeshInfo {
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    volatile uint32_t lockValue;
};

// Read lock held through a pointer (released only when set).
struct ReadLockScope {
    BSReadWriteLock* lock;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* unk08;
    void* unk10;
    void* unk18;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID) = 0;

    void* unk08;
};

class PrecomputedNavmeshInfoPathMap {
public:
    virtual ~PrecomputedNavmeshInfoPathMap();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

struct NavInfoEntry {
    uint32_t key;          // 0x00
    NavMeshInfo* value;    // 0x08
    NavInfoEntry* next;    // 0x10
};

struct NavInfoIterator {
    NavInfoEntry* entry;

    NavInfoIterator(NavInfoEntry* found) : entry(found) {}
};

// BSTHashMap<unsigned int, NavMeshInfo*> (scatter table).
struct NavInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;        // 0x0C
    uint32_t free;            // 0x10
    uint32_t lastFree;        // 0x14
    NavInfoEntry* sentinel;   // 0x18
    uint64_t unk20;
    NavInfoEntry* entries;    // 0x28

    NavInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        NavInfoEntry* found = 0;
        if (entries) {
            NavInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavInfoIterator(found);
    }
};

// BSTArray<BSNavmeshInfo*>.
struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*> (scatter table).
struct CKNavmeshInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;   // 0x0C
    uint32_t free;       // 0x10
    uint32_t lastFree;   // 0x14
    void* sentinel;      // 0x18
    uint64_t unk20;
    void* entries;       // 0x28
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID);

    bool bUpdateAll;               // 0x78
    NavmeshInfoArray StaleNavmeshInfos;   // 0x80
    NavInfoHashMap InfoMap;        // 0x98
    CKNavmeshInfoHashMap CKNavMeshInfoMap;   // 0xC8
    BSReadWriteLock MapLock;       // 0xF8
    bool bInit;                    // 0x100
};

// src: PC_PDB_2019 0x14074ec50
// Looks up the navmesh info for an id from this form's file (the id is fixed up by the file's compile index).
BSNavmeshInfo* NavMeshInfoMap::GetNavMeshInfoFixID(unsigned int auiNavMeshID)
{
    ReadLockScope scope = { &MapLock };
    scope.lock->LockForRead();
    uint32_t iID = auiNavMeshID;
    TESForm::AddCompileIndex(iID, GetFile(-1));
    BSNavmeshInfo* result = 0;
    NavInfoIterator it = InfoMap.Find(iID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->UnlockRead();
    return result;
}
}   // namespace f4m_14074ec50

// @f4 0x14074ed20
namespace f4m_14074ed20 {
class NavMeshInfo;

struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
    void FUN_141b10930();
    void FUN_141b10bf0();
};

void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct NavMeshInfoEntry {
    uint32_t key;
    NavMeshInfo* value;
    NavMeshInfoEntry* next;
};

struct NavMeshInfoIterator {
    NavMeshInfoEntry* entry;
    NavMeshInfoIterator(NavMeshInfoEntry* e) : entry(e) {}
};

struct NavMeshInfoTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    NavMeshInfoEntry* sentinel;
    uint64_t unk18;
    NavMeshInfoEntry* entries;

    NavMeshInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        FUN_141b107a0(crc, key, 0);
        NavMeshInfoEntry* found = 0;
        if (entries) {
            NavMeshInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavMeshInfoIterator(found);
    }
};

struct ReadLockScope {
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    NavMeshInfoTable infoMap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    BSReadWriteLock lock;
    NavMeshInfo* FUN_14074ed20(uint32_t formID);
};

// Looks up the navmesh info registered for a form id under the map's read lock.
NavMeshInfo* NavMeshInfoMap::FUN_14074ed20(uint32_t formID)
{
    ReadLockScope scope = { &lock };
    scope.lock->FUN_141b10930();
    NavMeshInfo* result = 0;
    NavMeshInfoIterator it = infoMap.Find(formID);
    if (it.entry)
        result = it.entry->value;
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
    return result;
}
}   // namespace f4m_14074ed20

// @f4 0x14074ede0
namespace f4m_14074ede0 {
// Key-to-value map (contents opaque here).
struct HandleMap
{
    uint8_t data[0x58];
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
bool FUN_140753a40(HandleMap* map, const uint32_t* key, void* result) throw();

// Holds a spin lock for the lifetime of the scope.
struct BSAutoLock
{
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* lockToHold) : lock(lockToHold) { FUN_141b10930(lock); }
    ~BSAutoLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// Map guarded by a spin lock.
struct LockedMapOwner
{
    uint8_t pad00[0xa0];
    HandleMap map;      // 0xa0
    BSSpinLock lock;    // 0xf8

    bool FUN_14074ede0(uint32_t key, void* result);
};

// Looks up key under the lock.
bool LockedMapOwner::FUN_14074ede0(uint32_t key, void* result)
{
    BSAutoLock locker(&lock);
    return FUN_140753a40(&map, &key, result);
}
}   // namespace f4m_14074ede0
