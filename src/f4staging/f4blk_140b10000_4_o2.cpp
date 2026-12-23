// src/f4staging/f4blk_140b10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <memory>

// @f4 0x140b14030
namespace f4m_140b14030 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b14030(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b14030

// @f4 0x140b14090
namespace f4m_140b14090 {
// BSTTuple<NiAVObject*,BGSKeyword*>
struct BSTTupleNiAVObjectBGSKeyword {
    BSTTupleNiAVObjectBGSKeyword(const BSTTupleNiAVObjectBGSKeyword& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleNiAVObjectBGSKeyword& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::Add(const BSTTupleNiAVObjectBGSKeyword& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleNiAVObjectBGSKeyword));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleNiAVObjectBGSKeyword*>(data)[index]) BSTTupleNiAVObjectBGSKeyword(item);
    }
    return index;
}
}   // namespace f4m_140b14090

// @f4 0x140b14100
namespace f4m_140b14100 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void FUN_140bebbc0(void* a_elem, const void* a_src);

struct Functor_140b14100 {
    void* vftable;
    void* m_allocator;
};

struct Array_140b14100 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t FUN_140b14100(Array_140b14100* a_this, const void* a_src) {
    Functor_140b14100 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = FUN_141b10d80(a_this->m_o10, &functor, a_this->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x38);
        if (elem) {
            FUN_140bebbc0(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140b14100

// @f4 0x140b14180
namespace f4m_140b14180 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTutorialEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTutorialEvent*));
}
}   // namespace f4m_140b14180

// @f4 0x140b141c0
namespace f4m_140b141c0 {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSConstructibleObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSConstructibleObject*));
}
}   // namespace f4m_140b141c0

// @f4 0x140b14200
namespace f4m_140b14200 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
}
}   // namespace f4m_140b14200

// @f4 0x140b14240
namespace f4m_140b14240 {
struct WorkbenchMenuBase_ModChoiceData;  // WorkbenchMenuBase::ModChoiceData

// BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>
struct WorkbenchMenuBase_ModChoiceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t WorkbenchMenuBase_ModChoiceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(WorkbenchMenuBase::ModChoiceData) */);
}
}   // namespace f4m_140b14240

// @f4 0x140b14280
namespace f4m_140b14280 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTutorialEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b14280

// @f4 0x140b142b0
namespace f4m_140b142b0 {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSConstructibleObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b142b0

// @f4 0x140b142e0
namespace f4m_140b142e0 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiAVObjectBGSKeywordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b142e0

// @f4 0x140b14310
namespace f4m_140b14310 {
extern "C" void FUN_140bebc50(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140b14310(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140bebc50(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b14310

// @f4 0x140b14480
namespace f4m_140b14480 {
// The same machine code as BSTArray<BSPathingStart,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1411f5480); the declarations below are named after that copy's types.

// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void FUN_140bebc50();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b14480(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::FUN_140b14480(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_140bebc50();
        ++item;
    }
}
}   // namespace f4m_140b14480

// @f4 0x140b144c0
namespace f4m_140b144c0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void FUN_140b144c0(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b144c0

// @f4 0x140b144d0
namespace f4m_140b144d0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void FUN_140b144d0(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b144d0

// @f4 0x140b144e0
namespace f4m_140b144e0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140b144e0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140b144e0

// @f4 0x140b14510
namespace f4m_140b14510 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b14510Functor {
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
        Unknown140b14510Functor functor;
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

class UnknownEvent140b14510;
class Unknown140b14510;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b14510 {
public:
    virtual ~UnknownSink140b14510();
    virtual int ProcessEvent(const UnknownEvent140b14510* event, Unknown140b14510* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b14510 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b14510*> sinks;
    BSTArray<UnknownSink140b14510*> pendingRegisters;
    BSTArray<UnknownSink140b14510*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b14510(const UnknownEvent140b14510* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b14510::FUN_140b14510(const UnknownEvent140b14510* event)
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
}   // namespace f4m_140b14510

// @f4 0x140b14820
namespace f4m_140b14820 {
class CookingMenu;

bool FUN_140b14820(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b14820

// @f4 0x140b14830
namespace f4m_140b14830 {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* FUN_140b14830(Obj* self) { return self->m_value; }
}   // namespace f4m_140b14830

// @f4 0x140b14840
namespace f4m_140b14840 {
// src: REASONED sets the field to the observed constant.
void SetByteAt558To1(uint8_t* fields) {
    fields[1368] = 0x1;
}
}   // namespace f4m_140b14840

// @f4 0x140b14850
namespace f4m_140b14850 {
void FUN_140b14850(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b14850

// @f4 0x140b148e0
namespace f4m_140b148e0 {
class CookingMenu;

bool FUN_140b148e0(const CookingMenu*)
{
    return true;
}
}   // namespace f4m_140b148e0

// @f4 0x140b148f0
namespace f4m_140b148f0 {
// name: copy of 0x1401e1040 (name_review): distinct name

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapPointerArraySlots_140b148f0(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace f4m_140b148f0

// @f4 0x140b14910
namespace f4m_140b14910 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_140b14910(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140b14910

// @f4 0x140b14950
namespace f4m_140b14950 {
extern "C" void FUN_141b11260(void* a, void* b, void* temp, uint32_t size);

struct Container
{
    void* m_pData;   // 0x00
};

void FUN_140b14950(Container* self, uint32_t a2, uint32_t a3)
{
    char* base = (char*)self->m_pData;
    uint8_t buffer[0x38];
    FUN_141b11260(base + 0x38 * (int64_t)a2, base + 0x38 * (int64_t)a3, buffer, 0x38);
}
}   // namespace f4m_140b14950

// @f4 0x140b149a0
namespace f4m_140b149a0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_140b149a0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_140b149a0

// @f4 0x140b149c0
namespace f4m_140b149c0 {
void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls FUN_141b11260 for 0x38-byte items with a one-item scratch buffer on the stack.
void FUN_140b149c0(void* target, void* source)
{
    char scratch[0x38];
    FUN_141b11260(target, source, scratch, 0x38);
}
}   // namespace f4m_140b149c0

// @f4 0x140b14ba0
namespace f4m_140b14ba0 {
void FUN_141b41d40(char*);
void FUN_141b42740(char*, void*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b14ba0(char* p0, void* p1, void* p2, uint8_t p3)
{
    *reinterpret_cast<char**>(((p0 + 0x8) - 0x8)) = DAT_142d1bd50;
    FUN_141b41d40((p0 + 0x8));
    FUN_141b42740((p0 + 0x10), p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x1C)) = p3;
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = 0x0;
    return p0;
}
}   // namespace f4m_140b14ba0

// @f4 0x140b14c00
namespace f4m_140b14c00 {
uint64_t FUN_141b41d40(uint64_t);
uint64_t FUN_141b42740(uint64_t, uint64_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_140220310(uint64_t, uint64_t);

extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_142d1bd60[];

uint64_t FUN_140b14c00(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d1bd50);
    FUN_141b41d40((arg1 + 8));
    FUN_141b42740(arg1 + 0x10, arg3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1bd60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg4;
    FUN_141b10fd0(arg1 + 0x28);
    FUN_141b10d00(arg1 + 0x38);
    FUN_140220310(arg5, arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 1;
    return arg1;
}
}   // namespace f4m_140b14c00

// @f4 0x140b14ca0
namespace f4m_140b14ca0 {
uint64_t FUN_141b41d40(uint64_t);
uint64_t FUN_141b42740(uint64_t, uint64_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_140b16650(uint64_t, uint64_t);

extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_142d1bd70[];

uint64_t FUN_140b14ca0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d1bd50);
    FUN_141b41d40((arg1 + 8));
    FUN_141b42740(arg1 + 0x10, arg3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1bd70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 1;
    FUN_141b42740(arg1 + 0x20, arg4);
    FUN_141b10fd0(arg1 + 0x28);
    FUN_141b10d00(arg1 + 0x38);
    FUN_140b16650(arg5, arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 2;
    return arg1;
}
}   // namespace f4m_140b14ca0

// @f4 0x140b14d40
namespace f4m_140b14d40 {
class TESForm;
class TESBoundObject;
class BSTDefaultScatterTable;
class BSScatterTable;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int uiValue;
        float fValue;
    };
}

template <class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Alloc> class BSTArray;

// An interned string and its case-sensitive twin; both hold a pointer into the string table.
class BSFixedString {
public:
    BSFixedString(const char* apText);   // 0x141b41d40

    const char* pText;                   // 0x00
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apText); // 0x141b42740

    const char* pText;                   // 0x00
};

extern const char* const DAT_143732350;
extern const char DAT_142d1aa70[];
extern const char DAT_14377d50c;         // the empty table's sentinel object

// The map that records which components a repair needs, in its empty state.
template <class Key, class Value, class Hash>
class BSTHashMap {
public:
    BSTHashMap()
        : uiSize(0), uiMask(0), uiFree(0), pSentinel(&DAT_14377d50c), pAllocator(0)
    {
    }

    unsigned int uiCapacity;    // 0x00
    unsigned int uiFreeCount;   // 0x04
    unsigned int uiBucketCount; // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiMask;        // 0x10
    unsigned int uiFree;        // 0x14
    const char* pSentinel;      // 0x18
    unsigned int uiPad0;        // 0x20
    unsigned int uiPad1;        // 0x24
    void* pAllocator;           // 0x28
};

class ExamineConfirmMenu {
public:
    class InitData {
    public:
        InitData(const char* apName, const char* apNameCS)
            : strName(apName), strNameCS(apNameCS), uiType(0), bFlag(false)
        {
        }

        virtual ~InitData() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strNameCS;  // 0x10
        unsigned int uiType;        // 0x18
        bool bFlag;                 // 0x1c
    };

    class InitDataRepairFailure : public InitData {
    public:
        typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

        InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA);

        RequiredItemArray const& rRequiredItemsA;                                       // 0x20
        BSTHashMap<TESBoundObject*, unsigned int, BSTDefaultScatterTable> AvailableComponents; // 0x28
    };
};

// src: PC_PDB_2019 0x140b14d40
ExamineConfirmMenu::InitDataRepairFailure::InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA)
    : InitData(DAT_143732350, DAT_142d1aa70)
    , rRequiredItemsA(arRequiredItemsA)
    , AvailableComponents()
{
    uiType = 3;
}
}   // namespace f4m_140b14d40

// @f4 0x140b14e60
namespace f4m_140b14e60 {
extern "C" void* DAT_142d1bd98;
extern "C" void* DAT_142d1be48;
extern "C" void FUN_1420b9c80(void* a, void* b, void* c);
extern "C" void FUN_140b325a0(void* self);

struct ExamineConfirmMenu_140b14e60 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint8_t unk18[0xc8];
    void* unkE0;
    uint32_t unkE8;
    uint32_t unkEC;
    void* unkF0;
};

extern "C" void FUN_140b14e60(ExamineConfirmMenu_140b14e60* self)
{
    self->vtable = &DAT_142d1bd98;
    self->vtable10 = &DAT_142d1be48;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0xe0;
    uint32_t eax = *reinterpret_cast<uint32_t*>(rbx + 8);
    eax >>= 6;
    if ((uint8_t)eax & 1) {
        void* r8 = *reinterpret_cast<void**>(rbx + 0x10);
        void* rcx = *reinterpret_cast<void**>(rbx);
        FUN_1420b9c80(rcx, rbx, r8);
        *reinterpret_cast<void**>(rbx) = nullptr;
    }
    *reinterpret_cast<uint32_t*>(rbx + 8) = 0;
    FUN_140b325a0(self);
}
}   // namespace f4m_140b14e60

// @f4 0x140b14ed0
namespace f4m_140b14ed0 {
extern uint8_t DAT_145a67189;

uint32_t FUN_140b14ed0()
{
    return DAT_145a67189;
}
}   // namespace f4m_140b14ed0

// @f4 0x140b14ee0
namespace f4m_140b14ee0 {
extern "C" void* DAT_145a67180;
extern "C" uint8_t DAT_145a67188;

extern "C" void FUN_140b14ee0(void* obj)
{
    void* old = DAT_145a67180;
    if (old != nullptr) {
        void** vtable = *reinterpret_cast<void***>(old);
        reinterpret_cast<void (*)(void*, int)>(vtable[0])(old, 1);
    }
    DAT_145a67180 = obj;
    DAT_145a67188 = (obj != nullptr) ? 1 : 0;
}
}   // namespace f4m_140b14ee0

// @f4 0x140b14f20
namespace f4m_140b14f20 {
// src: PC_PDB_2019 0x140b14f20
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    void AdvanceMovie(float afTimeDelta, unsigned int auiTime);
};

class ExamineConfirmMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

// src: PC_PDB_2019 0x140b14f20
void ExamineConfirmMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, static_cast<unsigned int>(auiTime));
}
}   // namespace f4m_140b14f20

// @f4 0x140b14f30
namespace f4m_140b14f30 {
// The event argument.  src: reasoned name
struct MenuEvent {
    char pad00[0x30];
    uint32_t state;  // +0x30
};

// The global "menu open" flag.  src: reasoned name
extern "C" uint8_t DAT_145a67189;

// The string the cancel menu is registered under.  src: a string in the executable
extern "C" char DAT_142d17440[];

// The menu manager global.  src: reasoned name
extern "C" BSFixedString* DAT_1458d0ac8;

// Raises the cancel menu.  src: reasoned name
extern "C" void FUN_1412be320(const char* name);

// Returns the confirm menu's name.  src: reasoned name
extern "C" BSFixedString* FUN_14204b0d0();

// Shows the menu.  src: reasoned name
extern "C" void FUN_14204cb90(BSFixedString* owner, BSFixedString* name, int mode);

// Opens either the cancel or the confirm menu depending on the event state.
// src: reasoned name
void FUN_140b14f30(void* unused, MenuEvent* event)
{
    switch (event->state)
    {
    case 1:
        FUN_1412be320(DAT_142d17440);
        DAT_145a67189 = 0;
        break;

    default:
        DAT_145a67189 = 1;
        break;
    }

    BSFixedString* manager = DAT_1458d0ac8;
    BSFixedString* name = FUN_14204b0d0();
    FUN_14204cb90(manager, name, 3);
}
}   // namespace f4m_140b14f30

// @f4 0x140b14f90
namespace f4m_140b14f90 {
void FUN_142110390(void*, const char*, int);

void FUN_140b14f90(void* apArg1)
{
    FUN_142110390(apArg1, "onAcceptPress", 0);
    FUN_142110390(apArg1, "onCancelPress", 1);
}
}   // namespace f4m_140b14f90

// @f4 0x140b14fd0
namespace f4m_140b14fd0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// A kind of HUD mode.  src: PC_PDB_2019 (class name)
class HUDModeType;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void FUN_140ae1ff0(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void FUN_140ae2030(const HUDModeType& mode);

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Menu = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float DAT_142c48d60;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A display object of a menu's movie.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // src: PC_PDB_2019 (bound name)
    template <class T, class Source>
    static void make_unique_ptr(std::unique_ptr<T>& object, Source& source);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x30];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// GameMenuBase)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;    // +88
    uint8_t pad90[0x50];
};

// The menu that asks to confirm an action at a workbench.  src: PC_PDB_2019 (class name); layout src: reasoned
class ExamineConfirmMenu : public GameMenuBase {
public:
    // What the menu is opened with.  src: PC_PDB_2019 (struct name)
    struct InitData {
        virtual ~InitData();
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

private:
    // src: PC_PDB_2019 (bound name)
    void Initialize(InitData* data);

public:
    Scaleform::GFx::Value ConfirmObj;   // +E0
};

// Handles a message to the confirm menu: opening it finds its confirm clip, colours the menu for the HUD, sets the
// HUD's message mode and fills the menu from the data it came with, which it then frees; closing it ends the
// message mode.
// src: PC_PDB_2019 0x140b14fd0
UI_MESSAGE_RESULTS ExamineConfirmMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show: {
        menuObj.GetMember("Confirm_mc", &ConfirmObj);
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kHUDColor_Menu, DAT_142c48d60);
        shaderFXObjects.push_back(filterHolder.get());
        FUN_140ae1ff0(HUDMode::QMessageMode());
        InitData* data = static_cast<InitData*>(static_cast<BSUIMessageData*>(arMessage.QData())->data2.p);
        Initialize(data);
        delete data;
        break;
    }
    case kMessage_Hide:
        FUN_140ae2030(HUDMode::QMessageMode());
        break;
    default:
        IMenu::ProcessMessage(arMessage);
        break;
    }
    return kMessageResult_Handled;
}
}   // namespace f4m_140b14fd0
