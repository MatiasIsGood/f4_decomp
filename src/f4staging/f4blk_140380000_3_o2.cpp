// src/f4staging/f4blk_140380000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140383060
namespace f4m_140383060 {
extern "C" bool FUN_1401584b0(void* self, void* ptr);
extern "C" void FUN_14038c720(void* self, void* a, void* b);

struct Cls_140383060 {
    void* field0;
};

extern "C" int FUN_140383060(Cls_140383060* self, uint8_t* ptr)
{
    void* obj = self->field0;
    bool first = FUN_1401584b0(obj, ptr);
    if (first) {
        FUN_14038c720(static_cast<uint8_t*>(self->field0) + 8, ptr + 4, ptr + 4);
    } else {
        bool second = FUN_1401584b0(self->field0, ptr + 4);
        if (second) {
            FUN_14038c720(static_cast<uint8_t*>(self->field0) + 8, ptr, ptr);
        }
    }
    return 1;
}
}   // namespace f4m_140383060

// @f4 0x1403830e0
namespace f4m_1403830e0 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

Form* FUN_140152c90(uint32_t formId);

struct ScrapArray;

struct ScrapAllocatorFunctor
{
    const void* dispatch;
    ScrapArray* allocator;
};

extern const void* DAT_142c49db8[];
uint32_t FUN_141b10d80(uint32_t* count, ScrapAllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

struct ScrapArray
{
    void* heap;
    Form** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

};

struct FormCollector
{
    const Form* source;
    ScrapArray* results;

    uint32_t FUN_1403830e0(uint32_t formId);
};

uint32_t FormCollector::FUN_1403830e0(uint32_t formId)
{
    if (formId != source->id)
    {
        Form* form = FUN_140152c90(formId);
        if (form && form->type == 0x6b)
        {
            ScrapArray* array = results;
            const uint32_t available = array->capacity;
            ScrapAllocatorFunctor allocator = {DAT_142c49db8, array};
            const uint32_t index = FUN_141b10d80(&array->count, &allocator, available, sizeof(Form*));
            Form** slot = array->entries + index;
            if (!slot)
                return 1;
            *slot = form;
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1403830e0

// @f4 0x140383190
namespace f4m_140383190 {
// The referenced object: its first word is the target of the two calls.  src: reasoned name
struct ObjectRef {
    void* m_pObject;            // 0x00
};

// Prepares the object for the data that follows.  src: traced callee
extern "C" void FUN_140d09a20(void* object, int32_t value, uint32_t extra);

// Appends the data block to the object.  src: traced callee
extern "C" void FUN_140d09eb0(void* object, void* data, uint32_t size,
                              uint32_t flag, uint32_t reserved);

// Prepares the referenced object and then appends an eight-byte data block.
// src: reasoned name
int32_t FUN_140383190(ObjectRef** self, const int32_t* value, void* data)
{
    FUN_140d09a20((*self)->m_pObject, *value, 0);
    FUN_140d09eb0((*self)->m_pObject, data, 8, 1, 0);
    return 1;
}
}   // namespace f4m_140383190

// @f4 0x140383440
namespace f4m_140383440 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140383440(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140383440

// @f4 0x1403834c0
namespace f4m_1403834c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403834c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403834c0

// @f4 0x140383550
namespace f4m_140383550 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140383550(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140383550

// @f4 0x1403835a0
namespace f4m_1403835a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403835a0(ManagedObject* const& object)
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
}   // namespace f4m_1403835a0

// @f4 0x140383620
namespace f4m_140383620 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140383620(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140383620

// @f4 0x140383640
namespace f4m_140383640 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140383640(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140383640

// @f4 0x1403836f0
namespace f4m_1403836f0 {
extern "C" uint32_t FUN_140382a20(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t FUN_1403836f0(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = FUN_140382a20(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_1403836f0

// @f4 0x140383750
namespace f4m_140383750 {
extern "C" uint32_t FUN_140388a30(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t FUN_140383750(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = FUN_140388a30(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140383750

// @f4 0x1403837b0
namespace f4m_1403837b0 {
// The cached payload copied into the work item.  src: reasoned name from the access pattern.
struct CachedValue
{
    uint64_t m_first;    // +0x00
    uint32_t m_second;   // +0x08
};

struct ResultSlot
{
    uint32_t m_value;    // +0x00
};

struct Processor;

// Recomputes a result from the work item.  src: call target FUN_140382ce0.
extern "C" uint32_t FUN_140382ce0(Processor* processor, CachedValue* value);

// Owner holding the work item, the result slot and the processor.  src: reasoned name from field layout.
struct Context
{
    CachedValue* m_value;      // +0x00
    ResultSlot* m_result;      // +0x08
    Processor* m_processor;    // +0x10
};

// FUN_1403837b0: copy the incoming payload, recompute the result and return it.
uint32_t FUN_1403837b0(Context* self, const CachedValue* src)
{
    self->m_value->m_first = src->m_first;
    self->m_value->m_second = src->m_second;
    self->m_result->m_value = FUN_140382ce0(self->m_processor, self->m_value);
    return self->m_result->m_value;
}
}   // namespace f4m_1403837b0

// @f4 0x140383830
namespace f4m_140383830 {
// src: PC_PDB_2019 0x140383830

class BGSLocationRefType;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSLocationRefType*, unsigned int> LocationRefTypeIndexPair;
typedef BSTArray<LocationRefTypeIndexPair, BSTArrayHeapAllocator> LocationRefTypeIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<LocationRefTypeIndexPair, BSTArrayHeapAllocator>(
    LocationRefTypeIndexArray& arArray, LocationRefTypeIndexPair const& arValue);
}   // namespace f4m_140383830

// @f4 0x1403838f0
namespace f4m_1403838f0 {
struct BSTArrayBase {
    struct IAllocatorFunctor {
        const void* dispatch;
    };

    uint32_t size;
    bool FUN_141b10f40(IAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;
};

struct HeapArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct HeapArrayAllocatorFunctor {
    BSTArrayBase::IAllocatorFunctor dispatch;
    BSTArrayHeapAllocator* allocator;
};

extern "C" const void* const DAT_142c4a948[];

extern "C" void FUN_1403838f0(HeapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        HeapArrayAllocatorFunctor allocator = { { DAT_142c4a948 }, &array.allocator };
        array.elements.FUN_141b10f40(allocator.dispatch, array.allocator.capacity, requested, 24);
    }
}
}   // namespace f4m_1403838f0

// @f4 0x140383930
namespace f4m_140383930 {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void FUN_140383930(UnkEntryArray* array, uint32_t extra)
{
    if (array->size + extra > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(array);
        FUN_141b10f40(array, allocatorFunctor, array->capacity, array->size + extra, 0x18);
    }
}
}   // namespace f4m_140383930

// @f4 0x140383970
namespace f4m_140383970 {
struct TwelveByteArrayStorage {
    void* data;
    uint32_t capacity;
};
struct TwelveByteArray : TwelveByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    TwelveByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool FUN_141b10f40(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void FUN_140383970(TwelveByteArray* array, uint32_t additional)
{
    const uint32_t elementSize = 12;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_140383970

// @f4 0x140383e10
namespace f4m_140383e10 {
// One special reference of a location: the reference type, the reference and its position.
// src: PC_PDB_2019 0x140383e10
struct SpecialRefData {
    void* pType;
    uint32_t iRefID;
    uint32_t iCellID;
    int16_t sX;
    int16_t sY;
};

struct MatchesSpecialRef;

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned from pointer traversal and index recovery.
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(BSTArray& arArray, uint32_t auiIndex) : pEntry(arArray.size == 0 ? 0 : arArray.GetData() + auiIndex) {}
        ~iterator() {}

        T& operator*() const { return *pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    T* GetData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(*this, 0); }
    iterator end() { return iterator(*this, size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        MoveItems(GetData(), auiIndex, size - moveCount, moveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount) {
            if (GetData())
                size = 0;
        } else {
            MoveItems(GetData(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // ConditionalRemove for the special-reference matcher.
    void FUN_140383e10(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
};

// src: reasoned from the form ID comparison.
struct MatchesSpecialRef {
    const TESForm*& pRef;

    bool operator()(const SpecialRefData& arData) const { return arData.iRefID == pRef->iFormID; }

private:
    MatchesSpecialRef& operator=(const MatchesSpecialRef&);
};

// src: PC_PDB_2019 0x140383e10
template <class T, class Allocator>
void BSTArray<T, Allocator>::FUN_140383e10(const MatchesSpecialRef& aFunctor, bool abRemoveFast)
{
    iterator it(0);
    if (size != 0)
        it.pEntry = GetData();
    while (true && it != iterator(*this, size)) {
        if (aFunctor(*it)) {
            if (abRemoveFast) {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                RemoveFast(index, 1);
                it = iterator(*this, index);
            } else {
                const uint32_t index = static_cast<uint32_t>(it.pEntry - GetData());
                Remove(index, 1);
                it = iterator(*this, index);
            }
        } else {
            ++it;
        }
    }
}

template void BSTArray<SpecialRefData, BSTArrayHeapAllocator>::FUN_140383e10(const MatchesSpecialRef& aFunctor, bool abRemoveFast);
}   // namespace f4m_140383e10

// @f4 0x140383fb0
namespace f4m_140383fb0 {
struct ScatterTableEntry140383fb0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140383fb0* next;
};

struct ScatterTable140383fb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140383fb0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140383fb0(ScatterTable140383fb0* table, ScatterTableEntry140383fb0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140383fb0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140383fb0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140383fb0* next = entry->next;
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
}   // namespace f4m_140383fb0
