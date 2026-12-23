// src/f4staging/f4blk_140810000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14081d5f0
namespace f4m_14081d5f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
class Unknown14081d5f0ContextScope {
public:
    explicit Unknown14081d5f0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown14081d5f0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081d5f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14081d5f0Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const char* apString);
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool FUN_14003b0a0(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0)
{
    FUN_14003b0a0(this, apString, 0);
}

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    FUN_14003b0a0(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14081d5f0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081d5f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown14081d5f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const char* apProjectFilename);
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// Creates the animation graph manager from one behaviour project file.  src: PC_PDB_2019 0x14081d5f0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(const char* apProjectFilename)
{
    Unknown14081d5f0ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > fileA;
    fileA.InitialReserve(1);
    BSStaticStringT<260> filePath(apProjectFilename);
    fileA.Add(filePath);
    return CreateAnimationGraphManager(fileA);
}
}   // namespace f4m_14081d5f0

// @f4 0x14081dbb0
namespace f4m_14081dbb0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }

    void PushBack(const T& arItem)
    {
        uint32_t capacity = this->uiCapacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (&((T*)this->pData)[index]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class NiAVObject;

// src: PC_PDB_2019 (BSAnimationGraphManager, BSIntrusiveRefCounted at +08)
class BSAnimationGraphManager {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    bool SetTargets(const BSScrapArray<NiAVObject*>& arTargets, bool abMapBonesC);

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 0-3 not needed here)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const = 0;

    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC);
};

// src: PC_PDB_2019 0x14081dbb0
bool IAnimationGraphManagerHolder::SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC)
{
    MemoryContextScope kContext(0x73);
    BSScrapArray<NiAVObject*> kTargets;
    kTargets.Reserve(1);
    kTargets.PushBack(&arNodeToAnimate);

    bool bResult = false;
    {
        MemoryContextScope kGetContext(0x73);
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManagerImpl(spManager))
            bResult = spManager->SetTargets(kTargets, abMapBonesC);
    }
    return bResult;
}
}   // namespace f4m_14081dbb0

// @f4 0x14081df00
namespace f4m_14081df00 {
class Object_14081df00
{
public:
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;         // 0x08
};

struct ObjectRef_14081df00
{
    Object_14081df00* ptr;
    ObjectRef_14081df00() throw() : ptr(0) {}
    ~ObjectRef_14081df00() throw()
    {
        Object_14081df00* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Target_14081df00
{
    Object_14081df00* object;
};

class Owner_14081df00
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Get(ObjectRef_14081df00* out);                                  // 0x20
    virtual bool Check(Target_14081df00* target);                                // 0x28
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void Apply(Target_14081df00* target, ObjectRef_14081df00* ref);     // 0x68

    bool FUN_14081df00(Target_14081df00* target);
};

void FUN_141607ee0(Object_14081df00* object);
void FUN_14081f320(Object_14081df00* object, Owner_14081df00** owner);
void FUN_14081d4e0(Owner_14081df00* owner, Target_14081df00* target);

bool Owner_14081df00::FUN_14081df00(Target_14081df00* target)
{
    ObjectRef_14081df00 ref;
    Get(&ref);
    if (target->object)
    {
        FUN_141607ee0(target->object);
        Owner_14081df00* self = this;
        FUN_14081f320(target->object, &self);
        FUN_14081d4e0(this, target);
    }
    bool result = Check(target);
    if (result && target->object != ref.ptr)
        Apply(target, &ref);
    return result;
}
}   // namespace f4m_14081df00

// @f4 0x14081dfc0
namespace f4m_14081dfc0 {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    unsigned int ProcessGraphEvent(const BSFixedString& eventName);
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

// src: PC_PDB_2019 0x14081dfc0
bool IAnimationGraphManagerHolder::NotifyAnimationGraphImpl(const BSFixedString& eventName)
{
    ManagerPtr manager;
    bool processed = GetAnimationGraphManager(manager);
    if (manager) {
        processed = manager->ProcessGraphEvent(eventName) != 0;
        if (processed)
            EventSuccessfullyProcessed();
    }
    return processed;
}
}   // namespace f4m_14081dfc0
