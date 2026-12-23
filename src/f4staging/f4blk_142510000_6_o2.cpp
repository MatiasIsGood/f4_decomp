// src/f4staging/f4blk_142510000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142516340
namespace f4m_142516340 {
struct Array_142516340 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_142516560(Array_142516340* array, uint32_t* scratch);

// Empties the array: runs FUN_142516560 on it, then frees the block when asked and sets the size to 0.
void FUN_142516340(Array_142516340* array, bool release)
{
    uint32_t scratch;
    FUN_142516560(array, &scratch);
    if (array->data) {
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_142516340

// @f4 0x1425163e0
namespace f4m_1425163e0 {
class BSNavmeshInfo;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1425163e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown1425163e0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in an array.
class Unknown1425163e0Iterator {
public:
    explicit Unknown1425163e0Iterator(const BSNavmeshInfo** item) : item(item) {}
    const BSNavmeshInfo*& operator*() const { return *item; }
    Unknown1425163e0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1425163e0Iterator& other) const { return item != other.item; }

    const BSNavmeshInfo** item;
};

class Unknown1425163e0DestArray;

// BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
bool FUN_1425181b0(Unknown1425163e0DestArray* array, uint32_t size);

// A BSTArray<const BSNavmeshInfo*> on the heap allocator.
class Unknown1425163e0DestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BSNavmeshInfo*& operator[](uint32_t index) { return static_cast<const BSNavmeshInfo**>(data)[index]; }
};

// A BSScrapArray<const BSNavmeshInfo*>.
class Unknown1425163e0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1425163e0Iterator begin()
    {
        const BSNavmeshInfo** first = nullptr;
        if (size) {
            first = static_cast<const BSNavmeshInfo**>(data);
        }
        return Unknown1425163e0Iterator(first);
    }
    Unknown1425163e0Iterator end()
    {
        const BSNavmeshInfo** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSNavmeshInfo**>(data) + size;
        }
        return Unknown1425163e0Iterator(last);
    }

    // Copies every item of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1425163e0(Unknown1425163e0DestArray& arDestArray);
};

bool Unknown1425163e0Array::FUN_1425163e0(Unknown1425163e0DestArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_1425181b0(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1425163e0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(const BSNavmeshInfo*))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1425163e0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(const BSNavmeshInfo*));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) const BSNavmeshInfo*(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1425163e0

// @f4 0x142516560
namespace f4m_142516560 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class MemoryManager;
extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern unsigned int DAT_1438cce00;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
		return DAT_1438cc980;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		FUN_141b10fc0(this);
		FUN_141b11250(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach_142516560(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x142516560
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach_142516560<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace f4m_142516560

// @f4 0x142516630
namespace f4m_142516630 {
struct _142516630_Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(_142516630_Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct _142516630_Entry {
    uint64_t key;
    uint64_t val;
    _142516630_Entry* next;
};

struct _142516630_Iter {
    _142516630_Entry* cur;
    _142516630_Entry* end;

    _142516630_Iter(_142516630_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142516630_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142516630_Entry* entries;

    _142516630_Iter Begin() const {
        return _142516630_Iter(entries, cap);
    }

    _142516630_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142516630
void _142516630_TraverseEntries(_142516630_Table* table, _142516630_Visitor** visitorPtr) {
    _142516630_Iter it = table->Begin();
    _142516630_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = (*visitorPtr)->Visit(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_142516630

// @f4 0x1425166d0
namespace f4m_1425166d0 {
struct _1425166d0_Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(_1425166d0_Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct _1425166d0_Entry {
    uint64_t key;
    uint64_t val;
    _1425166d0_Entry* next;
};

struct _1425166d0_Iter {
    _1425166d0_Entry* cur;
    _1425166d0_Entry* end;

    _1425166d0_Iter(_1425166d0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1425166d0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1425166d0_Entry* entries;

    _1425166d0_Iter Begin() const {
        return _1425166d0_Iter(entries, cap);
    }

    _1425166d0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1425166d0
void _1425166d0_TraverseEntries(_1425166d0_Table* table, _1425166d0_Visitor* visitor) {
    _1425166d0_Iter it = table->Begin();
    _1425166d0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = visitor->Visit(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1425166d0

// @f4 0x142516770
namespace f4m_142516770 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_142516770(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_142516770

// @f4 0x1425167e0
namespace f4m_1425167e0 {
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

void FUN_1425167e0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1425167e0

// @f4 0x1425168a0
namespace f4m_1425168a0 {
// FUN_1425168a0: ask the target for a count through its fifth virtual slot, set the
// list up for that many entries, then hand every entry to FUN_142517900.

struct VirtualTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetCount(uint32_t* count);
};

struct ElementList {
    void** items;
    uint32_t count;
};

extern void FUN_142518120(void* list, uint32_t count);
extern void FUN_142517900(void* target, void* item);

bool FUN_1425168a0(VirtualTarget* target, ElementList* list) {
    uint32_t count;
    target->GetCount(&count);
    FUN_142518120(list, count);
    for (uint32_t i = 0; i < count; ++i) {
        FUN_142517900(target, &list->items[i]);
    }
    return true;
}
}   // namespace f4m_1425168a0

// @f4 0x142516930
namespace f4m_142516930 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_142517780(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool FUN_142516930(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_142517780(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_142516930

// @f4 0x142516aa0
namespace f4m_142516aa0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142517da0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142516930(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142516aa0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142516930(table, table->entries, keyHash, key, value, extra)) {
        FUN_142517da0(table);
    }
}
}   // namespace f4m_142516aa0

// @f4 0x142516b30
namespace f4m_142516b30 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_142518270(Object* object, void* entry);

bool FUN_142516b30(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_142518270(object, &list->entries[i]);
    return true;
}
}   // namespace f4m_142516b30

// @f4 0x142516b90
namespace f4m_142516b90 {
struct Cls_142516b90 {
    void** vtable;
};

struct Cls_142516b90_arg {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" bool FUN_142516b90(Cls_142516b90* self, Cls_142516b90_arg* arg)
{
    uint32_t count = arg->count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_142516b90*, uint32_t)>(vtbl[4])(self, count);
    if (count != 0) {
        uint64_t offset = 0;
        uint64_t rsi = count;
        do {
            void** data = *reinterpret_cast<void***>(arg);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + offset);
            uint32_t value = 0;
            if (item != nullptr) {
                value = *reinterpret_cast<uint32_t*>(item);
            }
            void** selfVtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_142516b90*, uint32_t)>(selfVtbl[11])(self, value);
            offset += 8;
            --rsi;
        } while (rsi != 0);
    }
    return true;
}
}   // namespace f4m_142516b90

// @f4 0x142516c30
namespace f4m_142516c30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142516c30: construct the array allocator and base, then return it.
void* FUN_142516c30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142516c30

// @f4 0x142516c50
namespace f4m_142516c50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142516c50: construct the array allocator and base, then return it.
void* FUN_142516c50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142516c50

// @f4 0x142516de0
namespace f4m_142516de0 {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142516de0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray::FUN_142516de0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142516de0

// @f4 0x142516e20
namespace f4m_142516e20 {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142516e20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::FUN_142516e20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142516e20

// @f4 0x142516ec0
namespace f4m_142516ec0 {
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

void FUN_142517870(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_142516ec0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_142517870(entry, &entry->owner);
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
}   // namespace f4m_142516ec0
