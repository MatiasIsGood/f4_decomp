// src/f4staging/f4blk_140010000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140010060
namespace f4m_140010060 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool FUN_140010060(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_140010060

// @f4 0x1400100d0
namespace f4m_1400100d0 {
extern "C" void* FUN_1406c09e0(void*, uint32_t, void*);

struct Inner_100d0 { char pad[0x10]; void* f10; };
struct Holder_100d0 { Inner_100d0* p; };
struct Flags_100d0 { uint8_t b0 : 1; uint8_t b1 : 1; uint8_t rest : 6; };

bool FUN_1400100d0(void* a1, Holder_100d0* a2, uint32_t count, bool def)
{
    void* p10 = a2->p->f10;
    void* r = FUN_1406c09e0((char*)a1 + 8, count, p10);
    if (r)
        return ((Flags_100d0*)((char*)r + 8))->b1;
    return def;
}
}   // namespace f4m_1400100d0

// @f4 0x140010110
namespace f4m_140010110 {
extern "C" void* FUN_1406c09e0(void*, int, void*);

struct A_140010110 { char pad[8]; char field8; };
struct B_140010110 { char pad[0x10]; void* field10; };
struct C_140010110 { char pad[0x10]; float field10; };

inline void* getField10(B_140010110* b)
{
    return b->field10;
}

float FUN_140010110(A_140010110* a1, B_140010110** a2, int a3, float f4)
{
    void* p = FUN_1406c09e0(&a1->field8, a3, getField10(*a2));
    return p ? ((C_140010110*)p)->field10 : f4;
}
}   // namespace f4m_140010110

// @f4 0x140010160
namespace f4m_140010160 {
extern "C" void FUN_141b41e60(void*);

struct Item_140010160 { char pad0[8]; void* f8; void* f10; };
struct Self_140010160 {
    char pad0[4];
    int f4;
    int f8;
    int fc;
    char pad10[0x1804];
    Item_140010160* f1818;
};

void FUN_140010160(Self_140010160* self, void (*cb)(Item_140010160*, void*), bool clear)
{
    Item_140010160* p = self->f1818;
    if (p) {
        int n = self->f4;
        while (n--) {
            if (p->f10) {
                cb(p, &p->f8);
                p->f10 = 0;
                FUN_141b41e60(p);
            }
            p = (Item_140010160*)((char*)p + 0x18);
        }
        if (clear) {
            self->f4 = 0;
            self->f1818 = 0;
        }
    } else {
        self->f4 = 0;
    }
    int v = self->f4;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_140010160

// @f4 0x140010200
namespace f4m_140010200 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry10200
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry10200* m_next;     // 10

	ScatterEntry10200(const BSFixedString& a_key, void* const& a_value, ScatterEntry10200* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140011790(ScatterEntry10200* a_entry, ScatterEntry10200* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable10200
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry10200* m_eolPtr;   // 10

	ScatterEntry10200* FUN_140011ca0(ScatterEntry10200* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry10200* Find(ScatterEntry10200* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry10200* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140010200(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable10200::FUN_140010200(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry10200* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry10200(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry10200* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry10200* freeEntry = FUN_140011ca0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry10200* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140011790(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry10200* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry10200), entry, sizeof(ScatterEntry10200));
						prev->m_next = freeEntry;
						FUN_140011790(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140010200

// @f4 0x140010370
namespace f4m_140010370 {
struct MapEntry;

// Hash map whose entry block sits at 0x1818.
struct LargeHashMap
{
    uint8_t headerData[0x1818];
    MapEntry* entries;  // 0x1818
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_140010200(LargeHashMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void FUN_140012400(LargeHashMap* map);

// Hashes a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// Inserts key, growing the map until the insert succeeds.
void FUN_140010370(LargeHashMap* map, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = HashKey(*key);
    while (!FUN_140010200(map, map->entries, hash, key, value, extra))
        FUN_140012400(map);
}
}   // namespace f4m_140010370

// @f4 0x140010530
namespace f4m_140010530 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>,
// BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d78;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d98;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its name with the procedure factory
// manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrack(const void** creator, const BSFixedString& name)
{
    *creator = &DAT_142c49d78;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, name, &self);
    *creator = &DAT_142c49d98;
    return creator;
}
}   // namespace f4m_140010530

// @f4 0x140010580
namespace f4m_140010580 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d78;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureHeadtrack(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c49d78;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140010580

// @f4 0x140010600
namespace f4m_140010600 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};

extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

template <class Base, const BGSProcedureParamInfo* ParamTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
};

template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140010600

// @f4 0x140010660
namespace f4m_140010660 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140010660(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140010660

// @f4 0x140010750
namespace f4m_140010750 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint64_t unknown000;
};

void FUN_141b41d70(Object* object, void* context, Source* source);

Object* FUN_140010750(Object* object, void* context, Source* source)
{
    FUN_141b41d70(object, context, source);
    object->unknown008 = source->unknown000;
    return object;
}
}   // namespace f4m_140010750

// @f4 0x140010780
namespace f4m_140010780 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141b41d70(Object* object, uint64_t source);

Object* FUN_140010780(Object* object, uint64_t value, uint64_t source, uint64_t* result)
{
    FUN_141b41d70(object, source);
    object->unknown008 = *result;
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_140010780

// @f4 0x140010880
namespace f4m_140010880 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *allocator);
extern void FUN_141b10d00(BSTArrayBase *array);

struct ProcedureArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  ProcedureArrayStorage() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&elements);
  }
};

struct ProcedureRuntimeState {
  ProcedureRuntimeState() : state(0), target(nullptr) {}
  uint32_t state;
  void *target;
};

class BGSProcedureBase {
public:
  BGSProcedureBase();
  virtual ~BGSProcedureBase();
  ProcedureArrayStorage storage;
  bool enabled;
  ProcedureRuntimeState runtime;
};

// src: RTTI
BGSProcedureBase::BGSProcedureBase() : enabled(false) {}
}   // namespace f4m_140010880

// @f4 0x1400108d0
namespace f4m_1400108d0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureHeadtrack)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureHeadtrack : public BGSProcedureBase
{
public:
    BGSProcedureHeadtrack();
};

BGSProcedureHeadtrack::BGSProcedureHeadtrack()
{
}
}   // namespace f4m_1400108d0

// @f4 0x140010920
namespace f4m_140010920 {
struct RefCountedObject {
    void* vtable;
    long refCount;
};

struct CopyState {
    uint8_t base[0x10];
    uint64_t value;
    uint32_t flags;
    RefCountedObject* object;
};

extern "C" void FUN_1402f7bf0(CopyState* destination, const CopyState* source);

// src: target disassembly
CopyState* CopyStateAndRetain(CopyState* destination, const CopyState* source)
{
    FUN_1402f7bf0(destination, source);
    destination->value = source->value;
    destination->flags = source->flags;
    destination->object = source->object;

    RefCountedObject* object = source->object;
    if (object)
        _InterlockedIncrement(&object->refCount);

    destination->object = object;
    return destination;
}
}   // namespace f4m_140010920

// @f4 0x140010970
namespace f4m_140010970 {
extern "C" void FUN_1402f7bf0(void*);

struct S_140010920 {
    char pad0[0x10];
    void* f10;
    int f18;
    char pad1c[4];
    void* f20;
};

S_140010920* FUN_140010970(S_140010920* self, S_140010920* src)
{
    FUN_1402f7bf0(self);
    self->f10 = src->f10;
    self->f18 = src->f18;
    self->f20 = src->f20;
    void* p = src->f20;
    if (p)
        _InterlockedIncrement((long*)((char*)p + 8));
    self->f20 = p;
    return self;
}
}   // namespace f4m_140010970

// @f4 0x140010a00
namespace f4m_140010a00 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);

struct S_140010a00 { char pad[0x10]; char field10; char pad2[7]; char field18; };

S_140010a00* FUN_140010a00(S_140010a00* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->field10);
    self->field18 = 0;
    return self;
}
}   // namespace f4m_140010a00

// @f4 0x140010ad0
namespace f4m_140010ad0 {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140010ad0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_140010ad0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140010ad0

// @f4 0x140010b10
namespace f4m_140010b10 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c496c8[];
}

void BSTArrayBase_IAllocatorFunctor_Ctor(void* self)
{
    *(void**)self = DAT_142c496c8;
}
}   // namespace f4m_140010b10

// @f4 0x140010b20
namespace f4m_140010b20 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_140010b20(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_140010b20

// @f4 0x140010b30
namespace f4m_140010b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140010b70(void*);

void FUN_140010b30(Object* apArg1)
{
    FUN_140010b70(&apArg1->m8);
}
}   // namespace f4m_140010b30

// @f4 0x140010b40
namespace f4m_140010b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140010b70(void*);

void FUN_140010b40(Object* apArg1)
{
    FUN_140010b70(&apArg1->m8);
}
}   // namespace f4m_140010b40

// @f4 0x140010b50
namespace f4m_140010b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140010b70(void*);

void FUN_140010b50(Object* apArg1)
{
    FUN_140010b70(&apArg1->m8);
}
}   // namespace f4m_140010b50

// @f4 0x140010b60
namespace f4m_140010b60 {
extern "C" void FUN_140010b70(void* self);
// src: PC_PDB_2019 0x140010b60
void FUN_140010b60(void* self) { FUN_140010b70(self); }
}   // namespace f4m_140010b60

// @f4 0x140010b70
namespace f4m_140010b70 {
// FUN_140010b70: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table and lets go of the block: each entry in use (its key and value) goes to FUN_140011ec0, is marked free and has
// its key destroyed. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void Clear(EntryCallback callback, bool release);
    void FUN_140010b70();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

inline void ScatterTable::Clear(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}

void FUN_140011ec0(BSFixedString* key, void** value);   // releases one entry

void ScatterTable::FUN_140010b70()
{
    Clear(FUN_140011ec0, true);
}
}   // namespace f4m_140010b70

// @f4 0x140010d90
namespace f4m_140010d90 {
// Objects with an atomic reference count keep their dispatch table at offset 0
// and the count itself at offset 8.
struct RefCountVtableA {
    void* reserved;
    void (*release)(void* object);
};

struct RefCountedA {
    RefCountVtableA* vtable;
    volatile long refCount;
};

struct RefCountVtableB {
    void (*release)(void* object, int mode);
};

struct RefCountedB {
    RefCountVtableB* vtable;
    volatile long refCount;
};

// The owning object keeps two independently reference counted members.
class Owner {
public:
    void* field0;
    RefCountedB* field8;
    void* field10;
    void* field18;
    RefCountedA* field20;

    void FUN_140010d90();
};

extern "C" long _InterlockedDecrement(volatile long* value);

void Owner::FUN_140010d90() {
    RefCountedA* first = field20;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefCountedB* second = field8;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second, 1);
    }
}
}   // namespace f4m_140010d90

// @f4 0x140010e20
namespace f4m_140010e20 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140010e20(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140010e20

// @f4 0x140010eb0
namespace f4m_140010eb0 {
class IProcedure;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<IProcedure>* FUN_140010eb0(IBSTCreator<IProcedure>* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140010eb0

// @f4 0x140010f00
namespace f4m_140010f00 {
class IProcedure;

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140010f00

// @f4 0x140010f50
namespace f4m_140010f50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140010f50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_140010f50

// @f4 0x140010fa0
namespace f4m_140010fa0 {
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IPackageDataTypeCheck* FUN_140010fa0(IPackageDataTypeCheck* typeCheck, unsigned int flags)
{
    typeCheck->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, typeCheck, false);
    }
    return typeCheck;
}
}   // namespace f4m_140010fa0

// @f4 0x140010ff0
namespace f4m_140010ff0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140010ff0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_140010ff0
