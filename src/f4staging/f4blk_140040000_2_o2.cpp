// src/f4staging/f4blk_140040000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x140042020
namespace f4m_140042020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140042020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140042020* FUN_140042020();
};

extern void FUN_141b10d00(void*);

Cls140042020* Cls140042020::FUN_140042020()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140042020

// @f4 0x140042050
namespace f4m_140042050 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140042050 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140042050* FUN_140042050();
};

extern void FUN_141b10d00(void*);

Cls140042050* Cls140042050::FUN_140042050()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140042050

// @f4 0x1400420d0
namespace f4m_1400420d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void* heap, uint32_t* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
}

BSTArrayHeapAllocator* FUN_1400420d0(
    BSTArrayHeapAllocator* self, const BSTArrayHeapAllocator* source)
{
    self->capacity = source->capacity;
    if (source->data) {
        const uint32_t bytes = self->capacity + 4;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        self->data = FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
        memcpy_s(self->data, bytes, source->data, bytes);
        return self;
    }

    self->data = 0;
    return self;
}
}   // namespace f4m_1400420d0

// @f4 0x140042170
namespace f4m_140042170 {
void FUN_140044640();

struct Obj {
    uint64_t f0;
    uint32_t f8;
};

Obj* FUN_140042170(Obj* self)
{
    self->f0 = 0;
    self->f8 = 0;
    FUN_140044640();
    return self;
}
}   // namespace f4m_140042170

// @f4 0x140042190
namespace f4m_140042190 {
extern const char DAT_1436cde48[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140042190(Entry* entry)
{
    entry->field_10 = DAT_1436cde48;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140042190

// @f4 0x1400421f0
namespace f4m_1400421f0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436cde48;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1400421f0(InitObject* self)
{
    self->vtable = &DAT_1436cde48;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1400421f0

// @f4 0x140042250
namespace f4m_140042250 {
struct MemoryManager;
struct ScrapHeap;
struct ScratchEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const ScratchEntry DAT_1436cde48;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScratchEntry* entries;

    explicit ScratchStorage(ScrapHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScratchEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_140042250();
};

ScratchScatterTable* ScratchScatterTable::FUN_140042250()
{
    chainEnd = &DAT_1436cde48;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_140042250

// @f4 0x140042320
namespace f4m_140042320 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern void* FUN_141b0e470(MemoryManager* manager);

struct MemoryManagerHandle {
    void* context;
    MemoryManagerHandle();
};

// src: reasoned name; initializes the memory manager and acquires its context.
MemoryManagerHandle::MemoryManagerHandle()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    context = FUN_141b0e470(&DAT_1438cc980);
}
}   // namespace f4m_140042320

// @f4 0x140042360
namespace f4m_140042360 {
class BGSKeyword;
class BGSAttachParentArray;
class ScrapHeap;
class MemoryManager;

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;
extern "C" unsigned char DAT_1436cde48;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* pState, unsigned int* pInitState);
};

template <class Key, class Value>
class BSTScrapHashMap
{
public:
    BSTScrapHashMap();

    struct TableState
    {
        ScrapHeap* pScrapHeap;              // +0x20
        void* pNext;                        // +0x28
    };

    unsigned char m_base[0x0c];             // +0x00
    unsigned int m_zero0c;                  // +0x0c
    unsigned int m_zero10;                  // +0x10
    unsigned int m_zero14;                  // +0x14
    void* m_pTable;                         // +0x18
    TableState m_state;                     // +0x20
};

// src: PC_PDB_2019 0x140042360
template <class Key, class Value>
BSTScrapHashMap<Key, Value>::BSTScrapHashMap()
    : m_pTable(&DAT_1436cde48)
    , m_zero0c(0)
    , m_zero10(0)
    , m_zero14(0)
{
    TableState state;
    state.pScrapHeap = MemoryManager::Get().GetThreadScrapHeap();
    state.pNext = nullptr;
    m_state = state;
}

template class BSTScrapHashMap<BGSKeyword*, const BGSAttachParentArray*>;
}   // namespace f4m_140042360

// @f4 0x140042450
namespace f4m_140042450 {
// Clears the pointer the object holds and hands it back.
void** FUN_140042450(void** self)
{
    *self = 0;
    return self;
}
}   // namespace f4m_140042450

// @f4 0x140042460
namespace f4m_140042460 {
// An object with a reference counter.
struct RefCountedTarget {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

// A pointer cell that keeps its target alive.
struct PointerCell {
    RefCountedTarget* target;
};

// src: reasoned name - stores the object and adds one reference.
PointerCell* FUN_140042460(PointerCell* cell, RefCountedTarget* object)
{
    cell->target = object;
    if (object)
        _InterlockedIncrement(&object->refCount);
    return cell;
}
}   // namespace f4m_140042460

// @f4 0x140042480
namespace f4m_140042480 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra();
    virtual ~BGSObjectInstanceExtra();
    void* instance;
};

// src: RTTI for BGSObjectInstanceExtra and its extra-data type tag.
BGSObjectInstanceExtra::BGSObjectInstanceExtra() : BSExtraData(0x35), instance(0)
{}
}   // namespace f4m_140042480

// @f4 0x1400424a0
namespace f4m_1400424a0 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: RTTI for BSExtraData; constructs an entry in the supplied storage.
BSExtraData* ConstructExtraData(BSExtraData& storage, uint8_t type)
{
    storage.BSExtraData::BSExtraData(type);
    return &storage;
}
}   // namespace f4m_1400424a0

// @f4 0x1400424c0
namespace f4m_1400424c0 {
// A packed flag word split into a 24-bit value and its top byte.
struct FlagWord {
    uint32_t low24 : 24;
    uint32_t high8 : 8;
};

// src: reasoned name - sets the flag word's value and its top byte.
FlagWord* SetPackedFlagWord(FlagWord* flags, uint8_t high, uint32_t low)
{
    flags->low24 = low;
    flags->high8 = high;
    return flags;
}
}   // namespace f4m_1400424c0

// @f4 0x1400424e0
namespace f4m_1400424e0 {
// Sets the object's flag word to its default value and hands it back.
uint32_t* FUN_1400424e0(uint32_t* self)
{
    *self = 0xFF000000;
    return self;
}
}   // namespace f4m_1400424e0

// @f4 0x1400424f0
namespace f4m_1400424f0 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
    ScrapArrayStorage() : heap(0), data(0), capacity(0) {}
};
struct TaggedScrapArray {
    uint32_t flags;
    uint16_t tag;
    uint8_t status;
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
    TaggedScrapArray();
};
extern void FUN_141b10d00(BSTArrayBase* elements);

// src: reasoned name; initializes an empty tagged array and its scrap allocator.
TaggedScrapArray::TaggedScrapArray() : flags(0), tag(0), status(0)
{
    FUN_141b10d00(&elements);
}
}   // namespace f4m_1400424f0

// @f4 0x140042530
namespace f4m_140042530 {
struct ReferenceRegistry;
struct RegistrySharedState;
extern ReferenceRegistry* FUN_1400423d0(ReferenceRegistry* registry, void* source,
                                      RegistrySharedState* shared, void* context, void* storage);

// src: reasoned name; initializes a registry and returns the supplied registry object.
ReferenceRegistry* InitializeReferenceRegistry(ReferenceRegistry* registry, void* source,
                                               RegistrySharedState* shared, void* context, void* storage)
{
    FUN_1400423d0(registry, source, shared, context, storage);
    return registry;
}
}   // namespace f4m_140042530

// @f4 0x1400425b0
namespace f4m_1400425b0 {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400425b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSKeywordPtrArrayScrap::FUN_1400425b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400425b0

// @f4 0x1400425e0
namespace f4m_1400425e0 {
struct BGSMod_Container;  // BGSMod::Container
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSMod::Container*, BSScrapArrayAllocator>
struct BGSMod_ContainerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400425e0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_ContainerPtrArrayScrap::FUN_1400425e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400425e0

// @f4 0x140042610
namespace f4m_140042610 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140042610();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_ModPtrArrayScrap::FUN_140042610()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140042610

// @f4 0x140042640
namespace f4m_140042640 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140042640();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::FUN_140042640()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140042640

// @f4 0x140042670
namespace f4m_140042670 {
struct Anonymous_namespace_ModDamageData;  // `anonymous_namespace'::ModDamageData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ModDamageData, BSScrapArrayAllocator>
struct Anonymous_namespace_ModDamageDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140042670();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ModDamageDataArrayScrap::FUN_140042670()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140042670

// @f4 0x1400426a0
namespace f4m_1400426a0 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void FUN_141b114b0(ScrapArrayStorage* allocator);
extern void FUN_141b10fc0(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void FUN_1400426a0(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400426a0

// @f4 0x1400426d0
namespace f4m_1400426d0 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void FUN_141b114b0(ScrapArrayStorage* allocator);
extern void FUN_141b10fc0(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void FUN_1400426d0(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400426d0

// @f4 0x140042700
namespace f4m_140042700 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void FUN_141b114b0(ScrapArrayStorage* allocator);
extern void FUN_141b10fc0(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void FUN_140042700(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140042700

// @f4 0x140042730
namespace f4m_140042730 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void FUN_141b114b0(ScrapArrayStorage* allocator);
extern void FUN_141b10fc0(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void FUN_140042730(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140042730

// @f4 0x140042760
namespace f4m_140042760 {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void FUN_141b114b0(ScrapArrayStorage* allocator);
extern void FUN_141b10fc0(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void FUN_140042760(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140042760

// @f4 0x140042810
namespace f4m_140042810 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_140043a30(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_140042810(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_140043a30(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140042810

// @f4 0x140042900
namespace f4m_140042900 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A hundred reference-counted pointers at +8 and one more at +0x338; FUN_140042900 releases the single one, then the
// hundred last to first.
struct PointerTable42900
{
	void*                  unk000;       // 000
	NiPointer<NiRefObject> m_items[100]; // 008
	void*                  unk328;       // 328
	void*                  unk330;       // 330
	NiPointer<NiRefObject> m_extra;      // 338

	void FUN_140042900();
};

void PointerTable42900::FUN_140042900()
{
	m_extra.Release();
	NiPointer<NiRefObject>* item = m_items + 100;
	for (int i = 99; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140042900

// @f4 0x140042970
namespace f4m_140042970 {
extern "C" {
    void FUN_141b114b0(void* a);
    void* FUN_141b10fc0(void* a);
}

void* FUN_140042970(char* self)
{
    char* a = self + 8;
    if (*(void**)(a + 8)) {
        FUN_141b114b0(a);
        *(uint32_t*)(a + 0x18) = 0;
    }
    return FUN_141b10fc0(a + 0x18);
}
}   // namespace f4m_140042970

// @f4 0x1400429a0
namespace f4m_1400429a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A hundred reference-counted pointers at +8 and one more at +0x338; FUN_1400429a0 releases the single one, then the
// hundred last to first.
struct PointerTable429a0
{
	void*                  unk000;       // 000
	NiPointer<NiRefObject> m_items[100]; // 008
	void*                  unk328;       // 328
	void*                  unk330;       // 330
	NiPointer<NiRefObject> m_extra;      // 338

	void FUN_1400429a0();
};

void PointerTable429a0::FUN_1400429a0()
{
	m_extra.Release();
	NiPointer<NiRefObject>* item = m_items + 100;
	for (int i = 99; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_1400429a0

// @f4 0x140042a00
namespace f4m_140042a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140042a00(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140042a00

// @f4 0x140042a50
namespace f4m_140042a50 {
struct InstanceSelection;
extern InstanceSelection* FUN_140044040(InstanceSelection* output, const void* source, uint64_t flags);

// src: reasoned name; initializes a selection with its default flags.
InstanceSelection* InitializeDefaultInstanceSelection(InstanceSelection* output, const void* source)
{
    FUN_140044040(output, source, 0);
    return output;
}
}   // namespace f4m_140042a50

// @f4 0x140042a70
namespace f4m_140042a70 {
class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};
class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* replacement);
    IntrusiveSharedObject* object;
};

// src: reasoned name; acquires the new reference before releasing the previous object.
IntrusiveObjectPtr& IntrusiveObjectPtr::operator=(IntrusiveSharedObject* replacement)
{
    IntrusiveSharedObject* previous = object;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        object = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_140042a70

// @f4 0x140042ab0
namespace f4m_140042ab0 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& __that);

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x140042ab0
NiMatrix3& NiMatrix3::operator=(const NiMatrix3& __that)
{
    for (int i = 0; i < 3; i++)
        m_pEntry[i] = __that.m_pEntry[i];
    return *this;
}
}   // namespace f4m_140042ab0

// @f4 0x140042b20
namespace f4m_140042b20 {
struct TaggedVector3 { float x, y, z; };
struct TaggedVectorValue {
    uint32_t tag;
    TaggedVector3 value;
    void Set(uint32_t newTag, float x, float y, float z) {
        tag = newTag;
        value.x = x;
        value.y = y;
        value.z = z;
    }
};

// src: reasoned name; copies the tag and vector through their component setter.
TaggedVectorValue* CopyTaggedVectorValue(TaggedVectorValue* output, const TaggedVectorValue* source)
{
    output->Set(source->tag, source->value.x, source->value.y, source->value.z);
    return output;
}
}   // namespace f4m_140042b20

// @f4 0x140042b50
namespace f4m_140042b50 {
// Does nothing (an empty override or callback).
void FUN_140042b50()
{
}
}   // namespace f4m_140042b50

// @f4 0x140042b60
namespace f4m_140042b60 {
// True when the two objects hold different pointers.
bool FUN_140042b60(void** self, void** other)
{
    return *self != *other;
}
}   // namespace f4m_140042b60

// @f4 0x140042b70
namespace f4m_140042b70 {
struct ObjectReferenceSlot { void* object; };

// src: reasoned name; compares the referenced object pointers.
bool AreObjectReferenceSlotsDifferent(const ObjectReferenceSlot* first, const ObjectReferenceSlot* second)
{
    return first->object != second->object;
}
}   // namespace f4m_140042b70

// @f4 0x140042b80
namespace f4m_140042b80 {
struct ObjectReferenceSlot { void* object; };

// Compares the referenced object pointers for this pointer specialization.
bool FUN_140042b80(const ObjectReferenceSlot* first, const ObjectReferenceSlot* second)
{
    return first->object != second->object;
}
}   // namespace f4m_140042b80

// @f4 0x140042b90
namespace f4m_140042b90 {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapPointerArray { ScrapArrayStorage allocator; BSTArrayBase elements; };

// src: reasoned name; returns the indexed pointer slot in scrap storage.
void** GetScrapPointerSlot(ScrapPointerArray* array, uint32_t index)
{
    return static_cast<void**>(array->allocator.data) + index;
}
}   // namespace f4m_140042b90

// @f4 0x140042ba0
namespace f4m_140042ba0 {
// FUN_140042ba0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_140042ba0 {
    uint64_t* data;  // 00

    uint64_t* FUN_140042ba0(uint32_t a_index);
};

uint64_t* Object_140042ba0::FUN_140042ba0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_140042ba0

// @f4 0x140042bb0
namespace f4m_140042bb0 {
void** FUN_140042bb0(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_140042bb0

// @f4 0x140042bc0
namespace f4m_140042bc0 {
void** FUN_140042bc0(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_140042bc0

// @f4 0x140042bd0
namespace f4m_140042bd0 {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapPointerArray { ScrapArrayStorage allocator; BSTArrayBase elements; };
struct ScrapArrayRecord { uint64_t payload[3]; };

// src: reasoned name; returns the indexed 24-byte record in scrap storage.
ScrapArrayRecord* GetScrapArrayRecord(ScrapPointerArray* array, uint32_t index)
{
    return static_cast<ScrapArrayRecord*>(array->allocator.data) + index;
}
}   // namespace f4m_140042bd0

// @f4 0x140042be0
namespace f4m_140042be0 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* FUN_140042be0(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_140042be0

// @f4 0x140042bf0
namespace f4m_140042bf0 {
// A pointer at offset 0 (distinct from the FirstPointer type already in this unit).
struct FirstPointerB
{
    void* unk00;   // 00
};

void* FUN_140042bf0(FirstPointerB* self)
{
    return self->unk00;
}
}   // namespace f4m_140042bf0

// @f4 0x140042c00
namespace f4m_140042c00 {
// Object whose first member is a pointer, returned as-is.
struct PointerHolder
{
    void* first;
};

void* FUN_140042c00(PointerHolder* self)
{
    return self->first;
}
}   // namespace f4m_140042c00

// @f4 0x140042c10
namespace f4m_140042c10 {
// Object whose first member is a pointer, returned as-is.
struct PointerHolderB
{
    void* first;
};

void* FUN_140042c10(PointerHolderB* self)
{
    return self->first;
}
}   // namespace f4m_140042c10

// @f4 0x140042c20
namespace f4m_140042c20 {
// Object whose first member is a pointer, returned as-is.
struct PointerHolderC
{
    void* first;
};

void* FUN_140042c20(PointerHolderC* self)
{
    return self->first;
}
}   // namespace f4m_140042c20

// @f4 0x140042c30
namespace f4m_140042c30 {
struct FirstPointerD
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* FUN_140042c30(FirstPointerD* object)
{
    return object->first;
}
}   // namespace f4m_140042c30

// @f4 0x140042c40
namespace f4m_140042c40 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_140042c40(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_140042c40

// @f4 0x140042c50
namespace f4m_140042c50 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_140042c50(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_140042c50

// @f4 0x140042c60
namespace f4m_140042c60 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_140042c60(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_140042c60

// @f4 0x140042c70
namespace f4m_140042c70 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_140042c70(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace f4m_140042c70

// @f4 0x140042c80
namespace f4m_140042c80 {
bool FUN_140042c80(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_140042c80

// @f4 0x140042c90
namespace f4m_140042c90 {
bool FUN_140042c90(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_140042c90

// @f4 0x140042ca0
namespace f4m_140042ca0 {
// src: PC_PDB_2019 0x140042ca0
// Shared/ExtraData/BGSObjectInstanceExtra.cpp: LEVELED_OBJECT::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESForm;
struct ContainerItemExtra;

struct LEVELED_OBJECT
{
    ~LEVELED_OBJECT();

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

// Destroys one LEVELED_OBJECT, or (flag 2) an array of them whose element count is stored just before the first.
void* FUN_140042ca0(LEVELED_OBJECT* pObject, unsigned int uiFlags)
{
    if (uiFlags & 2)
    {
        unsigned __int64* puiBlock = reinterpret_cast<unsigned __int64*>(pObject) - 1;
        int iCount = *reinterpret_cast<int*>(puiBlock);
        LEVELED_OBJECT* pElement = pObject + iCount;
        while (--iCount >= 0)
            (--pElement)->~LEVELED_OBJECT();
        if (uiFlags & 1)
            MemoryManager::GetSingleton().Deallocate(puiBlock, false);
        return puiBlock;
    }

    pObject->~LEVELED_OBJECT();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}   // namespace f4m_140042ca0

// @f4 0x140042d80
namespace f4m_140042d80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400434b0(void* object);

void* FUN_140042d80(void* object, unsigned int flags)
{
    FUN_1400434b0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140042d80

// @f4 0x140042de0
namespace f4m_140042de0 {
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

// BSTScatterTableEntry<BGSKeyword*, BGSAttachParentArray*>: one slot of the hash table.
struct BGSKeywordBGSAttachParentArrayEntry {
    void* key;
    void* value;
    BGSKeywordBGSAttachParentArrayEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSKeywordBGSAttachParentArrayEntry* FUN_140042de0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSKeywordBGSAttachParentArrayEntry* BGSKeywordBGSAttachParentArrayEntry::FUN_140042de0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140042de0

// @f4 0x140042e30
namespace f4m_140042e30 {
class BGSObjectInstanceExtra {
public:
    void* FUN_140042e30(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14003b8c0(void* object);

void* BGSObjectInstanceExtra::FUN_140042e30(unsigned int flags)
{
    FUN_14003b8c0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140042e30

// @f4 0x140042e90
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_140042e90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_140042e90(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140042e90
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x140042ee0
namespace f4m_140042ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140042ee0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_140042ee0

// @f4 0x140042f40
namespace f4m_140042f40 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140042f40(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140042f40

// @f4 0x140042fa0
namespace f4m_140042fa0 {
struct BSReadWriteLock
{
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140042fa0
{
    explicit BSAutoWriteLock_140042fa0(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140042fa0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Table_140042fa0
{
    uint8_t pad[0x18];
};

struct Result_140042fa0;

Result_140042fa0* FUN_140080410(void* table, void* key) throw();

struct Registry_140042fa0
{
    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20

    Result_140042fa0* FUN_140042fa0(void* key);
};

Result_140042fa0* Registry_140042fa0::FUN_140042fa0(void* key)
{
    BSAutoWriteLock_140042fa0 guard(&lock);
    return FUN_140080410(table, key);
}
}   // namespace f4m_140042fa0

// @f4 0x140042ff0
namespace f4m_140042ff0 {
uint64_t FUN_141b10d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_140042ff0(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10d80((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    return callResult1;
}
}   // namespace f4m_140042ff0
