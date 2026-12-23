// src/f4staging/f4blk_141290000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1412910b0
namespace f4m_1412910b0 {
void FUN_1412915a0(void* self, void** value);

void FUN_1412910b0(void* self, void* value)
{
    void* saved = value;
    FUN_1412915a0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1412910b0

// @f4 0x141291110
namespace f4m_141291110 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1412916a0(void* object, Holder** holder);

void FUN_141291110(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1412916a0(object, &holderPtr);
}
}   // namespace f4m_141291110

// @f4 0x141291140
namespace f4m_141291140 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_141291790(void* object, Holder** holder);

void FUN_141291140(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_141291790(object, &holderPtr);
}
}   // namespace f4m_141291140

// @f4 0x141291170
namespace f4m_141291170 {
class ExtraDataList;

// One inventory item: the object and its list of stacks.
class BGSInventoryItem {
public:
    // One stack of the item: a count and the stack's extra data.
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;     // 08
        Stack* pNextStack;       // 10
        ExtraDataList* pExtra;   // 18
        uint32_t uiCount;       // 20
        uint16_t usFlags;        // 24
    };

    void* pObject;       // 00
    Stack* pStackData;   // 08
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// A small array: the high bit of the capacity marks the in-place buffer.
template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t uiCapacity;   // 00
    union {
        T* pHeapData;
        T localData[N];
    };                     // 08
    uint32_t uiSize;       // 10

    const T* GetData() const { return (uiCapacity & 0x80000000) ? localData : pHeapData; }
    const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
    uint32_t size() const { return uiSize; }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08

    template <class T>
    void ForEachEntryStack(const T& arFunctor) const;
};

// Keeps the first stack's extra data and sums the counts of the visited stacks.
struct StackTotals {
    ExtraDataList** ppExtra;
    uint16_t* pCount;

    void operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!*ppExtra) {
            *ppExtra = arStack.pExtra;
        }
        *pCount = static_cast<uint16_t>(*pCount + arStack.uiCount);
    }
};

// src: PC_PDB_2019 0x141291170
template <class T>
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const T& arFunctor) const
{
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hInvHandle.id);
    if (pItem) {
        uint32_t uiIndex = 0;
        uint32_t uiStackIndex = 0;
        const BGSInventoryItem::Stack* pStack = pItem->pStackData;
        BSContainer::ForEachResult eResult;
        do {
            if (!pStack) {
                break;
            }
            eResult = BSContainer::Continue;
            if (usStackIndexA[uiIndex] == uiStackIndex) {
                arFunctor(*pStack);
                ++uiIndex;
                if (uiIndex == usStackIndexA.size()) {
                    eResult = BSContainer::Stop;
                }
            }
            pStack = pStack->pNextStack;
            ++uiStackIndex;
        } while (eResult == BSContainer::Continue);
    }
}

template void InventoryUserUIInterfaceEntry::ForEachEntryStack<StackTotals>(const StackTotals& arFunctor) const;
}   // namespace f4m_141291170

// @f4 0x141291320
namespace f4m_141291320 {
struct _141291320_Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(_141291320_Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct _141291320_Entry {
    uint64_t key;
    _141291320_Obj* val;
    _141291320_Entry* next;
};

struct _141291320_Iter {
    _141291320_Entry* cur;
    _141291320_Entry* end;

    _141291320_Iter(_141291320_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _141291320_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291320_Entry* entries;

    _141291320_Iter Begin() const {
        return _141291320_Iter(entries, cap);
    }

    _141291320_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291320
void _141291320_TraverseEntries(_141291320_Table* table) {
    _141291320_Iter it = table->Begin();
    _141291320_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_141291320

// @f4 0x1412913c0
namespace f4m_1412913c0 {
struct _1412913c0_Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(_1412913c0_Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct _1412913c0_Entry {
    uint64_t key;
    _1412913c0_Obj* val;
    _1412913c0_Entry* next;
};

struct _1412913c0_Iter {
    _1412913c0_Entry* cur;
    _1412913c0_Entry* end;

    _1412913c0_Iter(_1412913c0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1412913c0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1412913c0_Entry* entries;

    _1412913c0_Iter Begin() const {
        return _1412913c0_Iter(entries, cap);
    }

    _1412913c0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1412913c0
void _1412913c0_TraverseEntries(_1412913c0_Table* table) {
    _1412913c0_Iter it = table->Begin();
    _1412913c0_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1412913c0

// @f4 0x141291460
namespace f4m_141291460 {
struct _141291460_Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(_141291460_Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct _141291460_Entry {
    uint64_t key;
    _141291460_Obj* val;
    _141291460_Entry* next;
};

struct _141291460_Iter {
    _141291460_Entry* cur;
    _141291460_Entry* end;

    _141291460_Iter(_141291460_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _141291460_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291460_Entry* entries;

    _141291460_Iter Begin() const {
        return _141291460_Iter(entries, cap);
    }

    _141291460_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291460
void _141291460_TraverseEntries(_141291460_Table* table) {
    _141291460_Iter it = table->Begin();
    _141291460_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141291460

// @f4 0x141291500
namespace f4m_141291500 {
struct _141291500_Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(_141291500_Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct _141291500_Entry {
    uint64_t key;
    _141291500_Obj* val;
    _141291500_Entry* next;
};

struct _141291500_Iter {
    _141291500_Entry* cur;
    _141291500_Entry* end;

    _141291500_Iter(_141291500_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _141291500_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291500_Entry* entries;

    _141291500_Iter Begin() const {
        return _141291500_Iter(entries, cap);
    }

    _141291500_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291500
void _141291500_TraverseEntries(_141291500_Table* table) {
    _141291500_Iter it = table->Begin();
    _141291500_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141291500

// @f4 0x1412915a0
namespace f4m_1412915a0 {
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
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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
    struct SetForEachShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) { return (*pFunctor)(arKey); }
        F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


namespace Interface3D
{
    class Renderer
    {
    public:
        static Renderer* GetByName(const BSFixedString& arName);
        // src: reasoned names (only the flag at +0x4d is used here)
        char cRendererData[0x4d];
        bool bEnabled;
    };
}
// A global flag (unnamed in the symbol map).
extern bool DAT_145adbdb0;

// src: reasoned names (only the renderer name at +0xc0 and the counts at +0xfc/+0x100 are used here)
class Inventory3DManager
{
public:
    char cManagerData[0xc0];
    BSFixedString sRendererName;
    char cItemData[0x34];
    unsigned int uiLoadedCount;
    unsigned int uiQueuedCount;

    // src: reasoned name
    unsigned int QPendingCount() const { return uiLoadedCount - uiQueuedCount; }
};

// The lambda passed to ForEach: enable each manager's renderer when nothing is pending.
struct UpdateRendererFunctor
{
    BSContainer::ForEachResult operator()(Inventory3DManager* apManager) const
    {
        Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(apManager->sRendererName);
        if (pRenderer)
        {
            bool bEnable;
            if (DAT_145adbdb0 || apManager->QPendingCount())
                bEnable = false;
            else
                bEnable = true;
            pRenderer->bEnabled = bEnable;
        }
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<Inventory3DManager*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > ManagerSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412915a0
void FUN_1412915a0(const ManagerSet::table_type* apTable, const ManagerSet::SetForEachConstShimFunctor<UpdateRendererFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1412915a0

// @f4 0x141291660
namespace f4m_141291660 {
// Second argument points at an 8-byte value the callee reads.
void FUN_141291790(void* owner, void* value);

void FUN_141291660(void* owner, void* value)
{
    void* saved = value;
    FUN_141291790(owner, &saved);
}
}   // namespace f4m_141291660

// @f4 0x141291680
namespace f4m_141291680 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1412916a0(void* owner, void* value);

void FUN_141291680(void* owner, void* value)
{
    void* saved = value;
    FUN_1412916a0(owner, &saved);
}
}   // namespace f4m_141291680

// @f4 0x1412916a0
namespace f4m_1412916a0 {
extern "C" void* FUN_14003ca20(uint32_t value);
extern "C" uint32_t FUN_14128fc50(void* context, void* record, uint8_t kind);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct OwnerBlock {
    uint8_t reserved[0x18];
    SubBlock* sub;
};

// FUN_1412916a0
void FUN_1412916a0(OwnerBlock* owner, void** out)
{
    SubBlock* sub = owner->sub;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint8_t* cur = entry + 4;
            uint32_t value = *(uint32_t*)entry;
            void* resolved = FUN_14003ca20(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*out;
            if (cur[2] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint32_t flags = *(uint32_t*)((uint8_t*)resolved + 0x10);
                bool check = (flags >> 7) & 1;
                if (check)
                    goto next_item;
            }
            if (!FUN_14128fc50(node[1], resolved, cur[0]))
                return;
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace f4m_1412916a0

// @f4 0x141291790
namespace f4m_141291790 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_14128ef00(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_141291790(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_14128ef00(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_141291790

// @f4 0x141291920
namespace f4m_141291920 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_141291920(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141291920

// @f4 0x1412919e0
namespace f4m_1412919e0 {
// Reference-counted payload held by an element.
struct Payload;
struct PayloadVtbl {
    char pad00[0x08];
    void (*release)(Payload* self);   // +0x08
};
struct Payload {
    PayloadVtbl*   vtbl;      // +0x00
    volatile long  refCount;  // +0x08
};

// One slot of the container: a refcounted pointer, a value and a payload.
struct Element {
    Payload*  object;   // +0x00
    uint64_t  value;    // +0x08
    void*     extra;    // +0x10
};

// Container with a heap block of elements.  src: reasoned name
struct Container {
    char       pad00[0x04];
    uint32_t   count;      // +0x04
    uint32_t   field08;    // +0x08
    uint32_t   field0c;    // +0x0c
    char       pad10[0x08];
    void*      allocator;  // +0x18
    Element*   data;       // +0x20
};

void FUN_141b14580(void* allocator, void* block);

// Destroys the container's elements, running the visitor on each, and frees
// the block when asked.  src: reasoned name
void FUN_1412919e0(Container* self, void (*visitor)(Element*, uint64_t*),
                   bool freeBlock)
{
    Element* element = self->data;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining != 0) {
            --remaining;
            if (element->extra) {
                visitor(element, &element->value);
                Payload* payload = element->object;
                element->extra = NULL;
                if (payload) {
                    long remaining = _InterlockedDecrement(&payload->refCount);
                    if (remaining == 0)
                        payload->vtbl->release(payload);
                }
            }
            ++element;
        }

        if (freeBlock) {
            FUN_141b14580(self->allocator, self->data);
            self->count = 0;
            self->data = NULL;
        }
    } else {
        self->count = 0;
    }

    self->field08 = self->count;
    self->field0c = self->count;
}
}   // namespace f4m_1412919e0

// @f4 0x141291b30
namespace f4m_141291b30 {
extern "C" void* DAT_1458d0800;
extern "C" void FUN_1400ee6d0(void* db, void* handle);

struct ResourceEntry_141291b30 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141291b30 {
    ResourceEntry_141291b30* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141291b30 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141291b30* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141291b30* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141291b30*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141291b30();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141291b30
uint32_t QueuedResourceList_141291b30::DrainPending_141291b30() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141291b30* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_1400ee6d0(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141291b30

// @f4 0x141291c10
namespace f4m_141291c10 {
struct ResourceEntry_141291c10 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_141291c10 {
    ResourceEntry_141291c10* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_141291c10 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_141291c10* pHeap;
        HandleEntry_141291c10 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_141291c10* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_141291c10 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cd0a0;
void FUN_14000eea0(void* apStreamer, ResourceEntry_141291c10* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_141291c10 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_141291c10 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_141291c10& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291c10
uint32_t BSQueuedResourceCollection_141291c10::ProcessBusyHandles(const RescheduleFunctor_141291c10& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_141291c10* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_141291c10* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    FUN_14000eea0(DAT_1458cd0a0 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_141291c10

// @f4 0x141291d30
namespace f4m_141291d30 {
struct ResourceEntry_141291d30 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_141291d30 {
    ResourceEntry_141291d30* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_141291d30 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_141291d30* pHeap;
        HandleEntry_141291d30 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_141291d30* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_141291d30 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458d0800;
void FUN_14010d0b0(void* apStreamer, ResourceEntry_141291d30* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_141291d30 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_141291d30 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_141291d30& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291d30
uint32_t BSQueuedResourceCollection_141291d30::ProcessBusyHandles(const RescheduleFunctor_141291d30& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_141291d30* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_141291d30* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    FUN_14010d0b0(DAT_1458d0800 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_141291d30

// @f4 0x141291e50
namespace f4m_141291e50 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t FUN_1402e5f40();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* FUN_14000e590(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool FUN_14000e330(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (FUN_14000e590(&streamer, resource, args)) {
                    FUN_14000e330(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::FUN_1402e5f40()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_141291e50
