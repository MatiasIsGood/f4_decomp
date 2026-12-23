// src/f4staging/f4blk_140280000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140287010
namespace f4m_140287010 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140287010(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140287010

// @f4 0x140287090
namespace f4m_140287090 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140287090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140287090

// @f4 0x140287120
namespace f4m_140287120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140287120(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140287120

// @f4 0x140287170
namespace f4m_140287170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140287170(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140287170

// @f4 0x1402871f0
namespace f4m_1402871f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402871f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402871f0

// @f4 0x140287210
namespace f4m_140287210 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140287210(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140287210

// @f4 0x140287240
namespace f4m_140287240 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140287240(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140287240

// @f4 0x1402872e0
namespace f4m_1402872e0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_140287ca0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1402872e0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_140287ca0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1402872e0

// @f4 0x140287350
namespace f4m_140287350 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void Free(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

void FUN_141b41e60(BSFixedString* string);

// Shared value stored in the table; released when its last reference goes away.
struct SharedValue
{
    void* unknown00;
    void* unknown08;
    void* unknown10;
    volatile long refCount;
};

void FUN_140287a10(SharedValue* value);

struct TableEntry
{
    BSFixedString key;
    SharedValue* value;
    TableEntry* next;
};

typedef void (*EntryVisitor)(BSFixedString* key, SharedValue** value);

struct NamedValueTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void FUN_140287350(EntryVisitor visitor, bool releaseStorage);
};

// Passes every used entry to the visitor, then releases its value and key. Frees the entry storage on request.
void NamedValueTable::FUN_140287350(EntryVisitor visitor, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                visitor(&entry->key, &entry->value);
                SharedValue* value = entry->value;
                entry->next = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0)
                {
                    FUN_140287a10(value);
                    Free(value);
                }
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        if (releaseStorage)
        {
            Free(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140287350

// @f4 0x140287470
namespace f4m_140287470 {
struct FixedStr_140287470;
extern "C" void FUN_141b41d70(FixedStr_140287470* dst, const FixedStr_140287470* src);

struct FixedStr_140287470 {
    void* pData;
    __forceinline FixedStr_140287470(const FixedStr_140287470& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_140287470 {
    uint64_t unk00[3];
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_140287a10(RefObj_140287470* obj);
}

struct SmartPtr_140287470 {
    RefObj_140287470* ptr;

    __forceinline SmartPtr_140287470& operator=(const SmartPtr_140287470& other) {
        RefObj_140287470* old = ptr;
        RefObj_140287470* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_140287a10(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_140287470(const SmartPtr_140287470& other) : ptr(other.ptr) {
        RefObj_140287470* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140287470;
extern "C" void FUN_1402881a0(ScatterEntry_140287470* dst, ScatterEntry_140287470* next, const FixedStr_140287470* key, const SmartPtr_140287470* value);

struct ScatterEntry_140287470 {
    FixedStr_140287470 key;
    SmartPtr_140287470 value;
    ScatterEntry_140287470* next;

    __forceinline ScatterEntry_140287470(ScatterEntry_140287470* nextEntry, const FixedStr_140287470& newKey, const SmartPtr_140287470& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140287470;
extern ScatterEntry_140287470* FUN_140288430(ScatterTable_140287470* table, ScatterEntry_140287470* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140287470 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140287470* sentinel;
    bool SetAt(ScatterEntry_140287470* entries, uint32_t hash, const FixedStr_140287470* key, const SmartPtr_140287470* value);
};

// src: PC_PDB_2019 0x140287470
bool ScatterTable_140287470::SetAt(ScatterEntry_140287470* entries, uint32_t hash, const FixedStr_140287470* key, const SmartPtr_140287470* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140287470* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140287470(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140287470* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140287470* freeEntry = FUN_140288430(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140287470* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1402881a0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140287470), entry, sizeof(ScatterEntry_140287470));
                        home->next = freeEntry;
                        FUN_1402881a0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140287470

// @f4 0x140287650
namespace f4m_140287650 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140288570(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140287470(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140287650(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140287470(table, table->entries, keyHash, key, value, extra)) {
        FUN_140288570(table);
    }
}
}   // namespace f4m_140287650

// @f4 0x1402876e0
namespace f4m_1402876e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402876e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402876e0

// @f4 0x140287700
namespace f4m_140287700 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_140287700(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140287700

// @f4 0x1402877d0
namespace f4m_1402877d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1402877d0 {
    void* unk00;
    void* unk08;
};

struct RefCounted_1402877d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

extern "C" BSFixedString_1402877d0* FUN_1402877d0(BSFixedString_1402877d0* self, const void* other, void** src)
{
    FUN_141b41d70(self, other);
    RefCounted_1402877d0* p = static_cast<RefCounted_1402877d0*>(*src);
    self->unk08 = *src;
    RefCounted_1402877d0* q = static_cast<RefCounted_1402877d0*>(*src);
    if (q != nullptr) {
        _InterlockedIncrement(&q->refCount);
    }
    self->unk08 = q;
    return self;
}
}   // namespace f4m_1402877d0

// @f4 0x140287810
namespace f4m_140287810 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140287810 {
    void* data;
};

struct RefCounted_140287810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

struct Result_140287810 {
    BSFixedString_140287810 str;
    RefCounted_140287810* ptr;
    void* unk10;
};

extern "C" Result_140287810* FUN_140287810(Result_140287810* self, void* rdx, const void* r8, RefCounted_140287810** r9)
{
    FUN_141b41d70(&self->str, r8);
    RefCounted_140287810* obj = *r9;
    self->ptr = obj;
    RefCounted_140287810* obj2 = *r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->ptr = obj2;
    self->unk10 = rdx;
    return self;
}
}   // namespace f4m_140287810

// @f4 0x140287940
namespace f4m_140287940 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_140287940(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140287940

// @f4 0x1402879a0
namespace f4m_1402879a0 {
struct RefBase_1402879a0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1402879a0 { RefBase_1402879a0* obj; };

struct ScrapArr_1402879a0 {
    Elem_1402879a0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1402879a0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402879a0::FUN_1402879a0() {
    Elem_1402879a0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1402879a0

// @f4 0x140287a10
namespace f4m_140287a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSNavmeshObstacleCoverData
{
public:
    virtual ~BSNavmeshObstacleCoverData();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiPointer_BSNavmeshObstacleCoverData
{
public:
    ~NiPointer_BSNavmeshObstacleCoverData() throw()
    {
        BSNavmeshObstacleCoverData* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    BSNavmeshObstacleCoverData* object;
};

// Stand-in for the BSTArray base (destructor FUN_1402879a0).
class BSTArray_FUN_1402879a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray_FUN_1402879a0() throw();
};

class BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData : public BSTArray_FUN_1402879a0
{
public:
    // src: PC_PDB_2019 0x140287a10
    ~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw();

    uint32_t m_uiRefCount;      // 0x18
};

BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData::~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw()
{
    NiPointer_BSNavmeshObstacleCoverData* data = (NiPointer_BSNavmeshObstacleCoverData*)this->data;
    if (data)
    {
        uint32_t count = size;
        NiPointer_BSNavmeshObstacleCoverData* it = data;
        if (count)
        {
            size_t n = count;
            do
            {
                it->~NiPointer_BSNavmeshObstacleCoverData();
                ++it;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140287a10

// @f4 0x140287af0
namespace f4m_140287af0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; the count word sits at +0x18.
struct RefCountedBlock_140287af0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long value;
};

// Object holding the block pointer at +8.
struct BlockHolder_140287af0
{
    void* unk00;
    RefCountedBlock_140287af0* block;
};

void FUN_140287a10(RefCountedBlock_140287af0* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);
void FUN_141b41e60(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void FUN_140287af0(BlockHolder_140287af0* holder)
{
    {
        RefCountedBlock_140287af0* object = holder->block;
        if (object != nullptr && _InterlockedDecrement(&object->value) == 0)
        {
            FUN_140287a10(object);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }

    FUN_141b41e60(holder);
}
}   // namespace f4m_140287af0

// @f4 0x140287b60
namespace f4m_140287b60 {
extern "C" void FUN_140287a10(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140287b60 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct Cls_140287b60 {
    uint8_t unk00[8];
    RefCounted_140287b60* unk08;
    uint64_t unk10;
};

extern "C" void FUN_140287b60(Cls_140287b60* self)
{
    RefCounted_140287b60* rbx = self->unk08;
    self->unk10 = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_140287a10(rbx);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_140287b60

// @f4 0x140287c20
namespace f4m_140287c20 {
extern "C" void FUN_140287a10(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140287c20 {
    void* ptr;
};

struct RefCounted_140287c20 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" void FUN_140287c20(Cls_140287c20* self)
{
    RefCounted_140287c20* obj = static_cast<RefCounted_140287c20*>(self->ptr);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    FUN_140287a10(obj);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_140287c20

// @f4 0x140287ca0
namespace f4m_140287ca0 {
extern "C" void FUN_140287a10(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140287ca0 {
    void* ptr;
};

struct RefObj_140287ca0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_140287ca0* FUN_140287ca0(Cls_140287ca0* self, Cls_140287ca0* other)
{
    RefObj_140287ca0* oldPtr = static_cast<RefObj_140287ca0*>(self->ptr);
    RefObj_140287ca0* newPtr = static_cast<RefObj_140287ca0*>(other->ptr);
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_140287a10(oldPtr);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, oldPtr, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140287ca0

// @f4 0x140287d20
namespace f4m_140287d20 {
struct ArrayItem;
struct ItemArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct SharedArray : ItemArray
{
    long references;
};

struct ArrayPointer
{
    SharedArray* array;

    ArrayPointer& FUN_140287d20(SharedArray* replacement);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140287a10(SharedArray* array);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ArrayPointer& ArrayPointer::FUN_140287d20(SharedArray* replacement)
{
    SharedArray* previous = array;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        array = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            FUN_140287a10(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
    return *this;
}
}   // namespace f4m_140287d20

// @f4 0x140287dd0
namespace f4m_140287dd0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140287a10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140287dd0(void* object, uint32_t flags)
{
    FUN_140287a10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140287dd0

// @f4 0x140287e30
namespace f4m_140287e30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140287b60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140287e30(void* object, uint32_t flags)
{
    FUN_140287b60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140287e30

// @f4 0x140287e90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140287e90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140287e90(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140287e90
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140287f00
namespace f4m_140287f00 {
struct BSPathingStreamReadVTable;
struct BSPathingStreamRead
{
    const BSPathingStreamReadVTable* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const BSPathingStreamReadVTable DAT_142c69b38;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

BSPathingStreamRead* FUN_140287f00(BSPathingStreamRead* object, uint32_t deletionFlags)
{
    object->vtable = &DAT_142c69b38;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140287f00

// @f4 0x140287f50
namespace f4m_140287f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c698d8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140152030(void*);
void* FUN_140287350(void*, void (*)(), unsigned char);
void FUN_140288510();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140287f50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c698d8;
    FUN_140287350(&apArg1->m28, FUN_140288510, 0);
    FUN_140287350(&apArg1->m28, FUN_140288510, 1);
    FUN_140152030(apArg1);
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
}   // namespace f4m_140287f50

// @f4 0x140287ff0
namespace f4m_140287ff0 {
// FUN_140287ff0: PathingStreamMasterFileRead, virtual function slot 16 (the deleting
// destructor). Unwinds to the BSPathingStreamRead base, then returns the object to its pool
// when bit 0 of a_flags asks for it, setting the pool up first if needed.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class PathingStreamMasterFileRead : public BSPathingStreamRead
{
public:
    PathingStreamMasterFileRead* FUN_140287ff0(unsigned int a_flags);
};

PathingStreamMasterFileRead* PathingStreamMasterFileRead::FUN_140287ff0(unsigned int a_flags)
{
    this->BSPathingStreamRead::~BSPathingStreamRead();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140287ff0
