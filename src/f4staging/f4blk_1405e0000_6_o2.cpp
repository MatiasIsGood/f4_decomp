// src/f4staging/f4blk_1405e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1405e6080
namespace f4m_1405e6080 {
struct Form_1405e6080 {
    virtual void DeleteThis(uint32_t flags);
    uint8_t pad08[0xa0];
    void* pFieldA8;
    void* pFieldB0;
};

struct GlobalObj_1405e6080 {
    uint8_t pad00[0xd70];
    Form_1405e6080* pFieldD70;
};

extern "C" {
extern void* DAT_1458cf080;
extern GlobalObj_1405e6080* DAT_145aa4388;
void FUN_14010ec30(void* handler, Form_1405e6080* form);
}

struct Array_1405e6080 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Form_1405e6080** Data() const { return static_cast<Form_1405e6080**>(data); }

    Form_1405e6080** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Form_1405e6080*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Form_1405e6080** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Form_1405e6080*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_1405e6080 {
    Form_1405e6080** ptr;
    EndIter_1405e6080(const Array_1405e6080* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1405e6080() {}
};

// Iterates forms and releases and deletes entries with an active sub-object.
// src: PC_PDB_2019 0x1405e6080
void Array_1405e6080::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Form_1405e6080** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1405e6080(this).ptr && result == 1) {
        Form_1405e6080* p = *it;
        if (p && p->pFieldB0) {
            FUN_14010ec30(DAT_1458cf080, p);
            p->pFieldA8 = 0;
            GlobalObj_1405e6080* g = DAT_145aa4388;
            if (g && g->pFieldD70 == p) {
                g->pFieldD70 = 0;
            }
            p->DeleteThis(1);
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1405e6080

// @f4 0x1405e6210
namespace f4m_1405e6210 {
struct ScatterTableEntry1405e6210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1405e6210* next;
};

struct ScatterTable1405e6210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e6210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405e6210(ScatterTable1405e6210* table, ScatterTableEntry1405e6210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e6210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e6210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405e6210* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e6210

// @f4 0x1405e62e0
namespace f4m_1405e62e0 {
struct ScatterTableEntry1405e62e0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405e62e0* next;
};

struct ScatterTable1405e62e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e62e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405e62e0(ScatterTable1405e62e0* table, ScatterTableEntry1405e62e0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e62e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e62e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405e62e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e62e0

// @f4 0x1405e63c0
namespace f4m_1405e63c0 {
struct ScatterTableEntry1405e63c0
{
    uint32_t key;
    ScatterTableEntry1405e63c0* next;
};

struct ScatterTable1405e63c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e63c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1405e63c0(ScatterTable1405e63c0* table, ScatterTableEntry1405e63c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e63c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e63c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1405e63c0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e63c0

// @f4 0x1405e6480
namespace f4m_1405e6480 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1405e6480(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e6480

// @f4 0x1405e6760
namespace f4m_1405e6760 {
// Copy constructor of the 24-byte tail member (placeholder, callee of this function).
void FUN_140362210(void* dst, const void* src);

// Stand-in for the 24-byte tail object (layout not modelled yet).
struct FillTail24 {
    uint8_t bytes[24];
};

// One 32-byte element: an 8-byte head copied by value, then the tail copy-constructed.
struct FillElem32 {
    uint64_t head;
    FillTail24 tail;
};

// Owner whose first member is the element buffer pointer.
struct FillOwner {
    FillElem32* data;
};

// Fills `count` consecutive elements starting at `index` with copies of `*value`.
void FUN_1405e6760(FillOwner* self, uint32_t index, uint32_t count, const FillElem32* value)
{
    FillElem32* p = self->data + index;
    if (count == 0) {
        return;
    }
    uint64_t n = count;
    do {
        if (p != NULL) {
            p->head = value->head;
            FUN_140362210(&p->tail, &value->tail);
        }
        ++p;
    } while (--n != 0);
}
}   // namespace f4m_1405e6760

// @f4 0x1405e6930
namespace f4m_1405e6930 {
namespace {
struct UNLOADED_NPC_DATA
{
    void* pData[4];
};
}

struct Anonymous_namespace_UNLOADED_NPC_DATA;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class Anonymous_namespace_UNLOADED_NPC_DATAArray
{
public:
    uint32_t Add(const Anonymous_namespace_UNLOADED_NPC_DATA& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::Add(const UNLOADED_NPC_DATA& arItem)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->Add(
        reinterpret_cast<const Anonymous_namespace_UNLOADED_NPC_DATA&>(arItem));
}

template <>
inline bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x1405e6930
template <>
template <>
bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::CopyTo<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(UNLOADED_NPC_DATA)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1405e6930

// @f4 0x1405e6aa0
namespace f4m_1405e6aa0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405e6aa0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6aa0

// @f4 0x1405e6af0
namespace f4m_1405e6af0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6af0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6af0

// @f4 0x1405e6b40
namespace f4m_1405e6b40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405e6b40(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6b40

// @f4 0x1405e6b90
namespace f4m_1405e6b90 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6b90(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6b90

// @f4 0x1405e6be0
namespace f4m_1405e6be0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6be0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6be0

// @f4 0x1405e6c30
namespace f4m_1405e6c30 {
struct CollectionEntry;

struct EntryArray
{
    CollectionEntry** entries;
    size_t capacity;
    uint32_t count;

    uint32_t FUN_1405e6c30(CollectionEntry* const& entry, uint32_t start) const;
};

uint32_t EntryArray::FUN_1405e6c30(CollectionEntry* const& entry, uint32_t start) const
{
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = start; index < count && found == missing; ++index)
    {
        if (entries[index] == entry)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405e6c30

// @f4 0x1405e6c80
namespace f4m_1405e6c80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6c80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6c80

// @f4 0x1405e6cd0
namespace f4m_1405e6cd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405e6cd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6cd0

// @f4 0x1405e6d20
namespace f4m_1405e6d20 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1405e6d20(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405e6d20

// @f4 0x1405e6d70
namespace f4m_1405e6d70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6d70(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6d70

// @f4 0x1405e6dc0
namespace f4m_1405e6dc0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405e6dc0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6dc0

// @f4 0x1405e6e10
namespace f4m_1405e6e10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405e6e10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6e10

// @f4 0x1405e6e60
namespace f4m_1405e6e60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1405e6e60

// @f4 0x1405e6ec0
namespace f4m_1405e6ec0 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_1405e6ec0(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_1405e6ec0

// @f4 0x1405e6f20
namespace f4m_1405e6f20 {
extern "C" bool FUN_140568480(void* self, void* key);

struct Cls_1405e6f20 {
    void* data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t FUN_1405e6f20(Cls_1405e6f20* self, void* key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    while (i < count && idx == 0xFFFFFFFF) {
        if (FUN_140568480(static_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(i) << 4), key)) {
            idx = i;
        }
        ++i;
    }
    return idx;
}
}   // namespace f4m_1405e6f20

// @f4 0x1405e6f90
namespace f4m_1405e6f90 {
struct Elem_1405e6f90 {
	uint64_t a;
	uint64_t b;
};

bool FUN_140568480(Elem_1405e6f90* elem, void* key);

struct Array_1405e6f90 {
	Elem_1405e6f90* data;
	uint32_t pad8;
	uint32_t padc;
	uint32_t size;

	int FUN_1405e6f90(void* key);
};

int Array_1405e6f90::FUN_1405e6f90(void* key)
{
	int found = -1;
	uint32_t n = size;
	for (uint32_t i = 0; i < n && found == -1; ++i) {
		if (FUN_140568480(&data[i], key))
			found = i;
	}
	return found;
}
}   // namespace f4m_1405e6f90
