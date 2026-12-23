// src/f4staging/f4blk_1413a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1413a72b0
namespace f4m_1413a72b0 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void FUN_1426e3bc0(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void FUN_1413a72b0(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            FUN_1426e3bc0(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1413a72b0

// @f4 0x1413a7380
namespace f4m_1413a7380 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult FUN_1413a6f90(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = FUN_1413a6f90(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult FUN_1413a7380(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7380 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::FUN_1413a7380(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7380

// @f4 0x1413a7410
namespace f4m_1413a7410 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult FUN_1413a6e70(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = FUN_1413a6e70(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult FUN_1413a7410(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7410 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::FUN_1413a7410(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7410

// @f4 0x1413a74a0
namespace f4m_1413a74a0 {
class Visitor
{
public:
    uint32_t FUN_1413a6f90(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_1413a74a0(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_1413a74a0(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_1413a6f90(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413a74a0

// @f4 0x1413a7520
namespace f4m_1413a7520 {
struct FormVisitor;
struct FormId
{
    uint32_t value;
};

uint32_t FUN_1413a6e70(FormVisitor* visitor, const FormId& id);

struct FormIdArray
{
    FormId* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t count;

    FormId* GetIterator(uint32_t index)
    {
        FormId* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t FUN_1413a7520(FormVisitor* visitor);
};

uint32_t FormIdArray::FUN_1413a7520(FormVisitor* visitor)
{
    FormId* begin = GetIterator(0);
    FormId* end = GetIterator(count);
    uint32_t result = 1;
    while (begin != end)
    {
        FormId id = *begin;
        result = FUN_1413a6e70(visitor, id);
        if (result != 1)
        {
            break;
        }
        ++begin;
    }
    return result;
}
}   // namespace f4m_1413a7520

// @f4 0x1413a75a0
namespace f4m_1413a75a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_8a7466084a65bc66e5a651a5a7392753
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return FUN_1413a6f90(ahActor); }
            BSContainer::ForEachResult FUN_1413a6f90(BSPointerHandle<Actor> ahActor) const;   // <lambda_8a74...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_7d356661ac978a88bed37038154ffeb8
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a75a0
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_8a7466084a65bc66e5a651a5a7392753<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_7d356661ac978a88bed37038154ffeb8>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_7d356661ac978a88bed37038154ffeb8& functor);
    }
}
}   // namespace f4m_1413a75a0

// @f4 0x1413a7650
namespace f4m_1413a7650 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return FUN_1413a6e70(ahActor); }
            BSContainer::ForEachResult FUN_1413a6e70(BSPointerHandle<Actor> ahActor) const;   // <lambda_ceb7...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_ae89de014c9ac0de9be5861038cc5a8c
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a7650
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_ae89de014c9ac0de9be5861038cc5a8c>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_ae89de014c9ac0de9be5861038cc5a8c& functor);
    }
}
}   // namespace f4m_1413a7650

// @f4 0x1413a7700
namespace f4m_1413a7700 {
struct EncounterZone;
typedef void (*EncounterZoneCallback)(EncounterZone* zone);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetNone()
    {
        rawType = 0;
    }
};

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    ScriptType resultType;
    uint8_t argumentMetadata[0x20];
    EncounterZoneCallback callback;
};

extern const void* DAT_142d98f88[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14270da50(NativeFunction* function, const char* name, const char* className, bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = DAT_146a8c9c0;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

NativeFunction* FUN_1413a7700(NativeFunction* function, const char* name,
                            const char* className, EncounterZoneCallback callback)
{
    FUN_14270da50(function, name, className, false, 0);
    function->callback = callback;
    function->vtable = DAT_142d98f88;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetNone();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace f4m_1413a7700

// @f4 0x1413a7ae0
namespace f4m_1413a7ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a7ae0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a7ae0

// @f4 0x1413a7b40
namespace f4m_1413a7b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a7b40(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a7b40

// @f4 0x1413a7ba0
namespace f4m_1413a7ba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a7ba0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a7ba0

// @f4 0x1413a7dd0
namespace f4m_1413a7dd0 {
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
extern "C" void* FUN_1413a7eb0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413a7dd0)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413a7dd0(void* stack, NativeFunction1413a7dd0 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413a7eb0(stack, vm);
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
}   // namespace f4m_1413a7dd0

// @f4 0x1413a7eb0
namespace f4m_1413a7eb0 {
struct ScriptObjectRef_1413a7eb0 {
    void* obj;
};

struct HandlePolicy_1413a7eb0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413a7eb0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413a7eb0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413a7eb0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6a)
void* UnpackScriptForm_1413a7eb0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a7eb0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x6au, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x6au, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a7eb0

// @f4 0x1413a7f70
namespace f4m_1413a7f70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a7f70(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f70

// @f4 0x1413a7f80
namespace f4m_1413a7f80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a7f80(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f80

// @f4 0x1413a7f90
namespace f4m_1413a7f90 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a7f90(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f90

// @f4 0x1413a7fa0
namespace f4m_1413a7fa0 {
class NiObject {
public:
    bool FUN_1413a7fa0();

    void* vtable;
};

bool NiObject::FUN_1413a7fa0()
{
    return vtable != 0;
}
}   // namespace f4m_1413a7fa0

// @f4 0x1413a7fb0
namespace f4m_1413a7fb0 {
struct ScriptVM;
struct ScriptArguments;
struct ScriptOutput;
struct ScratchAllocator;
struct ScriptResult;
typedef void (*ScriptCallback)(ScriptVM*, uint32_t stackId, ScriptArguments*);

struct ScratchBlock
{
    ScratchAllocator* allocator;
};

uint32_t FUN_142704000(ScratchAllocator* allocator, const ScratchBlock* block);
bool FUN_1413a7dd0(ScriptOutput* output, ScriptCallback callback, ScriptVM* vm, uint32_t stackId, ScriptResult* result);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    ScriptCallback callback;
};

bool FUN_1413a7fb0(NativeScriptCall* call, ScriptOutput* output, ScriptVM* vm,
                    uint32_t stackId, ScriptResult* result, const ScratchBlock* block)
{
    FUN_142704000(block->allocator, block);
    return FUN_1413a7dd0(output, call->callback, vm, stackId, result);
}
}   // namespace f4m_1413a7fb0
