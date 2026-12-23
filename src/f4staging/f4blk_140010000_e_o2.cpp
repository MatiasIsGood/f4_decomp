// src/f4staging/f4blk_140010000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14001e040
namespace f4m_14001e040 {
struct NameTree;

struct InternedName
{
    const void* entry;
};

struct NameRecord
{
    InternedName name;
    void* value;
};

struct NameNode
{
    NameRecord records[4];
    NameNode* children[5];
    uint32_t count;
};

const char* FUN_141b41fe0(const InternedName* name);
void FUN_141b41e60(InternedName* name);
void FUN_140026870(NameNode* node, uint32_t index, uint32_t newCount);
void FUN_1400259f0(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);
void FUN_140023ab0(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);

bool FUN_14001e040(NameTree* tree, NameNode* node, uint32_t* needsRebalance,
                  const InternedName* name, void* removalContext)
{
    uint32_t count = node->count;
    uint32_t lower = 0;
    uint32_t upper = count;
    // Find the first record whose interned text address is at or above the target.
    while (lower < upper)
    {
        uint32_t midpoint = (upper + lower) / 2;
        const char* target = FUN_141b41fe0(name);
        if (target <= FUN_141b41fe0(&node->records[midpoint].name))
            upper = midpoint;
        else
            lower = midpoint + 1;
    }

    NameNode* child = node->children[upper];
    if (upper < count && node->records[upper].name.entry == name->entry)
    {
        FUN_141b41e60(&node->records[upper].name);
        if (!child)
        {
            --count;
            FUN_140026870(node, upper, count);
            node->count = count;
            *needsRebalance = count < 2;
        }
        else
        {
            FUN_1400259f0(tree, node, child, needsRebalance, upper);
            if (*needsRebalance)
                FUN_140023ab0(tree, node, child, needsRebalance, upper);
        }
        return true;
    }

    if (child)
    {
        bool removed = FUN_14001e040(tree, child, needsRebalance, name, removalContext);
        if (*needsRebalance)
            FUN_140023ab0(tree, node, child, needsRebalance, upper);
        return removed;
    }
    return false;
}
}   // namespace f4m_14001e040

// @f4 0x14001e1d0
namespace f4m_14001e1d0 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct BSHandleRefObject_140c5e2b0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct Hazard_140c5e2b0 {
    char pad00[0x20];
    BSHandleRefObject_140c5e2b0 handleRefObject; // 0x20
};

struct BGSSaveGameBuffer_140c5e2b0;

__declspec(noalias) bool FUN_140023740(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void FUN_140d09aa0(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void FUN_14001e1d0(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    FUN_140023740(handle, &hazard);
    FUN_140d09aa0(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14001e1d0

// @f4 0x14001e240
namespace f4m_14001e240 {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct ByteBuffer {
    void* vtable;        // 0x00
    char* data;          // 0x08
    uint32_t size;       // 0x10
    uint32_t position;   // 0x14
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t newSize);

void FUN_14001e240(ByteBuffer* buffer, uint32_t value)
{
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_14001e240

// @f4 0x14001e290
namespace f4m_14001e290 {
// A key that compares by the value FUN_141b41fe0 reads from it.
struct MapKey
{
	unsigned long long m_handle;

	unsigned long long FUN_141b41fe0() const;
};

struct MapEntry
{
	MapKey m_key;
	void* m_value;
};

// B-tree node: up to four sorted entries, five children, the entry count.
struct MapNode
{
	MapEntry m_entries[4];
	MapNode* m_children[5];
	unsigned int m_count;

	bool FUN_14001e290(const MapKey& a_key, void**& a_result);
};

bool MapNode::FUN_14001e290(const MapKey& a_key, void**& a_result)
{
	MapNode* node = this;
	do
	{
		unsigned int count = node->m_count;
		unsigned int low = 0;
		unsigned int high = count;
		while (low < high)
		{
			unsigned int mid = (high + low) >> 1;
			unsigned long long key = a_key.FUN_141b41fe0();
			if (key <= node->m_entries[mid].m_key.FUN_141b41fe0())
				high = mid;
			else
				low = mid + 1;
		}
		if (high < count && node->m_entries[high].m_key.m_handle == a_key.m_handle)
		{
			*a_result = node->m_entries[high].m_value;
			return true;
		}
		node = node->m_children[high];
	} while (node);
	return false;
}
}   // namespace f4m_14001e290

// @f4 0x14001e370
namespace f4m_14001e370 {
struct ScatterEntry_14001e370 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_14001e370* next;

    ScatterEntry_14001e370(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_14001e370* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14001e370;
extern ScatterEntry_14001e370* FUN_140023580(ScatterTable_14001e370* table, ScatterEntry_14001e370* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14001e370 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14001e370* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14001e370* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_14001e370::InsertEntry(ScatterEntry_14001e370* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14001e370* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14001e370(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14001e370* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14001e370* freeEntry = FUN_140023580(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14001e370* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14001e370(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14001e370), entry, sizeof(ScatterEntry_14001e370));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14001e370(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14001e370

// @f4 0x14001e4e0
namespace f4m_14001e4e0 {
struct ScatterEntry_14001e4e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_14001e4e0* next;

    ScatterEntry_14001e4e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_14001e4e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14001e4e0;
extern ScatterEntry_14001e4e0* FUN_1400235e0(ScatterTable_14001e4e0* table, ScatterEntry_14001e4e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14001e4e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14001e4e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14001e4e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_14001e4e0::InsertEntry(ScatterEntry_14001e4e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14001e4e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14001e4e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14001e4e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14001e4e0* freeEntry = FUN_1400235e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14001e4e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14001e4e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14001e4e0), entry, sizeof(ScatterEntry_14001e4e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14001e4e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14001e4e0

// @f4 0x14001e650
namespace f4m_14001e650 {
extern "C" void FUN_14001d870(void*, void*, void*, void*, bool);

void FUN_14001e650(void* a, void* b, void* c, void* d)
{
    FUN_14001d870(a, b, c, d, false);
}
}   // namespace f4m_14001e650

// @f4 0x14001e670
namespace f4m_14001e670 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14001e370(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1400251f0(Object* object);

// Retries an operation until it succeeds.
void FUN_14001e670(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14001e370(object, object->field_20, value, id, arg, extra))
        FUN_1400251f0(object);
}
}   // namespace f4m_14001e670

// @f4 0x14001e700
namespace f4m_14001e700 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14001e4e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140025300(Object* object);

// Retries an operation until it succeeds.
void FUN_14001e700(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14001e4e0(object, object->field_20, value, id, arg, extra))
        FUN_140025300(object);
}
}   // namespace f4m_14001e700

// @f4 0x14001e7b0
namespace f4m_14001e7b0 {
extern "C" void FUN_14248b260(void*, void*);

bool FUN_14001e7b0(void* a, void* b)
{
    FUN_14248b260(b, a);
    return true;
}
}   // namespace f4m_14001e7b0

// @f4 0x14001e880
namespace f4m_14001e880 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;
// vtable of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b150;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    *creator = &DAT_142c4b150;
    return creator;
}
}   // namespace f4m_14001e880

// @f4 0x14001e8d0
namespace f4m_14001e8d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_14001e8d0

// @f4 0x14001e930
namespace f4m_14001e930 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_14001e930 {
    ParamArray_14001e930()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_14001e930();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_14001e930 {
    ParamList_14001e930() { flag = false; }

    ParamArray_14001e930 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_14001e930  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped();
}   // namespace f4m_14001e930

// @f4 0x14001e990
namespace f4m_14001e990 {
extern "C" void FUN_141b10930(void*);

struct S990 {
    void* ptr;
};

S990* FUN_14001e990(S990* self, void* p)
{
    self->ptr = p;
    FUN_141b10930(p);
    return self;
}
}   // namespace f4m_14001e990

// @f4 0x14001e9b0
namespace f4m_14001e9b0 {
extern "C" void FUN_1400244d0(void*, int);

struct S9b0 {
    void* ptr;
};

S9b0* FUN_14001e9b0(S9b0* self, void* p)
{
    self->ptr = p;
    FUN_1400244d0(p, 0);
    return self;
}
}   // namespace f4m_14001e9b0

// @f4 0x14001ea30
namespace f4m_14001ea30 {
extern "C" void FUN_140023740(void*, void*);

struct Sea30 {
    void* ptr;
};

Sea30* FUN_14001ea30(Sea30* self, void* p)
{
    self->ptr = nullptr;
    FUN_140023740(p, self);
    return self;
}
}   // namespace f4m_14001ea30

// @f4 0x14001ea60
namespace f4m_14001ea60 {
extern "C" void FUN_140023870(void*, void*);

struct Sea60 {
    void* ptr;
};

Sea60* FUN_14001ea60(Sea60* self, void* p)
{
    self->ptr = nullptr;
    FUN_140023870(p, self);
    return self;
}
}   // namespace f4m_14001ea60

// @f4 0x14001eac0
namespace f4m_14001eac0 {
class BSTArrayHeapAllocator;

class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
        virtual ~IAllocatorFunctor() throw() {}
    };
};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10d50(void*, void*, uint32_t, uint32_t);

struct OuterEac0 {
    char pad[0x10];
    char array[0x30];
};

OuterEac0* FUN_14001eac0(OuterEac0* self, uint32_t arg)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(self->array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    FUN_141b10d50(self->array, &functor, arg, 0x1c);
    return self;
}
}   // namespace f4m_14001eac0

// @f4 0x14001eb20
namespace f4m_14001eb20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14001eb20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14001eb20

// @f4 0x14001eb40
namespace f4m_14001eb40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14001eb40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14001eb40

// @f4 0x14001ec00
namespace f4m_14001ec00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* FUN_141b13790(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = FUN_141b13790(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* FUN_14001ec00();
};

// BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting * __ptr64,SettingCo in the 2019 PC symbols; placeholder name kept (template: BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::)
RecordQueue* RecordQueue::FUN_14001ec00()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ec00

// @f4 0x14001ec60
namespace f4m_14001ec60 {
struct ResultEc60 {
    char pad40[0x40];
    void* f40;
    char pad48[0x20];
    uint32_t f68;
};

struct OuterEc60 {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint64_t f10;
};

extern "C" ResultEc60* FUN_141b13790(void*, uint32_t);

OuterEc60* FUN_14001ec60(OuterEc60* self)
{
    uint64_t zero = 0;
    self->f0 = (uint32_t)zero;
    self->f8 = zero;
    self->f10 = zero;
    self->f4 = 4;
    ResultEc60* r = FUN_141b13790(self, 0x80);
    r->f68 = (uint32_t)zero;
    r->f40 = (void*)zero;
    self->f8 = (uint64_t)r;
    return self;
}
}   // namespace f4m_14001ec60

// @f4 0x14001ecd0
namespace f4m_14001ecd0 {
struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* FUN_141b13790(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = FUN_141b13790(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* FUN_14001ecd0();
};

RecordQueue* RecordQueue::FUN_14001ecd0()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ecd0

// @f4 0x14001ed30
namespace f4m_14001ed30 {
struct Node;

struct NodeList
{
    uint8_t unknown000[0x8];
    Node* headNode;
    Node** headLink;
    void* tailNode;
    void* owner;
    void* allocator;
    void* storage;
    uint32_t count;
};

void FUN_141b13830(NodeList* object);

NodeList* FUN_14001ed30(NodeList* object)
{
    FUN_141b13830(object);
    object->tailNode = 0;
    object->owner = 0;
    object->headNode = 0;
    object->headLink = &object->headNode;
    object->allocator = 0;
    object->storage = 0;
    object->count = 0;
    return object;
}
}   // namespace f4m_14001ed30

// @f4 0x14001ef00
namespace f4m_14001ef00 {
// vftable of SettingCollectionMap<Setting>  src: RTTI
// (??_7?$SettingCollectionMap@VSetting@@@@6B@)
extern char DAT_142c4a858[];

// The 0x80-byte table the map constructor allocates and then clears.
struct AllocResult {
    char pad00[0x40];
    uint64_t field40;
    char pad48[0x20];
    uint32_t field68;
    char pad6c[0x14];
};

// The map embedded in the collection at offset 0x120.
struct SubMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

extern "C" void* FUN_141b13790(void* obj, uint32_t size);

struct Obj {
    char pad0[8];
    bool flag8;
    char pad09[0x107];
    void* field110;
    char pad118[8];
    SubMap map;
};

// Constructs a SettingCollectionMap<Setting>: installs its vftable, clears its
// fields, and allocates and links an empty table into the embedded map.
// src: RTTI (vftable of SettingCollectionMap<Setting>)
void* SettingCollectionMapCtor(Obj* self) {
    self->field110 = nullptr;
    self->flag8 = false;
    ((void**)self)[0] = DAT_142c4a858;
    SubMap* map = &self->map;
    map->count = 0;
    map->capacity = 4;
    map->entries = nullptr;
    map->allocator = nullptr;
    AllocResult* result = (AllocResult*)FUN_141b13790(map, 0x80);
    result->field68 = 0;
    result->field40 = 0;
    map->entries = result;
    return self;
}
}   // namespace f4m_14001ef00

// @f4 0x14001ef70
namespace f4m_14001ef70 {
class GameSettingCollection;

// Interface of the global settings collection: slot 1 takes a setting that registers itself.
class SettingRegistry {
public:
    virtual void Slot0() = 0;
    virtual void Register(void* setting) = 0;
};

extern SettingRegistry* DAT_1458e1030;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_1400240b0(void);

// src: RTTI (vtable symbol ??_7?$SettingT@VGameSettingCollection@@@@6B@)
template <class T>
class SettingT {
public:
    SettingT(const char* settingName, int32_t settingType);
    virtual void Refresh();

    int32_t type;
    const char* name;
};

template <class T>
SettingT<T>::SettingT(const char* settingName, int32_t settingType)
{
    name = settingName;
    type = settingType;

    // Raise the thread-local marker while the setting joins the collection, then restore the previous value.
    uint32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(this);
    DAT_146a8c9c0 = previous;
}

template SettingT<GameSettingCollection>::SettingT(const char*, int32_t);
}   // namespace f4m_14001ef70

// @f4 0x14001eff0
namespace f4m_14001eff0 {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char DAT_142c4a918[];
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_1458e1030;
extern "C" void FUN_1400240b0();
struct S { char pad[0x10]; };

S* FUN_14001eff0(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = DAT_142c4a918;
    *(void**)self = vt;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    Global* g = DAT_1458e1030;
    g->vtable->fn(g, self);
    DAT_146a8c9c0 = saved;
    return self;
}
}   // namespace f4m_14001eff0
