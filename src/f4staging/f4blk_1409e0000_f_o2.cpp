// src/f4staging/f4blk_1409e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x1409ef090
namespace f4m_1409ef090 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void** m0; // +0x0
    uint8_t pad8[0x8];
    uint32_t m10; // +0x10

    bool empty() const { return m10 == 0; }
    void** begin() const { return empty() ? 0 : m0; }
    void** end() const { return empty() ? 0 : m0 + m10; }
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    Object5* volatile m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

extern volatile int DAT_1438cce04;
void FUN_140c6b4c0(void*, void*, void*, int);

int FUN_1409ef090(Object* apArg1, Object3* apArg2)
{
    void** cur = apArg1->begin();
    void** last = apArg1->end();
    for (; cur != last; ++cur)
    {
        void* item = (*cur);
        int tmp = DAT_1438cce04;
        FUN_140c6b4c0(&apArg2->m0->m0->m110, item, &tmp, 0);
    }
    return 1;
}
}   // namespace f4m_1409ef090

// @f4 0x1409ef110
namespace f4m_1409ef110 {
struct Item;

// Arguments forwarded to each visit.
struct VisitArgs
{
    void* first;   // 0x00
    void* second;  // 0x08
};

uint32_t FUN_1409efda0(Item* item, void* first, void* second);

// BSTArray<Item*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }
    Item** begin() const { return size == 0 ? 0 : items(); }
    Item** end() const { return size == 0 ? 0 : items() + size; }
};

// Holds the items being visited.
struct ItemOwner
{
    ItemArray items;  // 0x00

    uint32_t FUN_1409ef110(const VisitArgs& args);
};

// Visits every item while the visit asks to continue (1); returns the result that stopped it.
uint32_t ItemOwner::FUN_1409ef110(const VisitArgs& args)
{
    uint32_t result = 1;
    for (Item* item : items)
    {
        result = FUN_1409efda0(item, args.first, args.second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef110

// @f4 0x1409ef200
namespace f4m_1409ef200 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t FUN_1409ec650(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t FUN_1409ef200(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_1409ec650(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef200

// @f4 0x1409ef270
namespace f4m_1409ef270 {
void FUN_1409effc0(void* self, void** value);

void FUN_1409ef270(void* self, void* value)
{
    void* saved = value;
    FUN_1409effc0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef270

// @f4 0x1409ef290
namespace f4m_1409ef290 {
class TESForm;
struct TESBoundObject;
class TBO_InstanceData;
class Actor;
class BGSEquipSlot;

struct RefObj
{
    virtual ~RefObj();
    long refCount;
};

class BGSObjectInstance
{
public:
    TESForm* form;
    RefObj* smart;
    BGSObjectInstance(TESForm* form_, TBO_InstanceData* data);
};

struct ActorEquipManager
{
    bool EquipObject(Actor* actor, const BGSObjectInstance& instance, unsigned int a3, unsigned int a4,
                     const BGSEquipSlot* slot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

extern ActorEquipManager* DAT_1459d75c8;

struct Lambda
{
    Actor* actor;
};

struct BSTArrayStandin
{
    uint64_t field0;
    TESBoundObject** data;
    uint64_t field10;
    uint32_t count;
    int FUN_1409ef290(const Lambda& functor);
};

// src: PC_PDB_2019 0x1409ef290
int BSTArrayStandin::FUN_1409ef290(const Lambda& functor)
{
    struct Iter
    {
        TESBoundObject** pCurrent;
    };
    TESBoundObject** beginPtr = nullptr;
    if (count)
        beginPtr = data;
    Iter it;
    it.pCurrent = beginPtr;
    TESBoundObject** endPtr;
    if (!count)
        endPtr = nullptr;
    else
        endPtr = data + count;
    Iter e;
    e.pCurrent = endPtr;
    TESBoundObject*** itCur = &it.pCurrent;

    while (*itCur != e.pCurrent)
    {
        BGSObjectInstance instance((TESForm*)*(*itCur), nullptr);
        DAT_1459d75c8->EquipObject(functor.actor, instance, 0, 1, nullptr, false, false, false, true, false);
        RefObj* p = instance.smart;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
        ++(*itCur);
    }
    return 1;
}
}   // namespace f4m_1409ef290

// @f4 0x1409ef380
namespace f4m_1409ef380 {
void FUN_1409f00d0(void* self, void** value);

void FUN_1409ef380(void* self, void* value)
{
    void* saved = value;
    FUN_1409f00d0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef380

// @f4 0x1409ef3a0
namespace f4m_1409ef3a0 {
struct FormIdSet;
void FUN_14024c670(FormIdSet* forms, const uint32_t* key, const uint32_t* value);

struct Form
{
    void* dispatch;
    void* file;
    uint32_t flags;
    uint32_t id;
};

struct FormEntry
{
    Form* form;
    void* metadata;
};

struct FormArray
{
    void* allocator;
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* GetIterator(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }

    uint32_t FUN_1409ef3a0(FormIdSet* const& output) const;
};

uint32_t FormArray::FUN_1409ef3a0(FormIdSet* const& output) const
{
    FormEntry* current = GetIterator(0);
    FormEntry* end = GetIterator(count);
    for (; current != end; ++current)
    {
        if (Form* form = current->form)
        {
            const uint32_t id = form->id;
            FUN_14024c670(output, &id, &id);
        }
    }
    return 1;
}
}   // namespace f4m_1409ef3a0

// @f4 0x1409ef410
namespace f4m_1409ef410 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t FUN_1409ecab0(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t FUN_1409ef410(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_1409ecab0(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef410

// @f4 0x1409ef480
namespace f4m_1409ef480 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t FUN_1409e9d70(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t FUN_1409ef480(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_1409e9d70(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef480

// @f4 0x1409ef4f0
namespace f4m_1409ef4f0 {
// src: PC_PDB_2019 0x1409ef4f0

extern "C" {
extern unsigned char DAT_146542bc0;
void * FUN_140152c90(unsigned int formID);
void * FUN_1409e9350(void * aBot, void * aTree, unsigned char aFlag);
struct Found_1409ef4f0;
struct CallbackArgs_1409ef4f0;
struct RefObject_1409ef4f0;
Found_1409ef4f0 * FUN_141b97a10(void * aObject, void * aName);
int FUN_1409e9960(CallbackArgs_1409ef4f0 * aArgs, RefObject_1409ef4f0 ** aItem);
}

struct RefObject_1409ef4f0
{
    long refCount;
};

struct CallbackArgs_1409ef4f0
{
    void ** first;
    void ** second;
    void * third;
};

struct Found_1409ef4f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefObject_1409ef4f0 ** items;
    uint64_t unk20;
    uint32_t count;
};

struct Entry_1409ef4f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void * owner;
    unsigned int key;
    unsigned char flag;
};

struct Chunk_1409ef4f0
{
    Entry_1409ef4f0 * entries[0x20];
    Chunk_1409ef4f0 * next;
};

struct Queue_1409ef4f0
{
    uint64_t unk00;
    Chunk_1409ef4f0 * chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry_1409ef4f0 ** current;
    unsigned int remaining;
};

struct Context_1409ef4f0
{
    void * unk00;
    void * unk08;
};

int FUN_1409ef4f0(Queue_1409ef4f0 * queue, Context_1409ef4f0 * context)
{
    Chunk_1409ef4f0 * chunk = queue->chunk;
    unsigned int remaining = queue->remaining;
    Entry_1409ef4f0 ** current = queue->current;
    Entry_1409ef4f0 ** endOfChunk = reinterpret_cast<Entry_1409ef4f0 **>(&chunk->next);

    while (remaining != 0)
    {
        Entry_1409ef4f0 * __restrict entry = *current;
        --remaining;

        void * first = FUN_140152c90(entry->key);
        void * second = FUN_1409e9350(context->unk00, first, entry->flag);
        if (second != 0 && entry->owner != 0)
        {
            Found_1409ef4f0 * found = FUN_141b97a10(entry->owner, &DAT_146542bc0);
            if (found != 0)
            {
                CallbackArgs_1409ef4f0 args;
                args.first = &first;
                args.second = &second;
                args.third = context->unk08;

                RefObject_1409ef4f0 ** items = found->count == 0 ? 0 : found->items;
                RefObject_1409ef4f0 ** end = found->count == 0 ? 0 : found->items + found->count;
                for (RefObject_1409ef4f0 ** it = items; it != end; ++it)
                {
                    RefObject_1409ef4f0 * object = *it;
                    if (object != 0)
                        _InterlockedIncrement(&object->refCount);
                    if (FUN_1409e9960(&args, &object) != 1)
                        break;
                }
            }
        }

        ++current;
        if (current >= endOfChunk)
        {
            chunk = chunk->next;
            if (chunk != 0)
            {
                current = chunk->entries;
                endOfChunk = reinterpret_cast<Entry_1409ef4f0 **>(&chunk->next);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409ef4f0

// @f4 0x1409ef650
namespace f4m_1409ef650 {
void FUN_1409f0190(void* self, void** value);

void FUN_1409ef650(void* self, void* value)
{
    void* saved = value;
    FUN_1409f0190((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef650

// @f4 0x1409ef670
namespace f4m_1409ef670 {
struct BSTTuple1409ef670 {
    uint32_t first;
    uint32_t second;
};

struct TupleArray1409ef670 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTTuple1409ef670* begin()
    {
        if (base.size == 0)
            return nullptr;
        return static_cast<BSTTuple1409ef670*>(allocator.data);
    }

    BSTTuple1409ef670* end()
    {
        BSTTuple1409ef670* p = nullptr;
        if (base.size != 0)
            p = static_cast<BSTTuple1409ef670*>(allocator.data) + base.size;
        return p;
    }
};

extern "C" uint32_t FUN_1409eb240(void* functor, BSTTuple1409ef670* pair);

// src: PC_PDB_2019 0x1409ef670
uint32_t FUN_1409ef670(TupleArray1409ef670* array, void* functor)
{
    uint32_t result = 1;
    for (BSTTuple1409ef670* current = array->begin(), *end = array->end(); current != end; ++current) {
        BSTTuple1409ef670 pair = {current->first, current->second};
        result = FUN_1409eb240(functor, &pair);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef670

// @f4 0x1409ef6f0
namespace f4m_1409ef6f0 {
// A list of element pointers: the block, its capacity and the number of elements in use.
struct PointerList {
    void** items;
    uint64_t capacity;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : items; }
    void** end() const { return count == 0 ? 0 : items + count; }
};

void FUN_1409e8db0(void* element, void* value);

// Passes the value to every non-null element of the list.
int FUN_1409ef6f0(PointerList* list, void** value)
{
    for (void* element : *list) {
        if (element != 0) {
            FUN_1409e8db0(element, *value);
        }
    }
    return 1;
}
}   // namespace f4m_1409ef6f0

// @f4 0x1409ef750
namespace f4m_1409ef750 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t FUN_1409e9bc0(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t FUN_1409ef750(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_1409e9bc0(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef750

// @f4 0x1409ef7c0
namespace f4m_1409ef7c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1409ed120(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1409ef7c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1409ed120(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef7c0

// @f4 0x1409ef830
namespace f4m_1409ef830 {
struct Entry;
struct EntryVisitor;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry** Iterator(uint32_t index, uint32_t size) const
    {
        Entry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

uint32_t FUN_1409ed970(EntryVisitor* visitor, Entry* entry);

uint32_t FUN_1409ef830(const EntryArray* array, EntryVisitor* visitor)
{
    uint32_t result = 1;
    const uint32_t count = array->count;
    Entry** entry = array->Iterator(0, count);
    Entry** end = array->Iterator(count, count);
    for (; entry != end; ++entry)
    {
        result = FUN_1409ed970(visitor, *entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef830

// @f4 0x1409ef8a0
namespace f4m_1409ef8a0 {
class NiAVObject
{
};
class BSGeometry : public NiAVObject
{
};
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* apObject, float afAlpha, bool abRecurse);
};

// The lambda passed to ForEach: restore full alpha on every geometry.
struct ResetAlphaFunctor
{
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& arspGeometry) const
    {
        BSShaderUtil::SetMaterialAlpha(arspGeometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<ResetAlphaFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1409ef8a0
void FUN_1409ef8a0(const TargetSet* apSet, const ResetAlphaFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1409ef8a0

// @f4 0x1409ef940
namespace f4m_1409ef940 {
// One captured attachment entry: a 16-byte { pointer, byte flag } tuple.
struct Entry_1409ef940
{
    Entry_1409ef940() {}
    Entry_1409ef940(const Entry_1409ef940& other) : object(other.object), flag(other.flag) {}

    void* object;
    unsigned char flag;
};

// A 0x200-byte page holds 0x20 entries; the next-page link sits at its end.
struct Page_1409ef940
{
    Entry_1409ef940 entries[0x20];
    Page_1409ef940* next; // 0x200
};

struct Arena_1409ef940
{
    void* FUN_141b138a0(uint32_t size);

    Entry_1409ef940* Allocate()
    {
        if (!current || cursor == current->entries + 0x20)
        {
            Page_1409ef940* page = freePages;
            if (page)
                freePages = page->next;
            else
                page = (Page_1409ef940*)FUN_141b138a0(0x208);
            if (page)
            {
                page->next = nullptr;
                *tail = page;
                tail = &page->next;
            }
            else
                page = nullptr;
            current = page;
            cursor = page->entries;
            if (!first)
                first = page;
        }
        Entry_1409ef940* entry = cursor;
        ++count;
        cursor = entry + 1;
        return entry;
    }

    void* unk00;
    void* unk08;
    Page_1409ef940** tail;   // 0x10
    Page_1409ef940* current; // 0x18
    Page_1409ef940* freePages; // 0x20
    Entry_1409ef940* cursor; // 0x28
    Page_1409ef940* first;   // 0x30
    uint32_t count;          // 0x38
};

struct Iter_1409ef940
{
    Entry_1409ef940* p;
    Iter_1409ef940& operator++() { p += 1; return *this; }
    bool operator!=(const Iter_1409ef940& o) const { return p != o.p; }
    Entry_1409ef940& operator*() const { return *p; }
};
struct EntryArray_1409ef940 : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    Entry_1409ef940* begin() { return base.size == 0 ? nullptr : (Entry_1409ef940*)data; }
    Entry_1409ef940* end() { return base.size == 0 ? nullptr : (Entry_1409ef940*)data + base.size; }
};

struct Source_1409ef940
{
    void* vtable;
    EntryArray_1409ef940 entries;

    int FUN_1409ef940(Arena_1409ef940** arena);
};

int Source_1409ef940::FUN_1409ef940(Arena_1409ef940** arena)
{
    Iter_1409ef940 it = { entries.begin() };
    Entry_1409ef940* last = entries.end();
    for (; it.p != last; ++it)
    {
        Arena_1409ef940* a = *arena;
        Entry_1409ef940* entry = a->Allocate();
        if (entry)
            new (entry) Entry_1409ef940(*it);
    }
    return 1;
}
}   // namespace f4m_1409ef940

// @f4 0x1409efa50
namespace f4m_1409efa50 {
struct Shared {
    volatile long refCount;
};

struct SharedRef {
    __forceinline SharedRef(Shared* object) : object(object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    SharedRef(const SharedRef& other);
    ~SharedRef();

    Shared* object;
};

struct SharedVisitor {
    uint32_t FUN_1409e9960(SharedRef value);
};

struct SharedIterator {
    __forceinline SharedIterator() : position(0) {}
    __forceinline bool operator!=(const SharedIterator& other) const {
        return position != other.position;
    }
    __forceinline SharedIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Shared*& operator*() const {
        return *position;
    }

    Shared** position;
};

struct SharedArray {
    __forceinline SharedIterator begin() {
        SharedIterator it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline SharedIterator end() {
        SharedIterator it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t FUN_1409efa50(SharedVisitor* visitor);

    Shared** data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every element until the visitor stops.
uint32_t SharedArray::FUN_1409efa50(SharedVisitor* visitor) {
    uint32_t result = 1;
    for (Shared* element : *this) {
        result = visitor->FUN_1409e9960(SharedRef(element));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409efa50

// @f4 0x1409efae0
namespace f4m_1409efae0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    unsigned int Add(T&& arItem);

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BuildABot
{
// src: PC_PDB_2019 (BuildABot::ModTreeNode: its child nodes at 0x8)
class ModTreeNode
{
public:
    void* unk00;                          // 0x00 (not read here)
    BSTArray<ModTreeNode*> ChildrenA;     // 0x08
};
}

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes);

// src: PC_PDB_2019 (<lambda_f469b7090e0e7d30a1eda196568530e4>, BuildABot.cpp: collects a child node and everything below it)
struct lambda_f469b7090e0e7d30a1eda196568530e4
{
    BSScrapArray<BuildABot::ModTreeNode*>& rNodes;   // 0x00

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode* apChild) const
    {
        if (apChild)
            CollectNodes(apChild, rNodes);
        return BSContainer::kContinue;
    }
};

// src: reasoned name (adds the node, then every node below it, depth first; takes the node by value and moves it into the list)
inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes)
{
    arNodes.Add(std::move(apNode));
    const lambda_f469b7090e0e7d30a1eda196568530e4 kCollect = { arNodes };
    apNode->ChildrenA.ForEach(kCollect);
}

// src: PC_PDB_2019 0x1409efae0
template BSContainer::ForEachResult BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>::ForEach<lambda_f469b7090e0e7d30a1eda196568530e4>(
    const lambda_f469b7090e0e7d30a1eda196568530e4& arFunctor) const;
}   // namespace f4m_1409efae0

// @f4 0x1409efb70
namespace f4m_1409efb70 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_1409f36c0(void* visitor, void* element);

struct ContextSave_FUN_1409efb70
{
    explicit ContextSave_FUN_1409efb70(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_1409efb70
{
    explicit LockGuard_FUN_1409efb70(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_1409efb70
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_1409efb70(Owner_FUN_1409efb70* owner, void** visitor)
{
    ContextSave_FUN_1409efb70 save(0x73);
    LockGuard_FUN_1409efb70 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_1409f36c0(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_1409efb70

// @f4 0x1409efc90
namespace f4m_1409efc90 {
// FUN_1409efc90: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_1409efb70, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1409efc90 {
public:
    virtual ~Result_1409efc90();

    volatile long refCount;  // 08
};

void FUN_1409efb70(Result_1409efc90* a_result, void* a_arg);

class Object_1409efc90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1409efc90** a_result);  // 20

    void FUN_1409efc90(void* a_arg);
};

void Object_1409efc90::FUN_1409efc90(void* a_arg)
{
    Result_1409efc90* result = 0;
    if (Unk04(&result)) {
        FUN_1409efb70(result, a_arg);
    }
    Result_1409efc90* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1409efc90

// @f4 0x1409efce0
namespace f4m_1409efce0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409f0a50(void* object, Holder** holder);

void FUN_1409efce0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409f0a50(object, &holderPtr);
}
}   // namespace f4m_1409efce0

// @f4 0x1409efd10
namespace f4m_1409efd10 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409f0c30(void* object, Holder** holder);

void FUN_1409efd10(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409f0c30(object, &holderPtr);
}
}   // namespace f4m_1409efd10

// @f4 0x1409efd40
namespace f4m_1409efd40 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409f0b40(void* object, Holder** holder);

void FUN_1409efd40(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409f0b40(object, &holderPtr);
}
}   // namespace f4m_1409efd40

// @f4 0x1409efd70
namespace f4m_1409efd70 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409f0d20(void* object, Holder** holder);

void FUN_1409efd70(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409f0d20(object, &holderPtr);
}
}   // namespace f4m_1409efd70

// @f4 0x1409efda0
namespace f4m_1409efda0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1409efda0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1409efda0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1409efda0

// @f4 0x1409eff00
namespace f4m_1409eff00 {
// src: PC_PDB_2019 0x1409eff00
template<class T> class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* current) : pCurrent(current) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() {
        ++this->pCurrent;
        return *this;
    }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data) + size);
    }

    template<class U> unsigned Add(U item);
};

class BGSKeyword {
public:
    enum KeywordType { AttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};
class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

class BSFixedStringCS { BSStringPool::Entry* pData; };
class BGSLocalizedString { BSFixedStringCS StringData; };
class TESFullName : public BaseFormComponent { BGSLocalizedString strFullName; };
class BGSLocalizedStringDL { unsigned uiID; };
class TESDescription : public BaseFormComponent {
    unsigned uiFileOffset;
    unsigned uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};
namespace BSResource { class ID; }
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};
template<int Type> struct BGSTypedKeywordValue { unsigned short KeywordIndex; };
template<int Type> class BGSTypedKeywordValueArray {
    BGSTypedKeywordValue<Type>* pArray;
    unsigned uiSize;
};
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};
class BSDataBufferHeapAllocator;
template<unsigned Count, class Allocator> class BSTDataBuffer {
    char* pBuffer;
    unsigned uiSize;
};
namespace BGSMod {
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {};
namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription,
            public BGSModelMaterialSwap, public Container {
public:
    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
};
}
}

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BuildABot {
using BGSMod::Attachment::Mod;
bool CanModBePlacedAtIdx(const Mod& mod, unsigned char index);

class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const Mod*> AvailableModA;
};

struct AvailableModFilter {
    const BGSKeyword& arKeyword;
    unsigned char& aIdx;
    ModTreeNode* node;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        Mod* mod = static_cast<Mod*>(form);
        if (mod && mod->cTargetFormType == 0x2d &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint,
                mod->pAttachPoint.KeywordIndex) == &arKeyword &&
            BGSConstructibleObject::FindRecipe(mod) && CanModBePlacedAtIdx(*mod, aIdx))
            node->AvailableModA.Add(mod);
        return BSContainer::Continue;
    }
};
}

class BGSHotloadCompletedEvent;
template<class Event> class BSTEventSink;
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
class TESObjectList;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits {};
template<class Traits> struct BSTSingletonSDMBase;
template<class T, class Storage>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Storage> > : BSTSDMTraits<T, Storage>, Storage {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
public:
    template<class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);
};

// src: PC_PDB_2019 0x1409eff00
template<class F> void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    static_assert(offsetof(TESDataHandler, pFormArrayA) == 0x68, "form arrays");
    static_assert(offsetof(BGSMod::Attachment::Mod, cTargetFormType) == 0xc2, "mod target");
    static_assert(offsetof(BuildABot::ModTreeNode, AvailableModA) == 0x20, "available mods");
    for (TESForm* form : pFormArrayA[aeType])
        if (arFunc(form) == BSContainer::Stop)
            break;
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const BuildABot::AvailableModFilter&);
}   // namespace f4m_1409eff00

// @f4 0x1409effc0
namespace f4m_1409effc0 {
namespace BGSMod { namespace Attachment { struct Mod; } }

struct ModEntry {
    const BGSMod::Attachment::Mod* key;
    ModEntry* next;
};

struct ModTable {
    uint32_t pad0;
    uint32_t capacity;
    uint64_t pad8[3];
    ModEntry* entries;
    struct iterator {
        iterator(ModEntry* entry, ModEntry* end) : pEntry(entry), pEnd(end) {}
        explicit iterator(ModEntry* end) : pEntry(end), pEnd(end) {}
        iterator& operator++() { do { ++pEntry; } while (pEntry < pEnd && !pEntry->next); return *this; }
        bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }
        ModEntry* pEntry;
        ModEntry* pEnd;
    };
    iterator begin() const {
        ModEntry* pEntry = 0;
        ModEntry* pEnd = 0;
        if (entries) {
            pEntry = entries;
            pEnd = entries + capacity;
            while (entries && pEntry < pEnd && !pEntry->next)
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const {
        if (entries)
            return iterator(entries + capacity);
        return iterator(0);
    }
};

struct ModList {
    uint64_t pad0;
    ModEntry* data;
    uint64_t pad10;
    uint32_t count;
};

struct OuterLambda {
    ModList* owner;
    void* captured;
};

struct InnerLambda {
    const BGSMod::Attachment::Mod** keyRef;
    void* captured;
};

struct ShimFunctor {
    OuterLambda* lambda;
};

int FUN_1409ec650(InnerLambda* closure, ModEntry* element);

// src: PC_PDB_2019 0x1409effc0
void FUN_1409effc0(ModTable* table, ShimFunctor* functor)
{
    ModTable::iterator it2 = table->begin();
    ModTable::iterator itEnd2 = table->end();
    ModEntry*& cur = it2.pEntry;
    const BGSMod::Attachment::Mod* key;
    InnerLambda inner;
    if (it2 != itEnd2) {
        inner.keyRef = &key;
    while (it2 != itEnd2) {
        OuterLambda* outer = functor->lambda;
        key = cur->key;
        inner.captured = outer->captured;
        ModList* list = outer->owner;
        ModEntry* it = !list->count ? 0 : list->data;
        ModEntry* itEnd = !list->count ? 0 : list->data + list->count;
        while (it != itEnd) {
            if (FUN_1409ec650(&inner, it) != 1)
                break;
            ++it;
        }
        ++it2;
    }
    }
}
}   // namespace f4m_1409effc0
