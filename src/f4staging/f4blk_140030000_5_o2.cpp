// src/f4staging/f4blk_140030000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x140035100
namespace f4m_140035100 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);

void FUN_140035100(void* self)
{
    uint32_t f = *(uint32_t*)self;
    void* p = (f & 0x80000000) ? (char*)self + 8 : *(void**)((char*)self + 8);
    if (p) {
        FUN_141b11be0(self);
        *(uint32_t*)((char*)self + 0x10) = 0;
    }
    FUN_141b10fc0((char*)self + 0x10);
}
}   // namespace f4m_140035100

// @f4 0x140035140
namespace f4m_140035140 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);

void FUN_140035140(void* self)
{
    uint32_t f = *(uint32_t*)self;
    void* p = (f & 0x80000000) ? (char*)self + 8 : *(void**)((char*)self + 8);
    if (p) {
        FUN_141b11be0(self);
        *(uint32_t*)((char*)self + 0x10) = 0;
    }
    FUN_141b10fc0((char*)self + 0x10);
}
}   // namespace f4m_140035140

// @f4 0x140035210
namespace f4m_140035210 {
extern "C" {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_140035ce0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
}

struct ArrayPair {
    BSTArrayHeapAllocator firstAllocator;
    BSTArrayBase firstBase;
    BSTArrayHeapAllocator secondAllocator;
    BSTArrayBase secondBase;
};

void FUN_140000000(ArrayPair* self)
{
    if (self->secondAllocator.data) {
        self->secondAllocator.Deallocate();
        self->secondBase.size = 0;
    }

    FUN_141b10fc0(&self->secondBase);
    FUN_141b11250(&self->secondAllocator);

    if (self->firstAllocator.data) {
        FUN_140035ce0(&self->firstAllocator, 0, self->firstBase.size);
        self->firstAllocator.Deallocate();
        self->firstBase.size = 0;
    }

    FUN_141b10fc0(&self->firstBase);
    FUN_141b11250(&self->firstAllocator);
}
}   // namespace f4m_140035210

// @f4 0x140035370
namespace f4m_140035370 {
// A small array that keeps its items inline while the top bit of the header is set, on the heap otherwise.
struct SmallArray140035370 {
    uint32_t header;
    uint32_t unk04;
    union {
        void** heapItems;
        void* inlineItems[1];
    };
};

// Address of the item at the index.
void** FUN_140035370(SmallArray140035370* array, uint32_t index)
{
    void** items = (array->header & 0x80000000) ? array->inlineItems : array->heapItems;
    return &items[index];
}
}   // namespace f4m_140035370

// @f4 0x140035390
namespace f4m_140035390 {
struct ArrayContainer
{
    uint8_t unknown000[8];
    uint64_t* unknown008;
};

uint64_t* FUN_140035390(ArrayContainer* object, uint32_t index)
{
    return object->unknown008 + index;
}
}   // namespace f4m_140035390

// @f4 0x1400353a0
namespace f4m_1400353a0 {
void** FUN_1400353a0(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_1400353a0

// @f4 0x1400353b0
namespace f4m_1400353b0 {
struct Entry_1400353b0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68;
};

// src: reasoned - returns an entry from a table of 112-byte records.
Entry_1400353b0* GetTableEntry112(Entry_1400353b0* const* entries, unsigned int index)
{
    return *entries + index;
}
}   // namespace f4m_1400353b0

// @f4 0x1400353c0
namespace f4m_1400353c0 {
struct Element_1400353c0 { char pad[0x70]; };

struct Array_1400353c0
{
    Element_1400353c0* data;

};

Element_1400353c0* FUN_1400353c0(Array_1400353c0* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_1400353c0

// @f4 0x1400353d0
namespace f4m_1400353d0 {
// src: reasoned - computes an entry address with a 512-byte table stride.
unsigned char* GetTableEntry512(unsigned char* const* entries, unsigned int index)
{
    return *entries + static_cast<unsigned __int64>(index) * 512;
}
}   // namespace f4m_1400353d0

// @f4 0x1400353e0
namespace f4m_1400353e0 {
// src: reasoned - computes an entry address with a 512-byte table stride.
unsigned char* GetTableEntry512_1400353e0(unsigned char* const* entries, unsigned int index)
{
    return *entries + static_cast<unsigned __int64>(index) * 512;
}
}   // namespace f4m_1400353e0

// @f4 0x1400353f0
namespace f4m_1400353f0 {
// Object read by this accessor: the pointer it holds sits at 0.
struct LinkField
{
    void* unk00;
};

void* FUN_1400353f0(LinkField* self)
{
    return self->unk00;
}
}   // namespace f4m_1400353f0

// @f4 0x140035400
namespace f4m_140035400 {
// Object read by this accessor: the pointer it holds sits at 0.
struct BackLink
{
    void* unk00;
};

void* FUN_140035400(BackLink* self)
{
    return self->unk00;
}
}   // namespace f4m_140035400

// @f4 0x140035410
namespace f4m_140035410 {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* FUN_140035410(SlotObject* self)
{
    return self->unk00;
}
}   // namespace f4m_140035410

// @f4 0x140035420
namespace f4m_140035420 {
// src: reasoned; reads the pointer the object starts with.
void* FUN_140035420(void* const* self)
{
    return self[0];
}
}   // namespace f4m_140035420

// @f4 0x140035430
namespace f4m_140035430 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* FUN_140035430(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_140035430

// @f4 0x140035440
namespace f4m_140035440 {
// A pointer at offset 0 (distinct from the FirstPointer type already in this unit).
struct FirstPointerB
{
    void* unk00;   // 00
};

void* FUN_140035440(FirstPointerB* self)
{
    return self->unk00;
}
}   // namespace f4m_140035440

// @f4 0x140035450
namespace f4m_140035450 {
// Iterator over an array of 8-byte entries: the first member is the current position.
struct EntryIterator140035450 {
    uint64_t* current;

    EntryIterator140035450& FUN_140035450();
};

// Pre-increment: steps to the next entry and returns the iterator itself.
EntryIterator140035450& EntryIterator140035450::FUN_140035450()
{
    ++current;
    return *this;
}
}   // namespace f4m_140035450

// @f4 0x140035460
namespace f4m_140035460 {
// Advances the stride counter by a full record and returns the owning block.
unsigned long long* FUN_140035460(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035460

// @f4 0x140035470
namespace f4m_140035470 {
// Steps a cursor over 8-byte entries to the next entry and hands the cursor back.
void*** FUN_140035470(void*** cursor)
{
    ++*cursor;
    return cursor;
}
}   // namespace f4m_140035470

// @f4 0x140035480
namespace f4m_140035480 {
// Second instance of the record-stride bump for its own block type.
unsigned long long* FUN_140035480(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035480

// @f4 0x140035490
namespace f4m_140035490 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* FUN_140035490(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0x200;
	return apThis;
}
}   // namespace f4m_140035490

// @f4 0x1400354a0
namespace f4m_1400354a0 {
uint64_t FUN_1400354a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1) = (*reinterpret_cast<const uint64_t*>(arg1) + 8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 < (value1 + 0x100)) {
        return arg1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((value1 + 0x100));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    if (value4 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = value4;
    return arg1;
}
}   // namespace f4m_1400354a0

// @f4 0x1400354d0
namespace f4m_1400354d0 {
struct Self14013ed10 {
    int value;
};

// src: reasoned — compare the dwords behind the two pointer arguments
bool FUN_1400354d0(void* self, Self14013ed10* a, Self14013ed10* b)
{
    return a->value == b->value;
}
}   // namespace f4m_1400354d0

// @f4 0x1400354e0
namespace f4m_1400354e0 {
bool FUN_1400354e0(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400354e0

// @f4 0x1400354f0
namespace f4m_1400354f0 {
// FUN_1400354f0: stores a 32-bit value through the pointer held by the first argument and reports success.  src: reasoned name (placeholder kept)
bool FUN_1400354f0(uint32_t** destination, void* unused, const uint32_t* value)
{
    **destination = *value;
    return true;
}
}   // namespace f4m_1400354f0

// @f4 0x140035500
namespace f4m_140035500 {
struct vc0 {
    virtual void s0();
};


void FUN_140035500(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s0();
    return;
}
}   // namespace f4m_140035500

// @f4 0x140035510
namespace f4m_140035510 {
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

// BSTScatterTableEntry<uint, uint>: one slot of the hash table.
struct UintUintEntry {
    uint32_t key;
    uint32_t value;
    UintUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintUintEntry* FUN_140035510(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintUintEntry* UintUintEntry::FUN_140035510(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140035510

// @f4 0x140035560
namespace f4m_140035560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140031830(void* object);

void* FUN_140035560(void* object, unsigned int flags)
{
    FUN_140031830(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140035560

// @f4 0x1400355c0
namespace f4m_1400355c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140035180(void* object);

void* FUN_1400355c0(void* object, unsigned int flags)
{
    FUN_140035180(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400355c0

// @f4 0x140035620
namespace f4m_140035620 {
extern const unsigned char DAT_142c4b9d0[];

// BSTSmallArrayHeapAllocator<8> header: capacity/flag word plus the inline
// buffer or the pointer to the external allocation.
struct SmallArrayHeapCore {
    uint32_t Core;       // bit 31: using the inline buffer; bits 0..30: capacity
    uint32_t pad;
    union {
        void* pExternal;
        uint32_t Buffer[2];
    };
};

struct SmallArrayUInt {
    SmallArrayHeapCore ExtendedBuffer;  // offset 0
    BSTArrayBase Base;                  // offset 0x10
};

// Allocation functor for the small-array heap allocator.
struct SmallArrayFunctor {
    const unsigned char* vftable;
    SmallArrayUInt* allocator;

    SmallArrayFunctor(SmallArrayUInt* a)
        : vftable(DAT_142c4b9d0), allocator(a) {}
};

// BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8> >::Add  // src: PDB 1.10.155
uint32_t FUN_140035620(SmallArrayUInt* aArray, const uint32_t* aValue)
{
    uint32_t core = aArray->ExtendedBuffer.Core;
    SmallArrayFunctor functor(aArray);
    uint32_t index = aArray->Base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, 4);

    if (index != 0xFFFFFFFF) {
        uint32_t* data;
        if (aArray->ExtendedBuffer.Core & 0x80000000u)
            data = aArray->ExtendedBuffer.Buffer;
        else
            data = static_cast<uint32_t*>(aArray->ExtendedBuffer.pExternal);
        uint32_t* slot = data + index;
        if (slot != nullptr)
            *slot = *aValue;
    }
    return index;
}
}   // namespace f4m_140035620

// @f4 0x1400356a0
namespace f4m_1400356a0 {
template<int N> class BSTSmallArrayHeapAllocator {};

struct Outer {
    uint32_t flags;
    char pad[0xc];
    BSTArrayBase array;
};

uint32_t FUN_1400356a0(Outer* self, uint64_t* value)
{
    uint32_t count = self->flags & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 8);
    if (idx != 0xFFFFFFFFu) {
        uint64_t* data = (self->flags & 0x80000000u)
            ? (uint64_t*)((char*)self + 8)
            : *(uint64_t**)((char*)self + 8);
        uint64_t* slot = &data[idx];
        if (slot) *slot = *value;
    }
    return idx;
}
}   // namespace f4m_1400356a0

// @f4 0x140035720
namespace f4m_140035720 {
extern const void* DAT_142c49db8;
extern const void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_141b41d70(void* a1, const void* a2);

struct Functor_140035720 {
    const void* vftable;
    void* allocator;
};

uint32_t FUN_140035720(void* a1, const void* a2) {
    Functor_140035720 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = a1;
    uint32_t idx = FUN_141b10d80(static_cast<char*>(a1) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(a1) + 0x10), 8);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = *reinterpret_cast<char**>(static_cast<char*>(a1) + 8) + static_cast<uint64_t>(idx) * 8;
        if (elem) {
            FUN_141b41d70(elem, a2);
        }
    }
    return idx;
}
}   // namespace f4m_140035720

// @f4 0x1400357a0
namespace f4m_1400357a0 {
struct S { char pad[0x38]; uint32_t f38; };
extern "C" void* FUN_140036a00(S* self);
extern "C" void FUN_141b41d70(void* p, void* arg);
uint32_t FUN_1400357a0(S* self, void* arg) {
    void* p = FUN_140036a00(self);
    if (p) FUN_141b41d70(p, arg);
    return self->f38 - 1;
}
}   // namespace f4m_1400357a0

// @f4 0x140035890
namespace f4m_140035890 {
extern "C" char DAT_142c4b9d0[];
struct Functor { void* vtbl; void* owner; };
extern "C" void FUN_141b10d80(void* arr, Functor* f, uint32_t n, uint32_t m);
void FUN_140035890(void* self) {
    uint32_t n = *(uint32_t*)self;
    n &= ~(1u << 31);
    Functor f; f.owner = self; f.vtbl = DAT_142c4b9d0;
    FUN_141b10d80((char*)self + 0x10, &f, n, 4);
}
}   // namespace f4m_140035890

// @f4 0x1400358d0
namespace f4m_1400358d0 {
extern "C" char DAT_142c4b9d0[];
struct Functor { void* vtbl; void* owner; };
extern "C" void FUN_141b10d80(void* arr, Functor* f, uint32_t n, uint32_t m);
void FUN_1400358d0(void* self) {
    uint32_t n = *(uint32_t*)self;
    n &= ~(1u << 31);
    Functor f; f.owner = self; f.vtbl = DAT_142c4b9d0;
    FUN_141b10d80((char*)self + 0x10, &f, n, 8);
}
}   // namespace f4m_1400358d0

// @f4 0x140035910
namespace f4m_140035910 {
struct SubGraphData;  // SubGraphData

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
struct SubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(SubGraphData) */);
}
}   // namespace f4m_140035910

// @f4 0x140035950
namespace f4m_140035950 {
struct BSFixedString;  // BSFixedString
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_140035950

// @f4 0x140035990
namespace f4m_140035990 {
struct RaceSubGraphData;  // RaceSubGraphData

// BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>
struct RaceSubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t RaceSubGraphDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 512  /* sizeof(RaceSubGraphData) */);
}
}   // namespace f4m_140035990

// @f4 0x1400359d0
namespace f4m_1400359d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1400359d0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1400359d0

// @f4 0x140035a20
namespace f4m_140035a20 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140035a20(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140035a20

// @f4 0x140035aa0
namespace f4m_140035aa0 {
// Clears a small array: when it has storage (inline or on the heap) it optionally releases the heap storage, then
// sets the size to zero.

struct SmallArray
{
	void FUN_141b11be0();
	void FUN_140035aa0(bool a_freeMemory);

	uint32_t capacity;  // 00 (top bit: data is stored inline)
	uint32_t unk04;     // 04
	void* heapData;     // 08
	uint32_t size;      // 10
};

void SmallArray::FUN_140035aa0(bool a_freeMemory)
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		if (a_freeMemory)
			FUN_141b11be0();
		size = 0;
	}
}
}   // namespace f4m_140035aa0

// @f4 0x140035ae0
namespace f4m_140035ae0 {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140035ae0

// @f4 0x140035b10
namespace f4m_140035b10 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void FUN_141b11be0(Object* object);

void FUN_140035b10(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            FUN_141b11be0(object);
        }
        object->value = 0;
    }
}
}   // namespace f4m_140035b10

// @f4 0x140035b50
namespace f4m_140035b50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140035b50(bool enable);
};

void NiCamera::FUN_140035b50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140035b50

// @f4 0x140035b80
namespace f4m_140035b80 {
struct ArrayAllocation {
    void* data;
    uint32_t capacity;
};

struct ElementArray : ArrayAllocation {
    uint32_t size;
};

extern "C" void FUN_140035ce0(ElementArray* array, uint32_t first, uint32_t count);
extern "C" void FUN_141b111f0(ArrayAllocation* allocation);

extern "C" void FUN_140035b80(ElementArray* array, bool releaseStorage)
{
    if (array->data) {
        FUN_140035ce0(array, 0, array->size);
        if (releaseStorage) {
            FUN_141b111f0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140035b80

// @f4 0x140035bc0
namespace f4m_140035bc0 {
struct OwnedEntry
{
    unsigned char state[0x200];
};

struct ArrayStorage
{
    OwnedEntry* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayStorage storage;
    uint32_t count;
};

void FUN_140031830(OwnedEntry* entry);
void FUN_141b111f0(ArrayStorage* storage);

void FUN_140035bc0(EntryArray* array, bool releaseStorage)
{
    OwnedEntry* entry = array->storage.entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                FUN_140031830(entry);
                ++entry;
            } while (--remaining != 0);
        }
        if (releaseStorage)
            FUN_141b111f0(&array->storage);
        array->count = 0;
    }
}
}   // namespace f4m_140035bc0

// @f4 0x140035c50
namespace f4m_140035c50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry_140035c50(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140035c50

// @f4 0x140035cb0
namespace f4m_140035cb0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_140035cb0() {}
}   // namespace f4m_140035cb0

// @f4 0x140035cc0
namespace f4m_140035cc0 {
// Empty function: does nothing and returns. No vtable or name is known for it.
// Real name unknown: no vtable or string refers to it.
void FUN_140035cc0()
{
}
}   // namespace f4m_140035cc0

// @f4 0x140035cd0
namespace f4m_140035cd0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_140035cd0() {}
}   // namespace f4m_140035cd0

// @f4 0x140035e00
namespace f4m_140035e00 {
void FUN_140031830(void* block);

struct BlockOwner_140035e00
{
    uint8_t* blocks;
};

void FUN_140035e00(BlockOwner_140035e00* owner, uint32_t index, uint32_t count)
{
    uint8_t* block = owner->blocks + ((uint64_t)index << 9);
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_140031830(block);
        block += 0x200;
    }
}
}   // namespace f4m_140035e00

// @f4 0x140035e80
namespace f4m_140035e80 {
struct BucketEntry {
    uint8_t storage[0x70];
};

struct Bucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t storage[0x1C];
};

class BucketVisitor {
public:
    virtual int Visit(BucketEntry* entry) = 0;
};

// src: supplied Fallout 4 1.10.163 disassembly
int VisitBuckets(Bucket* buckets, BucketVisitor* visitor)
{
    int result = 1;
    for (uint32_t bucket = 0; bucket < 10 && result == 1; ++bucket) {
        for (uint32_t index = 0; index < buckets[bucket].array.size; ++index) {
            if (result != 1)
                break;

            result = visitor->Visit(
                static_cast<BucketEntry*>(buckets[bucket].allocator.data) + index);
        }
    }
    return result;
}
}   // namespace f4m_140035e80

// @f4 0x140035ef0
namespace f4m_140035ef0 {
struct ObjectGroupVisitor {
  virtual bool Visit(void *object) = 0;
};
struct VisitorReference {
  ObjectGroupVisitor *visitor;
};
extern void FUN_1400342a0(void *registry, uint32_t group,
                          const VisitorReference *visitor);
// src: reasoned — visits the objects associated with a group identifier.
void VisitObjectGroup(void *registry, uint32_t group,
                      ObjectGroupVisitor *visitor) {
  VisitorReference reference = {visitor};
  FUN_1400342a0(registry, group, &reference);
}
}   // namespace f4m_140035ef0

// @f4 0x140035fa0
namespace f4m_140035fa0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140035fa0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140035fa0
