// src/f4staging/f4blk_1402d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1402d0030
namespace f4m_1402d0030 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSCompoundSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_BGSCompoundSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402d0030

// @f4 0x1402d0080
namespace f4m_1402d0080 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterFactory_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* object, uint32_t flags)
{
    object->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402d0080

// @f4 0x1402d00d0
namespace f4m_1402d00d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402d00d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_1402d00d0

// @f4 0x1402d0120
namespace f4m_1402d0120 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSCompoundSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402d0120

// @f4 0x1402d0170
namespace f4m_1402d0170 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSSoundDescriptorForm*, (a set: no value)>: one slot of the hash table.
struct BGSSoundDescriptorFormSetEntry {
    void* key;
    BGSSoundDescriptorFormSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSSoundDescriptorFormSetEntry* FUN_1402d0170(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSSoundDescriptorFormSetEntry* BGSSoundDescriptorFormSetEntry::FUN_1402d0170(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402d0170

// @f4 0x1402d01c0
namespace f4m_1402d01c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6c998[];
void FUN_1402cfc20(void* ptr);
void FUN_1404be970(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1402d01c0(void** self, uint32_t flags) {
    self[0] = DAT_142c6c998;
    FUN_1402cfc20(reinterpret_cast<uint8_t*>(self) + 32);
    FUN_1404be970(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402d01c0

// @f4 0x1402d0230
namespace f4m_1402d0230 {
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void FUN_1402cc9f0(void* self, uint32_t index, uint32_t count);
extern "C" void* DAT_142c49db8;

struct FUN_1402d0230_Array {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" uint32_t FUN_1402d0230(FUN_1402d0230_Array* self)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c49db8;
    uint32_t index = FUN_141b10d80(&self->base, functor, self->unk10, 0x58);
    if (index != 0xFFFFFFFF) {
        FUN_1402cc9f0(self, index, 1);
    }
    return index;
}
}   // namespace f4m_1402d0230

// @f4 0x1402d0290
namespace f4m_1402d0290 {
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

typedef BSTSmallArrayHeapAllocator<24> SmallPointerStorage_1402d0290;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1402d0290> SmallPointerAllocator_1402d0290;

// An array of up to 3 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1402d0290 : public SmallPointerStorage_1402d0290
{
public:
    BSTArrayBase base;  // 0x20
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1402d0290(SmallPointerArray_1402d0290* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1402d0290 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1402d0290

// @f4 0x1402d0320
namespace f4m_1402d0320 {
struct BSISoundDescriptor_Resolution;  // BSISoundDescriptor::Resolution
class ScrapHeap;

// BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>
struct BSISoundDescriptor_ResolutionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundDescriptor_ResolutionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSISoundDescriptor::Resolution) */);
}
}   // namespace f4m_1402d0320

// @f4 0x1402d0360
namespace f4m_1402d0360 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_1402d0360();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1402d0360()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1402d0360

// @f4 0x1402d03a0
namespace f4m_1402d03a0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1402d03a0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 24); }
}   // namespace f4m_1402d03a0

// @f4 0x1402d03b0
namespace f4m_1402d03b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1402d03b0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1402d03b0

// @f4 0x1402d0450
namespace f4m_1402d0450 {
template <int N>
class BSTSmallArrayHeapAllocator {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char storage[N];
    };

protected:
    void* GetData() { return local ? storage : heap; }
};

class BSAudioMonitor {
public:
    class Request {
        float value;
        unsigned short type;

    public:
        Request() : value(0.0f), type(0) {}
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1402d0450
void BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSAudioMonitor::Request* next = static_cast<BSAudioMonitor::Request*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSAudioMonitor::Request;
}
}   // namespace f4m_1402d0450

// @f4 0x1402d0490
namespace f4m_1402d0490 {
struct FUN_1402d0490_Pair
{
    void* key;   // 0x00
    void* value; // 0x08
};

// Reasoned: constructs a pair in place (the storage may be NULL).
void FUN_1402d0490(FUN_1402d0490_Pair* pair, void* value, void* const* key)
{
    if (pair)
    {
        void* k = *key;
        pair->value = value;
        pair->key = k;
    }
}
}   // namespace f4m_1402d0490

// @f4 0x1402d04b0
namespace f4m_1402d04b0 {
struct Object;
struct Arg1;

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Object k30;
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Arg1 k30;
};

void FUN_1402cedc0(void*, void*, unsigned __int64);

void FUN_1402d04b0(Object* apThis, Arg1* apArg1)
{
	apArg1->u8 = apThis->u8;
	unsigned __int64 v0 = ((unsigned __int64)apThis->u4 << 0x20) | (unsigned __int64)apThis->u0;
	apArg1->u0 = (unsigned int)(v0);
	apArg1->u4 = (unsigned int)(v0 >> 0x20);
	apArg1->uc = apThis->uc;
	apArg1->u10 = apThis->u10;
	apArg1->u14 = apThis->u14;
	apArg1->u18 = apThis->u18;
	apArg1->u20 = apThis->u20;
	apArg1->u28 = apThis->u28;
	FUN_1402cedc0(&apThis->k30, &apArg1->k30, v0 >> 0x20);
}
}   // namespace f4m_1402d04b0

// @f4 0x1402d0510
namespace f4m_1402d0510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

class BGSSoundCategory;
class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category;
    unsigned flags;
public:
    BGSSoundDescriptor() : category(0), flags(0) {}
};

struct SoundEntry;
extern const unsigned char DAT_1436e0a20;
class SoundTable {
    unsigned __int64 policyStorage;
    unsigned hashPolicy;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const void* sentinel;
    unsigned __int64 allocatorState;
    SoundEntry* entries;
public:
    SoundTable() : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1436e0a20), entries(0) {}
};

class BGSCompoundSoundDef : public BGSSoundDescriptor {
    SoundTable sounds;
public:
    virtual ~BGSCompoundSoundDef();
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1402d0510
Base* BSTDerivedCreator<Derived, Base>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BGSSoundDescriptor* BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>::Create() const;
}   // namespace f4m_1402d0510

// @f4 0x1402d0590
namespace f4m_1402d0590 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1402d0590();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1402d0590()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1402d0590

// @f4 0x1402d05a0
namespace f4m_1402d05a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402d05a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402d05a0

// @f4 0x1402d05e0
namespace f4m_1402d05e0 {
class BGSCompoundSoundDef
{
public:
    virtual ~BGSCompoundSoundDef();
};

class BGSCompoundSoundDefCreator
{
public:
    void FUN_1402d05e0(BGSCompoundSoundDef* item);
};

void BGSCompoundSoundDefCreator::FUN_1402d05e0(BGSCompoundSoundDef* item)
{
    delete item;
}
}   // namespace f4m_1402d05e0

// @f4 0x1402d0600
namespace f4m_1402d0600 {
void FUN_1402d0600(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1402d0600

// @f4 0x1402d0610
namespace f4m_1402d0610 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_1402d0610(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_1402d0610

// @f4 0x1402d0640
namespace f4m_1402d0640 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_1402d0640(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_1402d0640

// @f4 0x1402d0650
namespace f4m_1402d0650 {
struct Bucket
{
    uint64_t key;
    Bucket* next;
};

struct ScatterTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
};

Bucket* FUN_1402d0650(ScatterTable* table, Bucket* buckets)
{
    Bucket* freeBucket = 0;
    if (table->freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        do
        {
            table->freeHint = (table->freeHint - 1) & mask;
            Bucket* bucket = buckets + table->freeHint;
            if (!bucket->next)
            {
                freeBucket = bucket;
            }
        } while (!freeBucket);
        --table->freeCount;
    }
    return freeBucket;
}
}   // namespace f4m_1402d0650

// @f4 0x1402d06a0
namespace f4m_1402d06a0 {
// FUN_1402d06a0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1402d06a0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1402d06a0(const Entry_1402d06a0* a_it, const Entry_1402d06a0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1402d06a0* FUN_1402d06a0(Entry_1402d06a0* a_begin, Entry_1402d06a0* a_end)
{
    while (IsEmpty_1402d06a0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1402d06a0

// @f4 0x1402d06c0
namespace f4m_1402d06c0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1402d06c0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402d06c0

// @f4 0x1402d0730
namespace f4m_1402d0730 {
void FUN_1402d0730()
{
}
}   // namespace f4m_1402d0730

// @f4 0x1402d0740
namespace f4m_1402d0740 {
unsigned FUN_1402d0740(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_1402d0740

// @f4 0x1402d0750
namespace f4m_1402d0750 {
unsigned FUN_1402d0750(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_1402d0750

// @f4 0x1402d0760
namespace f4m_1402d0760 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_1402d0760(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_1402d0760

// @f4 0x1402d0770
namespace f4m_1402d0770 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402d0770 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1402d0770();
};

void* Cls1402d0770::FUN_1402d0770()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1402d0770

// @f4 0x1402d0790
namespace f4m_1402d0790 {
struct Object_1402d0790
{
    uint8_t unk00[0xC];
    uint8_t value; // 0x0C
};

// Returns the 8-bit field at offset 0xC.
uint32_t FUN_1402d0790(const Object_1402d0790* object)
{
    return object->value;
}
}   // namespace f4m_1402d0790

// @f4 0x1402d07a0
namespace f4m_1402d07a0 {
// Returns the object itself.
void* FUN_1402d07a0(void* self) { return self; }
}   // namespace f4m_1402d07a0

// @f4 0x1402d07b0
namespace f4m_1402d07b0 {
// Returns the object itself.
void* FUN_1402d07b0(void* self) { return self; }
}   // namespace f4m_1402d07b0

// @f4 0x1402d07c0
namespace f4m_1402d07c0 {
struct UnkObject {
    float unk00;
};

float FUN_1402d07c0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1402d07c0

// @f4 0x1402d07d0
namespace f4m_1402d07d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402d07d0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402d07d0

// @f4 0x1402d07e0
namespace f4m_1402d07e0 {
struct Record_1402d07e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1402d07e0(const Record_1402d07e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402d07e0

// @f4 0x1402d07f0
namespace f4m_1402d07f0 {
// src: reasoned name

extern unsigned char DAT_1436e0a20[];

void* FUN_1402d07f0()
{
    return DAT_1436e0a20;
}
}   // namespace f4m_1402d07f0

// @f4 0x1402d0800
namespace f4m_1402d0800 {
// Returns the object itself.
void* FUN_1402d0800(void* self) { return self; }
}   // namespace f4m_1402d0800

// @f4 0x1402d0810
namespace f4m_1402d0810 {
// Returns the object itself.
void* FUN_1402d0810(void* self) { return self; }
}   // namespace f4m_1402d0810

// @f4 0x1402d0880
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402d0880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402d09d0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1402d0880(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1402d09d0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402d0880
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402d0990
namespace f4m_1402d0990 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6ca70[];

uint64_t FUN_1402d0990(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6ca70);
    const uint64_t callResult1 = FUN_141b10f40((arg1 + 0x20), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1402d0990

// @f4 0x1402d09d0
namespace f4m_1402d09d0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1402d09d0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1402d09d0

// @f4 0x1402d0b70
namespace f4m_1402d0b70 {
struct HashMap_1402d0b70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402cf750(HashMap_1402d0b70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402d0880(HashMap_1402d0b70* map);

void FUN_1402d0b70(HashMap_1402d0b70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402cf750(map, map->entries, keyHash, key, value, &result))
        FUN_1402d0880(map);
}
}   // namespace f4m_1402d0b70

// @f4 0x1402d0c00
namespace f4m_1402d0c00 {
struct SmallArray {
    unsigned int flags; char pad[4]; union { void* heap; char local[0x18]; }; unsigned int size;
    void* Data() { return (flags & 0x80000000) ? (void*)local : heap; }
    bool FUN_141b119a0(unsigned int count, unsigned int itemSize, unsigned int localSize);
    bool FUN_141b11a60(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize, unsigned int localSize);
    void FUN_1402d0450(unsigned int start, unsigned int count);
    bool FUN_1402d0c00(unsigned int newSize);
};
bool SmallArray::FUN_1402d0c00(unsigned int newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (Data()) size = 0;
    } else if (newSize == size) {
        ok = true;
    } else {
        unsigned int capacity = flags & 0x7FFFFFFF;
        if (newSize > capacity) {
            if (capacity == 0) ok = FUN_141b119a0(newSize, 8, 0x18);
            else ok = FUN_141b11a60(newSize, size, 0, 0, 8, 0x18);
            if (!ok) goto done;
            FUN_1402d0450(size, newSize - size);
        } else if (newSize >= size) {
            FUN_1402d0450(size, newSize - size);
        }
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_1402d0c00

// @f4 0x1402d0eb0
namespace f4m_1402d0eb0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142c6ca98[];
void FUN_140151e30(Object* apThis);

Object* FUN_1402d0eb0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142c6ca98;
	apThis->u1a = 0xc;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1402d0eb0

// @f4 0x1402d0f10
namespace f4m_1402d0f10 {
struct Object_1402d0f10
{
    void FUN_1402d0f10();

    uint8_t unk00[0x20];
    void* first; // 0x20
    void* second; // 0x28
};

// Clears both pointers.
void Object_1402d0f10::FUN_1402d0f10()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1402d0f10

// @f4 0x1402d0f30
namespace f4m_1402d0f30 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class ActorValueInfo : public TESForm
{
};

struct OldDamageTypeData
{
    uint32_t m_actorValueIndex;
    uint64_t m_spell;
};

struct DamageTypeData
{
    ActorValueInfo* m_resistValue;  // form ID until InitItem
    uint64_t m_spell;
};

void FUN_1402d1610(TESFile* file, OldDamageTypeData* data);     // reads a DNAM from before form version 78
void FUN_1402d1510(TESFile* file, DamageTypeData* data);        // reads a DNAM
ActorValueInfo* FUN_14069b3a0(uint32_t index);                  // actor value by its old index

class BGSDamageType : public TESForm
{
public:
    bool Load(TESFile* file);

    DamageTypeData m_data;  // 20
};

// src: RTTI (BGSDamageType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDamageType::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_DNAM:
            if (file->m_formVersion < 0x4e) {
                OldDamageTypeData old;
                old.m_actorValueIndex = 0;
                old.m_spell = 0;
                FUN_1402d1610(file, &old);
                ActorValueInfo* resist = FUN_14069b3a0(old.m_actorValueIndex);
                m_data.m_resistValue = (ActorValueInfo*)(uintptr_t)(resist ? resist->m_formID : 0);
                m_data.m_spell = old.m_spell;
            } else {
                FUN_1402d1510(file, &m_data);
            }
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1402d0f30
