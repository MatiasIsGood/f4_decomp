// src/f4staging/f4blk_140b80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140b8a050
namespace f4m_140b8a050 {
// FUN_140b8a050: a Pip-Boy array visitor that finds the element whose form ID member matches a form and records the
// element's ID.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};


class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (aValue != Value)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    T Value;    // 18
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

// the element member holding a form ID
extern BSFixedString DAT_145a69708;

class TESForm
{
public:
    char cPad00[0x54];
    unsigned int uiFormID;  // 54
};

// Finds the array element that stands for a form.
class FindFormElementFunctor
{
public:
    BSContainer::ForEachResult FUN_140b8a050(unsigned int auiIndex, PipboyObject* apElement);

    void SetFound(unsigned int auiID) { *puiID = auiID; }

    TESForm* pForm;         // 00
    unsigned int* puiID;    // 08
};

BSContainer::ForEachResult FindFormElementFunctor::FUN_140b8a050(unsigned int auiIndex, PipboyObject* apElement)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apElement->GetMember<unsigned int>(DAT_145a69708)->Value == pForm->uiFormID)
    {
        SetFound(apElement->GetId());
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace f4m_140b8a050

// @f4 0x140b8a140
namespace f4m_140b8a140 {
uint32_t FUN_140c47b10(void* object);

class Closure_140b8a140
{
public:
    int FUN_140b8a140(void* unused, void* object);

    uint32_t* id;       // 0x00
    bool* found;        // 0x08
};

int Closure_140b8a140::FUN_140b8a140(void* unused, void* object)
{
    uint32_t wanted = *id;
    if (FUN_140c47b10(object) == wanted || wanted == 0xffffffff)
    {
        *found = true;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140b8a140

// @f4 0x140b8a1a0
namespace f4m_140b8a1a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b8a1a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8a1a0

// @f4 0x140b8a220
namespace f4m_140b8a220 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b8a220(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8a220

// @f4 0x140b8a2b0
namespace f4m_140b8a2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b8a2b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b8a2b0

// @f4 0x140b8a300
namespace f4m_140b8a300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b8a300(ManagedObject* const& object)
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
}   // namespace f4m_140b8a300

// @f4 0x140b8a380
namespace f4m_140b8a380 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b8a380(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b8a380

// @f4 0x140b8a3a0
namespace f4m_140b8a3a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b8a3a0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b8a3a0

// @f4 0x140b8a500
namespace f4m_140b8a500 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b8a500(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a500

// @f4 0x140b8a550
namespace f4m_140b8a550 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b8a550(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a550

// @f4 0x140b8a5a0
namespace f4m_140b8a5a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b8a5a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a5a0

// @f4 0x140b8a5f0
namespace f4m_140b8a5f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b8a5f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a5f0

// @f4 0x140b8a640
namespace f4m_140b8a640 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b8a640(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a640

// @f4 0x140b8a690
namespace f4m_140b8a690 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b8a690(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a690

// @f4 0x140b8a6e0
namespace f4m_140b8a6e0 {
struct Item;
struct Context;

uint32_t FUN_140b89b70(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140b8a6e0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140b89b70(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b8a6e0

// @f4 0x140b8a7c0
namespace f4m_140b8a7c0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140b89f40(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140b8a7c0(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140b89f40(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140b8a7c0

// @f4 0x140b8a860
namespace f4m_140b8a860 {
extern "C" uint32_t FUN_140b8a050(void* visitor, uint64_t key, uint64_t val);

struct _140b8a860_Entry {
    uint64_t key;
    uint64_t val;
    _140b8a860_Entry* next;
};

struct _140b8a860_Iter {
    _140b8a860_Entry* cur;
    _140b8a860_Entry* end;

    _140b8a860_Iter(_140b8a860_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140b8a860_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8a860_Entry* entries;

    _140b8a860_Iter Begin() const {
        return _140b8a860_Iter(entries, cap);
    }

    _140b8a860_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8a860_TraverseEntries(_140b8a860_Table* table, void* visitor) {
    _140b8a860_Iter it = table->Begin();
    _140b8a860_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140b8a050(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8a860

// @f4 0x140b8a900
namespace f4m_140b8a900 {
extern "C" uint32_t FUN_140b89530(void* visitor, uint64_t key, uint64_t val);

struct _140b8a900_Entry {
    uint64_t key;
    uint64_t val;
    _140b8a900_Entry* next;
};

struct _140b8a900_Iter {
    _140b8a900_Entry* cur;
    _140b8a900_Entry* end;

    _140b8a900_Iter(_140b8a900_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140b8a900_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8a900_Entry* entries;

    _140b8a900_Iter Begin() const {
        return _140b8a900_Iter(entries, cap);
    }

    _140b8a900_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8a900_TraverseEntries(_140b8a900_Table* table, void* visitor) {
    _140b8a900_Iter it = table->Begin();
    _140b8a900_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140b89530(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8a900

// @f4 0x140b8a9a0
namespace f4m_140b8a9a0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140b89cd0(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140b8a9a0(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140b89cd0(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140b8a9a0

// @f4 0x140b8aa40
namespace f4m_140b8aa40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The data of a map marker.  src: RTTI
struct MapMarkerData;

// A value shown on the Pipboy.  src: RTTI
class PipboyValue {
public:
    // PipboyValue::GetId  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140c47b10();
};

// An object shown on the Pipboy.  src: RTTI
class PipboyObject : public PipboyValue {
};

// A hash table: map markers to their Pipboy objects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MarkerTable {
public:
    struct Entry {
        MapMarkerData* key;
        PipboyObject* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b8aa40(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_: looks for the marker with the wanted id, or for any marker when the id is -1 (its type has no name in C++).
struct FindMarker {
    BSContainer::ForEachResult operator()(MapMarkerData*& marker, PipboyObject*& object)
    {
        uint32_t wanted = id;
        if (object->FUN_140c47b10() == wanted || wanted == 0xFFFFFFFF) {
            found = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint32_t& id;
    bool& found;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MarkerTable::FUN_140b8aa40<FindMarker>(FindMarker& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b8aa40

// @f4 0x140b8ab10
namespace f4m_140b8ab10 {
extern "C" uint32_t FUN_140b89950(void* visitor, uint64_t key, uint64_t val);

struct _140b8ab10_Entry {
    uint64_t key;
    uint64_t val;
    _140b8ab10_Entry* next;
};

struct _140b8ab10_Iter {
    _140b8ab10_Entry* cur;
    _140b8ab10_Entry* end;

    _140b8ab10_Iter(_140b8ab10_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140b8ab10_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8ab10_Entry* entries;

    _140b8ab10_Iter Begin() const {
        return _140b8ab10_Iter(entries, cap);
    }

    _140b8ab10_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8ab10_TraverseEntries(_140b8ab10_Table* table, void* visitor) {
    _140b8ab10_Iter it = table->Begin();
    _140b8ab10_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140b89950(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8ab10

// @f4 0x140b8ac60
namespace f4m_140b8ac60 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ac60 { uint64_t key; void* value; ScatterEntry_140b8ac60* next; };

struct ScatterTable_140b8ac60 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ac60* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ac60* entries;

    __forceinline ScatterEntry_140b8ac60* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b8ac60* result = 0;
        if (entries) {
            ScatterEntry_140b8ac60* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ac60 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ac60 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ac60(Owner_140b8ac60* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ac60* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ac60

// @f4 0x140b8acf0
namespace f4m_140b8acf0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8acf0 { uint64_t key; void* value; ScatterEntry_140b8acf0* next; };

struct ScatterTable_140b8acf0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8acf0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8acf0* entries;

    __forceinline ScatterEntry_140b8acf0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b8acf0* result = 0;
        if (entries) {
            ScatterEntry_140b8acf0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8acf0 {
    uint8_t pad0[0x20];
    ScatterTable_140b8acf0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8acf0(Owner_140b8acf0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8acf0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8acf0

// @f4 0x140b8ad80
namespace f4m_140b8ad80 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ad80 { uint64_t key; void* value; ScatterEntry_140b8ad80* next; };

struct ScatterTable_140b8ad80 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ad80* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ad80* entries;

    __forceinline ScatterEntry_140b8ad80* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b8ad80* result = 0;
        if (entries) {
            ScatterEntry_140b8ad80* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ad80 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ad80 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ad80(Owner_140b8ad80* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ad80* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ad80

// @f4 0x140b8ae10
namespace f4m_140b8ae10 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ae10 { uint64_t key; void* value; ScatterEntry_140b8ae10* next; };

struct ScatterTable_140b8ae10 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ae10* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ae10* entries;

    __forceinline ScatterEntry_140b8ae10* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b8ae10* result = 0;
        if (entries) {
            ScatterEntry_140b8ae10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ae10 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ae10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ae10(Owner_140b8ae10* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ae10* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ae10

// @f4 0x140b8aea0
namespace f4m_140b8aea0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8aea0 { uint64_t key; void* value; ScatterEntry_140b8aea0* next; };

struct ScatterTable_140b8aea0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8aea0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8aea0* entries;

    __forceinline ScatterEntry_140b8aea0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b8aea0* result = 0;
        if (entries) {
            ScatterEntry_140b8aea0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8aea0 {
    uint8_t pad0[0x20];
    ScatterTable_140b8aea0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8aea0(Owner_140b8aea0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8aea0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8aea0

// @f4 0x140b8af30
namespace f4m_140b8af30 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTEventSink<LocalMapCameraUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapCameraUpdate_Event* a, const BSTEventSinkLocalMapCameraUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& array, BSTEventSinkLocalMapCameraUpdate_Event*& key, BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8af30

// @f4 0x140b8af90
namespace f4m_140b8af90 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& array, BSTEventSinkLocalMapCameraUpdate_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8af90

// @f4 0x140b8aff0
namespace f4m_140b8aff0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event>*, BSTEventSink<LocalMapPostRendered::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapPostRendered_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapPostRendered_Event* a, const BSTEventSinkLocalMapPostRendered_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& array, BSTEventSinkLocalMapPostRendered_Event*& key, BSTEventSinkLocalMapPostRendered_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocalMapPostRendered_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8aff0
