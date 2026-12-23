// src/f4staging/f4blk_140770000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"

// @f4 0x140773350
namespace f4m_140773350 {
class ScrapHeap;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator> {};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > NavmeshArray;
 // src: PC_PDB_2019 0x140773350
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace f4m_140773350

// @f4 0x140773450
namespace f4m_140773450 {
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> NavmeshArray;
 // src: PC_PDB_2019 0x140773450
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace f4m_140773450

// @f4 0x140773540
namespace f4m_140773540 {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

class BSPathingDoor;
class BSPathingCell;
class BSCompressedNavmeshBounds;

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA[3];
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& arLeft, const U& arRight) const { return arLeft.pPtr == arRight.pPtr; }
};

template <class T, class Functor, class Alloc, class U, int N>
unsigned int Find(const BSTObjectArena<T, Alloc, N>& arArena, const U& arItem, const Functor& arFunctor)
{
    unsigned int index = 0;
    for (typename BSTObjectArena<T, Alloc, N>::const_iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++it) {
        if (arFunctor(*it, arItem))
            return index;
        ++index;
    }
    return 0xffffffff;
}

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

namespace {
template <class Collection>
struct FetchConnectedNavmeshPtrFunctor {
    BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);

    Collection& rCollection;
};
}

// src: PC_PDB_2019 0x140773540
template <>
BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArena>::operator()(const BSNavmeshInfo& arInfo)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (arInfo.GetNavMesh(spmesh) && Find(rCollection, spmesh, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>()) == 0xffffffff) {
        rCollection.Add(spmesh);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_140773540

// @f4 0x140773b20
namespace f4m_140773b20 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140773b20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSContainer::ForEachResult
enum Unknown140773b20Result {
    kStop = 0,
    kContinue = 1
};

// The base of every game form.  src: PC_PDB_2019 TESForm (layout)
class Unknown140773b20Form {
public:
    virtual ~Unknown140773b20Form();

    bool GetDeleted() const { return (iFormFlags >> 5) & 1; }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// TESChildCell.  src: PC_PDB_2019 NavMesh (bases)
class Unknown140773b20ChildCell {
public:
    virtual ~Unknown140773b20ChildCell();
};

// BSNavmesh, reference-counted with its count at 0x08.  src: PC_PDB_2019 NavMesh (bases)
class Unknown140773b20Navmesh {
public:
    virtual ~Unknown140773b20Navmesh();

    uint32_t refCount;
};

// NavMesh.  src: PC_PDB_2019 NavMesh (layout)
class Unknown140773b20NavMesh : public Unknown140773b20Form, public Unknown140773b20ChildCell, public Unknown140773b20Navmesh {
};

class Unknown140773b20NavMeshPtr;

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown140773b20NavmeshPtr {
public:
    explicit Unknown140773b20NavmeshPtr(const Unknown140773b20NavMeshPtr& other);
    Unknown140773b20NavmeshPtr(const Unknown140773b20NavmeshPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown140773b20NavmeshPtr()
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    Unknown140773b20Navmesh* object;
};

// BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown140773b20NavMeshPtr {
public:
    Unknown140773b20NavMesh* get() const { return object; }

    Unknown140773b20NavMesh* object;
};

inline Unknown140773b20NavmeshPtr::Unknown140773b20NavmeshPtr(const Unknown140773b20NavMeshPtr& other) : object(other.get())
{
    if (other.get()) {
        _InterlockedIncrement(reinterpret_cast<long*>(&other.get()->refCount));
    }
}

// A BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator>.
class Unknown140773b20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown140773b20NavmeshPtr& item)
    {
        Unknown140773b20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140773b20NavmeshPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140773b20NavmeshPtr*>(data) + index) Unknown140773b20NavmeshPtr(item);
        }
    }
};

// `anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh> > >: the array the navmeshes go to.
struct Unknown140773b20Fetch {

    Unknown140773b20Array* array;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<...> >.  src: PC_PDB_2019 0x140773b20
struct Unknown140773b20Wrapper {
    // NonDeletedWrapper::operator()  src: PC_PDB_2019 0x140773b20
    Unknown140773b20Result FUN_140773b20(Unknown140773b20NavMeshPtr& aspNavmesh);

    const Unknown140773b20Fetch& functor;
};

// Adds the navmesh to the fetch functor's array unless it is deleted.
Unknown140773b20Result Unknown140773b20Wrapper::FUN_140773b20(Unknown140773b20NavMeshPtr& aspNavmesh)
{
    if (!aspNavmesh.get()->GetDeleted()) {
        Unknown140773b20NavmeshPtr item(aspNavmesh);
        functor.array->Add(item);
    }
    return kContinue;
}
}   // namespace f4m_140773b20

// @f4 0x140773bf0
namespace f4m_140773bf0 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class Y>
    BSTSmartPointer(Y* const& apObject) : pObject(apObject)
    {
        if (apObject) {
            RefManager<Y>::Acquire(apObject);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    T* pObject;
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena
{
public:
    void Add(const T& aItem) { new (Reserve()) T(aItem); }

private:
    void* Reserve();
};

class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
    char pad18[0x8];
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

struct NavmeshCollector
{
    NavmeshArena*& arena;
};

int FUN_140773bf0(NavmeshCollector& collector, NavMesh* const& navmesh)
{
    if (!navmesh->IsDeleted()) {
        collector.arena->Add(BSTSmartPointer<BSNavmesh>(navmesh));
    }
    return 1;
}
}   // namespace f4m_140773bf0

// @f4 0x140773c70
namespace f4m_140773c70 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRefCount() == 0)
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            RefCountPolicy::Acquire(pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCountPolicy>& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            RefCountPolicy::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                RefCountPolicy::Acquire(object);
            pPtr = object;
            if (previous)
                RefCountPolicy::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140771a60
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        rMap.SetAt(aspNavmesh->GetID(), aspNavmesh);
        return BSContainer::kContinue;
    }

    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rMap;
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);

        Functor& rFunctor;
    };
};

// src: PC_PDB_2019 0x140773c70
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh->IsDeleted())
        rFunctor(aspNavmesh);
    return BSContainer::kContinue;
}
}   // namespace f4m_140773c70
