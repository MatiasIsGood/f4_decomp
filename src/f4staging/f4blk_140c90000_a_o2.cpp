// src/f4staging/f4blk_140c90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140c9a060
namespace f4m_140c9a060 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c9a060(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140c9a060

// @f4 0x140c9a0c0
namespace f4m_140c9a0c0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage_140c9a0c0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140c9a0c0> SmallPointerAllocator_140c9a0c0;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140c9a0c0 : public SmallPointerStorage_140c9a0c0
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140c9a0c0(SmallPointerArray_140c9a0c0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140c9a0c0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140c9a0c0

// @f4 0x140c9a140
namespace f4m_140c9a140 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140c9a140(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140c9a140

// @f4 0x140c9a1b0
namespace f4m_140c9a1b0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class SpeechEntry : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> TESAudio_VoiceCategoryMgmt_SpeechEntryPtr;

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray::Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESAudio_VoiceCategoryMgmt_SpeechEntryPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESAudio_VoiceCategoryMgmt_SpeechEntryPtr*>(data)[index]) TESAudio_VoiceCategoryMgmt_SpeechEntryPtr(item);
    }
    return index;
}
}   // namespace f4m_140c9a1b0

// @f4 0x140c9a240
namespace f4m_140c9a240 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeCounterChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9a240

// @f4 0x140c9a280
namespace f4m_140c9a280 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t FUN_140c9a280();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140c9a280()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140c9a280

// @f4 0x140c9a2c0
namespace f4m_140c9a2c0 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundOutputModelPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSISoundOutputModel*));
}
}   // namespace f4m_140c9a2c0

// @f4 0x140c9a300
namespace f4m_140c9a300 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESAudio_Anonymous_namespace_SnapshotEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESAudio::`anonymous_namespace'::SnapshotEntry) */);
}
}   // namespace f4m_140c9a300

// @f4 0x140c9a340
namespace f4m_140c9a340 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9a340

// @f4 0x140c9a380
namespace f4m_140c9a380 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a380(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a380

// @f4 0x140c9a3d0
namespace f4m_140c9a3d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a3d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a3d0

// @f4 0x140c9a420
namespace f4m_140c9a420 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a420(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a420

// @f4 0x140c9a470
namespace f4m_140c9a470 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a470(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a470

// @f4 0x140c9a4c0
namespace f4m_140c9a4c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a4c0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a4c0

// @f4 0x140c9a510
namespace f4m_140c9a510 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a510(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a510

// @f4 0x140c9a560
namespace f4m_140c9a560 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c9a560(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a560

// @f4 0x140c9a760
namespace f4m_140c9a760 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);

extern "C" char* FUN_140c9a760(char* buffer, uint32_t value, const char* str, uint32_t extra, uint64_t arg)
{
    FUN_1400431d0(buffer, static_cast<uint64_t>(value), "%s%u%s", str, extra, arg);
    return buffer;
}
}   // namespace f4m_140c9a760

// @f4 0x140c9a7a0
namespace f4m_140c9a7a0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

char* FUN_140c9a7a0(char* buffer, const char* a, const char* b, const char* c)
{
    if (a && b && c)
    {
        size_t la = strlen(a);
        size_t lb = strlen(b);
        size_t lc = strlen(c);
        if (la + lb + lc < 0x40)
            FormatTextBuffer(buffer, 0x40, "%s%s%s", a, b, c);
    }
    return buffer;
}
}   // namespace f4m_140c9a7a0

// @f4 0x140c9a820
namespace f4m_140c9a820 {
extern "C" void* DAT_145a6b0d8;

struct FUN_140c9a820_Struct {
    uint8_t unk00[0x1e];
    uint8_t unk1e;
    uint8_t unk1f;
};

extern "C" bool FUN_140c9a820(FUN_140c9a820_Struct* self)
{
    if (self->unk1e != 0 || self->unk1f != 0) {
        return true;
    }
    void* obj = DAT_145a6b0d8;
    if (obj != nullptr) {
        typedef bool (*Func)(void*);
        bool result = (*reinterpret_cast<Func**>(obj))[0x50 / 8](obj);
        if (result) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c9a820

// @f4 0x140c9a860
namespace f4m_140c9a860 {
extern "C" void* DAT_145a6b0d8;

struct Cls_140c9a860 {
    uint8_t unk00[0x1c];
    uint8_t b1c;
    uint8_t b1d;
};

extern "C" bool FUN_140c9a860(Cls_140c9a860* self)
{
    if (self->b1c != 0 || self->b1d != 0) {
        return true;
    }
    void* obj = DAT_145a6b0d8;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtable[8])(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c9a860

// @f4 0x140c9a8a0
namespace f4m_140c9a8a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
unsigned char FUN_141ac81f0(void*);

unsigned char FUN_140c9a8a0(Object* apThis)
{
	unsigned __int64 r0 = GetTickCount64();
	unsigned __int64 v0 = r0 - apThis->u10;
	unsigned char r1 = FUN_141ac81f0(&apThis->k8);
	if (!(unsigned char)r1)
	{
	if ((__int64)v0 >= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c9a8a0

// @f4 0x140c9a8f0
namespace f4m_140c9a8f0 {
// FUN_140c9a8f0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c9a8f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_140c9a8f0 {
    void FUN_140c9a8f0(bool a_freeMemory);

    SmallArrayAllocator_140c9a8f0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c9a8f0::FUN_140c9a8f0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140c9a8f0

// @f4 0x140c9a930
namespace f4m_140c9a930 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSISoundOutputModelPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c9a930

// @f4 0x140c9a960
namespace f4m_140c9a960 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c9a960

// @f4 0x140c9a990
namespace f4m_140c9a990 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b111f0(Object*);

void FUN_140c9a990(Object* apArg1, unsigned char apArg2)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value6;
            do
            {
                value6 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                    }
                    value6 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_140c9a990

// @f4 0x140c9aa60
namespace f4m_140c9aa60 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_140c9aa60(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140c9aa60

// @f4 0x140c9aab0
namespace f4m_140c9aab0 {
// src: REASONED; Clears the array and optionally frees its storage.
void FUN_140c9aab0(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_140c9aab0

// @f4 0x140c9ac70
namespace f4m_140c9ac70 {
// src: PC_PDB_2019 0x140c9ac70 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_145a6bb10;
extern uint64_t DAT_1459da110;
extern uint8_t DAT_142d33eb8[];
extern uint8_t DAT_145a6bb00[];
extern uint8_t DAT_145a6bb28[];
void FUN_141b10d00(uint8_t*);

uint8_t* FUN_140c9ac70()
{
    DAT_145a6bb10 = 0x80000000u;
    DAT_1459da110 = (uint64_t)DAT_145a6bb00;
    *(uint64_t*)DAT_145a6bb00 = (uint64_t)DAT_142d33eb8;
    FUN_141b10d00(DAT_145a6bb28);
    return DAT_145a6bb00;
}
}   // namespace f4m_140c9ac70

// @f4 0x140c9acc0
namespace f4m_140c9acc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9acc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9acc0

// @f4 0x140c9ad00
namespace f4m_140c9ad00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9ad00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad00

// @f4 0x140c9ad40
namespace f4m_140c9ad40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9ad40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad40

// @f4 0x140c9ad80
namespace f4m_140c9ad80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9ad80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad80

// @f4 0x140c9adc0
namespace f4m_140c9adc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9adc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9adc0

// @f4 0x140c9ae00
namespace f4m_140c9ae00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9ae00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ae00

// @f4 0x140c9ae40
namespace f4m_140c9ae40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c9ae40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ae40

// @f4 0x140c9af50
namespace f4m_140c9af50 {
// Does nothing (an empty override or callback).
void FUN_140c9af50()
{
}
}   // namespace f4m_140c9af50

// @f4 0x140c9af60
namespace f4m_140c9af60 {
// Does nothing (an empty override or callback).
void FUN_140c9af60()
{
}
}   // namespace f4m_140c9af60

// @f4 0x140c9af70
namespace f4m_140c9af70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

template<>
// src: PC_PDB_2019 0x140c9af70
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpeechPtr* next = static_cast<SpeechPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpeechPtr();
}
}   // namespace f4m_140c9af70
