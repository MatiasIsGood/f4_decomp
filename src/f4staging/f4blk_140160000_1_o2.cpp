// src/f4staging/f4blk_140160000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x140161040
namespace f4m_140161040 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140161040(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140161040

// @f4 0x140161060
namespace f4m_140161060 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140161060(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140161060

// @f4 0x140161090
#pragma push_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")
namespace f4m_140161090 {
#ifndef F4_SCRAP_ARRAY_GROWTH_TYPES
#define F4_SCRAP_ARRAY_GROWTH_TYPES
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const DAT_142c49db8[];
bool FUN_141b10f40(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

#endif

void FUN_140161090(ScrapArray* array, uint32_t additional)
{
    const uint32_t elementSize = 4;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        ScrapAllocatorView allocator = { DAT_142c49db8, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_140161090
#pragma pop_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")

// @f4 0x1401610d0
namespace f4m_1401610d0 {
struct WordArrayStorage {
    uint32_t* data;
    uint32_t capacity;
};
struct WordArray : WordArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    WordArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool FUN_141b10f40(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void FUN_1401610d0(WordArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(uint32_t));
    }
}
}   // namespace f4m_1401610d0

// @f4 0x140161110
#pragma push_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")
namespace f4m_140161110 {
#ifndef F4_SCRAP_ARRAY_GROWTH_TYPES
#define F4_SCRAP_ARRAY_GROWTH_TYPES
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const DAT_142c49db8[];
bool FUN_141b10f40(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

#endif

void FUN_140161110(ScrapArray* array, uint32_t additional)
{
    const uint32_t elementSize = 12;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        ScrapAllocatorView allocator = { DAT_142c49db8, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_140161110
#pragma pop_macro("F4_SCRAP_ARRAY_GROWTH_TYPES")

// @f4 0x140161150
namespace f4m_140161150 {
struct BSTArrayBase {
    struct IAllocatorFunctor {
        const void* dispatch;
    };

    uint32_t size;
    bool FUN_141b10f40(IAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;
};

struct HeapArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct HeapArrayAllocatorFunctor {
    BSTArrayBase::IAllocatorFunctor dispatch;
    BSTArrayHeapAllocator* allocator;
};

extern "C" const void* const DAT_142c4a948[];

extern "C" void FUN_140161150(HeapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        HeapArrayAllocatorFunctor allocator = { { DAT_142c4a948 }, &array.allocator };
        array.elements.FUN_141b10f40(allocator.dispatch, array.allocator.capacity, requested, 12);
    }
}
}   // namespace f4m_140161150

// @f4 0x140161830
namespace f4m_140161830 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140161830 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140161830* FUN_140161830();
};

extern void FUN_141b10d00(void*);

Cls140161830* Cls140161830::FUN_140161830()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140161830

// @f4 0x140161860
namespace f4m_140161860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140161860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140161860* FUN_140161860();
};

extern void FUN_141b10d00(void*);

Cls140161860* Cls140161860::FUN_140161860()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140161860

// @f4 0x1401618c0
namespace f4m_1401618c0 {
struct BSResource_ID;  // BSResource::ID
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401618c0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSResource_IDArrayScrap::FUN_1401618c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401618c0

// @f4 0x1401618f0
namespace f4m_1401618f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401618f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401618f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401618f0

// @f4 0x140161960
namespace f4m_140161960 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c59fa8[];
extern uint8_t DAT_142c4bf38[];
void FUN_14015fe50(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140161960(void** self, uint32_t flags) {
    self[0] = DAT_142c59fa8;
    FUN_14015fe50(self);
    FUN_141b41e60(self + 1);
    self[0] = DAT_142c4bf38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140161960

// @f4 0x1401619e0
namespace f4m_1401619e0 {
// BSResource::ID
struct BSResource_ID {
    BSResource_ID(const BSResource_ID& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSResource_ID& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSResource_IDArrayScrap::Add(const BSResource_ID& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSResource_ID));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSResource_ID*>(data)[index]) BSResource_ID(item);
    }
    return index;
}
}   // namespace f4m_1401619e0

// @f4 0x140161a60
namespace f4m_140161a60 {
// BSResource::ID
struct BSResource_ID {
    BSResource_ID(const BSResource_ID& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSResource_ID& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSResource_IDArray::Add(const BSResource_ID& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSResource_ID));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSResource_ID*>(data)[index]) BSResource_ID(item);
    }
    return index;
}
}   // namespace f4m_140161a60

// @f4 0x140161ae0
namespace f4m_140161ae0 {
struct BSResource_ID;  // BSResource::ID
class ScrapHeap;

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_IDArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSResource::ID) */);
}
}   // namespace f4m_140161ae0

// @f4 0x140161b20
namespace f4m_140161b20 {
struct BSResource_ID;  // BSResource::ID

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_IDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSResource::ID) */);
}
}   // namespace f4m_140161b20

// @f4 0x140161b60
namespace f4m_140161b60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140161b60(bool enable);
};

void NiCamera::FUN_140161b60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140161b60

// @f4 0x140161c00
namespace f4m_140161c00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140161c00(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140161c00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_140161c00

// @f4 0x140161c40
namespace f4m_140161c40 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140161c40(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140161c40(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140161c40

// @f4 0x140161c80
namespace f4m_140161c80 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140161c80(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140161c80(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140161c80

// @f4 0x140161dc0
namespace f4m_140161dc0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140161dc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140161dc0

// @f4 0x140161e10
namespace f4m_140161e10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140161e10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140161e10

// @f4 0x140161e80
namespace f4m_140161e80 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140161e80(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140161e80

// @f4 0x140161ee0
namespace f4m_140161ee0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140161ee0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140161ee0

// @f4 0x140161f20
namespace f4m_140161f20 {
struct Object;
struct Owner;
Owner* FUN_140162970(Object* object);
void FUN_140164710(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140161f20(Object* object)
{
    FUN_140164710(FUN_140162970(object), object);
}
}   // namespace f4m_140161f20

// @f4 0x140161f50
namespace f4m_140161f50 {
struct Object;
struct Owner;
Owner* FUN_140162970(Object* object);
void FUN_1401649f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140161f50(Object* object)
{
    FUN_1401649f0(FUN_140162970(object), object);
}
}   // namespace f4m_140161f50

// @f4 0x140161f80
namespace f4m_140161f80 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142c5a198[];

Object* FUN_140161f80(Object* apThis)
{
	apThis->pVtable = DAT_142c5a198;
	apThis->u10 = 0;
	apThis->u8 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140161f80

// @f4 0x140161fb0
namespace f4m_140161fb0 {
// Sets a produce-form component's data to its defaults: no produce item, no harvest sound, no chances.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSSoundDescriptorForm;
class TESBoundObject;

// src: RTTI (TESProduceForm)
class TESProduceForm
{
public:
    virtual ~TESProduceForm();

    void FUN_140161fb0();

    BGSSoundDescriptorForm* harvestSound;
    TESBoundObject* produceItem;
    int8_t produceChance[4];
};

void TESProduceForm::FUN_140161fb0()
{
    produceItem = 0;
    harvestSound = 0;
    produceChance[0] = 0;
    produceChance[1] = 0;
    produceChance[2] = 0;
    produceChance[3] = 0;
}
}   // namespace f4m_140161fb0

// @f4 0x140161fd0
namespace f4m_140161fd0 {
// Does nothing (an empty override or callback).
void FUN_140161fd0()
{
}
}   // namespace f4m_140161fd0

// @f4 0x140161fe0
namespace f4m_140161fe0 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d6278[];
extern unsigned char DAT_1436cdee8[];

void FUN_140161fe0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436d6278), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    if ((callResult1 + 0x18) == 0) {
        return;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>((callResult1 + 0x18));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_140161fe0
