// src/f4staging/f4blk_140370000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14037a500
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14037a500 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T* pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t n) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), n, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    T* begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

enum ENUM_FORM_ID {};

class FindObjectIterator {
public:
    struct ObjectData {
        char pad[0x18];
    };
    ENUM_FORM_ID eFormType;
    void* pObject;
    BSPointerHandle<TESObjectREFR> hActivatingRef;
    BSPointerHandle<TESObjectREFR> hCurrentRef;
    float fCurrentDistanceSquared;
    BSTArray<ObjectData, BSScrapArrayAllocator> ObjectArray;
    NiPoint3 SearchCenter;
    float fSearchRadius;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct LoadedReferenceEntry {
    uint32_t first;
    BSPointerHandle<TESObjectREFR> second;
    LoadedReferenceEntry* next;
};

class LoadedReferenceHashMap {
public:
    class iterator {
    public:
        iterator() : entry(0), last(0) {}
        iterator(LoadedReferenceEntry* apTable, uint32_t size) : entry(0), last(0)
        {
            if (apTable) {
                entry = apTable;
                last = apTable + size;
                Skip();
            }
        }
        explicit iterator(LoadedReferenceEntry* apEnd) : entry(apEnd), last(apEnd) {}

        bool IsValid() const { return entry >= last || entry->next; }
        void Skip()
        {
            while (!IsValid())
                ++entry;
        }
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& o) const { return entry != o.entry; }
        LoadedReferenceEntry* operator->() const { return entry; }

        LoadedReferenceEntry* entry;
        LoadedReferenceEntry* last;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class F>
    void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->first, it->second);
    }

    char pad00[0xc];
    uint32_t uiCapacity;
    char pad10[0x18];
    LoadedReferenceEntry* pEntries;
};

class LoadedReferenceMap {
public:
    BSReadWriteLock kLock;
    LoadedReferenceHashMap kMap;
};

template <class T>
class ArrayIterator {
public:
    ArrayIterator(T* p) : pItem(p) {}
    ArrayIterator(const ArrayIterator& o) : pItem(o.pItem) {}
    bool operator!=(const ArrayIterator& o) const { return pItem != o.pItem; }
    ArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

typedef BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator> MapArray;

// the lambda of GatherObjects: every capture by reference
struct GatherVisitor {
    BSContainer::ForEachResult operator()(uint32_t auiKey, BSPointerHandle<TESObjectREFR> ahRef) const;

    FindObjectIterator& rIterator;
    LoadedReferenceMap*& rpmap;
    MapArray& rmapArray;
    NiPointer<TESObjectREFR>& rspactivatingRef;
    unsigned int& ruiFindFlags;
};

BSContainer::ForEachResult FUN_14037abb0(const GatherVisitor& arSelf, uint32_t auiKey, BSPointerHandle<TESObjectREFR>& arhRef);

inline BSContainer::ForEachResult GatherVisitor::operator()(uint32_t auiKey, BSPointerHandle<TESObjectREFR> ahRef) const
{
    return FUN_14037abb0(*this, auiKey, ahRef);
}

class BGSLoadedReferenceCollection {
public:
    LoadedReferenceMap ItemsMap;
    LoadedReferenceMap WeaponsMap;
    LoadedReferenceMap AmmoMap;
    LoadedReferenceMap ContainersMap;
    LoadedReferenceMap ActorsMap;
    LoadedReferenceMap* GetFormTypeMap(ENUM_FORM_ID aeFormType);
    void GatherObjects(FindObjectIterator& arIterator, unsigned int auiFindFlags);
};

struct ObjectDistanceFunctor {
};

template <class T, class F, class A>
uint32_t ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, uint32_t auiFirst, uint32_t auiLast);

void FUN_14037b430(BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>& arArray, const ObjectDistanceFunctor& arFunctor, uint32_t auiFirst, uint32_t auiLast);


template <class T, class F, class A>
inline void ArrayQuickSort(BSTArray<T, A>& arArray, const F& aFunctor)
{
    uint32_t uiCount = arArray.size;
    if (uiCount > 1) {
        uint32_t uiLast = uiCount - 1;
        if (uiLast) {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, aFunctor, 0, uiLast);
            if (uiPivot)
                FUN_14037b430(arArray, aFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                FUN_14037b430(arArray, aFunctor, uiPivot + 1, uiLast);
        }
    }
}

// src: PC_PDB_2019 0x14037a500
void BGSLoadedReferenceCollection::GatherObjects(FindObjectIterator& arIterator, unsigned int auiFindFlags)
{
    NiPointer<TESObjectREFR> spactivatingRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arIterator.hActivatingRef, spactivatingRef);
    MapArray mapArray(3);
    LoadedReferenceMap* pTypeMap = GetFormTypeMap(arIterator.eFormType);
    mapArray.Add(pTypeMap ? pTypeMap : &ItemsMap);
    if (auiFindFlags & 1)
        mapArray.Add(&ContainersMap);
    if (auiFindFlags & 6)
        mapArray.Add(&ActorsMap);
    ArrayIterator<LoadedReferenceMap*> itBegin(mapArray.begin());
    ArrayIterator<LoadedReferenceMap*> itEnd(mapArray.end());
    for (ArrayIterator<LoadedReferenceMap*>& it = itBegin; it != itEnd; ++it) {
        LoadedReferenceMap* pmap = *it;
        LoadedReferenceMap* pCur = pmap;
        GatherVisitor kVisitor = { arIterator, pmap, mapArray, spactivatingRef, auiFindFlags };
        BSAutoReadLock kLock(pCur->kLock);
        pCur->kMap.ForEach(kVisitor);
    }
    if (!(0.0f >= arIterator.fSearchRadius))
        ArrayQuickSort(arIterator.ObjectArray, ObjectDistanceFunctor());
}
}   // namespace f4m_14037a500
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
