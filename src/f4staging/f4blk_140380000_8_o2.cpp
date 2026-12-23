// src/f4staging/f4blk_140380000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140388050
namespace f4m_140388050 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14038a6b0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140388050(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14038a6b0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140388050

// @f4 0x140388110
namespace f4m_140388110 {
extern "C" {
void FUN_14038a6c0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140388110(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                FUN_14038a6c0(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140388110

// @f4 0x1403881d0
namespace f4m_1403881d0 {
extern "C" {
void FUN_14038a6d0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1403881d0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                FUN_14038a6d0(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1403881d0

// @f4 0x140388290
namespace f4m_140388290 {
// One chained hash-table slot.
struct HashEntry_140388290
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_140388290* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_140388290
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_140388290* buckets;   // 0x20
};

struct OwnedObject;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14038a6e0(uint32_t* key, uint32_t* value);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table and frees its bucket array.
void FUN_140388290(HashTable_140388290* table)
{
    HashEntry_140388290* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                FUN_14038a6e0(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140388290

// @f4 0x140388430
namespace f4m_140388430 {
class TESForm;
class BGSLocation;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory()
{
    FUN_140151c30(107);
    FUN_140151af0(this);
}
}   // namespace f4m_140388430

// @f4 0x1403884e0
namespace f4m_1403884e0 {
uint64_t FUN_1400ab2d0(uint64_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b111f0(uint64_t);

uint64_t FUN_1403884e0(uint64_t arg1)
{
    FUN_1400ab2d0((arg1 + 0x20));
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value181 == 0)) {
        FUN_141b111f0(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    FUN_141b10fc0(arg1 + 0x10);
    return FUN_141b11250(arg1);
}
}   // namespace f4m_1403884e0

// @f4 0x140388570
namespace f4m_140388570 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140388570(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140388570

// @f4 0x140388900
namespace f4m_140388900 {
// src: RTTI
class TESFaction : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFaction.
TESFaction* FUN_140388900(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESFaction*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140388900

// @f4 0x140388930
namespace f4m_140388930 {
// src: RTTI
class TESNPC : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESNPC.
TESNPC* FUN_140388930(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESNPC*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140388930

// @f4 0x140388960
namespace f4m_140388960 {
struct MemoryManager;

// A heap-allocated resource that owns a buffer and a state block.
struct OwnedResource
{
    void* buffer;
    uint64_t reserved;
    int32_t stateCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b111f0(OwnedResource* resource);
void FUN_141b10fc0(int32_t* state);
void FUN_141b11250(OwnedResource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

// Releases a resource and returns its memory to the memory manager; always returns 1.
int32_t FUN_140388960(void* context, void* unused, OwnedResource* resource)
{
    if (resource)
    {
        if (resource->buffer)
        {
            FUN_141b111f0(resource);
            resource->stateCount = 0;
        }
        FUN_141b10fc0(&resource->stateCount);
        FUN_141b11250(resource);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
    }
    return 1;
}
}   // namespace f4m_140388960

// @f4 0x140388be0
namespace f4m_140388be0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140388be0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388be0

// @f4 0x140388c60
namespace f4m_140388c60 {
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

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* FUN_140388c60(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry::FUN_140388c60(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140388c60

// @f4 0x140388cb0
namespace f4m_140388cb0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140388cb0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388cb0

// @f4 0x140388d00
namespace f4m_140388d00 {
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

void* FUN_140388d00(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140388d00

// @f4 0x140388d50
namespace f4m_140388d50 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, uint>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry {
    uint32_t key;
    uint32_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* FUN_140388d50(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintEntry::FUN_140388d50(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140388d50

// @f4 0x140388da0
namespace f4m_140388da0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSLocation (form type 0x6b).
struct BGSLocationFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c83818; // ConcreteFormFactory<BGSLocation, 107> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSLocationFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSLocation,107> (scalar deleting destructor)
BGSLocationFormFactory* BGSLocationFormFactory_DeletingDestructor(BGSLocationFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c83818;
    FUN_140151c30(0x6b);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140388da0

// @f4 0x140388e10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140388e10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSLocation;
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

ConcreteFormFactory<BGSLocation, 107>* FUN_140388e10(ConcreteFormFactory<BGSLocation, 107>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140388e10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140388e80
namespace f4m_140388e80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14037d8e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140388e80(void* object, uint32_t flags)
{
    FUN_14037d8e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388e80

// @f4 0x140388ee0
namespace f4m_140388ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400ab2d0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_140388ee0(Object* apArg1, int apArg2)
{
    FUN_1400ab2d0(&apArg1->m20, apArg2);
    if (apArg1->m0 != 0)
    {
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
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
}   // namespace f4m_140388ee0

// @f4 0x140388f60
namespace f4m_140388f60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14018b680(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140388f60(void* object, uint32_t flags)
{
    FUN_14018b680(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140388f60

// @f4 0x140388fd0
namespace f4m_140388fd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140388fd0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140388fd0
