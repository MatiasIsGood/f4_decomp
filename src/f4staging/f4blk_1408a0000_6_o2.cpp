// src/f4staging/f4blk_1408a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1408a6310
namespace f4m_1408a6310 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1408a3dc0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1408a3eb0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1408a6310(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1408a3dc0(list, key, 0, last);
            if (found != 0) {
                FUN_1408a3eb0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1408a3eb0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1408a6310

// @f4 0x1408a63b0
namespace f4m_1408a63b0 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1408a63b0(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a63b0

// @f4 0x1408a6450
namespace f4m_1408a6450 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1408a6450(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6450

// @f4 0x1408a64f0
namespace f4m_1408a64f0 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1408a64f0(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a64f0

// @f4 0x1408a6590
namespace f4m_1408a6590 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1408a6590(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6590

// @f4 0x1408a6630
namespace f4m_1408a6630 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool FUN_1408a6630(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6630

// @f4 0x1408a66d0
namespace f4m_1408a66d0 {
struct PathNode;

struct NodeArray
{
    PathNode** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_141b10d10(uint32_t* count, PathNode** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t stride);

bool FUN_1408a66d0(NodeArray* nodes, PathNode* const& target)
{
    uint32_t& count = nodes->count;
    const uint32_t length = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (length)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
                break;
            PathNode* const* entry = reinterpret_cast<PathNode* const*>(
                reinterpret_cast<const uint8_t*>(nodes->entries) + byteOffset);
            if (*entry == target)
                found = index;
            ++index;
            byteOffset += sizeof(PathNode*);
        } while (index < length);

        if (found != -1)
        {
            if (length == 1)
            {
                if (nodes->entries)
                    count = 0;
            }
            else
            {
                FUN_141b10d10(&count, nodes->entries, found, found + 1,
                              length - found - 1, sizeof(PathNode*));
                --count;
            }
        }
    }
    return found != -1;
}
}   // namespace f4m_1408a66d0

// @f4 0x1408a6770
namespace f4m_1408a6770 {
// FUN_1408a6770: removes the first element equal to the given pointer from a pointer array;
// returns whether one was found.

struct PointerBSTArray
{
    bool FUN_1408a6770(void* const* a_item);
    void FUN_1408a9cf0(uint32_t a_index, uint32_t a_count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PointerBSTArray::FUN_1408a6770(void* const* a_item)
{
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == *a_item) {
            found = i;
        }
    }
    if (found != -1) {
        FUN_1408a9cf0(found, 1);
    }
    return found != -1;
}
}   // namespace f4m_1408a6770

// @f4 0x1408a67e0
namespace f4m_1408a67e0 {
class CombatObject;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    bool operator==(const T* a_rhs) const {
        return m_pObject == a_rhs;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return (T*)this->data; }
    T& operator[](uint32_t aIndex) { return GetData()[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return GetData()[aIndex]; }

    void Remove(uint32_t aIndex, uint32_t aCount);
};

// src: PC_PDB_2019 0x1408a67e0
template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        arArray.Remove(index, 1);
    }
    return index != (uint32_t)-1;
}

template bool RemoveFirstEqual<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject*>(
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>&, CombatObject* const&);
}   // namespace f4m_1408a67e0

// @f4 0x1408a6850
namespace f4m_1408a6850 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntrya6850
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntrya6850* m_next;     // 10

	ScatterEntrya6850(const BSFixedString& a_key, void* const& a_value, ScatterEntrya6850* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1408a8c80(ScatterEntrya6850* a_entry, ScatterEntrya6850* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablea6850
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntrya6850* m_eolPtr;   // 10

	ScatterEntrya6850* FUN_1408a9130(ScatterEntrya6850* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntrya6850* Find(ScatterEntrya6850* a_start, const BSFixedString& a_key) const
	{
		ScatterEntrya6850* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1408a6850(ScatterEntrya6850* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTablea6850::FUN_1408a6850(ScatterEntrya6850* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntrya6850* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntrya6850(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntrya6850* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntrya6850* freeEntry = FUN_1408a9130(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntrya6850* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1408a8c80(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntrya6850* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntrya6850), entry, sizeof(ScatterEntrya6850));
						prev->m_next = freeEntry;
						FUN_1408a8c80(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1408a6850

// @f4 0x1408a69c0
namespace f4m_1408a69c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1408a9980(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1408a6850(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1408a69c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1408a6850(table, table->entries, keyHash, key, value, extra)) {
        FUN_1408a9980(table);
    }
}
}   // namespace f4m_1408a69c0

// @f4 0x1408a6a70
namespace f4m_1408a6a70 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1408a6a70 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1408a6a70* FUN_1408a6a70();
};

extern void FUN_141b10d00(void*);

Cls1408a6a70* Cls1408a6a70::FUN_1408a6a70()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1408a6a70

// @f4 0x1408a6aa0
namespace f4m_1408a6aa0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408a6aa0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408a6aa0

// @f4 0x1408a6ac0
namespace f4m_1408a6ac0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408a6ac0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408a6ac0

// @f4 0x1408a6ae0
namespace f4m_1408a6ae0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408a6ae0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408a6ae0

// @f4 0x1408a6b00
namespace f4m_1408a6b00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408a6b00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408a6b00

// @f4 0x1408a6b20
namespace f4m_1408a6b20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408a6b20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408a6b20

// @f4 0x1408a6b40
namespace f4m_1408a6b40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1408a6b40 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1408a6b40* FUN_1408a6b40();
};

extern void FUN_141b10d00(void*);

Cls1408a6b40* Cls1408a6b40::FUN_1408a6b40()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1408a6b40

// @f4 0x1408a6b70
namespace f4m_1408a6b70 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray180* FUN_1408a6b70(SmallArray180* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_1408a6b70

// @f4 0x1408a6e30
namespace f4m_1408a6e30 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1408a6e30(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1408a6e30

// @f4 0x1408a6e60
namespace f4m_1408a6e60 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1408a6e60(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1408a6e60(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1408a6e60

// @f4 0x1408a6f40
namespace f4m_1408a6f40 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray180* FUN_1408a6f40(SmallArray180* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_1408a6f40

// @f4 0x1408a6f80
namespace f4m_1408a6f80 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1409b3be0(Object* object, uint64_t value, uint64_t source);

Object* FUN_1408a6f80(Object* object, uint64_t value, uint64_t source)
{
    FUN_1409b3be0(object, value, source);
    object->unknown010 = source;
    return object;
}
}   // namespace f4m_1408a6f80

// @f4 0x1408a6fb0
namespace f4m_1408a6fb0 {
extern "C" {
    void FUN_1409b3be0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* FUN_1408a6fb0(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    FUN_1409b3be0(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408a6fb0
