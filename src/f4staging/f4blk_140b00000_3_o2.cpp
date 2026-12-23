// src/f4staging/f4blk_140b00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140b03030
namespace f4m_140b03030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b03030(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b03030

// @f4 0x140b03080
namespace f4m_140b03080 {
extern "C" void FUN_140af9d50(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b03080(unsigned int flag);
};

void *ObjectStub::FUN_140b03080(unsigned int flag)
{
    FUN_140af9d50(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b03080

// @f4 0x140b030c0
namespace f4m_140b030c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVCancelTradeInProgressCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class CancelTradeInProgressCallback : public IMessageBoxCallback {
    public:
        virtual ~CancelTradeInProgressCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::CancelTradeInProgressCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::CancelTradeInProgressCallback* object, unsigned int flags)
{
    object->nsBarterMenu::CancelTradeInProgressCallback::~CancelTradeInProgressCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b030c0

// @f4 0x140b03110
namespace f4m_140b03110 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmInvestmentCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmInvestmentCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmInvestmentCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmInvestmentCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmInvestmentCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmInvestmentCallback::~ConfirmInvestmentCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03110

// @f4 0x140b03160
namespace f4m_140b03160 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmTradeCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmTradeCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmTradeCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmTradeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmTradeCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmTradeCallback::~ConfirmTradeCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03160

// @f4 0x140b031b0
namespace f4m_140b031b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVHideMenuCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class HideMenuCallback : public IMessageBoxCallback {
    public:
        virtual ~HideMenuCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::HideMenuCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::HideMenuCallback* object, unsigned int flags)
{
    object->nsBarterMenu::HideMenuCallback::~HideMenuCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b031b0

// @f4 0x140b03200
namespace f4m_140b03200 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142050260(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { FUN_142050260(this); }

	void* FUN_140b03200(unsigned int flags);
};

void* IUIMessageData::FUN_140b03200(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140b03200

// @f4 0x140b03260
namespace f4m_140b03260 {
// The shared scrap heap and its one-time initialisation state.
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

// Releases a reference held by the sub-object at offset 8.
extern "C" void FUN_140b02850(void* subObject, uint32_t flags);
// Ensures the shared scrap heap is initialised.
extern "C" void FUN_141b0f450(void* heap, uint32_t* state);
// Frees a block back to the shared scrap heap.
extern "C" void FUN_141b0f2e0(void* heap, void* block, uint32_t alignment);

struct SubObject {
    void* unk00;
};

struct Target {
    void* unk00;
    SubObject subObject;
};

// Releases references on self and, when requested, frees it from the scrap heap.
Target* FUN_140b03260(Target* self, uint32_t flags)
{
    FUN_140b02850(&self->subObject, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140b03260

// @f4 0x140b032c0
namespace f4m_140b032c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

class IUIMessageData;
void FUN_142050260(IUIMessageData*) throw();

class IUIMessageData
{
public:
    virtual ~IUIMessageData() throw() { FUN_142050260(this); }
    IUIMessageData* FUN_140b032c0(uint32_t flags);
};

IUIMessageData* IUIMessageData::FUN_140b032c0(uint32_t flags)
{
    this->IUIMessageData::~IUIMessageData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140b032c0

// @f4 0x140b03320
namespace f4m_140b03320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVVendorCapsTooLowCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class VendorCapsTooLowCallback : public IMessageBoxCallback {
    public:
        virtual ~VendorCapsTooLowCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::VendorCapsTooLowCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::VendorCapsTooLowCallback* object, unsigned int flags)
{
    object->nsBarterMenu::VendorCapsTooLowCallback::~VendorCapsTooLowCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03320

// @f4 0x140b03390
namespace f4m_140b03390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140b03390(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b03390

// @f4 0x140b033e0
namespace f4m_140b033e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140b033e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b033e0

// @f4 0x140b034f0
namespace f4m_140b034f0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_1401a3480(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140b034f0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_1401a3480(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140b034f0

// @f4 0x140b035f0
namespace f4m_140b035f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b035f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b035f0

// @f4 0x140b03630
namespace f4m_140b03630 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b03630(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b03630

// @f4 0x140b03740
namespace f4m_140b03740 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140b03740(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140b03740(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140b03740

// @f4 0x140b037f0
namespace f4m_140b037f0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140b037f0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140b037f0* next;
};

struct HashMap_140b037f0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140b037f0* sentinel;
    uint64_t unk18;
    HashMapEntry_140b037f0* entries;
};

bool FUN_140b037f0(const HashMap_140b037f0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140b037f0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140b037f0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140b037f0

// @f4 0x140b03880
namespace f4m_140b03880 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140b03880(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140b03880

// @f4 0x140b03920
namespace f4m_140b03920 {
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
                pEntry = apData;
                pEnd = apData + auiCapacity;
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

struct BSTDefaultScatterTable;

class BarterMenu
{
public:
    struct ItemBarterData
    {
        int GetBarterQuantity() const;

        BSTHashMap<unsigned int, int, BSTDefaultScatterTable> StackQuantityMap;
        unsigned int CapsOwedByPlayer;
    };
};

// src: PC_PDB_2019 0x140b03920
int BarterMenu::ItemBarterData::GetBarterQuantity() const
{
    int iQuantity = 0;
    for (BSTHashMap<unsigned int, int, BSTDefaultScatterTable>::const_iterator it = StackQuantityMap.begin(), itEnd = StackQuantityMap.end(); it != itEnd; ++it)
        iQuantity += it->kValue;
    return iQuantity;
}
}   // namespace f4m_140b03920

// @f4 0x140b03990
namespace f4m_140b03990 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_140b03990(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140b03990

// @f4 0x140b039a0
namespace f4m_140b039a0 {
// FUN_1401a7550: receives the forwarded first argument and the zero-extended second.
int FUN_1401a7550(int a, unsigned int b);

// FUN_140b039a0: forwards its first argument unchanged, truncates its second
// argument to an unsigned short, and tails into FUN_1401a7550.
int FUN_140b039a0(int a, int b) {
    return FUN_1401a7550(a, (unsigned short)b);
}
}   // namespace f4m_140b039a0

// @f4 0x140b039b0
namespace f4m_140b039b0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140b039b0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140b039b0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140b039b0

// @f4 0x140b03a10
namespace f4m_140b03a10 {
struct HashEntry_140b03a10
{
    uint64_t value;     // 00
    HashEntry_140b03a10* next;    // 08
};

struct HashTable_140b03a10
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b03a10* FUN_140b03a10(HashTable_140b03a10* table, HashEntry_140b03a10* entries)
{
    HashEntry_140b03a10* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b03a10* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b03a10

// @f4 0x140b03a60
namespace f4m_140b03a60 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140b03a60(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b03a60

// @f4 0x140b03a80
namespace f4m_140b03a80 {
// 16-byte scatter-table entry: an entry is in use when its chain link is set.
struct ScatterEntry
{
    void* value;         // 00
    ScatterEntry* next;  // 08
};

// Returns the first entry in [entry, end) that is in use, or end.
ScatterEntry* FUN_140b03a80(ScatterEntry* entry, ScatterEntry* end)
{
    bool found = false;
    while (!found && entry < end)
    {
        if (entry->next)
            found = true;
        else
            ++entry;
    }
    return entry;
}
}   // namespace f4m_140b03a80

// @f4 0x140b03aa0
namespace f4m_140b03aa0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140b03aa0(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b03aa0

// @f4 0x140b03b60
namespace f4m_140b03b60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* FUN_1420419c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140b03b60()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b60

// @f4 0x140b03b90
namespace f4m_140b03b90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* FUN_1420419c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140b03b90()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b90

// @f4 0x140b03c00
namespace f4m_140b03c00 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140b03c00(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140b03c00

// @f4 0x140b03c70
namespace f4m_140b03c70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b03c70(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140b03c70(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140b03c70

// @f4 0x140b03cb0
namespace f4m_140b03cb0 {
void FUN_1420b1d20(char*, char*, char*, char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b03cb0(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = value1 & 0x8f;
    bool value5 = value4 == 0xA;
    FUN_1420b1d20(value3, value2, arg2, arg1, 0, 0, value5);
}
}   // namespace f4m_140b03cb0

// @f4 0x140b03cf0
namespace f4m_140b03cf0 {
// Runs the operation on the two objects.  src: reasoned name
extern "C" void FUN_1420b1d20(void* a0, void* a1, void* a3, void* a2, void* a4, void* a5, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
    char pad00c[0x04];
    void* m_p10;          // 0x10
};

// Runs the operation with the state flag.
// src: reasoned name
void FUN_140b03cf0(Self* self, void* a2, void* a3, void* a4, void* a5)
{
    bool flag = (self->m_u8 & 0x8f) == 0xa;
    FUN_1420b1d20(self->m_p0, self->m_p10, a3, a2, a4, a5, flag);
}
}   // namespace f4m_140b03cf0

// @f4 0x140b03d40
namespace f4m_140b03d40 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x2);
}
}   // namespace f4m_140b03d40

// @f4 0x140b03d80
namespace f4m_140b03d80 {
// Does nothing (an empty override or callback).
void FUN_140b03d80()
{
}
}   // namespace f4m_140b03d80

// @f4 0x140b03d90
namespace f4m_140b03d90 {
// Does nothing (an empty override or callback).
void FUN_140b03d90()
{
}
}   // namespace f4m_140b03d90

// @f4 0x140b03da0
namespace f4m_140b03da0 {
class BarterMenu;

// src: RTTI (slot 6 of BarterMenu's vtable, shared with 54 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b03da0(BarterMenu* object)
{
}
}   // namespace f4m_140b03da0

// @f4 0x140b03db0
namespace f4m_140b03db0 {
extern char DAT_145a66dd0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b03db0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b03db0() const
{
    return &DAT_145a66dd0;
}
}   // namespace f4m_140b03db0

// @f4 0x140b03dc0
namespace f4m_140b03dc0 {
extern int DAT_145a66d78;
extern unsigned char DAT_145a66d70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcb9e0();

void* FUN_140b03dc0()
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 = DAT_145a66d78 | 1;
        FUN_141b41d40(DAT_145a66d70, "Cancel");
        FUN_142936bcc(FUN_142bcb9e0);
    }
    return DAT_145a66d70;
}
}   // namespace f4m_140b03dc0

// @f4 0x140b03e80
namespace f4m_140b03e80 {
extern int DAT_145a66d88;
extern unsigned char DAT_145a66d80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcb9f0();

void* FUN_140b03e80()
{
    if ((DAT_145a66d88 & 1) == 0)
    {
        DAT_145a66d88 = DAT_145a66d88 | 1;
        FUN_141b41d40(DAT_145a66d80, "L3");
        FUN_142936bcc(FUN_142bcb9f0);
    }
    return DAT_145a66d80;
}
}   // namespace f4m_140b03e80

// @f4 0x140b03ef0
namespace f4m_140b03ef0 {
extern int DAT_145a66da8;
extern unsigned char DAT_145a66da0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcba00();

void* FUN_140b03ef0()
{
    if ((DAT_145a66da8 & 1) == 0)
    {
        DAT_145a66da8 = DAT_145a66da8 | 1;
        FUN_141b41d40(DAT_145a66da0, "R3");
        FUN_142936bcc(FUN_142bcba00);
    }
    return DAT_145a66da0;
}
}   // namespace f4m_140b03ef0

// @f4 0x140b03f50
namespace f4m_140b03f50 {
extern int DAT_145a66d98;
extern unsigned char DAT_145a66d90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcba10();

void* FUN_140b03f50()
{
    if ((DAT_145a66d98 & 1) == 0)
    {
        DAT_145a66d98 = DAT_145a66d98 | 1;
        FUN_141b41d40(DAT_145a66d90, "RShoulder");
        FUN_142936bcc(FUN_142bcba10);
    }
    return DAT_145a66d90;
}
}   // namespace f4m_140b03f50
