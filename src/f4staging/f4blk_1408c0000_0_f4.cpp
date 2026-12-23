// src/f4staging/f4blk_1408c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1408c04f0
namespace f4m_1408c04f0 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// The read-lock policy of the engine's scoped lock guard.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The reserved position value (16 bytes per the entry size; its fields are not used here).
struct CombatPosition {
    uint64_t uiData0;  // 00 (placeholder: not used here)
    uint64_t uiData8;  // 08 (placeholder: not used here)
};

class CombatPositionMap {
public:
    enum POSITION {
        POSITION_0,  // value names are guesses
        POSITION_1,
        POSITION_COUNT
    };

    // The map key: the actor's handle and the position (field names are guesses).
    struct Key {
        Key(const BSPointerHandle<Actor>& ahActor, POSITION aePosition) : hActor(ahActor), ePosition(aePosition) {}

        bool operator==(const Key& aRhs) const
        {
            return hActor.uiHandle == aRhs.hActor.uiHandle && ePosition == aRhs.ePosition;
        }

        BSPointerHandle<Actor> hActor;  // 00
        POSITION ePosition;             // 04
    };

    // BSTHashMap<Key,CombatPosition,BSTDefaultScatterTable>: only what the lookup reads (names are guesses).
    struct Entry {
        Key key;               // 00
        CombatPosition value;  // 08
        Entry* pNext;          // 18
    };

    struct PositionTable {
        Entry* Find(const Key& aKey) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
            Entry* pFound = 0;
            if (pTable) {
                Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->key == aKey) {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pTerminator);
                }
            }
            return pFound;
        }

        uint64_t uiHashPolicy;      // 00 (placeholder: the empty hash policy base)
        uint32_t uiPad08;           // 08 (placeholder)
        uint32_t uiSize;            // 0C
        uint32_t uiFree;            // 10
        uint32_t uiLastFree;        // 14
        Entry* pTerminator;         // 18
        uint64_t uiAllocator;       // 20 (placeholder: the allocator's state)
        Entry* pTable;              // 28
    };

    bool HasReservedPosition(Actor* apActor, POSITION aePosition) const;

    uint64_t uiSingleton;           // 00 (placeholder: the BSTSingletonSDM base)
    PositionTable Map;              // 08
    mutable BSReadWriteLock Lock;   // 38
};

// src: PC_PDB_2019 0x1408c04f0
bool CombatPositionMap::HasReservedPosition(Actor* apActor, POSITION aePosition) const
{
    bool bResult = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
    if (aePosition < POSITION_COUNT) {
        bResult = Map.Find(Key(hactor, aePosition)) != 0;
    } else {
        for (unsigned int i = 0; i < POSITION_COUNT; ++i) {
            if (bResult)
                break;
            bResult = Map.Find(Key(hactor, (POSITION)i)) != 0;
        }
    }
    return bResult;
}
}   // namespace f4m_1408c04f0

// @f4 0x1408c08d0
namespace f4m_1408c08d0 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class Actor;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// The write-lock policy of the engine's scoped lock guard.  src: PC_PDB_2019 (BSAutoLockWriteLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The reserved position value (16 bytes per the entry size; its fields are not used here).
struct CombatPosition {
    uint64_t uiData0;  // 00 (placeholder: not used here)
    uint64_t uiData8;  // 08 (placeholder: not used here)
};

class CombatPositionMap {
public:
    enum POSITION {
        POSITION_0,  // value names are guesses
        POSITION_1,
        POSITION_COUNT
    };

    // The map key: the actor's handle and the position (field names are guesses).
    struct Key {
        Key(BSPointerHandle<Actor> ahActor, POSITION aePosition) : hActor(ahActor), ePosition(aePosition) {}

        bool operator==(const Key& aRhs) const
        {
            return hActor.uiHandle == aRhs.hActor.uiHandle && ePosition == aRhs.ePosition;
        }

        BSPointerHandle<Actor> hActor;  // 00
        POSITION ePosition;             // 04
    };

    // Entry layout for BSTHashMap<Key,CombatPosition,BSTDefaultScatterTable> (field names inferred).
    struct Entry {
        Key key;               // 00
        CombatPosition value;  // 08
        Entry* pNext;          // 18
    };

    struct PositionTable {
        __forceinline void Remove(const Key& aKey)
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
            if (!pTable)
                return;
            Entry* entry = &pTable[hash & (uiSize - 1)];
            if (!entry->pNext)
                return;
            Entry* previous = 0;
            while (!(entry->key == aKey)) {
                previous = entry;
                entry = entry->pNext;
                if (entry == pTerminator)
                    return;
            }
            Entry* next = entry->pNext;
            if (next == pTerminator) {
                if (previous)
                    previous->pNext = pTerminator;
                entry->pNext = 0;
            } else {
                entry->pNext = 0;
                memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                next->pNext = 0;
            }
            ++uiFree;
        }

        uint64_t tableState;        // 00 (opaque table state)
        char kernelTraits;          // 08 placeholder (scatter kernel traits; meaning unknown)
        uint32_t uiSize;            // 0C
        uint32_t uiFree;            // 10
        uint32_t uiLastFree;        // 14
        Entry* pTerminator;         // 18
        char allocatorState;        // 20 placeholder (allocator; meaning unknown)
        Entry* pTable;              // 28
    };

    void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);

    char singletonState;        // 00 placeholder (BSTSingletonSDM base)
    PositionTable Map;          // 08
    BSReadWriteLock Lock;       // 38
};

// src: PC_PDB_2019 0x1408c08d0
void CombatPositionMap::UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    if (aePosition < POSITION_COUNT) {
        Map.Remove(Key(ahActor, aePosition));
    } else {
        for (unsigned int i = 0; i < POSITION_COUNT; ++i)
            Map.Remove(Key(ahActor, static_cast<POSITION>(i)));
    }
}
}   // namespace f4m_1408c08d0
