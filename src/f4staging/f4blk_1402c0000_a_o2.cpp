// src/f4staging/f4blk_1402c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x1402ca1a0
namespace f4m_1402ca1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1402ca320(void*);

void FUN_1402ca1a0(Object* apArg1)
{
    FUN_1402ca320(&apArg1->m8);
}
}   // namespace f4m_1402ca1a0

// @f4 0x1402ca1b0
namespace f4m_1402ca1b0 {
// Effect parameter interface: every effect is identified by a hash key. // src: PDB 1.10.155
struct BSIAudioEffectParameters {
    virtual void dtr();
    virtual unsigned int GetKey() const;
    virtual const void* GetName() const;
};

// Factory creator of one parameter type. // src: PDB 1.10.155
struct IBSTCreator {
    virtual void dtr();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(const BSIAudioEffectParameters* apParams) const;
};

// One chained hash slot: key, its creator and the continuation of the chain. // src: PDB 1.10.155
struct BSTScatterTableEntry {
    unsigned int Key;
    const IBSTCreator* Value;
    BSTScatterTableEntry* pNext;
};

// Static scatter table over the creators, sized for three entries.
// src: PDB 1.10.155 BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit>
struct BSTFactoryManager {
    unsigned char gap0[0xc]; // empty traits and hash policy bases, size field alignment
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    unsigned char gap20[0xc0]; // static entry buffer of the allocator
    BSTScatterTableEntry* pTable;
};

// Factory manager singleton. // src: PDB 1.10.155 BSTSingletonImplicit::QInstance
BSTFactoryManager* __fastcall FUN_1402cb120();

// 32-bit CRC of the key into a slot index hash. // src: PDB 1.10.155 BSCRC32::GenerateCRC
void __fastcall FUN_141b107a0(unsigned int* puiHash, unsigned int uiKey, unsigned int uiCRC);

// Clears one effect: the creator registered under the effect's key is dropped.
// src: PDB 1.10.155 BGSAudioEffectChain::ClearData
struct BGSAudioEffectChainClearDataLambda {
    __int64 __fastcall operator()(const BSIAudioEffectParameters* a2);
};

__int64 __fastcall BGSAudioEffectChainClearDataLambda::operator()(const BSIAudioEffectParameters* a2)
{
    const unsigned int uiKey = a2->GetKey();
    BSTFactoryManager* pManager = FUN_1402cb120();
    unsigned int uiHash;
    FUN_141b107a0(&uiHash, uiKey, 0);

    BSTScatterTableEntry* pFound = NULL;
    BSTScatterTableEntry* pTable = pManager->pTable;
    if (pTable != NULL)
    {
        BSTScatterTableEntry* pEntry = &pTable[uiHash & (pManager->uiSize - 1)];
        if (pEntry != NULL && pEntry->pNext != NULL)
        {
            while (pFound == NULL)
            {
                if (pEntry->Key == uiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == NULL || pEntry == pManager->pTerminator)
                    break;
            }
        }
    }

    if (pFound != NULL)
    {
        const IBSTCreator* pCreator = pFound->Value;
        if (pCreator != NULL)
            pCreator->Destroy(a2);
    }
    return 1;
}
}   // namespace f4m_1402ca1b0

// @f4 0x1402ca2b0
namespace f4m_1402ca2b0 {
struct Item;
struct Context;

uint32_t FUN_1402ca1b0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402ca2b0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402ca1b0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402ca2b0

// @f4 0x1402ca320
namespace f4m_1402ca320 {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t FUN_1402ca320(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1402ca320(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402ca320

// @f4 0x1402ca390
namespace f4m_1402ca390 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1402ca390(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1402ca390

// @f4 0x1402ca400
namespace f4m_1402ca400 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1402ca400(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1402ca400

// @f4 0x1402ca490
namespace f4m_1402ca490 {
extern uint8_t DAT_142c6c1e0[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
uint64_t FUN_141b13f70(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1402ca490(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 3) = 0;
  argument1[5] = 0;
  argument1[6] = 0;
  *argument1 = (uint64_t)DAT_142c6c1e0;
  argument1[4] = argument2;
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  value1 = FUN_141b13f70((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(8));
  argument1[6] = value1;
  return argument1;
}
}   // namespace f4m_1402ca490

// @f4 0x1402ca510
namespace f4m_1402ca510 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402ca510(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402ca510

// @f4 0x1402ca640
namespace f4m_1402ca640 {
class TESForm;
class BGSAudioEffectChain;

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
ConcreteFormFactory<BGSAudioEffectChain, 149>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(149, this);
}
}   // namespace f4m_1402ca640

// @f4 0x1402ca6e0
namespace f4m_1402ca6e0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state) throw();
void FUN_141b14580(ScrapHeap* heap, void* memory) throw();

class BSMemStorageScrapAllocator
{
};

class Base_FUN_141b58f10
{
public:
    ~Base_FUN_141b58f10() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeScrap_1402ca6e0(void* memory) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
    FUN_141b14580(heap, memory);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_FUN_141b58f10
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeScrap_1402ca6e0(storage);
    }

    void FUN_1402ca6e0();
};

template <class Allocator>
void BSMemStorageAllocated<Allocator>::FUN_1402ca6e0()
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
}

template class BSMemStorageAllocated<BSMemStorageScrapAllocator>;
}   // namespace f4m_1402ca6e0

// @f4 0x1402ca740
namespace f4m_1402ca740 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1402ca740(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1402ca740

// @f4 0x1402ca7e0
namespace f4m_1402ca7e0 {
// BSTScatterTableEntry layout: 24 bytes (0x18)  // src: reasoned
struct BSTScatterTableEntry {
    uint32_t Key;       // offset 0x00
    char     pad[4];    // offset 0x04
    void* Value;        // offset 0x08
    void* pNext;        // offset 0x10
};

// BSTScatterTableBase layout (template specialization fields)  // src: PDB 1.10.155
struct BSTScatterTableBase {
    char     pad[4];            // offset 0x00
    uint32_t uiSize;            // offset 0x04  // src: PDB 1.10.155
    uint32_t uiFree;            // offset 0x08  // src: PDB 1.10.155
    int32_t  uiLastFree;        // offset 0x0C  // src: PDB 1.10.155
    char     pad2[0xC8];        // offset 0x10 - 0xD7
    BSTScatterTableEntry* pTable; // offset 0xD8  // src: PDB 1.10.155
};

// NoOpFunctor: called to notify removal of an entry  // src: PDB 1.10.155
void __fastcall FUN_1402cb100(uint32_t* key, void** value);

// BSTScatterTableBase destructor  // src: PDB 1.10.155
void __fastcall FUN_1402ca7e0(BSTScatterTableBase* pScatterTable) {
    BSTScatterTableEntry* pTable = pScatterTable->pTable;
    if (pTable != nullptr) {
        uint32_t i = pScatterTable->uiSize;
        for (; i != 0; ++pTable) {
            --i;
            if (pTable->pNext != nullptr) {
                FUN_1402cb100(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->pTable = nullptr;
        pScatterTable->uiLastFree = 0;
    }
    else {
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->uiLastFree = 0;
    }
}
}   // namespace f4m_1402ca7e0

// @f4 0x1402ca8b0
namespace f4m_1402ca8b0 {
class TESForm;
class BGSAudioEffectChain;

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
ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory()
{
    FUN_140151c30(149);
    FUN_140151af0(this);
}
}   // namespace f4m_1402ca8b0

// @f4 0x1402ca968
namespace f4m_1402ca968 {
// src: reasoned from the secondary destructor slot following TESForm
class BSIAudioEffectChain
{
public:
    virtual ~BSIAudioEffectChain();
};

// src: RTTI BGSAudioEffectChain
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    virtual ~BGSAudioEffectChain();
};

// src: PC_PDB_2019 0x1402ca968 (secondary destructor thunk, owner from RTTI)
BGSAudioEffectChain::~BGSAudioEffectChain()
{
}
}   // namespace f4m_1402ca968

// @f4 0x1402ca980
namespace f4m_1402ca980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6c1e0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b14580(void*, void*);
void* FUN_141b58f10(Object*);

Object* FUN_1402ca980(Object* apArg1, int apArg2)
{
    void* value = apArg1->m30;
    apArg1->m0 = DAT_142c6c1e0;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0e470(DAT_1438cc980);
    FUN_141b14580(result2, value);
    FUN_141b58f10(apArg1);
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
}   // namespace f4m_1402ca980

// @f4 0x1402caa30
namespace f4m_1402caa30 {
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

// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* FUN_1402caa30(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntry::FUN_1402caa30(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402caa30

// @f4 0x1402caa80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402caa80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAudioEffectChain;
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

ConcreteFormFactory<BGSAudioEffectChain, 149>* FUN_1402caa80(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402caa80
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402caaf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402caaf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAudioEffectChain;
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

ConcreteFormFactory<BGSAudioEffectChain, 149>* FUN_1402caaf0(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402caaf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402cab60
namespace f4m_1402cab60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402c9b80(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402cab60(void* object, uint32_t flags)
{
    FUN_1402c9b80(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cab60

// @f4 0x1402cabc0
namespace f4m_1402cabc0 {
struct BSIAudioEffectChain;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141aeb9b0(BSIAudioEffectChain* chain);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BSIAudioEffectChain* FUN_1402cabc0(BSIAudioEffectChain* chain, uint32_t deletionFlags)
{
    FUN_141aeb9b0(chain);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, chain, false);
    }
    return chain;
}
}   // namespace f4m_1402cabc0

// @f4 0x1402cac20
namespace f4m_1402cac20 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402cac20(BSIAudioEffectParameters* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIAudioEffectParametersPtrArray::FUN_1402cac20(BSIAudioEffectParameters* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIAudioEffectParameters*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIAudioEffectParameters**>(data)[index]) BSIAudioEffectParameters*(item);
    }
    return index;
}
}   // namespace f4m_1402cac20

// @f4 0x1402cac80
namespace f4m_1402cac80 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIAudioEffectParametersPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIAudioEffectParameters*));
}
}   // namespace f4m_1402cac80

// @f4 0x1402cacc0
namespace f4m_1402cacc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1402cacc0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1402cacc0

// @f4 0x1402cad10
namespace f4m_1402cad10 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIAudioEffectParametersPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402cad10

// @f4 0x1402cad40
namespace f4m_1402cad40 {
class BSFixedString;
class FactoryManager_1402cad40;

class FactoryCreator_1402cad40
{
public:
    virtual ~FactoryCreator_1402cad40();
    virtual void* Create();
};

FactoryManager_1402cad40* FUN_1402cb120();
FactoryCreator_1402cad40* FUN_1402caff0(FactoryManager_1402cad40* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1402cad40(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1402cad40* creator = FUN_1402caff0(FUN_1402cb120(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1402cad40

// @f4 0x1402cae30
namespace f4m_1402cae30 {
// src: RTTI (class key)
class BSIAudioEffectParameters;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> BSIAudioEffectParametersFactoryManager;

template <>
class BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSIAudioEffectParameters>* FUN_1402caff0(uint32_t& key);
};

template <>
class BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSIAudioEffectParametersFactoryManager* FUN_1402cb120();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSIAudioEffectParameters with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3>::Destroy(uint32_t& key, BSIAudioEffectParameters* object)
{
    IBSTCreator<BSIAudioEffectParameters>* factory = BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager>::FUN_1402cb120()->FUN_1402caff0(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1402cae30

// @f4 0x1402cae70
namespace f4m_1402cae70 {
class MemoryManager;
class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeThreadScrapAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, allocation);
}
}   // namespace f4m_1402cae70

// @f4 0x1402caef0
namespace f4m_1402caef0 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;

    Entry* FUN_1402caef0(Entry* storage, uint32_t hash, const uint32_t& key) const;
};

Entry* EntryTable::FUN_1402caef0(Entry* storage, uint32_t hash, const uint32_t& key) const
{
    Entry* found = 0;
    if (storage)
    {
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        Entry* entry = storage + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_1402caef0

// @f4 0x1402caf50
namespace f4m_1402caf50 {
struct HashEntry_1402caf50
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry_1402caf50* next;        // 0x10: null when the slot is empty
};

struct Map_1402caf50
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_1402caf50* sentinel;    // 0x10
    char pad18[0xd8 - 0x18];
    HashEntry_1402caf50* entries;     // 0xd8

    bool FUN_1402caf50(const uint32_t* key, void** out);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1402caf50* Find_1402caf50(Map_1402caf50* table, HashEntry_1402caf50* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1402caf50* result = 0;
    if (entries)
    {
        HashEntry_1402caf50* entry = &entries[hash & (table->capacity - 1)];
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
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool Map_1402caf50::FUN_1402caf50(const uint32_t* key, void** out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_1402caf50* entry = Find_1402caf50(this, entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_1402caf50

// @f4 0x1402caff0
namespace f4m_1402caff0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1402caff0 { uint32_t key; void* value; Entry_1402caff0* next; };

struct Table_1402caff0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402caff0* sentinel;
    uint8_t pad18[0xc0];
    Entry_1402caff0* entries;

    __forceinline Entry_1402caff0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_1402caff0* result = 0;
        if (entries) {
            Entry_1402caff0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1402caff0 {
    uint8_t pad0[0x8];
    Table_1402caff0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402caff0(Owner_1402caff0* table, const uint32_t& key)
{
    void* value = 0;
    Entry_1402caff0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402caff0
