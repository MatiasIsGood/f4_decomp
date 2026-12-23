// src/f4staging/f4blk_1411d0000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include <intrin.h>

// @f4 0x1411ded10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411ded10 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSAutoReadLock: LockForRead in the constructor, null-tested UnlockRead at the end)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted, 0xb0 bytes; only the count is used here)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: map (BSTSmallArrayHeapAllocatorCore: the size word, high bit set while the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize;   // 0x00
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the core, then the heap pointer or the local buffer)
template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(Buffer.cLocal) : Buffer.pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    } Buffer;   // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }
    void Clear(bool abFreeMemory = true)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

class BSActorPathingMessage;

// The actor's pathing message queue: the count, then the messages (the layout its kept destructor 0x14000da30 shows).
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > MessagesA;   // 0x08 (src: reasoned name)
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
    typedef typename Table::Entry Entry;

    // the verified one-exit lookup (as in the matched 0x14133c7c0)
    bool GetAt(const Key& akKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
        Entry* pFound = 0;
        if (kTable.pEntries)
        {
            Entry* pEntry = &kTable.pEntries[uiHash & (kTable.uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != kTable.pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    void* pPad00;
    Table kTable;   // 0x08
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table> >
{
};

class CombatPath;

// src: PC_PDB_2019 (CombatPathManager, 0x40 bytes: the singleton base, PathMap at 0x08, Lock at 0x38)
class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (CombatPathManager::QueuedPathData)
    struct QueuedPathData
    {
        BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spPath;
    };

    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPath);

    BSTHashMap<const CombatPath*, QueuedPathData, BSTDefaultScatterTable> PathMap;   // 0x08
    BSReadWriteLock Lock;                                                           // 0x38
};

// src: PC_PDB_2019 0x1411ded10
bool CombatPathManager::GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPath)
{
    bool bResult = false;
    QueuedPathData pathData;
    bool bFound;
    {
        BSAutoReadLock kLock(&Lock);
        bFound = PathMap.GetAt(apPath, pathData);
    }
    if (bFound)
    {
        arspRequest = pathData.spRequest;
        arspPath = pathData.spPath;
        bResult = arspPath != 0;
    }
    return bResult;
}
}   // namespace f4m_1411ded10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
