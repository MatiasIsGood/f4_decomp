// src/f4staging/f4blk_140ec0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x140ec9210
namespace f4m_140ec9210 {
uint64_t FUN_1401a61d0(uint64_t);

uint32_t FUN_140ec9210(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value111) = value141;
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value111 + 0x8);
        if (!(value241 == 0)) {
            *reinterpret_cast<uint32_t*>(value241 + 0x20) = (value181 < 1) ? 1 : value181;
        }
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value541);
        if (!(value611 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value571);
            const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value611 + 0x1a);
            const uint32_t value771 = *reinterpret_cast<const uint32_t*>(value691);
            if (!(static_cast<uint32_t>(value721) != value771)) {
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value571 + 0x8);
                const uint64_t callResult891 = FUN_1401a61d0(value541);
                *reinterpret_cast<uint32_t*>(value821) = (*reinterpret_cast<const uint32_t*>(value821) + static_cast<uint32_t>(callResult891));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ec9210

// @f4 0x140ec9310
namespace f4m_140ec9310 {
struct HandleRefObject_140ec9310
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140ec9310
{
    char pad000[0x20];
    HandleRefObject_140ec9310 handleRef;   // 0x20
    char pad030[0xe0 - 0x30];
    void* field_e0;
};

struct Target_140ec9310
{
    void* slot;     // 0
    void* sink;     // 8
};

struct Ctx_140ec9310
{
    float* value;
    void* sink;
};

struct Visitor_140ec9310
{
    Ctx_140ec9310* ctx;

    int FUN_140ec9310(void* unused, const uint32_t* handle);
};

void FUN_14000ab60(const uint32_t* handle, Reference_140ec9310** reference);
bool FUN_140ec7590(Reference_140ec9310* ref, float value);
bool FUN_1412707b0(void* a, void* b);
Reference_140ec9310** FUN_14024b470(void* sink);
extern void* DAT_145a5fc90;

int Visitor_140ec9310::FUN_140ec9310(void* unused, const uint32_t* handle)
{
    Reference_140ec9310* found = 0;
    FUN_14000ab60(handle, &found);
    Reference_140ec9310* reference = found;
    if (reference)
    {
        Ctx_140ec9310* c = ctx;
        if (FUN_140ec7590(reference, *c->value) && FUN_1412707b0(DAT_145a5fc90, reference->field_e0))
        {
            Reference_140ec9310** slot = FUN_14024b470(c->sink);
            if (slot)
                *slot = reference;
        }
        HandleRefObject_140ec9310* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140ec9310

// @f4 0x140ec9460
namespace f4m_140ec9460 {
struct Object_140ec9460;
struct Object2_140ec9460;
struct Object3_140ec9460;
struct Object4_140ec9460;
struct Object5_140ec9460;
struct Object6_140ec9460;

struct Object_140ec9460
{
    Object3_140ec9460* m0; 
    Object5_140ec9460* m8; 
};

struct Object2_140ec9460
{
    int m0; 
    uint8_t pad4[0x4];
    void* m8; 
};

struct Object3_140ec9460
{
    void* m0; 
    Object4_140ec9460* m8; 
};

struct Object4_140ec9460
{
    uint8_t pad0[0x20];
    int m20; 
};

struct Object5_140ec9460
{
    void* m0; 
    void* m8; 
};

struct Object6_140ec9460
{
    void* m0; 
};

extern void* DAT_145a5fc90;
Object6_140ec9460* FUN_14024b470(void*);
extern "C" unsigned char FUN_1412707b0(void*, void*, void*);

int FUN_140ec9460(Object_140ec9460* apArg1, Object2_140ec9460* apArg2)
{
    int value9 = 1;
    if (apArg2 != 0)
    {
        Object3_140ec9460* value = apArg1->m0;
        int value2 = apArg2->m0;
        apArg1->m0->m0 = apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object5_140ec9460* value4 = apArg1->m8;
        Object3_140ec9460* value5 = apArg1->m0;
        void* arg2 = value5->m0;
        unsigned char result = FUN_1412707b0(DAT_145a5fc90, arg2, value);
        int value8 = 1;
        if (result != 0)
        {
            void* value6 = value4->m8;
            Object6_140ec9460* result2 = (Object6_140ec9460*)FUN_14024b470(value4->m0);
            if (result2 != 0)
            {
                result2->m0 = value6;
            }
            value8 = 0;
        }
        value9 = value8;
    }
    return value9;
}
}   // namespace f4m_140ec9460

// @f4 0x140ec9500
namespace f4m_140ec9500 {
struct Form_140ec9500
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ec9500
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140ec9500** form);

struct Functor_140ec9500
{
    const uint8_t* formType;
    Collector_140ec9500** collector;

    uint32_t operator()(Form_140ec9500** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140ec9500(Functor_140ec9500* self, Form_140ec9500** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ec9500

// @f4 0x140ec9590
namespace f4m_140ec9590 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void FUN_140fc7320(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to FUN_140fc7320 for the event's target
// when there is one; returns 1.
uint32_t FUN_140ec9590(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        FUN_140fc7320(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec9590

// @f4 0x140ec95e0
namespace f4m_140ec95e0 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void FUN_140fc7320(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to FUN_140fc7320 for the event's target
// when there is one; returns 1.
uint32_t FUN_140ec95e0(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        FUN_140fc7320(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec95e0

// @f4 0x140ec9720
namespace f4m_140ec9720 {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void FUN_140fc7320(void* first, float value, void* third);

int FUN_140ec9720(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            FUN_140fc7320(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace f4m_140ec9720

// @f4 0x140ec9790
namespace f4m_140ec9790 {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void FUN_140fc7320(void* first, float value, void* third);

int FUN_140ec9790(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            FUN_140fc7320(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace f4m_140ec9790

// @f4 0x140ec9a30
namespace f4m_140ec9a30 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9a30(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9a30

// @f4 0x140ec9aa0
namespace f4m_140ec9aa0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9aa0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9aa0

// @f4 0x140ec9b10
namespace f4m_140ec9b10 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9b10(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9b10

// @f4 0x140ec9b80
namespace f4m_140ec9b80 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9b80(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9b80

// @f4 0x140ec9bf0
namespace f4m_140ec9bf0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9bf0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9bf0

// @f4 0x140ec9c60
namespace f4m_140ec9c60 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9c60(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9c60

// @f4 0x140ec9cd0
namespace f4m_140ec9cd0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9cd0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9cd0

// @f4 0x140ec9d40
namespace f4m_140ec9d40 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9d40(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9d40

// @f4 0x140ec9db0
namespace f4m_140ec9db0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140ec9db0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140ec9db0

// @f4 0x140ec9e20
namespace f4m_140ec9e20 {
// src: PC_PDB_2019 0x140ec9e20
// BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::Add<BShkbAnimationGraph*>(
//     BShkbAnimationGraph* aP0) (Game/AI/PlayerCharacter.cpp): appends the graph's movement-data event source.

class BSMovementDataChangedEvent;


// src: PC_PDB_2019 (BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator>, layout only)
class EventSinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSTEventSource<Event>)
template <class Event>
class BSTEventSource
{
public:
    EventSinkArray Sinks;                 // 00
    EventSinkArray PendingRegisters;      // 18
    EventSinkArray PendingUnregisters;    // 30
    BSSpinLock SinksLock;                 // 48
    bool bNotifying;                      // 50
};

class BSActiveGraphIfInactiveEvent;

// src: PC_PDB_2019 (BSIRagdollDriver + BSIntrusiveRefCounted, the leading bases of BShkbAnimationGraph)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};
class BSAnimationGraphEvent;

// src: PC_PDB_2019 (BShkbAnimationGraph), its bases up to the movement-data event source at +0xc0
class BShkbAnimationGraph
    : public BSIRagdollDriver
    , public BSIntrusiveRefCounted
    , public BSTEventSource<BSActiveGraphIfInactiveEvent>
    , public BSTEventSource<BSAnimationGraphEvent>
    , public BSTEventSource<BSMovementDataChangedEvent>
{
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U aP0)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&((T*)this->data)[uiIndex]) T(aP0);
        return uiIndex;
    }
};

template unsigned int BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>
    ::Add<BShkbAnimationGraph*>(BShkbAnimationGraph* aP0);
}   // namespace f4m_140ec9e20

// @f4 0x140ec9ea0
namespace f4m_140ec9ea0 {
// Stand-ins for the game types used by this array's element conversion.
class BSScrapArrayAllocator {
public:
    void* data;
};

class BSTransformDeltaEvent {};

template <class T>
class BSTEventSource {
public:
    void* vftable;
    unsigned char rest[0x50];
};

class BShkbAnimationGraph {};

// The array object's fields at their observed offsets.
struct EventSourceArray {
    BSScrapArrayAllocator allocator;                                // +0x00
    BSTEventSource<BSTransformDeltaEvent>** data;                   // +0x08
    uint32_t capacity;                                              // +0x10
    uint32_t pad14;                                                 // +0x14
    BSTArrayBase base;                                              // +0x18
};

unsigned int FUN_140ec9ea0(EventSourceArray* pthis, BShkbAnimationGraph* aP0) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&pthis->allocator);
    uint32_t index = pthis->base.AddUninitialized(functor, pthis->capacity, 8);

    if (index != (uint32_t)-1) {
        BSTEventSource<BSTransformDeltaEvent>** slot = pthis->data + index;
        if (slot) {
            BSTEventSource<BSTransformDeltaEvent>* value = aP0
                ? reinterpret_cast<BSTEventSource<BSTransformDeltaEvent>*>(reinterpret_cast<char*>(aP0) + 0x170)
                : 0;
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_140ec9ea0

// @f4 0x140ec9f20
namespace f4m_140ec9f20 {
// A reference-counted object's count word: the count sits in the low half and the handle
// flag word above it.  src: reasoned name
union RefWord {
    uint32_t raw;
    struct {
        uint16_t count;
        uint16_t handleFlags;
    };
};

struct RefObject {
    void* typeInfo;  // 0x00
    RefWord word;    // 0x08
};

// The dynamic array of object pointers, held as a heap allocator block plus the element count.
struct RefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140ec9f20(RefObject* object);
};

// Appends a pointer to the array, taking a handle reference on the object first.
uint32_t RefObjectArray::FUN_140ec9f20(RefObject* object) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(RefObject*));
    if (index != (uint32_t)-1) {
        RefObject** slot = static_cast<RefObject**>(data) + index;
        if (slot) {
            if (object != 0 && object->word.handleFlags != 0) {
                uint32_t old, next;
                do {
                    old = object->word.raw;
                    next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->word.raw, next, old) != (long)old);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_140ec9f20

// @f4 0x140ec9fb0
namespace f4m_140ec9fb0 {
// FUN_140ec9fb0: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t FUN_140ec9fb0(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}
}   // namespace f4m_140ec9fb0
