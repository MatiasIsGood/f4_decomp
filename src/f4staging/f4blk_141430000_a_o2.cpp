// src/f4staging/f4blk_141430000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14143a020
namespace f4m_14143a020 {
extern "C" void FUN_140097c20(void* self, uint16_t* outWord, uint32_t* outDword);

struct FUN_14143a020_Struct {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" bool FUN_14143a020(FUN_14143a020_Struct* self, void* arg)
{
    uint16_t local30 = 0;
    uint32_t local38 = 0;
    FUN_140097c20(*(void**)((uint8_t*)arg + 0x18), &local30, &local38);
    return local30 == self->unk08;
}
}   // namespace f4m_14143a020

// @f4 0x14143a0c0
namespace f4m_14143a0c0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A reference, or an object in an inventory; its default constructor clears it.
struct RefrOrInventoryObj
{
    RefrOrInventoryObj() : pObject(0), uiUnk08(0), usUnk0C(0), bUnk0E(false) {}
    void* pObject;
    unsigned int uiUnk08;
    unsigned short usUnk0C;
    bool bUnk0E;
};

namespace
{
class AddItemFunctor : public DelayFunctor
{
public:
    AddItemFunctor() : pUnk20(0) {}
    virtual ~AddItemFunctor();
    virtual void Run(BSScript::Variable& arResult);
    RefrOrInventoryObj kObject;
    void* pUnk20;
};
}

// src: PC_PDB_2019 0x14143a0c0
template class ConcreteDelayFunctorFactory<AddItemFunctor, 19>;
}
}   // namespace f4m_14143a0c0

// @f4 0x14143a170
namespace f4m_14143a170 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class ApplyHavokImpulseFunctor : public DelayFunctor
{
public:
    ApplyHavokImpulseFunctor() : pUnk28(0) {}
    virtual ~ApplyHavokImpulseFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    NiPoint3 kDirection;
    float fMagnitude;
    void* pUnk28;
};
}

// src: PC_PDB_2019 0x14143a170
template class ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>;
}
}   // namespace f4m_14143a170

// @f4 0x14143a210
namespace f4m_14143a210 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142da7c68;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142da7c68;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14143a210(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14143a210

// @f4 0x14143a2b0
namespace f4m_14143a2b0 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    void swap(BSTSmartPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* object = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = object;
        }
    }
    void reset(T* object)
    {
        BSTSmartPointer kTemp(object);
        swap(kTemp);
    }

    T* m_pObject;
};

namespace GameScript {

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor() : m_uiRefCount(0), m_uiStackID(0) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};

}

// The virtual function table of the functor that damages a reference.  That class lives in an unnamed namespace
// in the game (GameScript, DamageObjectFunctor), so its table is referred to by address here.
extern const void* const DAT_142da7558[];

namespace GameScript {

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) DamageObjectFunctorTable : public DelayFunctor {
public:
    DamageObjectFunctorTable() { *reinterpret_cast<const void* const**>(this) = DAT_142da7558; }
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// Holds one reference to the script machine.
struct VMPointer {
    VMPointer() : m_pObject(0) {}

    void* m_pObject;
};

// Damages a reference when it is run.
class __declspec(novtable) DamageObjectFunctor : public DamageObjectFunctorTable {
public:
    DamageObjectFunctor() : m_fDamage(0.0f) {}

    ObjectRefHandle m_hRef;
    float m_fDamage;
    VMPointer m_spVM;
};

// Makes functors of one class when saved ones are loaded.
template <class Functor, int TypeID>
class ConcreteDelayFunctorFactory {
public:
    virtual ~ConcreteDelayFunctorFactory();

    // src: PC_PDB_2019 0x14143a2b0
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
    {
        apNewObj.reset(new Functor);
    }
};

template void ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;

}
}   // namespace f4m_14143a2b0

// @f4 0x14143a350
namespace f4m_14143a350 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142da7698;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142da7698;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14143a350(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14143a350

// @f4 0x14143a3f0
namespace f4m_14143a3f0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

// DisableFunctor vtable and the invalid reference handle.
extern const void* DAT_142da7638[];
struct ObjectRefHandle {
    uint32_t handle;

    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
};

extern ObjectRefHandle DAT_1438cce04;

// Virtual interface of a delay functor (slot 0 destroys it).
class DelayFunctorInterface {
public:
    virtual void* DeleteThis(uint32_t auiFlags);
};

struct DelayFunctorBase {
    const void* const* vtable;
    long refCount;
    uint32_t unk0C;
    uint64_t unk10;

    DelayFunctorBase(const void* const* table) : refCount(0), unk0C(0)
    {
        const void* const** slot = &vtable;
        *slot = table;
    }
};

struct DisableFunctor : DelayFunctorBase {
    ObjectRefHandle targetHandle;
    bool fadeOut;
    void* unk20;

    DisableFunctor() : DelayFunctorBase(DAT_142da7638), targetHandle(DAT_1438cce04), fadeOut(false), unk20(0) {}
};

struct DelayFunctorPointer {
    DelayFunctorBase* pPtr;

    DelayFunctorPointer(DelayFunctorBase* object) : pPtr(object)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    ~DelayFunctorPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            reinterpret_cast<DelayFunctorInterface*>(pPtr)->DeleteThis(1);
    }

    DelayFunctorPointer& operator=(DelayFunctorBase* object)
    {
        DelayFunctorPointer replacement(object);
        if (pPtr != replacement.pPtr) {
            DelayFunctorBase* previous = pPtr;
            pPtr = replacement.pPtr;
            replacement.pPtr = previous;
        }
        return *this;
    }
};

class DisableFunctorFactory {
public:
    void FUN_14143a3f0(DelayFunctorPointer& apNewObj) const;
};

// Creates a new disable functor and stores it in the given smart pointer.
void DisableFunctorFactory::FUN_14143a3f0(DelayFunctorPointer& apNewObj) const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(DisableFunctor), 0, false);
    apNewObj = memory ? new (memory) DisableFunctor() : 0;
}
}   // namespace f4m_14143a3f0

// @f4 0x14143a490
namespace f4m_14143a490 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class DropObjectFunctor : public DelayFunctor
{
public:
    DropObjectFunctor() : pObject(0) {}
    virtual ~DropObjectFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    void* pUnk18;
    void* pObject;
};
}

// src: PC_PDB_2019 0x14143a490
template class ConcreteDelayFunctorFactory<DropObjectFunctor, 12>;
}
}   // namespace f4m_14143a490

// @f4 0x14143a530
namespace f4m_14143a530 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A reference, or an object in an inventory; its default constructor clears it.
struct RefrOrInventoryObj
{
    RefrOrInventoryObj() : pObject(0), uiUnk08(0), usUnk0C(0), bUnk0E(false) {}
    void* pObject;
    unsigned int uiUnk08;
    unsigned short usUnk0C;
    bool bUnk0E;
};

namespace
{
class DropRefFunctor : public DelayFunctor
{
public:
    DropRefFunctor() {}
    virtual ~DropRefFunctor();
    virtual void Run(BSScript::Variable& arResult);
    RefrOrInventoryObj kObject;
};
}

// src: PC_PDB_2019 0x14143a530
template class ConcreteDelayFunctorFactory<DropRefFunctor, 30>;
}
}   // namespace f4m_14143a530

// @f4 0x14143a5d0
namespace f4m_14143a5d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern uint32_t DAT_1438cce04;
extern const void* const DAT_142da75d8[];

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ObjectRefHandle
{
public:
    uint32_t uiHandle;

    ObjectRefHandle()
        : uiHandle(DAT_1438cce04)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiStackID;

    DelayFunctor()
        : iRefCount(0)
        , uiStackID(0)
    {
        vtable = DAT_142da75d8;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class EnableFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pUnk10;
    FunctorMemberPtr pUnk18;
    ObjectRefHandle hObject;
    bool bFadeIn;

    EnableFunctor()
        : DelayFunctor()
        , bFadeIn(false)
    {
    }

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14143a5d0
template <>
void ConcreteDelayFunctorFactory<EnableFunctor, 3>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new EnableFunctor();
}

}
}   // namespace f4m_14143a5d0

// @f4 0x14143a680
namespace f4m_14143a680 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class ForceAddRemoveRagdollFunctor : public DelayFunctor
{
public:
    ForceAddRemoveRagdollFunctor() : pUnk18(0), bUnk20(false) {}
    virtual ~ForceAddRemoveRagdollFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    void* pUnk18;
    bool bUnk20;
};
}

// src: PC_PDB_2019 0x14143a680
template class ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>;
}
}   // namespace f4m_14143a680

// @f4 0x14143a7e0
namespace f4m_14143a7e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142da74c8[];
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
}

struct FunctorRefBase {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    FunctorRefBase* ptr;

    FunctorSmartPtr(FunctorRefBase* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        FunctorRefBase* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint64_t f_8;
    uint64_t f_10;
    uint32_t f_18;
    uint16_t f_1c;
    uint8_t f_1e;
    uint8_t pad_end[0x1];
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14143a7e0
void FUN_14143a7e0(void* self, FunctorSmartPtr* outPtr)
{
    (void)self;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->f_10 = 0;
        obj->f_18 = 0;
        obj->f_1c = 0;
        obj->f_1e = 0;
        obj->vftable = DAT_142da74c8;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<FunctorRefBase*>(obj));
    if (outPtr->ptr != tmp.ptr) {
        FunctorRefBase* old = outPtr->ptr;
        outPtr->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}
}   // namespace f4m_14143a7e0

// @f4 0x14143a880
namespace f4m_14143a880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct MoveToEditorLocation;
struct FunctorDispatch
{
    void (*Destroy)(MoveToEditorLocation* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142da7458;

struct MoveToEditorLocation
{
    const FunctorDispatch* dispatch;
    long references;
    uint32_t stackId;
    void* target;
    uint32_t handle;
    uint16_t state;
    bool queued;

    MoveToEditorLocation() throw()
    {
        references = 0;
        stackId = 0;
        target = 0;
        handle = 0;
        state = 0;
        queued = false;
        dispatch = &DAT_142da7458;
    }
};

struct FunctorReference
{
    MoveToEditorLocation* pointer;

    explicit FunctorReference(MoveToEditorLocation* functor) : pointer(functor)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->references);
    }

    void Swap(FunctorReference& other)
    {
        MoveToEditorLocation* previous = pointer;
        if (previous != other.pointer)
        {
            pointer = other.pointer;
            other.pointer = previous;
        }
    }

    ~FunctorReference()
    {
        MoveToEditorLocation* functor = pointer;
        if (functor && !_InterlockedDecrement(&functor->references))
            functor->dispatch->Destroy(functor, 1);
    }
};

struct FunctorFactory;

void FUN_14143a880(FunctorFactory*, FunctorReference& result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(MoveToEditorLocation), 0, false);
    FunctorReference temporary(memory ? new (memory) MoveToEditorLocation : 0);
    result.Swap(temporary);
}
}   // namespace f4m_14143a880

// @f4 0x14143a920
namespace f4m_14143a920 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142da7718[];
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
}

struct FunctorRefBase {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    FunctorRefBase* ptr;

    FunctorSmartPtr(FunctorRefBase* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        FunctorRefBase* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint64_t f_8;
    uint32_t f_10;
    uint8_t pad_14[0x4];
    uint64_t f_18;
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14143a920
void CreateFunctor(void* self, FunctorSmartPtr* outPtr)
{
    (void)self;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->f_10 = 0;
        obj->f_18 = 0;
        obj->vftable = DAT_142da7718;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<FunctorRefBase*>(obj));
    if (outPtr->ptr != tmp.ptr) {
        FunctorRefBase* old = outPtr->ptr;
        outPtr->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}
}   // namespace f4m_14143a920

// @f4 0x14143a9c0
namespace f4m_14143a9c0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

namespace
{
class RemoveComponentFunctor : public DelayFunctor
{
public:
    RemoveComponentFunctor() : pUnk18(0), uiUnk20(0), bUnk24(false) {}
    virtual ~RemoveComponentFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectPointer kUnk10;
    void* pUnk18;
    unsigned int uiUnk20;
    bool bUnk24;
};
}

// src: PC_PDB_2019 0x14143a9c0
template class ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>;
}
}   // namespace f4m_14143a9c0

// @f4 0x14143aa60
namespace f4m_14143aa60 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const void* const DAT_142da7048[];

extern void FUN_141b0f450(char* buffer, uint32_t* initFence);
extern void* FUN_141b0efd0(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ActorHandle
{
public:
    uint32_t uiHandle;

    ActorHandle()
        : uiHandle(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
    {
        vtable = DAT_142da7048;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class RemoveItemFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pSourceRef;
    FunctorMemberPtr pItem;
    FunctorMemberPtr pOtherContainer;
    ActorHandle hOtherContainer;

    RemoveItemFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14143aa60
template <>
void ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new RemoveItemFunctor();
}

}
}   // namespace f4m_14143aa60

// @f4 0x14143ab00
namespace f4m_14143ab00 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    void swap(BSTSmartPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* object = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = object;
        }
    }
    void reset(T* object)
    {
        BSTSmartPointer kTemp(object);
        swap(kTemp);
    }

    T* m_pObject;
};

namespace GameScript {

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor() : m_uiRefCount(0), m_uiStackID(0) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};

}

// The virtual function table of the functor that damages a reference.  That class lives in an unnamed namespace
// in the game (GameScript, DamageObjectFunctor), so its table is referred to by address here.
extern const void* const DAT_142da7b28[];

namespace GameScript {

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) DamageObjectFunctorTable : public DelayFunctor {
public:
    DamageObjectFunctorTable() { *reinterpret_cast<const void* const**>(this) = DAT_142da7b28; }
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// Holds one reference to the script machine.
struct VMPointer {
    VMPointer() : m_pObject(0) {}

    void* m_pObject;
};

// Damages a reference when it is run.
class __declspec(novtable) DamageObjectFunctor : public DamageObjectFunctorTable {
public:
    DamageObjectFunctor() : m_fDamage(0.0f) {}

    ObjectRefHandle m_hRef;
    float m_fDamage;
    VMPointer m_spVM;
};

// Makes functors of one class when saved ones are loaded.
template <class Functor, int TypeID>
class ConcreteDelayFunctorFactory {
public:
    virtual ~ConcreteDelayFunctorFactory();

    // src: PC_PDB_2019 0x14143ab00
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
    {
        apNewObj.reset(new Functor);
    }
};

template void ConcreteDelayFunctorFactory<DamageObjectFunctor, 17>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;

}
}   // namespace f4m_14143ab00

// @f4 0x14143ac50
namespace f4m_14143ac50 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class SetMotionTypeFunctor : public DelayFunctor
{
public:
    SetMotionTypeFunctor() : iMotionType(0xFFFF), pUnk18(0), bUnk20(false) {}
    virtual ~SetMotionTypeFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    int iMotionType;
    void* pUnk18;
    bool bUnk20;
};
}

// src: PC_PDB_2019 0x14143ac50
template class ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>;
}
}   // namespace f4m_14143ac50

// @f4 0x14143adb0
namespace f4m_14143adb0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class SetScaleFunctor : public DelayFunctor
{
public:
    SetScaleFunctor() : fScale(1.0f), pUnk18(0) {}
    virtual ~SetScaleFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    float fScale;
    void* pUnk18;
};
}

// src: PC_PDB_2019 0x14143adb0
template class ConcreteDelayFunctorFactory<SetScaleFunctor, 11>;
}
}   // namespace f4m_14143adb0

// @f4 0x14143ae50
namespace f4m_14143ae50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_1438cce04;
extern void* DAT_142da7ba8[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor() {}

    long uiRefCount;
    unsigned int uiStackID;
};

struct BSPointerHandle {
    unsigned int uiHandle;
    BSPointerHandle() {}
    BSPointerHandle& operator=(unsigned int auiVal) {
        uiHandle = auiVal;
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct DelayFunctorLayout {
    void* pVftable;
    BSIntrusiveRefCounted kRef;
    unsigned int uiStackID;

    DelayFunctorLayout() : kRef(), uiStackID(0) {}
};

struct WaitFor3DFunctorLayout : public DelayFunctorLayout {
    BSPointerHandle kHandle;
    unsigned int uiPad14;
    void* pTarget;
    bool bFlag;
    char cPad21[7];

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    WaitFor3DFunctorLayout()
        : DelayFunctorLayout() {
        pVftable = DAT_142da7ba8;
        kHandle = DAT_1438cce04;
        pTarget = 0;
        bFlag = false;
    }
};

} // namespace GameScript

struct BSTSmartPointerIntrusiveRefCount {
    static void IncRef(GameScript::DelayFunctor* apPtr) {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void DecRef(GameScript::DelayFunctor* apPtr) {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount::IncRef(pPtr);
        }
    }

    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount::DecRef(pPtr);
        }
    }

    void Assign(T* apNew) {
        BSTSmartPointer temp(apNew);
        if (pPtr != temp.pPtr) {
            T* pOld = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = pOld;
        }
    }
};

// src: PC_PDB_2019 0x14143ae50
void FUN_14143ae50(
    const void* apFactory,
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) {
    (void)apFactory;
    GameScript::WaitFor3DFunctorLayout* pObj =
        new GameScript::WaitFor3DFunctorLayout();
    apNewObj.Assign(reinterpret_cast<GameScript::DelayFunctor*>(pObj));
}
}   // namespace f4m_14143ae50

// @f4 0x14143aef0
namespace f4m_14143aef0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_1438cce04;
extern void* DAT_142da7c08[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor() {}

    long uiRefCount;
    unsigned int uiStackID;
};

struct BSPointerHandle {
    unsigned int uiHandle;
    BSPointerHandle() {}
    BSPointerHandle& operator=(unsigned int auiVal) {
        uiHandle = auiVal;
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct DelayFunctorLayout {
    void* pVftable;
    BSIntrusiveRefCounted kRef;
    unsigned int uiStackID;

    DelayFunctorLayout() : kRef(), uiStackID(0) {}
};

struct WaitForResourceRecalcFunctorLayout : public DelayFunctorLayout {
    BSPointerHandle kHandle;
    unsigned int uiPad14;
    void* pTarget;
    bool bFlag;
    char cPad21[7];

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    WaitForResourceRecalcFunctorLayout()
        : DelayFunctorLayout() {
        pVftable = DAT_142da7c08;
        kHandle = DAT_1438cce04;
        pTarget = 0;
        bFlag = false;
    }
};

} // namespace GameScript

struct BSTSmartPointerIntrusiveRefCount {
    static void IncRef(GameScript::DelayFunctor* apPtr) {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void DecRef(GameScript::DelayFunctor* apPtr) {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount::IncRef(pPtr);
        }
    }

    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount::DecRef(pPtr);
        }
    }

    void Assign(T* apNew) {
        BSTSmartPointer temp(apNew);
        if (pPtr != temp.pPtr) {
            T* pOld = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = pOld;
        }
    }
};

// src: PC_PDB_2019 0x14143aef0
void FUN_14143aef0(
    const void* apFactory,
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) {
    (void)apFactory;
    GameScript::WaitForResourceRecalcFunctorLayout* pObj =
        new GameScript::WaitForResourceRecalcFunctorLayout();
    apNewObj.Assign(reinterpret_cast<GameScript::DelayFunctor*>(pObj));
}
}   // namespace f4m_14143aef0

// @f4 0x14143af90
namespace f4m_14143af90 {
void FUN_141417a10(void* apThis);

void* FUN_14143af90(void* apThis)
{
	FUN_141417a10(apThis);
	return apThis;
}
}   // namespace f4m_14143af90

// @f4 0x14143afb0
namespace f4m_14143afb0 {
void FUN_141419710(void* apThis);

void* FUN_14143afb0(void* apThis)
{
	FUN_141419710(apThis);
	return apThis;
}
}   // namespace f4m_14143afb0

// @f4 0x14143afd0
namespace f4m_14143afd0 {
void FUN_1414177e0(void* apThis);

void* FUN_14143afd0(void* apThis)
{
	FUN_1414177e0(apThis);
	return apThis;
}
}   // namespace f4m_14143afd0

// @f4 0x14143aff0
namespace f4m_14143aff0 {
void FUN_1414182d0(void* apThis);

void* FUN_14143aff0(void* apThis)
{
	FUN_1414182d0(apThis);
	return apThis;
}
}   // namespace f4m_14143aff0
