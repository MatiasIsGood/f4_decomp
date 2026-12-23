// src/f4staging/f4blk_140a50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a5b010
namespace f4m_140a5b010 {

extern void* DAT_145a64328;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58930(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b010(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58930(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64328 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b010

// @f4 0x140a5b080
namespace f4m_140a5b080 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace BSTGlobalEvent
{
    struct KillSDMEvent;
}

// src: RTTI (vtable ??_7?$BSTEventSink@UKillSDMEvent@BSTGlobalEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

// Stand-in for the event source member; its destructor is FUN_140a589d0.
class EventSourceMember_FUN_140a589d0
{
public:
    ~EventSourceMember_FUN_140a589d0() throw();

    char data[0x58];
};

extern void* DAT_145a64350;     // the event source singleton

// Clears the singleton pointer when the instance goes away.
struct SingletonSDM_140a5b080
{
    ~SingletonSDM_140a5b080() { DAT_145a64350 = 0; }
};

// src: RTTI (BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>, slot 0)
class ForcedEnemyHealthEventSource_140a5b080 : public SingletonSDM_140a5b080, public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_140a5b080(uint32_t flags);

    void* pad08;
    EventSourceMember_FUN_140a589d0 source;     // 0x10
};

// Deleting destructor.
void* ForcedEnemyHealthEventSource_140a5b080::FUN_140a5b080(uint32_t flags)
{
    this->ForcedEnemyHealthEventSource_140a5b080::~ForcedEnemyHealthEventSource_140a5b080();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140a5b080

// @f4 0x140a5b0f0
namespace f4m_140a5b0f0 {

extern void* DAT_145a64378;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58a70(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b0f0(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58a70(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64378 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b0f0

// @f4 0x140a5b160
namespace f4m_140a5b160 {

extern void* DAT_145a64368;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58b10(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b160(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58b10(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64368 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b160

// @f4 0x140a5b1d0
namespace f4m_140a5b1d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64338;

struct EventSource140a5b1d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a5b1d0* FUN_140a5b1d0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a58bb0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a5b1d0* EventSource140a5b1d0::FUN_140a5b1d0(uint32_t flags)
{
    FUN_140a58bb0(source);
    vftable = DAT_142c4b900;
    DAT_145a64338 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a5b1d0

// @f4 0x140a5b240
namespace f4m_140a5b240 {

extern void* DAT_145a64330;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58c50(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b240(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58c50(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64330 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b240

// @f4 0x140a5b2b0
namespace f4m_140a5b2b0 {

extern void* DAT_145a64380;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58cf0(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b2b0(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58cf0(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64380 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b2b0

// @f4 0x140a5b320
namespace f4m_140a5b320 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a642f0;

struct EventSource140a5b320 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a5b320* FUN_140a5b320(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a58d90(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a5b320* EventSource140a5b320::FUN_140a5b320(uint32_t flags)
{
    FUN_140a58d90(source);
    vftable = DAT_142c4b900;
    DAT_145a642f0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a5b320

// @f4 0x140a5b390
namespace f4m_140a5b390 {

extern void* DAT_145a64320;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58e30(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b390(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58e30(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64320 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b390

// @f4 0x140a5b400
namespace f4m_140a5b400 {

extern void* DAT_145a64348;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a58ed0(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a5b400(EventSinkObject* object, uint32_t flags)
{
    FUN_140a58ed0(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a64348 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}



}   // namespace f4m_140a5b400

// @f4 0x140a5b470
namespace f4m_140a5b470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a50f20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a5b470(void* apArg1, int apArg2)
{
    FUN_140a50f20(apArg1, apArg2);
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
}   // namespace f4m_140a5b470

// @f4 0x140a5b4d0
namespace f4m_140a5b4d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a51a60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a5b4d0(void* apArg1, int apArg2)
{
    FUN_140a51a60(apArg1, apArg2);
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
}   // namespace f4m_140a5b4d0

// @f4 0x140a5b530
namespace f4m_140a5b530 {
// Stand-in for an object holding two reference-counted handles.  src: reasoned
// from the release calls; the class has no shared header yet.
class RefHolder {
public:
    void* FUN_140a5b530(unsigned int flags);

    void* first;
    void* second;
};

void FUN_141b41e60(void* handle);
void FUN_141b427e0(void* handle);
void FUN_141b0f450(char* memoryManager, int* state);
void FUN_141b0f2e0(char* memoryManager, void* block, unsigned int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

void* RefHolder::FUN_140a5b530(unsigned int flags)
{
    FUN_141b41e60(&this->second);
    FUN_141b427e0(&this->first);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_140a5b530

// @f4 0x140a5b5a0
namespace f4m_140a5b5a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b5a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b5a0

// @f4 0x140a5b600
namespace f4m_140a5b600 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b600(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b600

// @f4 0x140a5b660
namespace f4m_140a5b660 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b660(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b660

// @f4 0x140a5b6c0
namespace f4m_140a5b6c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b6c0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b6c0

// @f4 0x140a5b720
namespace f4m_140a5b720 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b720(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b720

// @f4 0x140a5b780
namespace f4m_140a5b780 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b780(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b780

// @f4 0x140a5b7e0
namespace f4m_140a5b7e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b7e0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b7e0

// @f4 0x140a5b840
namespace f4m_140a5b840 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b840(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b840

// @f4 0x140a5b8a0
namespace f4m_140a5b8a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b8a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b8a0

// @f4 0x140a5b900
namespace f4m_140a5b900 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b900(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b900

// @f4 0x140a5b960
namespace f4m_140a5b960 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b960(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b960

// @f4 0x140a5b9c0
namespace f4m_140a5b9c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5b9c0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5b9c0

// @f4 0x140a5ba20
namespace f4m_140a5ba20 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5ba20(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5ba20

// @f4 0x140a5ba80
namespace f4m_140a5ba80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5ba80(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5ba80

// @f4 0x140a5bae0
namespace f4m_140a5bae0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5bae0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5bae0

// @f4 0x140a5bb40
namespace f4m_140a5bb40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5bb40(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5bb40

// @f4 0x140a5bba0
namespace f4m_140a5bba0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5bba0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5bba0

// @f4 0x140a5bc00
namespace f4m_140a5bc00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5bc00(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5bc00

// @f4 0x140a5bc60
namespace f4m_140a5bc60 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a5bc60(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a5bc60

// @f4 0x140a5bcc0
namespace f4m_140a5bcc0 {
struct BSTEventSinkColorUpdateEvent;  // BSTEventSink<ColorUpdateEvent>

// BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkColorUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkColorUpdateEvent*));
}
}   // namespace f4m_140a5bcc0

// @f4 0x140a5bd00
namespace f4m_140a5bd00 {
struct BSTEventSinkDoBeforeNewOrLoadCompletedEvent;  // BSTEventSink<DoBeforeNewOrLoadCompletedEvent>

// BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDoBeforeNewOrLoadCompletedEvent*));
}
}   // namespace f4m_140a5bd00

// @f4 0x140a5bd40
namespace f4m_140a5bd40 {
struct BSTEventSinkQueueSurvivalBumpDownMessage;  // BSTEventSink<QueueSurvivalBumpDownMessage>

// BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkQueueSurvivalBumpDownMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQueueSurvivalBumpDownMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQueueSurvivalBumpDownMessage*));
}
}   // namespace f4m_140a5bd40

// @f4 0x140a5bd80
namespace f4m_140a5bd80 {
struct BSTEventSinkRevertPlayerCharacterEvent;  // BSTEventSink<RevertPlayerCharacterEvent>

// BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRevertPlayerCharacterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRevertPlayerCharacterEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRevertPlayerCharacterEvent*));
}
}   // namespace f4m_140a5bd80

// @f4 0x140a5bdc0
namespace f4m_140a5bdc0 {
struct BSTEventSinkBSTValueRequestEventConditionBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventConditionBoyEvent*));
}
}   // namespace f4m_140a5bdc0

// @f4 0x140a5be00
namespace f4m_140a5be00 {
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayState;  // BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventFaderMenuDisplayState*));
}
}   // namespace f4m_140a5be00

// @f4 0x140a5be40
namespace f4m_140a5be40 {
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent*));
}
}   // namespace f4m_140a5be40

// @f4 0x140a5be80
namespace f4m_140a5be80 {
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent*));
}
}   // namespace f4m_140a5be80

// @f4 0x140a5bec0
namespace f4m_140a5bec0 {
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent;  // BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent*));
}
}   // namespace f4m_140a5bec0

// @f4 0x140a5bf00
namespace f4m_140a5bf00 {
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent;  // BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent*));
}
}   // namespace f4m_140a5bf00

// @f4 0x140a5bf40
namespace f4m_140a5bf40 {
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent*));
}
}   // namespace f4m_140a5bf40

// @f4 0x140a5bf80
namespace f4m_140a5bf80 {
struct BSTEventSinkConditionBoyEvent;  // BSTEventSink<ConditionBoyEvent>

// BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkConditionBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkConditionBoyEvent*));
}
}   // namespace f4m_140a5bf80

// @f4 0x140a5bfc0
namespace f4m_140a5bfc0 {
struct BSTEventSinkFaderMenuDisplayState;  // BSTEventSink<FaderMenuDisplayState>

// BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>
struct BSTEventSinkFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFaderMenuDisplayStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFaderMenuDisplayState*));
}
}   // namespace f4m_140a5bfc0
