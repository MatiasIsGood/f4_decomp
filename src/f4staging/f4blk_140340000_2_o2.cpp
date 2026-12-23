// src/f4staging/f4blk_140340000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403420b0
namespace f4m_1403420b0 {
struct AutoLoadDoorRolloverEventSink;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct AutoLoadDoorRolloverEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<AutoLoadDoorRolloverEvent>
struct AutoLoadDoorRolloverEventSource {
    BSSpinLock lock;
    AutoLoadDoorRolloverEventSinkPtrArray sinks;
    AutoLoadDoorRolloverEventSinkPtrArray pendingRegisters;
    AutoLoadDoorRolloverEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1403420b0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AutoLoadDoorRolloverEventSource::FUN_1403420b0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403420b0

// @f4 0x140342150
namespace f4m_140342150 {
struct ClearQuickContainerEventSink;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct ClearQuickContainerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ClearQuickContainerEvent>
struct ClearQuickContainerEventSource {
    BSSpinLock lock;
    ClearQuickContainerEventSinkPtrArray sinks;
    ClearQuickContainerEventSinkPtrArray pendingRegisters;
    ClearQuickContainerEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_140342150();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ClearQuickContainerEventSource::FUN_140342150()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140342150

// @f4 0x1403421f0
namespace f4m_1403421f0 {
struct DoorLockpick_EventSink;  // BSTEventSink<DoorLockpick::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct DoorLockpick_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<DoorLockpick::Event>
struct DoorLockpick_EventSource {
    BSSpinLock lock;
    DoorLockpick_EventSinkPtrArray sinks;
    DoorLockpick_EventSinkPtrArray pendingRegisters;
    DoorLockpick_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1403421f0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DoorLockpick_EventSource::FUN_1403421f0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403421f0

// @f4 0x140342290
namespace f4m_140342290 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void FUN_140342290(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342290

// @f4 0x140342320
namespace f4m_140342320 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void FUN_140342320(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342320

// @f4 0x140342350
namespace f4m_140342350 {
class TESForm;
class TESObjectDOOR;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory()
{
    FUN_140151c30(32);
    FUN_140151af0(this);
}
}   // namespace f4m_140342350

// @f4 0x1403423b0
namespace f4m_1403423b0 {
struct RegisteredObject1403423b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_1403420b0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_1458e3c58;

void FUN_1403423b0(RegisteredObject1403423b0* self)
{
    FUN_1403420b0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_1458e3c58 = nullptr;
}
}   // namespace f4m_1403423b0

// @f4 0x1403423e0
namespace f4m_1403423e0 {
struct RegisteredObject1403423e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140342150(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_1458e3c50;

void FUN_1403423e0(RegisteredObject1403423e0* self)
{
    FUN_140342150(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_1458e3c50 = nullptr;
}
}   // namespace f4m_1403423e0

// @f4 0x140342430
namespace f4m_140342430 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void FUN_140342430(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342430

// @f4 0x1403425bc
namespace f4m_1403425bc {
struct TESObjectDOORPrimaryBase_1403425bc {
    virtual ~TESObjectDOORPrimaryBase_1403425bc();
    char pad[0x60];
};

struct TESObjectDOORSecondaryBase_1403425bc {
    virtual ~TESObjectDOORSecondaryBase_1403425bc();
};

class TESObjectDOOR : public TESObjectDOORPrimaryBase_1403425bc, public TESObjectDOORSecondaryBase_1403425bc {
public:
    // src: RTTI 0x1403425bc
    virtual ~TESObjectDOOR();
};


template <class T>
void InstantiateVtable_1403425bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1403425bc<TESObjectDOOR>();
}   // namespace f4m_1403425bc

// @f4 0x1403425c8
namespace f4m_1403425c8 {
// src: modding community, bound object components
class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    TESForm* soundTag;
};

namespace BGSMod { namespace Template { class Item; }}

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();

    struct Bound
    {
        short x, y, z;
    };

    Bound boundMin;
    Bound boundMax;
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> objectTemplates;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};

class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

class TESModelTextureSwap : public BaseFormComponent
{
public:
    virtual ~TESModelTextureSwap();
};

// src: reasoned, the components preceding the model in TESObjectDOOR
class DoorForm : public TESBoundObject
{
public:
    TESFullName name;
};

static_assert(sizeof(DoorForm) == 0x78, "Door model offset");

// src: RTTI, TESObjectDOOR model component destructor
class TESObjectDOOR : public DoorForm, public TESModelTextureSwap
{
public:
    virtual ~TESObjectDOOR();
};

TESObjectDOOR::~TESObjectDOOR()
{
}
}   // namespace f4m_1403425c8

// @f4 0x140342610
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140342610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectDOOR;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectDOOR, 32>* FUN_140342610(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342610
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140342680
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140342680 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectDOOR;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectDOOR, 32>* FUN_140342680(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342680
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403426f0
namespace f4m_1403426f0 {
extern void* DAT_1458e3c58;
extern const void* const DAT_142c4b900[];
void FUN_1403420b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    FUN_1403420b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458e3c58 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403426f0

// @f4 0x140342760
namespace f4m_140342760 {
extern void* DAT_1458e3c50;
extern const void* const DAT_142c4b900[];
void FUN_140342150(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearQuickContainerEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearQuickContainerEvent(void* object, uint32_t flags) {
    FUN_140342150(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458e3c50 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342760

// @f4 0x1403427d0
namespace f4m_1403427d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403427d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403427d0

// @f4 0x140342820
namespace f4m_140342820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_140342820(void* apArg1, int apArg2)
{
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140342820

// @f4 0x140342880
namespace f4m_140342880 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140342880(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140342880

// @f4 0x1403428d0
namespace f4m_1403428d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403428d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403428d0

// @f4 0x140342920
namespace f4m_140342920 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14033afc0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140342920(void* object, uint32_t flags)
{
    FUN_14033afc0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140342920

// @f4 0x140342980
namespace f4m_140342980 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140342980(BSTEventSinkAutoLoadDoorRolloverEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::FUN_140342980(BSTEventSinkAutoLoadDoorRolloverEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(data)[index]) BSTEventSinkAutoLoadDoorRolloverEvent*(item);
    }
    return index;
}
}   // namespace f4m_140342980

// @f4 0x1403429e0
namespace f4m_1403429e0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1403429e0(BSTEventSinkClearQuickContainerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::FUN_1403429e0(BSTEventSinkClearQuickContainerEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkClearQuickContainerEvent**>(data)[index]) BSTEventSinkClearQuickContainerEvent*(item);
    }
    return index;
}
}   // namespace f4m_1403429e0

// @f4 0x140342a40
namespace f4m_140342a40 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140342a40(BSTEventSinkDoorLockpick_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::FUN_140342a40(BSTEventSinkDoorLockpick_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDoorLockpick_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDoorLockpick_Event**>(data)[index]) BSTEventSinkDoorLockpick_Event*(item);
    }
    return index;
}
}   // namespace f4m_140342a40

// @f4 0x140342aa0
namespace f4m_140342aa0 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace f4m_140342aa0

// @f4 0x140342ae0
namespace f4m_140342ae0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace f4m_140342ae0

// @f4 0x140342b20
namespace f4m_140342b20 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace f4m_140342b20

// @f4 0x140342b60
namespace f4m_140342b60 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342b60

// @f4 0x140342b90
namespace f4m_140342b90 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearQuickContainerEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342b90

// @f4 0x140342bc0
namespace f4m_140342bc0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDoorLockpick_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342bc0

// @f4 0x140342bf0
namespace f4m_140342bf0 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void FUN_140342bf0(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342bf0

// @f4 0x140342c60
namespace f4m_140342c60 {
class MemoryManager;
class TESObjectDOOR;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectDOOR* FUN_14033ae70(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectDOOR* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectDOOR* ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x150;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14033ae70(storage);
    }
    return nullptr;
}
}   // namespace f4m_140342c60

// @f4 0x140342cf0
namespace f4m_140342cf0 {
// Does nothing (an empty override or callback).
void FUN_140342cf0()
{
}
}   // namespace f4m_140342cf0

// @f4 0x140342d00
namespace f4m_140342d00 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void FUN_141b427e0(void* apThis);

void FUN_140342d00(Object* apThis)
{
	FUN_141b427e0(&apThis->k8);
	apThis->u10 = 0;
}
}   // namespace f4m_140342d00

// @f4 0x140342d30
namespace f4m_140342d30 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectDOORFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x20);
}
}   // namespace f4m_140342d30

// @f4 0x140342d40
namespace f4m_140342d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140342d40(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140342d40

// @f4 0x140342d50
namespace f4m_140342d50 {
int64_t FUN_140342d50(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140342d50

// @f4 0x140342d60
namespace f4m_140342d60 {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_140342d60(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140342d60

// @f4 0x140342d70
namespace f4m_140342d70 {
// src: reasoned - flag bit 4 of the word at +0x10.
struct FlaggedObject
{
	bool FUN_140342d70() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

bool FlaggedObject::FUN_140342d70() const
{
	return (flags >> 4) & 1 ? true : false;
}
}   // namespace f4m_140342d70

// @f4 0x140342d80
namespace f4m_140342d80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectDOORFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140342d80

// @f4 0x140342d90
namespace f4m_140342d90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140342d90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140342d90

// @f4 0x140342da0
namespace f4m_140342da0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectDOORFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4);
}
}   // namespace f4m_140342da0

// @f4 0x140342db0
namespace f4m_140342db0 {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_140342db0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140342db0

// @f4 0x140342dc0
namespace f4m_140342dc0 {
// movzx eax, byte ptr [rcx + 0x217]. // src: reasoned name

unsigned char FUN_140342dc0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x217);
}
}   // namespace f4m_140342dc0

// @f4 0x140342dd0
namespace f4m_140342dd0 {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* g_1458e3c58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton::KillSDM()
{
    if (g_1458e3c58) {
        g_1458e3c58->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        g_1458e3c58 = nullptr;
    }
}
}   // namespace f4m_140342dd0

// @f4 0x140342e00
namespace f4m_140342e00 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* g_1458e3c50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton::KillSDM()
{
    if (g_1458e3c50) {
        g_1458e3c50->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        g_1458e3c50 = nullptr;
    }
}
}   // namespace f4m_140342e00

// @f4 0x140342e30
namespace f4m_140342e30 {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* g_1458e3c58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (g_1458e3c58) {
        g_1458e3c58->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        g_1458e3c58 = nullptr;
    }
}
}   // namespace f4m_140342e30

// @f4 0x140342e60
namespace f4m_140342e60 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* g_1458e3c50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase::KillSDM()
{
    if (g_1458e3c50) {
        g_1458e3c50->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        g_1458e3c50 = nullptr;
    }
}
}   // namespace f4m_140342e60

// @f4 0x140342e90
namespace f4m_140342e90 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace f4m_140342e90

// @f4 0x140342ec0
namespace f4m_140342ec0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearQuickContainerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace f4m_140342ec0

// @f4 0x140342ef0
namespace f4m_140342ef0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDoorLockpick_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace f4m_140342ef0

// @f4 0x140342f20
namespace f4m_140342f20 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140342f20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140342f20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140342f20;
class Unknown140342f20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140342f20 {
public:
    virtual ~UnknownSink140342f20();
    virtual int ProcessEvent(const UnknownEvent140342f20* event, Unknown140342f20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140342f20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140342f20*> sinks;
    BSTArray<UnknownSink140342f20*> pendingRegisters;
    BSTArray<UnknownSink140342f20*> pendingUnregisters;
    int8_t notifying;

    void FUN_140342f20(const UnknownEvent140342f20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140342f20::FUN_140342f20(const UnknownEvent140342f20* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140342f20
