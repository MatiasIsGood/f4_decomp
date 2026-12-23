// src/f4staging/f4blk_1400a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1400a5250
namespace f4m_1400a5250 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1400a5250(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5250

// @f4 0x1400a52a0
namespace f4m_1400a52a0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1400a52a0(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a52a0

// @f4 0x1400a52f0
namespace f4m_1400a52f0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1400a52f0(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a52f0

// @f4 0x1400a5340
namespace f4m_1400a5340 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1400a5340(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5340

// @f4 0x1400a5390
namespace f4m_1400a5390 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1400a5390(TESFormPtrArray& array, TESForm*& key, uint32_t start, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5390

// @f4 0x1400a53e0
namespace f4m_1400a53e0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1400a53e0(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a53e0

// @f4 0x1400a5430
namespace f4m_1400a5430 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1400a5430(BGSKeywordPtrArray& array, BGSKeyword*& key, uint32_t start, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5430

// @f4 0x1400a5480
namespace f4m_1400a5480 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1400a5480(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5480

// @f4 0x1400a54d0
namespace f4m_1400a54d0 {
uint32_t FUN_1400a54d0(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1400a54d0

// @f4 0x1400a5520
namespace f4m_1400a5520 {
// Linear search of a dynamic array of 8-byte entries for a 32-bit key held in
// each entry's first field, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Entry1400a5520 {
    uint32_t value;
    uint32_t unknown4;
};

struct Arr1400a5520 : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_1400a5520(const Arr1400a5520* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const Entry1400a5520*)self->data)[i].value == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_1400a5520

// @f4 0x1400a5570
namespace f4m_1400a5570 {
// A key: an object pointer and a 32-bit discriminator.
struct PairKey
{
    void* object;
    uint32_t id;
};

// An array that keeps one entry inline; bit 31 of the capacity word says the inline slot is in use.
struct SmallPairKeyArray
{
    uint32_t capacity;
    union
    {
        PairKey* heapData;
        PairKey localData[1];
    };
    uint32_t size;

    uint32_t FUN_1400a5570(const PairKey& key, uint32_t start) const;
};

// Returns the index of the first entry from start on that equals key, or -1.
uint32_t SmallPairKeyArray::FUN_1400a5570(const PairKey& key, uint32_t start) const
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = start; i < size && found == (uint32_t)-1; ++i)
    {
        const PairKey* data = (capacity & 0x80000000) ? localData : heapData;
        if (data[i].object == key.object && data[i].id == key.id)
            found = i;
    }
    return found;
}
}   // namespace f4m_1400a5570

// @f4 0x1400a55e0
namespace f4m_1400a55e0 {
struct HandleKey {
    bool operator==(const HandleKey& other) const { return object == other.object && id == other.id; }

    void* object;
    uint32_t id;
};

struct HandleKeySmallArray {
    uint32_t FUN_1400a55e0(const HandleKey& key) const;

    const HandleKey* GetData() const {
        return (capacityAndFlags & 0x80000000) ? reinterpret_cast<const HandleKey*>(&storage) : *reinterpret_cast<HandleKey* const*>(&storage);
    }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint8_t storage[0x10];
    uint32_t size;
};

// The index of the key, or -1.
uint32_t HandleKeySmallArray::FUN_1400a55e0(const HandleKey& key) const {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (index != 0xffffffff) {
            break;
        }
        const HandleKey* data = (capacityAndFlags & 0x80000000) ? reinterpret_cast<const HandleKey*>(&storage) : *reinterpret_cast<HandleKey* const*>(&storage);
        if (data[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a55e0

// @f4 0x1400a5730
namespace f4m_1400a5730 {
struct Array_1400a5730
{
    uint32_t flags;             
    uint32_t unk04;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint32_t count;             
    uint32_t unk1c;             

    void* data()
    {
        if (flags & 0x80000000)
            return &unk08;
        return (void*)unk08;
    }
};

struct Element_1400a5730
{
    void* unk00;
    void* unk08;
};

struct Holder_1400a5730
{
    void** unk00;
    void* unk08;
    uint8_t* unk10;
};

void* FUN_1400ba4a0(void* a, void* b, uint8_t c);
void FUN_14008e0d0(void* a, void* b, void* c, bool d);

int FUN_1400a5730(Array_1400a5730* array, Holder_1400a5730* holder)
{
    Element_1400a5730* begin;
    uint32_t count = array->count;
    if (count == 0) {
        begin = 0;
    } else {
        begin = (Element_1400a5730*)array->data();
    }

    Element_1400a5730* end = 0;
    if (count != 0) {
        end = (Element_1400a5730*)((uint64_t)count * 16 + (uint64_t)array->data());
    }

    while (begin != end) {
        uint8_t flag = *holder->unk10;
        void* result = FUN_1400ba4a0(holder->unk08, begin, flag);
        void* target = *holder->unk00;
        void* ref = begin->unk00;
        FUN_14008e0d0(target, result, ref, false);
        ++begin;
    }
    return 1;
}
}   // namespace f4m_1400a5730

// @f4 0x1400a57e0
namespace f4m_1400a57e0 {
struct Elem {
    void* record;
    uint64_t extra;
};

struct Arr {
    uint32_t flags;
    uint32_t pad0;
    void* data;
    uint64_t pad1;
    uint32_t count;
    uint32_t pad2;
};

struct Handler {
    void* lookup;
    void* table;
};

struct Big {
    uint8_t pad[0x100];
    void* field100;
};

struct Ctx {
    Handler* handler;
    void* search;
    uint8_t* flagByte;
};

void* FUN_1400ba4a0(void* a, Elem* e, uint8_t b);
void* FUN_14008dc80(void* a, void* b, bool c);
void FUN_14008df50(void* a, uint32_t* b, void* c);

int FUN_0x1400a57e0(Arr* arr, Ctx* ctx)
{
    uint32_t n = arr->count;
    Elem* begin;
    if (n == 0) {
        begin = 0;
    } else if ((arr->flags & 0x80000000u) != 0) {
        begin = (Elem*)((char*)arr + 8);
    } else {
        begin = (Elem*)arr->data;
    }

    Elem* end = 0;
    if (n != 0) {
        void* base;
        if ((arr->flags & 0x80000000u) != 0) {
            base = (char*)arr + 8;
        } else {
            base = arr->data;
        }
        end = (Elem*)((char*)base + (size_t)n * sizeof(Elem));
    }

    for (Elem* it = begin; it != end; ++it) {
        void* p1 = FUN_1400ba4a0(ctx->search, it, *ctx->flagByte);
        void* rec = it->record;
        Handler* h = ctx->handler;
        if (p1 != 0) {
            void* p2 = FUN_14008dc80(h->lookup, rec, true);
            if (p2 != p1) {
                uint32_t v = *(uint32_t*)h->table;
                Big* big = (Big*)p1;
                FUN_14008df50(big->field100, &v, rec);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1400a57e0

// @f4 0x1400a58c0
namespace f4m_1400a58c0 {
namespace BSContainer {
enum ForEachResult : int32_t {
    kStop = 0,
    kContinue = 1
};
}

class TESObjectREFR;
struct LinkedRefSearchFunctor;

struct ExtraLinkedRef {
    struct LinkedRef {
        void* reference;
        void* keyword;
    };

protected:
    friend struct LinkedRefSearchFunctor;
    TESObjectREFR* GetReferenceFromData(const LinkedRef& entry, bool warn) const;
};

struct LinkedRefSearchData {
    bool* found;
    TESObjectREFR* wanted;
    void** outReference;
};

struct LinkedRefSearchFunctor {
    LinkedRefSearchData* data;
    const ExtraLinkedRef* owner;
    const bool* warn;

    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& entry) const {
        TESObjectREFR* ref = owner->GetReferenceFromData(entry, *warn);
        LinkedRefSearchData* searchData = data;
        if (ref == searchData->wanted) {
            if (searchData->outReference != 0) {
                *searchData->outReference = entry.reference;
            }
            *searchData->found = true;
        }
        return *searchData->found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        if ((capacity & 0x80000000u) != 0) {
            return local;
        }
        return heap;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData());
    }

    T* end() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData()) + size;
    }

    BSContainer::ForEachResult FUN_1400a58c0(const LinkedRefSearchFunctor& functor);
};

BSContainer::ForEachResult BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::FUN_1400a58c0(
    const LinkedRefSearchFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (ExtraLinkedRef::LinkedRef* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400a58c0

// @f4 0x1400a5990
namespace f4m_1400a5990 {
// Stand-in for a list node: the call goes through the sixth virtual slot and the forward
// link sits right after the table pointer.
class ListNode
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28(void* value);

    ListNode* next;
};

// Hands the value held by the caller's pointer to every node of the list.
void FUN_1400a5990(ListNode* node, void** value)
{
    while (node)
    {
        node->Unk28(*value);
        node = node->next;
    }
}
}   // namespace f4m_1400a5990

// @f4 0x1400a59e0
namespace f4m_1400a59e0 {
struct Entry
{
    void* object;
    uint64_t metadata;
};
struct EntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry localEntry;
        Entry* allocation;
    };
    uint32_t count;

    Entry* Data()
    {
        return capacityAndFlags & 0x80000000u ? &localEntry : allocation;
    }
};
struct Visitor;
uint32_t FUN_1400a2db0(Visitor* visitor, Entry* entry);

uint32_t FUN_1400a59e0(EntryArray* entries, Visitor* visitor)
{
    Entry* current = entries->count == 0 ? 0 : entries->Data();
    Entry* end = 0;
    if (entries->count != 0)
        end = entries->Data() + entries->count;
    uint32_t result = 1;
    for (; current != end; ++current)
    {
        result = FUN_1400a2db0(visitor, current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1400a59e0

// @f4 0x1400a5a80
namespace f4m_1400a5a80 {
struct Target_1400a5a80;
struct Lookup_1400a5a80;

// An entry of the array: sixteen bytes.
struct Entry_1400a5a80
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray_1400a5a80
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry_1400a5a80* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry_1400a5a80*)inlineStorage;
        return (Entry_1400a5a80*)heapEntries;
    }

    Entry_1400a5a80* end()
    {
        if (!count)
            return 0;
        Entry_1400a5a80* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry_1400a5a80*)inlineStorage;
        else
            entries = (Entry_1400a5a80*)heapEntries;
        return entries + count;
    }
};

struct Resolved_1400a5a80
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context_1400a5a80
{
    Target_1400a5a80** target; // 0x00
    Lookup_1400a5a80* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved_1400a5a80* FUN_1400ba4a0(Lookup_1400a5a80* lookup, Entry_1400a5a80* entry, uint8_t mode);
uint32_t* FUN_140411410(Target_1400a5a80* target, uint32_t* handle);
void FUN_14008df50(void* owner, uint32_t* handle, uint32_t flags);

int FUN_1400a5a80(SmallArray_1400a5a80* self, Context_1400a5a80* context)
{
    Entry_1400a5a80* it = self->begin();
    Entry_1400a5a80* end = self->end();
    for (; it != end; ++it)
    {
        Resolved_1400a5a80* resolved = FUN_1400ba4a0(context->lookup, it, *context->mode);
        Target_1400a5a80** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            FUN_14008df50(owner, FUN_140411410(*targetSlot, &handle), 0);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5a80

// @f4 0x1400a5c10
namespace f4m_1400a5c10 {
struct Target_1400a5a80;
struct Lookup_1400a5a80;

// An entry of the array: sixteen bytes.
struct Entry_1400a5a80
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray_1400a5c10
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry_1400a5a80* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry_1400a5a80*)inlineStorage;
        return (Entry_1400a5a80*)heapEntries;
    }

    Entry_1400a5a80* end()
    {
        if (!count)
            return 0;
        Entry_1400a5a80* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry_1400a5a80*)inlineStorage;
        else
            entries = (Entry_1400a5a80*)heapEntries;
        return entries + count;
    }
};

struct Resolved_1400a5a80
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context_1400a5c10
{
    Target_1400a5a80** target; // 0x00
    Lookup_1400a5a80* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved_1400a5a80* FUN_1400ba4a0(Lookup_1400a5a80* lookup, Entry_1400a5a80* entry, uint8_t mode);
uint32_t* FUN_140411410(Target_1400a5a80* target, uint32_t* handle);
void FUN_14008dda0(void* owner, uint32_t* handle, uint64_t value);

int FUN_1400a5c10(SmallArray_1400a5c10* self, Context_1400a5c10* context)
{
    Entry_1400a5a80* it = self->begin();
    Entry_1400a5a80* end = self->end();
    for (; it != end; ++it)
    {
        Resolved_1400a5a80* resolved = FUN_1400ba4a0(context->lookup, it, *context->mode);
        uint64_t value = it->unk00;
        Target_1400a5a80** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            FUN_14008dda0(owner, FUN_140411410(*targetSlot, &handle), value);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5c10

// @f4 0x1400a5ce0
namespace f4m_1400a5ce0 {
struct Entry_1400a5ce0
{
    uint64_t key;
    uint64_t value;
};

struct EntryList_1400a5ce0
{
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    union
    {
        Entry_1400a5ce0 local[1];   // 0x08
        Entry_1400a5ce0* heap;
    } storage;
    uint32_t size;                  // 0x18

    Entry_1400a5ce0* data()
    {
        return (capacityAndFlags & 0x80000000) ? storage.local : storage.heap;
    }
    Entry_1400a5ce0* begin() { return size == 0 ? 0 : data(); }
    Entry_1400a5ce0* end() { return size == 0 ? 0 : data() + size; }
};

struct Source_1400a5ce0
{
    char pad[0x100];
    void* target;
};

struct Context_1400a5ce0
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint8_t* flag;          // 0x10
};

Source_1400a5ce0* FUN_1400ba4a0(void* owner, Entry_1400a5ce0* entry, uint32_t flag);
void* FUN_140411410(void* owner, void* tmp);
void FUN_14008dda0(void* target, void* value, uint64_t key);

int FUN_1400a5ce0(EntryList_1400a5ce0* list, Context_1400a5ce0* ctx)
{
    Entry_1400a5ce0* it = list->begin();
    Entry_1400a5ce0* last = list->end();
    for (; it != last; ++it)
    {
        Source_1400a5ce0* src = FUN_1400ba4a0(ctx->second, it, *ctx->flag);
        uint64_t key = it->key;
        void* first = ctx->first;
        if (src)
        {
            char tmp[8];
            void* target = src->target;
            void* v = FUN_140411410(*(void**)first, tmp);
            FUN_14008dda0(target, v, key);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5ce0

// @f4 0x1400a5db0
namespace f4m_1400a5db0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct BGSKeyword;     // src: PDB 1.10.155
struct TESObjectREFR;  // src: PDB 1.10.155
struct ExtraDataList;  // src: PDB 1.10.155

// One linked-reference entry.  src: PDB 1.10.155 ExtraLinkedRef::LinkedRef
struct LinkedRef {
    BGSKeyword* pKeyword;  // +0x00
    char pad[8];           // +0x08
};

// A 4-byte typed reference handle.  src: PDB 1.10.155
struct RefHandle {
    unsigned int iBits;
};

// The closure captured by the cleanup lambda.  src: PDB 1.10.155
struct ForEachLambda {
    struct OwnerInfo* arFunc;  // +0x00
    void* context;             // +0x08
    const bool* abWarn;        // +0x10
};

struct OwnerInfo {
    TESObjectREFR* apOwner;  // +0x00
};

struct TESObjectREFR {
    char pad[0x100];
    ExtraDataList* spExtraList;  // +0x100
};

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16>>  src: PDB 1.10.155
struct LinkedRefArray {
    unsigned int flags;  // +0x00, bit 0x80000000 selects the internal buffer
    unsigned int pad0;   // +0x04
    union {
        LinkedRef* pExternal;   // +0x08
        LinkedRef internal[1];  // +0x08, 16 bytes of inline storage
    };
    unsigned int size;  // +0x18
    unsigned int pad1;  // +0x1C

    LinkedRef* data()
    {
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* begin()
    {
        if (size == 0)
            return nullptr;
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* end()
    {
        LinkedRef* p = nullptr;
        if (size != 0)
            p = data() + size;
        return p;
    }
};

extern TESObjectREFR* FUN_1400ba4a0(void* context, const LinkedRef* ref, bool warn);
extern bool FUN_1400ba410(BGSKeyword* keyword);
extern RefHandle* FUN_140411410(TESObjectREFR* ref, RefHandle* out);
extern void FUN_14008df50(ExtraDataList* pExtraList, RefHandle* handle, void* arg);
extern void FUN_140098db0(ExtraDataList* pExtraList, TESObjectREFR* owner);

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_fd7f5e64f338004bc8004a46cf42557e> >  // src: PC_PDB_2019 0x1400a5db0
BSContainer::ForEachResult FUN_1400a5db0(LinkedRefArray* pArray, const ForEachLambda* functor)
{
    for (LinkedRef* it = pArray->begin(), *itEnd = pArray->end(); it != itEnd; ++it)
    {
        TESObjectREFR* ref = FUN_1400ba4a0(functor->context, it, *functor->abWarn);
        OwnerInfo* arFunc = functor->arFunc;
        if (ref != nullptr)
        {
            if (!FUN_1400ba410(it->pKeyword))
            {
                ExtraDataList* pExtraList = ref->spExtraList;
                RefHandle handle;
                RefHandle* pHandle = FUN_140411410(arFunc->apOwner, &handle);
                FUN_14008df50(pExtraList, pHandle, nullptr);
            }
            FUN_140098db0(ref->spExtraList, arFunc->apOwner);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1400a5db0

// @f4 0x1400a5ea0
namespace f4m_1400a5ea0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1400a5ef0(void* object, Holder** holder);

void FUN_1400a5ea0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1400a5ef0(object, &holderPtr);
}
}   // namespace f4m_1400a5ea0

// @f4 0x1400a5ed0
namespace f4m_1400a5ed0 {
void FUN_1400a5ef0(void* object, void*& value);

void FUN_1400a5ed0(void* object, void* value)
{
    void* copy = value;
    FUN_1400a5ef0(object, copy);
}
}   // namespace f4m_1400a5ed0

// @f4 0x1400a5ef0
namespace f4m_1400a5ef0 {
// src: reasoned names for the form flags and mod index records
class TESForm
{
public:
    virtual ~TESForm();

    struct SourceFiles* sourceFiles;
    unsigned int formFlags;

    bool IsDeleted() const
    {
        return (formFlags & (1u << 7)) != 0;
    }

    bool IsPlayable() const
    {
        return (formFlags & (1u << 4)) != 0;
    }
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm
{};
}
}

struct ModIndexData
{
    unsigned int formID;
    unsigned short index;
    bool disabled;
};

// src: reasoned names for the data buffer's block directory
struct BSDataBufferHeapAllocator
{
    const unsigned char* buffer;
    unsigned int directoryOffset;
};

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer : public Allocator
{
    struct BlockInfo
    {
        unsigned int offset : 24;
        unsigned int type : 8;
    };

public:
    unsigned int GetBlock(unsigned int type, const ModIndexData*& entries) const
    {
        if (this->buffer)
        {
            const BlockInfo* block = reinterpret_cast<const BlockInfo*>(this->buffer + this->directoryOffset);
            if (block)
            {
                unsigned int offset = 0;
                for (unsigned int blockIndex = 0; blockIndex < BlockCount; ++blockIndex, ++block)
                {
                    unsigned char blockType = static_cast<unsigned char>(block->type);
                    if (blockType == type)
                    {
                        entries = reinterpret_cast<const ModIndexData*>(this->buffer + offset);
                        return block->offset / sizeof(ModIndexData);
                    }
                    if (blockType == 0xFF)
                        break;
                    offset += block->offset;
                }
            }
        }

        entries = nullptr;
        return 0;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    unsigned int type;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int formID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: reasoned names for the captured mod search state
struct ModSearchResult
{
    BGSMod::Attachment::Mod** mod;
};

struct ModSearch
{
    const bool* excludeDeleted;
    const ModSearchResult* result;
};

struct FindModIndexFunctor
{
    const ModSearch* search;

    int operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& entry) const
    {
        const ModSearch& context = *search;
        if (entry.disabled || (*context.excludeDeleted && mod->IsDeleted()))
            return true;

        const ModSearchResult* result = context.result;
        if (mod->IsPlayable())
            *result->mod = mod;

        return *result->mod == nullptr;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
template <>
void BGSObjectInstanceExtra::ForEachModIndexData(const FindModIndexFunctor& arFunctor) const
{
    if (pValues)
    {
        const ModIndexData* entries;
        unsigned int count = pValues->GetBlock(0, entries);
        for (unsigned int index = 0; index < count; ++index, ++entries)
        {
            BGSMod::Attachment::Mod* mod = GetModFromID(entries->formID);
            if (mod && !arFunctor(mod, *entries))
                break;
        }
    }
}
}   // namespace f4m_1400a5ef0

// @f4 0x1400a5ff0
namespace f4m_1400a5ff0 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a57e0(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a5ff0(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a57e0(collection, &context);
}
}   // namespace f4m_1400a5ff0
