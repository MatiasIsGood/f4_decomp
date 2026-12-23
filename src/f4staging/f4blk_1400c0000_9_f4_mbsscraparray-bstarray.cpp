// src/f4staging/f4blk_1400c0000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1400c91c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400c91c0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class IKeywordFormBase;
enum IO_TASK_PRIORITY : int;
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class QueuedFile {
public:
    virtual ~QueuedFile();
    uint64_t iKey;
    QueuedFile *pLeft, *pRight, **ppRoot;
    uint64_t uiParentAndBlack;
    volatile long iRefCount;
    void QueueMe();
};
namespace BShkbHkxDB {
    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY, QueuedFile*);
    };
}

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(unsigned reserve) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), reserve, sizeof(T));
    }
    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    bool empty() const { return size == 0; }
    T* begin() {
        T* it = static_cast<T*>(data);
        if (empty())
            it = 0;
        return it;
    }
    T* end() {
        T* it = 0;
        if (!empty())
            it = static_cast<T*>(data) + size;
        return it;
    }
};
struct FurnitureQuery {
    BSScrapArray<const IKeywordFormBase*>& targets;
    BSScrapArray<SubgraphIdentifier>& identifiers;
};
class AnimationClipDataSingleton {
public:
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier&, BShkbHkxDB::QueuedHandles&);
};
extern AnimationClipDataSingleton* DAT_1458d0770;
extern void* DAT_1458cf080;
extern void FUN_1400ce560(void*, int, FurnitureQuery&);
class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};
struct BSTSmartPointerGamebryoRefCount;
template<class T, class RefCountPolicy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void operator=(T* handles) {
        T* old = ptr;
        if (handles != old) {
            if (handles)
                _InterlockedIncrement(&handles->iRefCount);
            ptr = handles;
            if (old) {
                long remaining = _InterlockedDecrement(&old->iRefCount);
                if (remaining == 0) delete old;
            }
        }
    }
};
class ExtraFurnitureEntryData : public BSExtraData {
public:
    ExtraFurnitureEntryData(IO_TASK_PRIORITY, const IKeywordFormBase&, QueuedFile*);
    virtual ~ExtraFurnitureEntryData();
    BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> spFurnitureTextData;
};

// src: PC_PDB_2019 0x1400c91c0
ExtraFurnitureEntryData::ExtraFurnitureEntryData(IO_TASK_PRIORITY aePriority, const IKeywordFormBase& arRefrC, QueuedFile* apParent)
    : BSExtraData(0xd4) {
    BSScrapArray<const IKeywordFormBase*> targetA(1);
    targetA.Push(&arRefrC);
    BSScrapArray<SubgraphIdentifier> identifierA(32);
    FurnitureQuery query = {targetA, identifierA};
    FUN_1400ce560(DAT_1458cf080, 17, query);
    if (identifierA.size) {
        void* memory = MemoryManager::Instance().Allocate(0xe0, 0, false);
        BShkbHkxDB::QueuedHandles* handles = new (memory) BShkbHkxDB::QueuedHandles(aePriority, apParent);
        spFurnitureTextData = handles;
        for (auto& id : identifierA)
            DAT_1458d0770->QueueSubgraphAndOffsetData(id, *spFurnitureTextData);
        spFurnitureTextData->QueueMe();
    }
}
}   // namespace f4m_1400c91c0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
