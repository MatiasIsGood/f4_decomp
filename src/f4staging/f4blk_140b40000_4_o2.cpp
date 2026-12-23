// src/f4staging/f4blk_140b40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b440e0
namespace f4m_140b440e0 {
struct Uchar;  // uchar
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b440e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UcharArray::FUN_140b440e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b440e0

// @f4 0x140b44190
namespace f4m_140b44190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* status);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct StringEntry
{
    uint32_t hash;
    uint32_t handle;
    const char* text;
};

void FUN_140b44eb0(StringEntry* entry, uint32_t* handle);

inline void FreeStringEntries(StringEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t size;
    uint32_t freeCount;
    void* allocatorContext;
    void* endOfChain;
    StringEntry* entries;

    void FUN_140b44190();
};

void StringTable::FUN_140b44190()
{
    StringEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->text)
            {
                FUN_140b44eb0(entry, &entry->handle);
                entry->text = 0;
            }
            ++entry;
        }
        FreeStringEntries(entries);
        capacity = 0;
        size = 0;
        entries = 0;
        freeCount = 0;
    }
    else
    {
        capacity = 0;
        size = 0;
        freeCount = 0;
    }
}
}   // namespace f4m_140b44190

// @f4 0x140b44290
namespace f4m_140b44290 {
void FUN_141b41e60(char*);
extern char DAT_142d1e1f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b44290(char* arg0)
{
    FUN_141b41e60((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = DAT_142d1e1f8;
}
}   // namespace f4m_140b44290

// @f4 0x140b442f0
namespace f4m_140b442f0 {
void FUN_141b41e60(char*);
extern char DAT_142d1e1f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b442f0(char* arg0)
{
    FUN_141b41e60((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = DAT_142d1e1f8;
}
}   // namespace f4m_140b442f0

// @f4 0x140b44420
namespace f4m_140b44420 {
void FUN_140b45c10(void*);

int FUN_140b44420(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140b45c10(v1);
    return 1;
}
}   // namespace f4m_140b44420

// @f4 0x140b44440
namespace f4m_140b44440 {
void FUN_140b41160(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b44440(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_140b41160(value2, value1);
    }
}
}   // namespace f4m_140b44440

// @f4 0x140b44540
namespace f4m_140b44540 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ChargenCharacterUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UChargenCharacterUpdateEvent@@@@)
template <>
class BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChargenCharacterUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChargenCharacterUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ChargenCharacterUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44540

// @f4 0x140b44590
namespace f4m_140b44590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b44590(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b44590

// @f4 0x140b445e0
namespace f4m_140b445e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cab290(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b445e0(void* apArg1, int apArg2)
{
    FUN_140cab290(apArg1, apArg2);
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
}   // namespace f4m_140b445e0

// @f4 0x140b44640
namespace f4m_140b44640 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7InputEvent@@6B@)
class InputEvent
{
public:
    virtual ~InputEvent() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    char pad08[0x28 - 0x8];
};

// Stand-in for the event's name member; its destructor is FUN_141b41e60.
class EventName_FUN_141b41e60
{
public:
    ~EventName_FUN_141b41e60() throw();

    const char* data;
};

// src: RTTI (ButtonEvent, virtual slot 0: deleting destructor)
class ButtonEvent : public InputEvent
{
public:

    void* FUN_140b44640(uint32_t flags);

    EventName_FUN_141b41e60 name;   // 0x28
};

// Destroys the event and frees it when bit 0 of the flags is set.
void* ButtonEvent::FUN_140b44640(uint32_t flags)
{
    this->ButtonEvent::~ButtonEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140b44640

// @f4 0x140b446b0
namespace f4m_140b446b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVChangePresetConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ChangePresetConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ChangePresetConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ChangePresetConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ChangePresetConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ChangePresetConfirmCallback::~ChangePresetConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b446b0

// @f4 0x140b44700
namespace f4m_140b44700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ExitConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ExitConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ExitConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ExitConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ExitConfirmCallback::~ExitConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44700

// @f4 0x140b44750
namespace f4m_140b44750 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* FUN_140b44750(InputEvent_140b44750* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b44750

// @f4 0x140b447c0
namespace f4m_140b447c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (slot 0 of InputEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InputEvent* object, unsigned int flags)
{
    object->InputEvent::~InputEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b447c0

// @f4 0x140b44810
namespace f4m_140b44810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AULooksInputRepeatHandler@@)
struct LooksInputRepeatHandler : public BSInputEventUser {
public:
    virtual ~LooksInputRepeatHandler() {}
};

// src: RTTI (slot 0 of LooksInputRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksInputRepeatHandler* object, unsigned int flags)
{
    object->LooksInputRepeatHandler::~LooksInputRepeatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44810

// @f4 0x140b44860
namespace f4m_140b44860 {
extern "C" void FUN_140b3ced0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b44860(unsigned int flag);
};

void *ObjectStub::FUN_140b44860(unsigned int flag)
{
    FUN_140b3ced0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b44860

// @f4 0x140b448a0
namespace f4m_140b448a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b448a0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b448a0

// @f4 0x140b44900
namespace f4m_140b44900 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b44900(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b44900

// @f4 0x140b44960
namespace f4m_140b44960 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkChargenCharacterUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkChargenCharacterUpdateEvent*));
}
}   // namespace f4m_140b44960

// @f4 0x140b449a0
namespace f4m_140b449a0 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLooksMenuEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b449a0

// @f4 0x140b449e0
namespace f4m_140b449e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140b449e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b449e0

// @f4 0x140b44af0
namespace f4m_140b44af0 {
struct Uchar;  // uchar

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44af0

// @f4 0x140b44b20
namespace f4m_140b44b20 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLooksMenuEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44b20

// @f4 0x140b44c50
namespace f4m_140b44c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b44c50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b44c50

// @f4 0x140b44ca0
namespace f4m_140b44ca0 {
// Does nothing (an empty override or callback).
void FUN_140b44ca0()
{
}
}   // namespace f4m_140b44ca0

// @f4 0x140b44cb0
namespace f4m_140b44cb0 {
// Does nothing (an empty override or callback).
void FUN_140b44cb0()
{
}
}   // namespace f4m_140b44cb0

// @f4 0x140b44cc0
namespace f4m_140b44cc0 {
// Does nothing (an empty override or callback).
void FUN_140b44cc0()
{
}
}   // namespace f4m_140b44cc0

// @f4 0x140b44cd0
namespace f4m_140b44cd0 {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* FUN_140b44cd0(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace f4m_140b44cd0

// @f4 0x140b44d00
namespace f4m_140b44d00 {
// FUN_140b44d00: entry a_index of the pointer array at +0x78, or null when a_index is not below the count at +0x88.
// src: reasoned (name unknown)
struct Object_140b44d00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void**   data;  // 78
    uint32_t capacity;  // 80
    uint32_t unk84;  // 84
    uint32_t count;  // 88

    void* FUN_140b44d00(uint32_t a_index);
};

void* Object_140b44d00::FUN_140b44d00(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140b44d00

// @f4 0x140b44d20
namespace f4m_140b44d20 {
struct Entry;

// src: reasoned name
struct Bucket {
    Entry** data;
    void* unknown008;
    uint32_t count;
};

struct Table {
    char unknown000[0x98];
    Bucket buckets[1];

    Entry* FUN_140b44d20(int bucket, uint32_t index);
};

// The entry at the index in the bucket, or null when out of range.
Entry* Table::FUN_140b44d20(int bucket, uint32_t index)
{
    if (index < buckets[bucket].count)
        return buckets[bucket].data[index];
    return 0;
}
}   // namespace f4m_140b44d20

// @f4 0x140b44d50
namespace f4m_140b44d50 {
struct HashEntry_140b44d50
{
    uint64_t value;     // 00
    HashEntry_140b44d50* next;    // 08
};

struct HashTable_140b44d50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b44d50* FUN_140b44d50(HashTable_140b44d50* table, HashEntry_140b44d50* entries)
{
    HashEntry_140b44d50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b44d50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b44d50

// @f4 0x140b44da0
namespace f4m_140b44da0 {
// FUN_140b44da0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140b44da0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140b44da0(const Entry_140b44da0* a_it, const Entry_140b44da0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140b44da0* FUN_140b44da0(Entry_140b44da0* a_begin, Entry_140b44da0* a_end)
{
    while (IsEmpty_140b44da0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140b44da0

// @f4 0x140b44dc0
namespace f4m_140b44dc0 {
class IDEvent;

bool FUN_140b44dc0(const IDEvent*)
{
    return true;
}
}   // namespace f4m_140b44dc0

// @f4 0x140b44dd0
namespace f4m_140b44dd0 {
class InputEvent;

bool FUN_140b44dd0(const InputEvent*)
{
    return false;
}
}   // namespace f4m_140b44dd0

// @f4 0x140b44de0
namespace f4m_140b44de0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140b44de0(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b44de0

// @f4 0x140b44e50
namespace f4m_140b44e50 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140b44e50(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140b44e50

// @f4 0x140b44e80
namespace f4m_140b44e80 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLooksMenuEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b44e80

// @f4 0x140b44eb0
namespace f4m_140b44eb0 {
// Does nothing (an empty override or callback).
void FUN_140b44eb0()
{
}
}   // namespace f4m_140b44eb0

// @f4 0x140b44ec0
namespace f4m_140b44ec0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b44ec0Functor {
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
        Unknown140b44ec0Functor functor;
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

class UnknownEvent140b44ec0;
class Unknown140b44ec0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b44ec0 {
public:
    virtual ~UnknownSink140b44ec0();
    virtual int ProcessEvent(const UnknownEvent140b44ec0* event, Unknown140b44ec0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b44ec0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b44ec0*> sinks;
    BSTArray<UnknownSink140b44ec0*> pendingRegisters;
    BSTArray<UnknownSink140b44ec0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b44ec0(const UnknownEvent140b44ec0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b44ec0::FUN_140b44ec0(const UnknownEvent140b44ec0* event)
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
}   // namespace f4m_140b44ec0
