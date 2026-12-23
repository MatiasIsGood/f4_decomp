// src/f4staging/f4blk_140770000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"

// @f4 0x140771420
namespace f4m_140771420 {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock DAT_145a05fd0;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* FUN_1424acdf0(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown140771420Form {
public:
    virtual ~Unknown140771420Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown140771420Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown140771420Ptr {
public:
    template <class U>
    Unknown140771420Ptr(const Unknown140771420Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown140771420Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140771420Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSNavmeshInfo*>.
class Unknown140771420InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown140771420Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown140771420Fetch {
    void operator()(const Unknown140771420Ptr<BSNavmesh>& navmesh) { infos->Add(FUN_1424acdf0(navmesh.object)); }

    Unknown140771420InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown140771420Iterator {
public:
    explicit Unknown140771420Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140771420Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140771420Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown140771420Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140771420Ptr<NavMesh> Item;

    Unknown140771420Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown140771420Iterator<Item>(first);
    }
    Unknown140771420Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown140771420Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771420
class NavMeshArray {
public:
    void FUN_140771420(Unknown140771420Fetch& arFunctor);

    Unknown140771420Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771420
void NavMeshArray::FUN_140771420(Unknown140771420Fetch& arFunctor)
{
    DAT_145a05fd0.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    DAT_145a05fd0.UnlockRead();
}
}   // namespace f4m_140771420

// @f4 0x140771570
namespace f4m_140771570 {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock DAT_145a05fd0;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* FUN_1424acdf0(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown140771570Form {
public:
    virtual ~Unknown140771570Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown140771570Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown140771570Ptr {
public:
    template <class U>
    Unknown140771570Ptr(const Unknown140771570Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown140771570Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140771570Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSNavmeshInfo*>.
class Unknown140771570InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown140771570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown140771570Fetch {
    void operator()(const Unknown140771570Ptr<BSNavmesh>& navmesh) { infos->Add(FUN_1424acdf0(navmesh.object)); }

    Unknown140771570InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown140771570Iterator {
public:
    explicit Unknown140771570Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140771570Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140771570Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown140771570Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140771570Ptr<NavMesh> Item;

    Unknown140771570Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown140771570Iterator<Item>(first);
    }
    Unknown140771570Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown140771570Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771570
class NavMeshArray {
public:
    void FUN_140771570(Unknown140771570Fetch& arFunctor);

    Unknown140771570Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771570
void NavMeshArray::FUN_140771570(Unknown140771570Fetch& arFunctor)
{
    DAT_145a05fd0.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    DAT_145a05fd0.UnlockRead();
}
}   // namespace f4m_140771570

// @f4 0x1407716c0
namespace f4m_1407716c0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// The lock that guards the loaded navmeshes.
extern BSReadWriteLock DAT_145a05fd0;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<U>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSNavmesh: virtual destructor, then the intrusive count at 0x08)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PC_PDB_2019 (TESChildCell)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (NavMesh: TESForm, TESChildCell at 0x20, BSNavmesh at 0x28)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

typedef BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshPtrArray;
typedef BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator> BSNavmeshPtrArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Add for an array of smart pointers.
template <class T>
inline uint32_t AddItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = DAT_142c4a948;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(T));
    kFunctor.vtable = DAT_142c496c8;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

// src: PC_PDB_2019 (BSTArrayConstIterator<T>)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T>
inline BSTArrayIterator<T> BeginOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T>
inline BSTArrayIterator<T> EndOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// BSTArray::ForEach.
template <class T, class F>
inline BSContainer::ForEachResult ForEachItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (BSTArrayIterator<T> kIter = BeginOf(arArray), kEnd = EndOf(arArray); kIter != kEnd; ++kIter)
    {
        eResult = arFunctor(*kIter);
        if (eResult != BSContainer::CONTINUE)
            break;
    }
    return eResult;
}

// Collects the navmeshes into an array of smart pointers.
template <class Array>
struct FetchNavmeshPtr
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        AddItem(rArray, aspNavmesh);
        return BSContainer::CONTINUE;
    }

    Array& rArray;
};

class NavMeshArray
{
public:
    // Passes each navmesh that is not deleted on to the functor.
    template <class F>
    struct NonDeletedWrapper
    {
        NonDeletedWrapper(F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavMesh)
        {
            if (!aspNavMesh->IsDeleted())
                return rFunctor(aspNavMesh);
            return BSContainer::CONTINUE;
        }

        F& rFunctor;
    };

    void FUN_1407716c0(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor);

    NavMeshPtrArray NavMeshes;   // 0x00
};

// NavMeshArray::ForEachNonDeleted<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh>>>>  // src: PC_PDB_2019 0x1407716c0
void NavMeshArray::FUN_1407716c0(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor)
{
    DAT_145a05fd0.LockForRead();
    NonDeletedWrapper<FetchNavmeshPtr<BSNavmeshPtrArray> > kWrapper(arFunctor);
    ForEachItem(NavMeshes, kWrapper);
    DAT_145a05fd0.UnlockRead();
}
}   // namespace f4m_1407716c0
