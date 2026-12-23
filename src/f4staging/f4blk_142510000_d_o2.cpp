// src/f4staging/f4blk_142510000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14251d1a0
namespace f4m_14251d1a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14251d1a0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14251d1a0() throw() {}
};

// src: RTTI (??_7BSPathingLOSGrid@@6B@)
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid() throw() : extra(0) {}
    virtual ~BSPathingLOSGrid();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
    }

    BSTArray_14251d1a0<uint32_t> cells;     // 0x08
    void* extra;                            // 0x20
};

class GridSource_14251c370;
void FUN_14251c370(GridSource_14251c370* source, BSPathingLOSGrid* grid);

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct GridEntry_14251d1a0;

struct GridMap_14251d1a0 {
    char pad00[0x20];
    GridEntry_14251d1a0* entries;   // 0x20

    bool FUN_14251d7d0(GridEntry_14251d1a0* table, uint32_t hash, const uint32_t* key, BSPathingLOSGrid** value,
                       bool* inserted);
    void FUN_14251efe0();          // grow
};

struct GridCache_14251d1a0 {
    char pad00[0x10];
    GridMap_14251d1a0 grids;        // 0x10
};

struct GridOwner_14251d1a0 {
    int FUN_14251d1a0(uint32_t key, GridSource_14251c370* source);

    GridCache_14251d1a0* cache;
};

int GridOwner_14251d1a0::FUN_14251d1a0(uint32_t key, GridSource_14251c370* source)
{
    uint32_t id = key;
    BSPathingLOSGrid* grid = new BSPathingLOSGrid();
    FUN_14251c370(source, grid);
    GridMap_14251d1a0* grids = &cache->grids;
    uint32_t hashValue;
    FUN_141b107a0(&hashValue, id, 0);
    uint32_t hash = hashValue;
    bool inserted;
    while (!grids->FUN_14251d7d0(grids->entries, hash, &key, &grid, &inserted))
        grids->FUN_14251efe0();
    return 1;
}
}   // namespace f4m_14251d1a0

// @f4 0x14251d320
namespace f4m_14251d320 {
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14251d320Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray of bytes on the heap.
struct ByteArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct iterator {
        uint8_t* ptr;
        iterator(uint8_t* ptr) : ptr(ptr) {}
        uint8_t& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() const
    {
        uint8_t* first = 0;
        if (size) {
            first = static_cast<uint8_t*>(data);
        }
        return iterator(first);
    }
    iterator end() const
    {
        uint8_t* last;
        if (size == 0) {
            last = 0;
        } else {
            last = static_cast<uint8_t*>(data) + size;
        }
        return iterator(last);
    }

    bool Reserve(uint32_t count)
    {
        Unknown14251d320Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        bool result = FUN_141b10f40(this, reinterpret_cast<IAllocatorFunctor&>(functor), capacity, count, 1);
        functor.vtable = DAT_142c496c8;
        return result;
    }

    void push_back(const uint8_t& value)
    {
        Unknown14251d320Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, 1);
        functor.vtable = DAT_142c496c8;
        if (index != 0xFFFFFFFF) {
            new (static_cast<uint8_t*>(data) + index) uint8_t(value);
        }
    }
};

bool FUN_14251f360(ByteArray* array, uint32_t count);

bool FUN_14251d320(const ByteArray* source, ByteArray* dest)
{
    if (dest->size >= source->size) {
        uint32_t index = 0;
        for (const uint8_t& value : *source) {
            static_cast<uint8_t*>(dest->data)[index++] = value;
        }
        FUN_14251f360(dest, source->size);
        return true;
    }
    if (dest->capacity < source->size && !dest->Reserve(source->size)) {
        return false;
    }
    uint32_t oldSize = dest->size;
    uint32_t index = 0;
    for (const uint8_t& value : *source) {
        if (index < oldSize) {
            static_cast<uint8_t*>(dest->data)[index++] = value;
        } else {
            dest->push_back(value);
        }
    }
    return true;
}
}   // namespace f4m_14251d320

// @f4 0x14251d4a0
namespace f4m_14251d4a0 {
struct Item;
struct Context;

uint32_t FUN_14251d070(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14251d4a0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14251d070(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14251d4a0

// @f4 0x14251d510
namespace f4m_14251d510 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_14251d1a0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_14251d510(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_14251d1a0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_14251d510

// @f4 0x14251d5b0
namespace f4m_14251d5b0 {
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
bool FUN_14251d5b0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14251d5b0

// @f4 0x14251d620
namespace f4m_14251d620 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14251d620(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14251d620

// @f4 0x14251d6e0
namespace f4m_14251d6e0 {
extern "C" void FUN_14251f360(void* self, uint32_t count);

struct VTable_14251d6e0 {
    void* pad00[4];
    void (*func20)(void* self, uint32_t* out);
    void* pad28[4];
    void (*func48)(void* self, void* item);
};

struct Object_14251d6e0 {
    VTable_14251d6e0* vtable;
};

struct Target_14251d6e0 {
    void* data;
};

extern "C" bool FUN_14251d6e0(Object_14251d6e0* self, Target_14251d6e0* target)
{
    uint32_t count;
    self->vtable->func20(self, &count);
    FUN_14251f360(target, count);
    for (uint32_t i = 0; i < count; ++i) {
        self->vtable->func48(self, (uint8_t*)target->data + i);
    }
    return true;
}
}   // namespace f4m_14251d6e0

// @f4 0x14251d750
namespace f4m_14251d750 {
extern "C" void FUN_14251f3f0(void* self, uint32_t count);
extern "C" void FUN_14251ec90(void* self, void* item);

struct Cls_14251d750 {
    void** vtable;
};

struct Cls_14251d750_arg {
    void** data;
};

extern "C" bool FUN_14251d750(Cls_14251d750* self, Cls_14251d750_arg* arg)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_14251d750*, uint32_t*)>(vtbl[4])(self, &count);
    FUN_14251f3f0(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            FUN_14251ec90(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14251d750

// @f4 0x14251d7d0
namespace f4m_14251d7d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14251ea20(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_14251d7d0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14251ea20(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14251d7d0

// @f4 0x14251d940
namespace f4m_14251d940 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14251d7d0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14251efe0(Object* object);

// Retries an operation until it succeeds.
void FUN_14251d940(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14251d7d0(object, object->field_20, value, id, arg, extra))
        FUN_14251efe0(object);
}
}   // namespace f4m_14251d940

// @f4 0x14251d9d0
namespace f4m_14251d9d0 {
// Stream used to serialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamWrite;

// Serialization methods, in vtable order.  src: PDB 1.10.155
struct BSPathingStreamWriteVtbl {
    bool (__fastcall *DoWrite)(BSPathingStreamWrite *, const void *);
    bool (__fastcall *DoWrite_2)(BSPathingStreamWrite *, float);
    bool (__fastcall *DoWrite_3)(BSPathingStreamWrite *, unsigned __int64);
    bool (__fastcall *DoWrite_4)(BSPathingStreamWrite *, __int64);
    bool (__fastcall *DoWrite_5)(BSPathingStreamWrite *, unsigned int);
    bool (__fastcall *DoWrite_6)(BSPathingStreamWrite *, int);
    bool (__fastcall *DoWrite_7)(BSPathingStreamWrite *, unsigned short);
    bool (__fastcall *DoWrite_8)(BSPathingStreamWrite *, short);
    bool (__fastcall *DoWrite_9)(BSPathingStreamWrite *, unsigned char);
    bool (__fastcall *DoWrite_10)(BSPathingStreamWrite *, unsigned char);
};

struct BSPathingStreamWrite {
    BSPathingStreamWriteVtbl *vtable;
};

// A BSTArray of bytes: the allocator's data pointer is the buffer and the
// base's size field holds the element count.
struct ByteStreamArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSPathingStreamWrite::Write<BSTArray<char, BSTArrayHeapAllocator> >  // src: PDB 1.10.155
bool FUN_14251d9d0(BSPathingStreamWrite *stream, const ByteStreamArray *values)
{
    __int64 remaining = values->size;
    stream->vtable->DoWrite_5(stream, (unsigned int)remaining);

    if ((unsigned int)remaining != 0) {
        __int64 index = 0;
        do {
            const unsigned char *buffer = (const unsigned char *)values->data;
            stream->vtable->DoWrite_10(stream, buffer[index]);
            ++index;
            --remaining;
        } while (remaining != 0);
    }
    return true;
}
}   // namespace f4m_14251d9d0

// @f4 0x14251da40
namespace f4m_14251da40 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class BSPathingStreamRead;
class BSPathingStreamWrite;

// One cell of a line-of-sight grid.
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void Write(BSPathingStreamWrite& arStream) const;
};

// The output side of the pathing serializer.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool DoWriteBytes(const void* apData, uint32_t auiSize);
    virtual bool DoWriteString(const char* apString);
    virtual bool DoWriteNumericID(uint32_t auiID);
    virtual bool DoWriteCount(uint32_t auiCount);

    template <class T>
    bool Write(const T& akValue);
};

// Writes the cell count, then every cell.
// src: PC_PDB_2019 0x14251da40
template <>
bool BSPathingStreamWrite::Write<BSTArray<BSPathingLOSGridCell*> >(const BSTArray<BSPathingLOSGridCell*>& akValue) {
    uint32_t uiCount = akValue.GetSize();
    DoWriteCount(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        akValue[i]->Write(*this);
    }
    return true;
}
}   // namespace f4m_14251da40

// @f4 0x14251dad0
namespace f4m_14251dad0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14251dad0: construct the array allocator and base, then return it.
void* FUN_14251dad0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14251dad0

// @f4 0x14251daf0
namespace f4m_14251daf0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14251daf0: construct the array allocator and base, then return it.
void* FUN_14251daf0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14251daf0

// @f4 0x14251dc30
namespace f4m_14251dc30 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// A grid of line-of-sight cells over a navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSTSmartPointer& navmesh);

    virtual ~BSPathingLOSGrid();
    BSTArray cells;
    void* navmesh;
    // BSPathingLOSGrid::Setup  // src: modding community (Buffout 4 PDB)
    void FUN_14251c1c0(BSTSmartPointer& navmesh);
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGrid::BSPathingLOSGrid(BSTSmartPointer& navmesh) : navmesh(0)
{
    FUN_14251c1c0(navmesh);
}
}   // namespace f4m_14251dc30

// @f4 0x14251dd20
namespace f4m_14251dd20 {
extern "C" uint8_t DAT_1430311e0[];  // src: RTTI - BSPathingLOSGrid vtable
extern "C" void* FUN_141b10fd0(void* allocator);
extern "C" void* FUN_141b10d00(void* arrayBase);

// One engine array of the grid: the allocator block and the element base.
// src: reasoned name
struct LOSGridArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[0x08];       // 0x10

    LOSGridArray()
    {
        FUN_141b10fd0(m_auAllocator);
        FUN_141b10d00(m_auBase);
    }
};

// The grid: vtable, one array and a trailing field.
// src: RTTI (??_7BSPathingLOSGrid@@6B@)
struct BSPathingLOSGrid
{
    void* m_pVtable;              // 0x00
    LOSGridArray m_kArray;        // 0x08
    uint64_t m_uField20;          // 0x20

    BSPathingLOSGrid();
};

// Constructs the grid in member order.  src: RTTI (??_7BSPathingLOSGrid@@6B@)
BSPathingLOSGrid::BSPathingLOSGrid()
    : m_pVtable(DAT_1430311e0)
    , m_kArray()
    , m_uField20(0)
{
}
}   // namespace f4m_14251dd20

// @f4 0x14251dd60
namespace f4m_14251dd60 {
// The navmesh-info type is only used as a pointer: declare it by name.
class BSNavmeshInfo;

// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_array);

// The class's vtable. src: RTTI (??_7BSPathingLOSGridCell@@6B@)
extern const void* DAT_143031200;

// The heap block and the array state, each built by its own constructor.
struct Array_14251dd60
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_14251dd60* Init()
	{
		FUN_141b10fd0(&m_allocator);
		FUN_141b10d00(&m_base);
		return this;
	}
};

// BSPathingLOSGridCell's layout: vtable, seen flag, the array, the mesh pointer and the grid index.
struct BSPathingLOSGridCell_14251dd60
{
	const void*       m_vtable;            // 00
	bool              bAllSeen;            // 08
	Array_14251dd60   SeenTriangleList;    // 10
	BSNavmeshInfo*    pNavMeshInfo;        // 28
	unsigned int      iNavMeshGridCellIndex; // 30

	BSPathingLOSGridCell_14251dd60(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex);
};

// src: PC_PDB_2019 0x14251dd60
BSPathingLOSGridCell_14251dd60::BSPathingLOSGridCell_14251dd60(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex)
{
	m_vtable = &DAT_143031200;
	SeenTriangleList.Init();
	bAllSeen = false;
	pNavMeshInfo = apNavMeshInfo;
	iNavMeshGridCellIndex = aiGridIndex;
}
}   // namespace f4m_14251dd60

// @f4 0x14251ddc0
namespace f4m_14251ddc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One cell of a pathing line-of-sight grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell();

    virtual ~BSPathingLOSGridCell();
    bool loaded;
    BSTArray navmeshes;
    void* cover;
    int32_t index;
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGridCell::BSPathingLOSGridCell()
{
    loaded = false;
    cover = 0;
    index = -1;
}
}   // namespace f4m_14251ddc0

// @f4 0x14251de30
namespace f4m_14251de30 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14251de30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharArray::FUN_14251de30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14251de30

// @f4 0x14251de70
namespace f4m_14251de70 {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14251de70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPathingLOSGridCellPtrArray::FUN_14251de70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14251de70

// @f4 0x14251df10
namespace f4m_14251df10 {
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

void FUN_14251eb40(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14251df10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14251eb40(entry, &entry->owner);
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
}   // namespace f4m_14251df10
