// src/f4staging/f4blk_141370000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141379020
namespace f4m_141379020 {
extern "C" {
    extern const char DAT_142d93390[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141379020 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141379020() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141379020(void*** a, void* dst) {
    _FmtBuf_141379020 b;
    FUN_140550b00(&b, DAT_142d93390, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141379020

// @f4 0x141379090
namespace f4m_141379090 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141379090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141379090

// @f4 0x141379110
namespace f4m_141379110 {
extern char* DAT_1438ccfd0;
extern void FUN_140006a20(void*, void*, uint32_t);

// Param1: dword at +0x00.
struct P1_187 {
    uint32_t f00;           // +0x00
};

bool FUN_141379110(P1_187* p1, void** p2)
{
    void* v = *p2;
    if (v) {
        FUN_140006a20(DAT_1438ccfd0 + 0x200, v, p1->f00);
    }
    return false;
}
}   // namespace f4m_141379110

// @f4 0x141379180
namespace f4m_141379180 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_141379530(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141379180(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_141379530(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141379180

// @f4 0x1413793d0
namespace f4m_1413793d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413793d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413793d0

// @f4 0x1413793f0
namespace f4m_1413793f0 {
struct EventSource;

extern EventSource* DAT_1438ccfd8;

void FUN_140004050(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool FUN_1413793f0(void* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_1413793f0

// @f4 0x141379480
namespace f4m_141379480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141379480(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141379480

// @f4 0x1413794d0
namespace f4m_1413794d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413794d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413794d0

// @f4 0x141379530
namespace f4m_141379530 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_141379530(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141379530

// @f4 0x1413796c0
namespace f4m_1413796c0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_1413796c0 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_1413796c0(const SingleSimpleArgumentCallable_1413796c0& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_1413796c0 {
    const void* vtable;
    SingleSimpleArgumentCallable_1413796c0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_1413796c0(const SingleSimpleArgumentCallable_1413796c0& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_1413796c0(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_1413796c0& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_1413796c0 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_1413796c0));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_1413796c0(callable) : 0;
    return function;
}
}   // namespace f4m_1413796c0

// @f4 0x141379960
namespace f4m_141379960 {
extern void** FUN_141383a10(void* array);
extern void FUN_1426ed160(void* object);
// src: reasoned name; appends and retains an object, returning its final index.
unsigned int AppendRetainedObject(void* array, void* object)
{
    void** slot = FUN_141383a10(array);
    if (slot) {
        *slot = object;
        if (object)
            FUN_1426ed160(object);
    }
    return *reinterpret_cast<unsigned int*>(static_cast<char*>(array) + 0x38) - 1;
}
}   // namespace f4m_141379960

// @f4 0x1413799a0
namespace f4m_1413799a0 {
// A ref-counted object: the count is the first member of this base (a derived class with a
// vtable has it at +8). DecRef returns the count after the decrement.
struct BSIntrusiveRefCounted
{
    void IncRef() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() throw() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }

    unsigned int uiRefCount;  // 0x00
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor() throw();

        unsigned int uiStackID;  // 0x10
    };
}

template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static T0* Acquire(T0* apPtr) throw()
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSIntrusiveRefCounted*>(apPtr)->uiRefCount));
        return apPtr;
    }

    static void Release(T0* apPtr) throw()
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) throw() : pPtr(aRhs.pPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(T0* apPtr) throw() : pPtr(apPtr) { T1<T0>::Acquire(apPtr); }
    ~BSTSmartPointer() throw() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer<T0, T1>& operator=(T0* apRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            T1<T0>::Acquire(apRhs);
            pPtr = apRhs;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            T1<T0>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    T0* pPtr;  // 0x00
};

// One slot of a free list: the constructed element and the next free slot.
template <class T0>
struct BSTFreeListElem
{
    T0& Elem() { return *reinterpret_cast<T0*>(RawElem); }

    // Copies aP0 into the slot (the by-value parameter is the caller's copy of the argument).
    template <class T2>
    void ConstructElem(T2 aP0) throw()
    {
        if (this)
            new (&Elem()) T0(aP0);
    }

    unsigned char RawElem[sizeof(T0)];  // 0x00: the element
    BSTFreeListElem<T0>* pNext;         // 0x08
};

template <class T0>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    // src: PC_PDB_2019 0x1413799a0
    template <class T2>
    bool Allocate(BSTFreeListElem<T0>*& apResult, T2 aP0)
    {
        // Take the lock (0 = free), pop the head of the free list, release the lock (1 = held).
        bool bResult;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
        }
        _mm_mfence();
        if (pFree)
        {
            apResult = pFree;
            pFree = apResult->pNext;
            apResult->pNext = 0;
            bResult = true;
        }
        else
        {
            bResult = false;
            apResult = 0;
        }
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 0, 1);

        // Q14: the functor pointer is read once, right after the unlock, so that this one load serves
        // the copy into the slot and the release of the parameter on both ways out (the game's code
        // loads it before the bResult test). The test of pPtr keeps that load ahead of the branch;
        // it changes nothing on this path, where bResult is already false.
        GameScript::DelayFunctor* pPtr = aP0.pPtr;
        if (bResult)
        {
            apResult->ConstructElem(aP0);
            return true;
        }
        if (pPtr == 0)
            return false;
        return bResult;
    }

    unsigned int uiLock;              // 0x08
    BSTFreeListElem<T0>* pFree;       // 0x10
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// The instantiation the game keeps (BGSGameVM.cpp).
template bool BSTFreeList<DelayFunctorPtr>::Allocate<DelayFunctorPtr>(BSTFreeListElem<DelayFunctorPtr>*& apResult, DelayFunctorPtr aP0);
}   // namespace f4m_1413799a0

// @f4 0x141379ae0
namespace f4m_141379ae0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141379ae0
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141379ae0* next;
};

struct ScatterTable141379ae0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141379ae0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141379ae0(ScatterTable141379ae0* table, ScatterTableEntry141379ae0* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141379ae0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141379ae0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141379ae0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141379ae0

// @f4 0x141379cc0
namespace f4m_141379cc0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141379cc0 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_141379cc0(const SingleSimpleArgumentCallable_141379cc0& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141379cc0 {
    const void* vtable;
    SingleSimpleArgumentCallable_141379cc0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141379cc0(const SingleSimpleArgumentCallable_141379cc0& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141379cc0(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141379cc0& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141379cc0 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141379cc0));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141379cc0(callable) : 0;
    return function;
}
}   // namespace f4m_141379cc0

// @f4 0x141379da0
namespace f4m_141379da0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141379da0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141379da0

// @f4 0x141379df0
namespace f4m_141379df0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141379df0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141379df0

// @f4 0x141379e90
namespace f4m_141379e90 {
struct Target_141379e90 { virtual void v0(); };

struct Sub_141379e90 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual Sub_141379e90* Add(uint32_t id, void* item);
};

struct Mgr_141379e90 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void Apply(Sub_141379e90* s, void* ctx, void* a, void* b, void* c);
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual Sub_141379e90* GetSub();
};

struct Item_141379e90 {
    char pad[0x8c];
    uint16_t count;
};

struct Ctx_141379e90 {
    void* p00;
    void* p08;
    Mgr_141379e90* mgr;
    void* p18;
    char p20[8];
};

struct List_141379e90 {
    Item_141379e90** data;
    uint64_t pad08;
    uint32_t size;

    Item_141379e90** begin() { return size == 0 ? 0 : data; }
    Item_141379e90** end() { return size == 0 ? 0 : data + size; }
};

int FUN_141379e90(List_141379e90* list, Ctx_141379e90* ctx)
{
    Item_141379e90** it = list->begin();
    Item_141379e90** last = list->end();
    for (; it != last; ++it) {
        Item_141379e90* item = *it;
        if (item && item->count) {
            Sub_141379e90* s = ctx->mgr->GetSub();
            Sub_141379e90* r = s->Add(0xa3, *it);
            ctx->mgr->Apply(r, ctx, ctx->p08, ctx->p18, ctx->p20);
        }
    }
    return 1;
}
}   // namespace f4m_141379e90

// @f4 0x141379f40
namespace f4m_141379f40 {
class TESObjectREFR;

void FUN_141379e90(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ProcessUnk18();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ProcessUnk18()
{
    unk18++;
    FUN_141379e90(this);
    unk18--;
}
}   // namespace f4m_141379f40

// @f4 0x141379f60
namespace f4m_141379f60 {
struct Node_141379f60
{
    void* data;                 // 0x00
    Node_141379f60* next;       // 0x08
};

struct Query_141379f60
{
    bool ok;                    // 0x00
    void* arg;                  // 0x08
};

bool FUN_1412d4610(void* data, void* arg) throw();

struct Registry_141379f60
{
    char pad00[8];
    volatile long lock;         // 0x08
    char pad0c[0x0c];
    Node_141379f60* head;       // 0x18

    void FUN_141379f60(Query_141379f60* q);
};

void Registry_141379f60::FUN_141379f60(Query_141379f60* q)
{
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (Node_141379f60* node = head; node; node = node->next)
    {
        q->ok = q->ok && FUN_1412d4610(node->data, q->arg);
        if (!q->ok)
            break;
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_141379f60
