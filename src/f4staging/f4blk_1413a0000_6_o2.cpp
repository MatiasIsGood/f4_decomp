// src/f4staging/f4blk_1413a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413a6050
namespace f4m_1413a6050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a6050(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413a6050

// @f4 0x1413a6150
namespace f4m_1413a6150 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413a6250(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413a6150)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413a6150(void* stack, NativeFunction1413a6150 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413a6250(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413a6150

// @f4 0x1413a6230
namespace f4m_1413a6230 {
void FUN_1413a5b70(void* apThis);

void* FUN_1413a6230(void* apThis)
{
	FUN_1413a5b70(apThis);
	return apThis;
}
}   // namespace f4m_1413a6230

// @f4 0x1413a6250
namespace f4m_1413a6250 {
// BSScript::TypeTraits<BGSBaseAlias *>::ExtractFromVariable  // src: PDB 1.10.155
struct BSScriptVariable
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 DAT_14671e578;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int FUN_1404de1a0(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* FUN_1426ef0f0(BSScriptVariable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 FUN_1426ec110(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

const void* FUN_1413a6250(BSScriptVariable* akVar, void* arVM)
{
    const void* result = nullptr;
    bool isObject = FUN_1404de1a0(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = FUN_1426ef0f0(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)DAT_14671e578;
            unsigned __int64 handle = FUN_1426ec110(object);
            if (vtable->HandleIsType((void*)DAT_14671e578, 0xa0, handle))
            {
                object = FUN_1426ef0f0(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = FUN_1426ec110(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                            ->IsHandleLoaded((void*)DAT_14671e578, handle))
                    {
                        result = ((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                                     ->GetObjectForHandle((void*)DAT_14671e578, 0xa0, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a6250

// @f4 0x1413a6310
namespace f4m_1413a6310 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a6310(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a6310

// @f4 0x1413a6320
namespace f4m_1413a6320 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a6320(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a6320

// @f4 0x1413a6330
namespace f4m_1413a6330 {
class NiObject {
public:
    bool FUN_1413a6330();

    void* vtable;
};

bool NiObject::FUN_1413a6330()
{
    return vtable != 0;
}
}   // namespace f4m_1413a6330

// @f4 0x1413a6340
namespace f4m_1413a6340 {
class BGSBaseAlias;
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413a60b0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSBaseAlias, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413a60b0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSBaseAlias, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a6340

// @f4 0x1413a63a0
namespace f4m_1413a63a0 {
class BGSBaseAlias;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413a6150(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSBaseAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413a6150(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSBaseAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a63a0

// @f4 0x1413a6400
namespace f4m_1413a6400 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a6400(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 80, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a6400

// @f4 0x1413a6480
namespace f4m_1413a6480 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a6480(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 80, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a6480

// @f4 0x1413a6500
namespace f4m_1413a6500 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a6500_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a6500_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a6500(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xa0, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a6500

// @f4 0x1413a6570
namespace f4m_1413a6570 {
// The "ConstructibleObject" form type name, kept as a plain data blob.  src: string in the executable
extern "C" char DAT_142d98c90[];

// The registry that receives a form type and its name.  src: reasoned name
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.  src: reasoned name
struct FormTypeOwner
{
    FormTypeRegistry* m_pRegistry;  // 0x00
};

// Registers the ConstructibleObject form type (0x8F) with the registry.  src: reasoned name
void RegisterConstructibleObjectType(FormTypeOwner* pOwner)
{
    pOwner->m_pRegistry->RegisterType(0x8F, DAT_142d98c90);
}
}   // namespace f4m_1413a6570

// @f4 0x1413a6590
namespace f4m_1413a6590 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1413a6590(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413a6590

// @f4 0x1413a65b0
namespace f4m_1413a65b0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413a65b0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413a65b0

// @f4 0x1413a65f0
namespace f4m_1413a65f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1413a65f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413a65f0

// @f4 0x1413a6600
namespace f4m_1413a6600 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a6600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6600

// @f4 0x1413a6650
namespace f4m_1413a6650 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413a6650 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413a6650 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413a6650* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413a6650* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413a6650(void* context, Entry1413a6650** item)
{
    EntryManager1413a6650* manager = DAT_1458cd0a0;
    Entry1413a6650* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413a6650

// @f4 0x1413a66a0
namespace f4m_1413a66a0 {
void FUN_140372c90(void*, uint32_t);
void FUN_140372d50(void*, int);

void FUN_1413a66a0(void*, uint32_t value2, void* object)
{
    FUN_140372c90(object, value2 | 0xffffffff);
    FUN_140372d50(object, 0);
}
}   // namespace f4m_1413a66a0

// @f4 0x1413a6880
namespace f4m_1413a6880 {
// The block of a BSTArray on the scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapPointerCollector {
    uint32_t FUN_1413a6880(void* item);

    ScrapPointerArray* array;
};

// Appends item to the collected array; always continues.
uint32_t ScrapPointerCollector::FUN_1413a6880(void* item) {
    ScrapPointerArray* items = array;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items->allocator);
    uint32_t index = items->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}
}   // namespace f4m_1413a6880

// @f4 0x1413a6900
namespace f4m_1413a6900 {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class BGSEncounterZone;
class Actor;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { if (size == 0) return 0; return static_cast<T*>(data); }
    BSTArrayIterator<T> end() { if (size == 0) return 0; return static_cast<T*>(data) + size; }
};
template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess
};
class PositionPlayerEvent;
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
};

extern ProcessLists* DAT_1458cee98;  // pinstanceS

namespace BSContainer {
    enum ForEachResult { STOP, CONTINUE };
}

// Counting visitor the lambda captures by reference (adds one per matching actor). Name is a guess.
struct CountActor {
    int& count;
};

struct lambda_8a7466084a65bc66e5a651a5a7392753 {
    BGSEncounterZone* apSelf;
    BGSKeyword*& required;
    BGSKeyword*& excluded;
    CountActor& visitor;
};

extern BSContainer::ForEachResult FUN_1413a6f90(
    const lambda_8a7466084a65bc66e5a651a5a7392753*, ActorHandle);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413a6900
int mem_EncounterZone_CountActors(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    BGSEncounterZone* apSelf, BGSKeyword* arg1, BGSKeyword* arg2)
{
    int count = 0;
    CountActor visitor = { count };
    BGSKeyword* required = arg1;
    BGSKeyword* excluded = arg2;
    lambda_8a7466084a65bc66e5a651a5a7392753 visit = { apSelf, required, excluded, visitor };
    ProcessLists* lists = DAT_1458cee98;
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    for (unsigned int level = 0; level < 4 && result == BSContainer::CONTINUE; ++level) {
        BSTArray<ActorHandle>* actors = lists->AllProcessArrays[level];
        for (ActorHandle handle : *actors) {
            result = FUN_1413a6f90(&visit, handle);
            if (result != BSContainer::CONTINUE)
                break;
        }
    }
    return count;
}
}
}
}   // namespace f4m_1413a6900

// @f4 0x1413a6a10
namespace f4m_1413a6a10 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 106 as "EncounterZone".  src: STRING "EncounterZone"
void FUN_1413a6a10(Holder* holder)
{
    holder->sink->Report(106, "EncounterZone");
}
}   // namespace f4m_1413a6a10

// @f4 0x1413a6c20
namespace f4m_1413a6c20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a6c20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6c20

// @f4 0x1413a6ca0
namespace f4m_1413a6ca0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a6ca0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6ca0

// @f4 0x1413a6d30
namespace f4m_1413a6d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413a6d30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413a6d30

// @f4 0x1413a6d80
namespace f4m_1413a6d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413a6d80(ManagedObject* const& object)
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
}   // namespace f4m_1413a6d80

// @f4 0x1413a6e00
namespace f4m_1413a6e00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413a6e00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a6e00

// @f4 0x1413a6e20
namespace f4m_1413a6e20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413a6e20(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a6e20
