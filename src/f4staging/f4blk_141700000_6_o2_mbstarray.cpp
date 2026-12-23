// src/f4staging/f4blk_141700000_6_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <new>
#include <utility>

// @f4 0x1417061f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1417061f0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() throw() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};

class hkLoader : public hkReferencedObject {
public:
    virtual ~hkLoader();
    virtual void* load(void*, void*);
    virtual void* load(void*, void*, void*);
    virtual void* load(void*, void*, void*, void*);
    virtual void* load(const char*);
    virtual void* load(const char*, void*);
    virtual void* load(const char*, void*, void*);
    virtual void* load(const char*, void*, void*, void*);
    virtual void* load(int, int);

    void* m_loadedDataPtr;
    int32_t m_loadedDataSize;
    int32_t m_loadedDataCapacity;
};

namespace BSResource {

struct EntryBase {
    uint64_t uiFlags;
    uint64_t uiID;
    uint64_t uiHash;
    uint64_t uiUserData;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry) throw();
};

template <class T>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class Args>
class Entry : public EntryBase {
public:
    T pData;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry) throw();

    EntryT* pHead;
    EntryT* pTail;
    uint64_t uiCount;
};

template <class EntryT, class DBT>
class RHandleType {
public:
    RHandleType() : pEntry(0) {}
    RHandleType(RHandleType&& arOther) throw()
    {
        EntryT* pMoved = arOther.pEntry;
        arOther.pEntry = 0;
        pEntry = pMoved;
    }
    ~RHandleType() throw();

    EntryT* pEntry;
};

} // namespace BSResource

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void EnsureSpace(uint32_t auiExtra)
    {
        if (size + auiExtra > capacity) {
            SetAllocSize(size + auiExtra);
        }
    }

    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), capacity, auiAllocSize, sizeof(T));
    }

    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu) {
            T* pSlot = &static_cast<T*>(data)[uiIndex];
            if (pSlot) {
                new (pSlot) T(std::move(arItem));
            }
        }
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, capacity, sizeof(T));
    }
};

namespace BShkbHkxDB {

struct DBTraits {};

typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;
typedef BSTArray<HandleType, BSTArrayHeapAllocator> HandleArray;

class ProjectDBData;

class hkxDBData : public hkLoader, public BSAnimationDBData {
public:
    virtual ProjectDBData* QProjectData() throw();
};

class ProjectDBData : public hkxDBData {
public:
    bool BeginPopulateHandles(HandleArray*& arphandleA) throw();
    void EndPopulateHandles() throw();
};

} // namespace BShkbHkxDB

namespace BSResource {

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    static void Release(BShkbHkxDB::EntryType* apEntry);

    uint64_t aStorage[0x44E0];
    EntryQueue<BShkbHkxDB::EntryType> aReleaseQueues[32];
    volatile uint32_t uiReleaseQueueIndex;
};

} // namespace BSResource

extern BShkbHkxDB::DBType* DAT_1438ccfd0;

namespace BSResource {

inline void EntryDB<BShkbHkxDB::DBTraits>::Release(BShkbHkxDB::EntryType* apEntry) throw()
{
    EntryDB* pDB = DAT_1438ccfd0;
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
        uint32_t uiSlot = pDB->uiReleaseQueueIndex + 31u;
        pDB->aReleaseQueues[static_cast<size_t>(uiSlot) & 31u].Push(apEntry);
    }
}

template <class EntryT, class DBT>
inline RHandleType<EntryT, DBT>::~RHandleType() throw()
{
    if (pEntry) {
        EntryT* p = pEntry;
        DBT::Release(p);
    }
}

} // namespace BSResource

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual ~hkbAssetLoader() {}
};

class BSTObjectArenaScrapAlloc {
public:
    ScrapHeap* pScrapHeap;
};

extern "C" void FUN_14170bf90(void* apArena) throw();

template <class T, class Alloc, uint32_t PageCount>
class BSTObjectArena {
public:
    struct Page {
        T aItems[PageCount];
        Page* pNext;
    };

    struct iterator {
        T* pCur;
        Page* pPage;

        iterator(T* apCur, Page* apPage)
            : pCur(apCur)
            , pPage(apPage)
        {
        }

        bool operator!=(const iterator& arRhs) const
        {
            return pCur != arRhs.pCur;
        }

        T& operator*() const
        {
            return *pCur;
        }

        T* operator->() const
        {
            return pCur;
        }

        iterator& operator++()
        {
            ++pCur;
            if (pCur >= &pPage->aItems[PageCount]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCur = pPage->aItems;
                }
            }
            return *this;
        }
    };

    ~BSTObjectArena() throw()
    {
        FUN_14170bf90(this);
    }

    iterator begin()
    {
        return pFront == pEnd ? end() : iterator(pHead ? pFront : 0, pHead);
    }

    iterator end()
    {
        T* p = pEnd;
        if (pTail && p >= &pTail->aItems[PageCount]) {
            if (pTail->pNext) {
                p = pTail->pNext->aItems;
            }
        }
        return iterator(p, 0);
    }

    Alloc kAlloc;
    Page* pHead;
    Page** ppTailNext;
    Page* pTail;
    Page* pFreeList;
    T* pEnd;
    T* pFront;
    uint32_t uiSize;
};

namespace {

class BSResourceAssetLoader : public hkbAssetLoader {
public:
    struct Entry {
        void* pAsset;
        BShkbHkxDB::HandleType kHandle;
    };

    virtual ~BSResourceAssetLoader();

    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32> kLoadedAssets;
    MemoryManager::AutoScrapBuffer kScrapBuffer;
    Entry* pLastLoadedEntry;
    BShkbHkxDB::HandleType kProjectHandle;
    BShkbHkxDB::HandleArray* pHandleArray;
    bool bPopulateHandles;
};

// src: PC_PDB_2019 0x1417061f0
BSResourceAssetLoader::~BSResourceAssetLoader() throw()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(115), false, 0, 0);

    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32>::iterator kIter = kLoadedAssets.begin();
    BSTObjectArena<Entry, BSTObjectArenaScrapAlloc, 32>::iterator kEnd = kLoadedAssets.end();

    BShkbHkxDB::HandleArray* phandleA = pHandleArray;
    BShkbHkxDB::ProjectDBData* pProjectData = 0;
    if (!phandleA) {
        if (kProjectHandle.pEntry && kProjectHandle.pEntry->pData && bPopulateHandles) {
            pProjectData = static_cast<BShkbHkxDB::hkxDBData*>(kProjectHandle.pEntry->pData)->QProjectData();
            pProjectData->BeginPopulateHandles(phandleA);
        }
    }

    if (phandleA) {
        phandleA->EnsureSpace(kLoadedAssets.uiSize);
        for (; kIter != kEnd; ++kIter) {
            if (kIter->kHandle.pEntry != kProjectHandle.pEntry) {
                phandleA->Add(std::move(kIter->kHandle));
            }
        }
        if (pProjectData) {
            pProjectData->EndPopulateHandles();
        }
    }
}

} // namespace
}   // namespace f4m_1417061f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
