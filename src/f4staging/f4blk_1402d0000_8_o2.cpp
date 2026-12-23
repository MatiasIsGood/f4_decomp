// src/f4staging/f4blk_1402d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x1402d8080
namespace f4m_1402d8080 {
// BSFixedString: a single reference-counted string handle.  // src: F4SE
struct BSFixedString {
    void* m_data;
};

// BGSMaterialSwap::Entry, the mapped value stored in the material swap table.  // src: PDB 1.10.155
struct BGSMaterialSwapEntry {
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};

// One bucket of a scatter table: key, mapped value, chain link.  // src: PDB 1.10.155
struct BSTScatterTableEntry {
    BSFixedString Key;
    BGSMaterialSwapEntry Value;
    BSTScatterTableEntry* pNext;
};

void FUN_141b0f2e0(void* allocator, void* p, bool a3);             // MemoryManager::Deallocate
void FUN_141b0f450(void* state, unsigned int* fence);              // MemoryManager::UpdateInitState
void FUN_141b41e60(BSFixedString* a1);                             // BSFixedString::~BSFixedString

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>::
// scalar deleting destructor  // src: PDB 1.10.155
BSTScatterTableEntry* FUN_1402d8080(BSTScatterTableEntry* self, int a2)
{
    self->pNext = nullptr;
    FUN_141b41e60(&self->Value.cSwapMaterial);
    FUN_141b41e60(&self->Key);

    if ((a2 & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1402d8080

// @f4 0x1402d80f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d80f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSMaterialSwap;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSMaterialSwap, 145>* FUN_1402d80f0(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d80f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d8160
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d8160 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSMaterialSwap;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSMaterialSwap, 145>* FUN_1402d8160(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d8160
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d81d0
namespace f4m_1402d81d0 {
struct MaterialPath;
struct MaterialReplacement;
struct MemoryManager;

typedef void (*ScrubMaterialSwap)(MaterialPath* path, MaterialReplacement* replacement);

struct MaterialSwapTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct BGSMaterialSwap
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* formData;
    MaterialSwapTable swaps;
};

extern const void* DAT_142c6d3c8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1402d88d0(MaterialPath* path, MaterialReplacement* replacement);
void FUN_1402d7780(MaterialSwapTable* table, ScrubMaterialSwap scrub, bool freeStorage);
void FUN_140152030(BGSMaterialSwap* materialSwap);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BGSMaterialSwap* FUN_1402d81d0(BGSMaterialSwap* materialSwap, uint32_t deleteFlags)
{
    materialSwap->vtable = &DAT_142c6d3c8;
    FUN_1402d7780(&materialSwap->swaps, FUN_1402d88d0, true);
    FUN_140152030(materialSwap);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, materialSwap, false);
    }
    return materialSwap;
}
}   // namespace f4m_1402d81d0

// @f4 0x1402d8250
namespace f4m_1402d8250 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402d8250(BGSMaterialSwap* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMaterialSwapPtrArray::FUN_1402d8250(BGSMaterialSwap* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMaterialSwap*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMaterialSwap**>(data)[index]) BGSMaterialSwap*(item);
    }
    return index;
}
}   // namespace f4m_1402d8250

// @f4 0x1402d82b0
namespace f4m_1402d82b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_1402d82b0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_1402d82b0

// @f4 0x1402d8310
namespace f4m_1402d8310 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialSwapPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMaterialSwap*));
}
}   // namespace f4m_1402d8310

// @f4 0x1402d8350
namespace f4m_1402d8350 {
class ScrapHeap;

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace f4m_1402d8350

// @f4 0x1402d8390
namespace f4m_1402d8390 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1402d8390(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_1402d8390

// @f4 0x1402d8420
namespace f4m_1402d8420 {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMaterialSwapPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402d8420

// @f4 0x1402d8450
namespace f4m_1402d8450 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402d8450(bool enable);
};

void NiCamera::FUN_1402d8450(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402d8450

// @f4 0x1402d84b0
namespace f4m_1402d84b0 {
// BGSMaterialSwap::Entry  // src: PDB 1.10.155
struct MaterialSwapEntry
{
    BSFixedString cSwapMaterial;
    uint32_t fColorRemappingIndex;
};

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry>  // src: PDB 1.10.155
struct MaterialSwapTableEntry
{
    BSFixedString Key;
    MaterialSwapEntry Value;
    void* pNext;
};

// BSFixedString copy constructor. // src: PDB 1.10.155
extern "C" void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

// Copies the key and value into a material-swap scatter-table entry and links it into its chain.
// src: PDB 1.10.155 (BSTScatterTableKernel<...>::ConstructEntry)
void FUN_1402d84b0(MaterialSwapTableEntry* apEntry, void* apNext,
                   const BSFixedString* aKey, const MaterialSwapEntry* aValue)
{
    if (apEntry != nullptr)
    {
        MaterialSwapEntry* pValue = &apEntry->Value;
        FUN_141b41d70(&apEntry->Key, aKey);
        FUN_141b41d70(&pValue->cSwapMaterial, &aValue->cSwapMaterial);
        pValue->fColorRemappingIndex = aValue->fColorRemappingIndex;
        apEntry->pNext = apNext;
    }
}
}   // namespace f4m_1402d84b0

// @f4 0x1402d8510
namespace f4m_1402d8510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSFixedString;
extern char DAT_1436e0eb0;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436e0eb0) {}
};

class BGSMaterialSwap : public TESForm {
    struct Entry;
    BSTHashMap<BSFixedString, Entry> swapMap;
public:
    BGSMaterialSwap() { formType = 145; }
    virtual ~BGSMaterialSwap();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402d8510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSMaterialSwap, 145>::Create();
}   // namespace f4m_1402d8510

// @f4 0x1402d8590
namespace f4m_1402d8590 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402d8590(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402d8590

// @f4 0x1402d85d0
namespace f4m_1402d85d0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_1402d85d0(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1402d85d0

// @f4 0x1402d8650
namespace f4m_1402d8650 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1402d76f0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1402d76f0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1402d8650(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1402d8650

// @f4 0x1402d8700
namespace f4m_1402d8700 {
// A wrapper whose first field is the object passed to the setup helper.
struct Source {
    void* object;
};

// The receiver keeps the cached state at offset 0x20.
struct Target {
    int unk00;
    int unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* cached;
};

extern "C" {
void FUN_141b10830(int* result, void* object, int flags);
void FUN_1402d76f0(Target* target, void* cached, int result, Source* source, void* extra);
}

extern "C" void FUN_1402d8700(Target* target, Source* source, void* extra)
{
    int result;
    FUN_141b10830(&result, source->object, 0);
    FUN_1402d76f0(target, target->cached, result, source, extra);
}
}   // namespace f4m_1402d8700

// @f4 0x1402d8760
namespace f4m_1402d8760 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialSwapFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x91);
}
}   // namespace f4m_1402d8760

// @f4 0x1402d8770
namespace f4m_1402d8770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402d8770(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d8770

// @f4 0x1402d8780
namespace f4m_1402d8780 {
int64_t FUN_1402d8780(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1402d8780

// @f4 0x1402d8790
namespace f4m_1402d8790 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_1402d8790(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_1402d8790

// @f4 0x1402d87e0
namespace f4m_1402d87e0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialSwapFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402d87e0

// @f4 0x1402d87f0
namespace f4m_1402d87f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402d87f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d87f0

// @f4 0x1402d8800
namespace f4m_1402d8800 {
class MaterialSwapFactory
{
public:
    uint32_t FUN_1402d8800() const;
};

uint32_t MaterialSwapFactory::FUN_1402d8800() const
{
    return 111;
}
}   // namespace f4m_1402d8800

// @f4 0x1402d8810
namespace f4m_1402d8810 {
// A 32-byte element; +0x18 is an optional pointer.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
    void* m_field18;  // +0x18
};

// Returns the first element in [begin, end) whose +0x18 pointer is null, or
// end when none is.  src: reasoned name
Element* FUN_1402d8810(Element* begin, Element* end)
{
    for (;;) {
        bool stop = begin >= end || begin->m_field18 != NULL;
        if (stop)
            break;
        ++begin;
    }
    return begin;
}
}   // namespace f4m_1402d8810

// @f4 0x1402d8830
namespace f4m_1402d8830 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_1402d8830(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1402d8830

// @f4 0x1402d8850
namespace f4m_1402d8850 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_1402d8850(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1402d8850

// @f4 0x1402d8870
namespace f4m_1402d8870 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402d8870(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402d8870

// @f4 0x1402d8880
namespace f4m_1402d8880 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_1402d8880(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_1402d8880

// @f4 0x1402d88a0
namespace f4m_1402d88a0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_1402d88a0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1402d88a0

// @f4 0x1402d88d0
namespace f4m_1402d88d0 {
void FUN_1402d88d0()
{
}
}   // namespace f4m_1402d88d0

// @f4 0x1402d88e0
namespace f4m_1402d88e0 {
// Returns the object itself.
void* FUN_1402d88e0(void* self) { return self; }
}   // namespace f4m_1402d88e0

// @f4 0x1402d88f0
namespace f4m_1402d88f0 {
// Returns the object itself.
void* FUN_1402d88f0(void* self) { return self; }
}   // namespace f4m_1402d88f0

// @f4 0x1402d8900
namespace f4m_1402d8900 {
// src: reasoned name

extern unsigned char DAT_1436e0eb0[];

void* FUN_1402d8900()
{
    return DAT_1436e0eb0;
}
}   // namespace f4m_1402d8900

// @f4 0x1402d8910
namespace f4m_1402d8910 {
struct Object_1402d8910
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* FUN_1402d8910(Object_1402d8910* object)
{
    return &object->value;
}
}   // namespace f4m_1402d8910

// @f4 0x1402d8920
namespace f4m_1402d8920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402d8920(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402d8920

// @f4 0x1402d8930
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402d8930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402d8b50(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402d8930(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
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
                FUN_1402d8b50(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402d8930
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402d8a40
namespace f4m_1402d8a40 {
struct PointerArray
{
    void** entries;
    void* allocator;
    uint32_t size;
};

void FUN_141b10d10(uint32_t* size, void** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

void FUN_1402d8a40(PointerArray* array, uint32_t start, uint32_t count)
{
    if (count == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        FUN_141b10d10(&array->size, array->entries, start, start + count,
                      array->size - start - count, sizeof(*array->entries));
        array->size -= count;
    }
}
}   // namespace f4m_1402d8a40

// @f4 0x1402d8aa0
namespace f4m_1402d8aa0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1402d8aa0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1402d8aa0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402d8aa0

// @f4 0x1402d8b50
namespace f4m_1402d8b50 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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
bool FUN_1402d8b50(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1402d8b50

// @f4 0x1402d8cf0
namespace f4m_1402d8cf0 {
struct HashMap_1402d8cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402d7950(HashMap_1402d8cf0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402d8930(HashMap_1402d8cf0* map);

void FUN_1402d8cf0(HashMap_1402d8cf0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402d7950(map, map->entries, keyHash, key, value, &result))
        FUN_1402d8930(map);
}
}   // namespace f4m_1402d8cf0

// @f4 0x1402d8d90
namespace f4m_1402d8d90 {
extern "C" {
    void FUN_141b41ed0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void FUN_1402d8d90(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);
    
    FUN_141b41ed0(target_plus_8);
    
    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val; 
    
    
    
    
    
    
    
    
    
}
}   // namespace f4m_1402d8d90

// @f4 0x1402d8dc0
namespace f4m_1402d8dc0 {
extern "C" {
    void FUN_141b41ed0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void FUN_1402d8dc0(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);
    
    FUN_141b41ed0(target_plus_8);
    
    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val; 
    
    
    
    
    
    
    
    
    
}
}   // namespace f4m_1402d8dc0

// @f4 0x1402d8df0
namespace f4m_1402d8df0 {
class BGSSoundCategory;
class TESFile;
class TESFileArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer {
    const TESFileArray* files;
};

class TESForm : public BaseFormComponent {
public:
    TESForm();
    virtual ~TESForm();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSSoundCategorySnapshot : public TESForm {
public:
    BGSSoundCategorySnapshot();
    virtual ~BGSSoundCategorySnapshot();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

private:
    enum { FORM_TYPE = 0x98 };
    BSTHashMap<BGSSoundCategory*, float> categoryMult;
    uint8_t priority;
};

extern "C" const BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage> DAT_1436e0f78;

// src: PC_PDB_2019 0x1402d8df0
BGSSoundCategorySnapshot::BGSSoundCategorySnapshot() : categoryMult(&DAT_1436e0f78), priority(50) {
    static_assert(sizeof(BGSSoundCategorySnapshot) == 0x58, "sound category snapshot layout");
    cFormType = FORM_TYPE;
}
}   // namespace f4m_1402d8df0

// @f4 0x1402d8e40
namespace f4m_1402d8e40 {
extern char DAT_142c6d6d8;
extern char DAT_1436e0f78;

void FUN_140151e30(void* object);

struct Snap {
    void* vtable;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    short unk18;
    unsigned char unk1a;
    char unk1b;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    void* unk38;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    volatile unsigned char unk50;
};

// Initializes a sound category snapshot from a byte value.
Snap* FUN_1402d8e40(Snap* obj, unsigned char value) {
    FUN_140151e30(obj);
    obj->vtable = &DAT_142c6d6d8;
    obj->unk2c = 0;
    obj->unk30 = 0;
    obj->unk38 = &DAT_1436e0f78;
    obj->unk34 = 0;
    obj->unk48 = 0;
    obj->unk4c = 0;
    unsigned char* flag = &obj->unk1a;
    unsigned char clamped = value > 100 ? 100 : value;
    *flag = 0x98;
    obj->unk50 = clamped;
    return obj;
}
}   // namespace f4m_1402d8e40

// @f4 0x1402d8ea0
namespace f4m_1402d8ea0 {
extern const void* const DAT_142c6d6d8[];
extern void FUN_1402da0b0(void*);
extern void FUN_140152030(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundCategorySnapshot(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = DAT_142c6d6d8;
    FUN_1402da0b0(object + 0x28);
    FUN_140152030(object);
}
}   // namespace f4m_1402d8ea0

// @f4 0x1402d8ed0
namespace f4m_1402d8ed0 {
// src: RTTI (class key)
class BGSSoundCategory;

// The value returned when the snapshot has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float DAT_142c48d60;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the sound-category-to-multiplier hash table.  src: reasoned (key, value, next: 24 bytes)
struct CategoryMultEntry {
    const BGSSoundCategory* key;
    float value;
    CategoryMultEntry* next;
};

// A hash table from sound category to multiplier.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CategoryMultMap {
    CategoryMultEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CategoryMultEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CategoryMultEntry* sentinel;
    uint64_t pad20;
    CategoryMultEntry* entries;
};

// A saved set of sound category volumes.  src: RTTI
class BGSSoundCategorySnapshot {
public:
    float GetCategoryMult(BGSSoundCategory* category) const;

    uint8_t pad000[0x20];
    CategoryMultMap categoryMults;  // src: reasoned (the table at +0x20)
};

// The volume multiplier this snapshot gives a sound category, or the default.  src: modding community (Buffout 4 PDB)
float BGSSoundCategorySnapshot::GetCategoryMult(BGSSoundCategory* category) const
{
    float result = DAT_142c48d60;
    CategoryMultEntry* entry = categoryMults.Find(category);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402d8ed0
