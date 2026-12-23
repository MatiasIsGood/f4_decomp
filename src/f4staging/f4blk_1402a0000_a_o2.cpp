// src/f4staging/f4blk_1402a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1402aa0e0
namespace f4m_1402aa0e0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int FUN_1402aa0e0(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402aa0e0

// @f4 0x1402aa1b0
namespace f4m_1402aa1b0 {
// src: RTTI
class BGSColorForm : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSColorForm.
BGSColorForm* FUN_1402aa1b0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSColorForm*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402aa1b0

// @f4 0x1402aa1e0
namespace f4m_1402aa1e0 {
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

void* FUN_1402aa1e0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402aa1e0

// @f4 0x1402aa230
namespace f4m_1402aa230 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402aa230(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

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
}   // namespace f4m_1402aa230

// @f4 0x1402aa280
namespace f4m_1402aa280 {
extern "C" void* DAT_142c6ad58;
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Entry_1402aa280 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Entry_1402aa280* FUN_1402aa280(Entry_1402aa280* self, uint32_t flags)
{
    self->vtable = &DAT_142c6ad58;
    FUN_14072aa20(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa280

// @f4 0x1402aa2f0
namespace f4m_1402aa2f0 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402aa2f0 {
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator allocator;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" Cls_1402aa2f0* FUN_1402aa2f0(Cls_1402aa2f0* self, uint32_t flags)
{
    if (self->allocator.data != nullptr) {
        FUN_141b111f0(&self->allocator);
        self->unk20 = 0;
    }
    FUN_141b10fc0(&self->unk20);
    FUN_141b11250(&self->allocator);
    FUN_141b427e0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa2f0

// @f4 0x1402aa380
namespace f4m_1402aa380 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c6ad58;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Entry_1402aa380 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Entry_1402aa380* FUN_1402aa380(Entry_1402aa380* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142c6ad58;
    FUN_14072aa20(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa380

// @f4 0x1402aa400
namespace f4m_1402aa400 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSCharacterTint
{
    class Entry
    {
    public:
        virtual ~Entry() {}
        Entry* FUN_1402aa400(uint32_t deleteFlags);
    };
}

BGSCharacterTint::Entry* BGSCharacterTint::Entry::FUN_1402aa400(uint32_t deleteFlags)
{
    this->Entry::~Entry();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402aa400

// @f4 0x1402aa450
namespace f4m_1402aa450 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct TintTemplateEntry;
void FUN_1402a9e50(TintTemplateEntry* entry);

TintTemplateEntry* FUN_1402aa450(TintTemplateEntry* entry, uint32_t deletionFlags)
{
    FUN_1402a9e50(entry);
    if (deletionFlags & 1)
        FreeMemory(entry);
    return entry;
}
}   // namespace f4m_1402aa450

// @f4 0x1402aa4b0
namespace f4m_1402aa4b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402aa4b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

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
}   // namespace f4m_1402aa4b0

// @f4 0x1402aa500
namespace f4m_1402aa500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6ad58[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072aa20(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b427e0(void*);

void* FUN_1402aa500(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m30);
    FUN_141b41e60(&apArg1->m28);
    FUN_141b41e60(&apArg1->m20);
    apArg1->m0 = DAT_142c6ad58;
    FUN_14072aa20(&apArg1->m10);
    FUN_141b427e0(&apArg1->m8);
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
}   // namespace f4m_1402aa500

// @f4 0x1402aa590
namespace f4m_1402aa590 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402aa590(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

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
}   // namespace f4m_1402aa590

// @f4 0x1402aa5e0
namespace f4m_1402aa5e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1402aa5e0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402aa5e0

// @f4 0x1402aa640
namespace f4m_1402aa640 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402aa640(BGSCharacterTint_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_EntryPtrArray::FUN_1402aa640(BGSCharacterTint_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Entry**>(data)[index]) BGSCharacterTint_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa640

// @f4 0x1402aa6a0
namespace f4m_1402aa6a0 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402aa6a0(BGSCharacterTint_Template_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_EntryPtrArray::FUN_1402aa6a0(BGSCharacterTint_Template_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Entry**>(data)[index]) BGSCharacterTint_Template_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa6a0

// @f4 0x1402aa700
namespace f4m_1402aa700 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402aa700(BGSCharacterTint_Template_Group* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_GroupPtrArray::FUN_1402aa700(BGSCharacterTint_Template_Group* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Group*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Group**>(data)[index]) BGSCharacterTint_Template_Group*(item);
    }
    return index;
}
}   // namespace f4m_1402aa700

// @f4 0x1402aa760
namespace f4m_1402aa760 {
// BGSCharacterTint::Template::Palette::ColorValue
struct BGSCharacterTint_Template_Palette_ColorValue {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::Add(const BGSCharacterTint_Template_Palette_ColorValue& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Palette_ColorValue));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Palette_ColorValue*>(data)[index]) BGSCharacterTint_Template_Palette_ColorValue(item);
    }
    return index;
}
}   // namespace f4m_1402aa760

// @f4 0x1402aa7e0
namespace f4m_1402aa7e0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aa7e0

// @f4 0x1402aa820
namespace f4m_1402aa820 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_1402aa820

// @f4 0x1402aa860
namespace f4m_1402aa860 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_1402aa860

// @f4 0x1402aa8a0
namespace f4m_1402aa8a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aa8a0

// @f4 0x1402aa900
namespace f4m_1402aa900 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa900

// @f4 0x1402aa930
namespace f4m_1402aa930 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa930

// @f4 0x1402aa960
namespace f4m_1402aa960 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_GroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa960

// @f4 0x1402aa990
namespace f4m_1402aa990 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_Palette_ColorValueArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa990

// @f4 0x1402aa9c0
namespace f4m_1402aa9c0 {
// An object the array owns.
struct OwnedItem {
    virtual ~OwnedItem();
};

// An array of owned pointers, laid out as the engine's dynamic array.
struct OwnedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    OwnedItem** begin() { return empty() ? 0 : static_cast<OwnedItem**>(data); }
    OwnedItem** end() { return empty() ? 0 : static_cast<OwnedItem**>(data) + size; }

    void FUN_1402aa9c0();
};

// Deletes every item the array points to, then frees the array's storage.
void OwnedItemArray::FUN_1402aa9c0()
{
    OwnedItem** item = begin();
    OwnedItem** last = end();
    for (; item != last; ++item) {
        delete *item;
    }
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1402aa9c0

// @f4 0x1402aaa40
namespace f4m_1402aaa40 {
void FUN_1402aaa40(uint8_t *self, uint32_t a1,uint32_t a2)
{
    struct { uint64_t v; } w_v1;
    uint64_t *v2;

    v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)a1 * 0x18);
    if (a2 != 0) {
        w_v1.v = (uint64_t)a2;
        do {
            if (v2 != (uint64_t *)0x0) {
                *v2 = 0;
                v2[1] = 0;
                *(uint16_t *)(v2 + 2) = 0;
            }
            v2 = v2 + 3;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace f4m_1402aaa40

// @f4 0x1402aaa80
namespace f4m_1402aaa80 {
struct S { void* f0; uint32_t f8; char pc[4]; void* f10; };
void FUN_1402aaa80(S* self, void* b, void* c, uint32_t* d)
{
    if (!self) return;
    self->f0 = *(void**)c;
    self->f8 = *d;
    self->f10 = b;
}
}   // namespace f4m_1402aaa80

// @f4 0x1402aaaa0
namespace f4m_1402aaaa0 {
void FUN_141b14580(void*);

void FUN_1402aaaa0(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_1402aaaa0

// @f4 0x1402aaab0
namespace f4m_1402aaab0 {
void FUN_1402aaab0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1402aaab0

// @f4 0x1402aaac0
namespace f4m_1402aaac0 {
// Does nothing (an empty override or callback).
void FUN_1402aaac0()
{
}
}   // namespace f4m_1402aaac0

// @f4 0x1402aaad0
namespace f4m_1402aaad0 {
// Does nothing (an empty override or callback).
void FUN_1402aaad0()
{
}
}   // namespace f4m_1402aaad0

// @f4 0x1402aaae0
namespace f4m_1402aaae0 {
// Does nothing (an empty override or callback).
void FUN_1402aaae0()
{
}
}   // namespace f4m_1402aaae0

// @f4 0x1402aaaf0
namespace f4m_1402aaaf0 {
// Empty function: no references from any vtable, purpose unknown.
void FUN_1402aaaf0()
{
}
}   // namespace f4m_1402aaaf0

// @f4 0x1402aab00
namespace f4m_1402aab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1402aab70(void*);

void FUN_1402aab00(Object* apArg1)
{
    FUN_1402aab70(&apArg1->m8);
}
}   // namespace f4m_1402aab00

// @f4 0x1402aab10
namespace f4m_1402aab10 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1402aab10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402aab10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402aab10

// @f4 0x1402aab70
namespace f4m_1402aab70 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    void* key;
    uint32_t value;   // 0x08
    uint32_t pad0c;
    MapEntry* next;   // 0x10
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

// Hash map keyed by pointer with 32-bit values.
struct PointerMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad08[8];
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    // Walks the chain for hash looking for key; returns the entry or null.
    MapEntry* FindEntry(uint32_t hash, void* const* key) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == *key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool FUN_1402aab70(void* const* key, uint32_t* value) const;
};

// Looks key up and copies its value out when present.
bool PointerMap::FUN_1402aab70(void* const* key, uint32_t* value) const
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    MapEntry* entry = FindEntry(hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_1402aab70

// @f4 0x1402aac50
namespace f4m_1402aac50 {
// BSTScatterTableEntry<BGSCharacterTint::Entry*, uint>: one slot of the hash table.
struct BGSCharacterTint_EntryUintEntry {
    void* key;
    uint32_t value;
    BGSCharacterTint_EntryUintEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterTint::Entry* and values uint: the counts of a hash table.
struct BGSCharacterTint_EntryUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterTint_EntryUintEntry* FUN_1402aac50(BGSCharacterTint_EntryUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterTint_EntryUintEntry* BGSCharacterTint_EntryUintEntryKernel::FUN_1402aac50(BGSCharacterTint_EntryUintEntry* entries)
{
    BGSCharacterTint_EntryUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402aac50

// @f4 0x1402aad00
namespace f4m_1402aad00 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402aad00(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402aad00

// @f4 0x1402aad90
namespace f4m_1402aad90 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1402aad90(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1402aad90

// @f4 0x1402aae00
namespace f4m_1402aae00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1402aae00(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1402aae00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1402aae00

// @f4 0x1402aae40
namespace f4m_1402aae40 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_EntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aae40

// @f4 0x1402aae70
namespace f4m_1402aae70 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_Template_Palette_ColorValueArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aae70

// @f4 0x1402aaea0
namespace f4m_1402aaea0 {
void FUN_1402aaea0()
{
}
}   // namespace f4m_1402aaea0

// @f4 0x1402aaeb0
namespace f4m_1402aaeb0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaeb0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1402aaeb0(Owner_1402aaeb0* p) { return p->value; }
}   // namespace f4m_1402aaeb0

// @f4 0x1402aaec0
namespace f4m_1402aaec0 {
struct ObjectWithField10 {
  void *unk00;
  void *unk08;
  void *field10;
};

void *FUN_1402aaec0(ObjectWithField10 *object) { return &object->field10; }
}   // namespace f4m_1402aaec0

// @f4 0x1402aaed0
namespace f4m_1402aaed0 {
// Reasoned: the value at 0x30, or 0 while flag 2 (at 0x40) is set.
struct FUN_1402aaed0_Object
{
    uint32_t FUN_1402aaed0() const;

    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint8_t  unk34[0xc];
    uint8_t  flags; // 0x40
};

uint32_t FUN_1402aaed0_Object::FUN_1402aaed0() const
{
    if (flags & 2)
        return 0;
    return value;
}
}   // namespace f4m_1402aaed0

// @f4 0x1402aaee0
namespace f4m_1402aaee0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1402aaee0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1402aaee0

// @f4 0x1402aaef0
namespace f4m_1402aaef0 {
// Returns the object itself.
void* FUN_1402aaef0(void* self) { return self; }
}   // namespace f4m_1402aaef0

// @f4 0x1402aaf00
namespace f4m_1402aaf00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1402aaf00(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1402aaf00

// @f4 0x1402aaf10
namespace f4m_1402aaf10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
};

unsigned int FUN_1402aaf10(UnkObject* self) {
    return self->unk1C;
}
}   // namespace f4m_1402aaf10

// @f4 0x1402aaf20
namespace f4m_1402aaf20 {
struct Object_1402aaf20
{
    uint8_t unk00[0x10];
    uint16_t value; // 0x10
};

// Returns the 16-bit field at offset 0x10.
uint32_t FUN_1402aaf20(const Object_1402aaf20* object)
{
    return object->value;
}
}   // namespace f4m_1402aaf20

// @f4 0x1402aaf30
namespace f4m_1402aaf30 {
// Returns the object itself.
void* FUN_1402aaf30(void* self) { return self; }
}   // namespace f4m_1402aaf30

// @f4 0x1402aaf40
namespace f4m_1402aaf40 {
// Returns the object itself.
void* FUN_1402aaf40(void* self) { return self; }
}   // namespace f4m_1402aaf40

// @f4 0x1402aaf50
namespace f4m_1402aaf50 {
struct Record_1402aaf50
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned int unk18;
    unsigned short unk1c;
    unsigned char flags;
};

bool FUN_1402aaf50(const Record_1402aaf50* record)
{
    return (record->flags & 1u) > 0u;
}
}   // namespace f4m_1402aaf50

// @f4 0x1402aaf60
namespace f4m_1402aaf60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf60 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_1402aaf60(Owner_1402aaf60* p) { return p->value; }
}   // namespace f4m_1402aaf60

// @f4 0x1402aaf70
namespace f4m_1402aaf70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf70 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1402aaf70(Owner_1402aaf70* p) { return p->value; }
}   // namespace f4m_1402aaf70

// @f4 0x1402aaf80
namespace f4m_1402aaf80 {
// src: reasoned name

extern unsigned char DAT_1436dfe24[];

void* FUN_1402aaf80()
{
    return DAT_1436dfe24;
}
}   // namespace f4m_1402aaf80

// @f4 0x1402aaf90
namespace f4m_1402aaf90 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf90 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1402aaf90(Owner_1402aaf90* p) { return p->value; }
}   // namespace f4m_1402aaf90

// @f4 0x1402aafa0
namespace f4m_1402aafa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402aafa0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafa0

// @f4 0x1402aafb0
namespace f4m_1402aafb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402aafb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafb0

// @f4 0x1402aafc0
namespace f4m_1402aafc0 {
// Element of the hashed array (0x18 bytes).
struct Node1402aafc0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402aafc0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1402aafc0* f20;     // +0x20 data

    void FUN_1402aafc0();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_1402ab550(Cls1402aafc0*, Node1402aafc0*, int, Node1402aafc0*);
extern void FUN_141b14580(void*, void*);

void Cls1402aafc0::FUN_1402aafc0()
{
    uint32_t count = f04;
    Node1402aafc0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1402aafc0* data = (Node1402aafc0*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node1402aafc0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1402aafc0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1402aafc0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_1402ab550(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_1402aafc0
