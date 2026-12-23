// src/f4staging/f4blk_1402c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <stddef.h>
#include <string.h>

// @f4 0x1402cf000
namespace f4m_1402cf000 {
extern "C" uint32_t FUN_1402ceb60(void* visitor, uint64_t key);

struct _1402cf000_Entry {
    uint64_t key;
    _1402cf000_Entry* next;
};

struct _1402cf000_Iter {
    _1402cf000_Entry* cur;
    _1402cf000_Entry* end;

    _1402cf000_Iter(_1402cf000_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cf000_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cf000_Entry* entries;

    _1402cf000_Iter Begin() const {
        return _1402cf000_Iter(entries, cap);
    }

    _1402cf000_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1402cf000_TraverseEntries(_1402cf000_Table* table, void* visitor) {
    _1402cf000_Iter it = table->Begin();
    _1402cf000_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ceb60(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cf000

// @f4 0x1402cf0a0
namespace f4m_1402cf0a0 {
void FUN_1402cf390(void* self, void** value);

void FUN_1402cf0a0(void* self, void* value)
{
    void* saved = value;
    FUN_1402cf390((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0a0

// @f4 0x1402cf0c0
namespace f4m_1402cf0c0 {
void FUN_1402cf460(void* self, void** value);

void FUN_1402cf0c0(void* self, void* value)
{
    void* saved = value;
    FUN_1402cf460((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0c0

// @f4 0x1402cf0e0
namespace f4m_1402cf0e0 {
void FUN_1402cf540(void* self, void** value);

void FUN_1402cf0e0(void* self, void* value)
{
    void* saved = value;
    FUN_1402cf540((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402cf0e0

// @f4 0x1402cf100
namespace f4m_1402cf100 {
extern "C" uint32_t FUN_1402ce700(void* visitor, uint64_t key);

struct _1402cf100_Entry {
    uint64_t key;
    _1402cf100_Entry* next;
};

struct _1402cf100_Iter {
    _1402cf100_Entry* cur;
    _1402cf100_Entry* end;

    _1402cf100_Iter(_1402cf100_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cf100_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cf100_Entry* entries;

    _1402cf100_Iter Begin() const {
        return _1402cf100_Iter(entries, cap);
    }

    _1402cf100_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1402cf100_TraverseEntries(_1402cf100_Table* table, void* visitor) {
    _1402cf100_Iter it = table->Begin();
    _1402cf100_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ce700(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cf100

// @f4 0x1402cf1a0
namespace f4m_1402cf1a0 {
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

// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm {
public:
    // BGSSoundDescriptorForm::GetMaxAudibleDistance  // src: modding community (Buffout 4 PDB)
    float FUN_1404bf060();
    // BGSSoundDescriptorForm::GetIsLoop  // src: modding community (Buffout 4 PDB)
    bool FUN_1404bf080();
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402cf1a0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_39952a638f5aad8679a3ff26b493cdcc_: reads whether the first sound loops, then stops (its type has no name in C++).
struct FirstIsLoop {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* sound) const
    {
        isLoop = sound->FUN_1404bf080();
        return BSContainer::kStop;
    }

    bool& isLoop;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::FUN_1402cf1a0<SetForEachConstShimFunctor<FirstIsLoop>>(SetForEachConstShimFunctor<FirstIsLoop>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402cf1a0

// @f4 0x1402cf250
namespace f4m_1402cf250 {
extern "C" uint32_t FUN_1402ce950(void* visitor, uint64_t key);

struct _1402cf250_Entry {
    uint64_t key;
    _1402cf250_Entry* next;
};

struct _1402cf250_Iter {
    _1402cf250_Entry* cur;
    _1402cf250_Entry* end;

    _1402cf250_Iter(_1402cf250_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cf250_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cf250_Entry* entries;

    _1402cf250_Iter Begin() const {
        return _1402cf250_Iter(entries, cap);
    }

    _1402cf250_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1402cf250_TraverseEntries(_1402cf250_Table* table, void** visitorPtr) {
    _1402cf250_Iter it = table->Begin();
    _1402cf250_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ce950(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cf250

// @f4 0x1402cf2f0
namespace f4m_1402cf2f0 {
extern "C" uint32_t FUN_1402ceb60(void* visitor, uint64_t key);

struct _1402cf2f0_Entry {
    uint64_t key;
    _1402cf2f0_Entry* next;
};

struct _1402cf2f0_Iter {
    _1402cf2f0_Entry* cur;
    _1402cf2f0_Entry* end;

    _1402cf2f0_Iter(_1402cf2f0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cf2f0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cf2f0_Entry* entries;

    _1402cf2f0_Iter Begin() const {
        return _1402cf2f0_Iter(entries, cap);
    }

    _1402cf2f0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1402cf2f0_TraverseEntries(_1402cf2f0_Table* table, void** visitorPtr) {
    _1402cf2f0_Iter it = table->Begin();
    _1402cf2f0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ceb60(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cf2f0

// @f4 0x1402cf390
namespace f4m_1402cf390 {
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
    __forceinline void ForEachImpl(F& aFunctor) const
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


class TESForm
{
public:
    virtual ~TESForm();
    char cFormData[0x18];
};
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    // src: reasoned name (slot 3)
    virtual bool IsAudible(float afDistance) const;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

namespace
{
    // src: reasoned names (a distance in, the result out)
    struct AudibilityTestFunctor
    {
        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& arpForm)
        {
            bAudible = arpForm && arpForm->IsAudible(fDistance);
            return bAudible ? BSContainer::kStop : BSContainer::kContinue;
        }
        float fDistance;
        bool bAudible;
    };
}

typedef BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SoundSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachShimFunctor<`anonymous namespace'::AudibilityTestFunctor> >;
// the anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1402cf390
void FUN_1402cf390(const SoundSet::table_type* apTable, SoundSet::SetForEachShimFunctor<AudibilityTestFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1402cf390

// @f4 0x1402cf460
namespace f4m_1402cf460 {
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

// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm : public TESForm {
public:
    // BGSSoundDescriptorForm::HasChildForm  // src: modding community (Buffout 4 PDB)
    bool FUN_1404bf0b0(TESForm* child, uint32_t depth);
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402cf460(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a form among the sounds and their children.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct HasChildFormFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* sound)
    {
        found = found || sound == child;
        if (!found && sound && depth) {
            found = sound->FUN_1404bf0b0(child, depth - 1);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm* child;
    uint32_t depth;
    bool found;
};
}


// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::FUN_1402cf460<SetForEachShimFunctor<HasChildFormFunctor>>(SetForEachShimFunctor<HasChildFormFunctor>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402cf460

// @f4 0x1402cf540
namespace f4m_1402cf540 {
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

// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm {
public:
    // BGSSoundDescriptorForm::GetMaxAudibleDistance  // src: modding community (Buffout 4 PDB)
    float FUN_1404bf060();
    // BGSSoundDescriptorForm::GetIsLoop  // src: modding community (Buffout 4 PDB)
    bool FUN_1404bf080();
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402cf540(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Finds the largest audible distance of the sounds.  src: modding community (Buffout 4 PDB, name)
struct MaxAudibleDistanceFunctor {
    void operator()(BGSSoundDescriptorForm* sound)
    {
        if (sound) {
            float distance = sound->FUN_1404bf060();
            maxDistance = maxDistance > distance ? maxDistance : distance;
        }
    }

    float maxDistance;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::FUN_1402cf540<SetForEachShimFunctor<MaxAudibleDistanceFunctor>>(SetForEachShimFunctor<MaxAudibleDistanceFunctor>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402cf540

// @f4 0x1402cf5f0
namespace f4m_1402cf5f0 {
extern "C" uint32_t FUN_1402ce700(void* visitor, uint64_t key);

struct _1402cf5f0_Entry {
    uint64_t key;
    _1402cf5f0_Entry* next;
};

struct _1402cf5f0_Iter {
    _1402cf5f0_Entry* cur;
    _1402cf5f0_Entry* end;

    _1402cf5f0_Iter(_1402cf5f0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1402cf5f0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402cf5f0_Entry* entries;

    _1402cf5f0_Iter Begin() const {
        return _1402cf5f0_Iter(entries, cap);
    }

    _1402cf5f0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1402cf5f0_TraverseEntries(_1402cf5f0_Table* table, void** visitorPtr) {
    _1402cf5f0_Iter it = table->Begin();
    _1402cf5f0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402ce700(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402cf5f0

// @f4 0x1402cf690
namespace f4m_1402cf690 {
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
void FUN_1402cf690(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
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
}   // namespace f4m_1402cf690

// @f4 0x1402cf750
namespace f4m_1402cf750 {
extern "C" {
void* __fastcall FUN_1402d0650(void* table, void* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterEntry {
    void* key;
    ScatterEntry* next;
    __forceinline ScatterEntry(void* k, ScatterEntry* n) : key(k), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x1402cf750
    bool SetAt(ScatterEntry* entries, uint32_t hash, void* const& key, void* const& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, void* const& key, void* const& val, void* functor) {
    (void)val;
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            void* k = key;
            bool found = false;
            do {
                if (cur->key == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(FUN_1402d0650(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402cf750

// @f4 0x1402cf880
namespace f4m_1402cf880 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402d0880(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402cf750(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402cf880(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402cf750(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402d0880(table);
    }
}
}   // namespace f4m_1402cf880

// @f4 0x1402cf920
namespace f4m_1402cf920 {
struct SoundFactoryTable;
struct SoundFactoryRegistry
{
    void* allocator;
    SoundFactoryTable* Table() { return reinterpret_cast<SoundFactoryTable*>(&allocator + 1); }
};

struct CompoundSoundCreator;
extern void* DAT_142c6ca18;
extern void* DAT_142c6ca38;

SoundFactoryRegistry* FUN_1402ccd30();
void FUN_1402cd100(SoundFactoryTable* table, const uint32_t& type, CompoundSoundCreator* const& creator);

struct CompoundSoundCreator
{
    void** dispatch;

    CompoundSoundCreator* FUN_1402cf920(const uint32_t& type);
};

CompoundSoundCreator* CompoundSoundCreator::FUN_1402cf920(const uint32_t& type)
{
    dispatch = &DAT_142c6ca18;
    CompoundSoundCreator* creator = this;
    FUN_1402cd100(FUN_1402ccd30()->Table(), type, creator);
    dispatch = &DAT_142c6ca38;
    return this;
}
}   // namespace f4m_1402cf920

// @f4 0x1402cf970
namespace f4m_1402cf970 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const DAT_142c6ca18;

void* FUN_1402ccd30();
void FUN_1402cd100(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSCompoundSoundDef(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c6ca18;
    const void* self = creator;
    FUN_1402cd100(static_cast<char*>(FUN_1402ccd30()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1402cf970

// @f4 0x1402cfc20
namespace f4m_1402cfc20 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1402d0730(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1402cfc20(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1402d0730(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1402cfc20

// @f4 0x1402cfe00
namespace f4m_1402cfe00 {
uint64_t FUN_1404bf080(uint64_t);

uint32_t FUN_1402cfe00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_1404bf080(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value4) = static_cast<uint8_t>(callResult1);
    return 0;
}
}   // namespace f4m_1402cfe00

// @f4 0x1402cfe40
namespace f4m_1402cfe40 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// The functor first holds the distance threshold, then the last test result.  // src: reasoned
struct AudibilityTestFunctor
{
    float threshold;
    uint8_t bAudible;
};

// DoAudibilityTest is virtual slot 3 of BSISoundDescriptor.  // src: CommonLibF4
struct BSISoundDescriptorVTable
{
    uint8_t pad00[0x18];
    bool (__fastcall* DoAudibilityTest)(BSISoundDescriptor* self, float distance);
};

struct BSISoundDescriptor
{
    BSISoundDescriptorVTable* vtable;
};

struct BGSSoundDescriptorForm
{
    uint8_t pad00[0x20];
    BSISoundDescriptor soundDescriptor;
};

struct SetForEachShim
{
    AudibilityTestFunctor* rFunctor;
};

// src: PC_PDB_2019 0x1402cfe40
BSContainer::ForEachResult FUN_1402cfe40(SetForEachShim* self,
                                         BGSSoundDescriptorForm* const& akKey,
                                         BGSSoundDescriptorForm* const& formal)
{
    BGSSoundDescriptorForm* form = akKey;
    AudibilityTestFunctor* functor = self->rFunctor;
    (void)formal;
    uint32_t result = 0;
    uint32_t audible = form != nullptr &&
        form->soundDescriptor.vtable->DoAudibilityTest(&form->soundDescriptor, functor->threshold) ? 1 : 0;
    functor->bAudible = (uint8_t)audible;
    result = (functor->bAudible == 0);
    return (BSContainer::ForEachResult)result;
}
}   // namespace f4m_1402cfe40

// @f4 0x1402cfe90
namespace f4m_1402cfe90 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BGSSoundDescriptor;

class BGSSoundDescriptorForm {
public:
    uint8_t pad00[40];
    BGSSoundDescriptor* pImpl;

    bool HasChildForm(BGSSoundDescriptorForm* apForm, uint32_t auiMaxDepth);
};

extern "C" bool FUN_1404bf0b0(BGSSoundDescriptorForm* self, BGSSoundDescriptorForm* apForm, uint32_t auiMaxDepth);

struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableHeapAllocator {};

template <class Key, class HashPolicy, class Allocator>
struct BSTSetTraits {};

template <class Traits>
class BSTSetBase {
public:
    template <class Functor>
    struct SetForEachShimFunctor {
        Functor* functor;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&);
    };
};

namespace {
    struct HasChildFormFunctor {
        BGSSoundDescriptorForm* target;
        uint32_t maxDepth;
        bool found;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* akKey) {
            found = found || (akKey == target);
            if (!found && akKey && maxDepth) {
                found = FUN_1404bf0b0(akKey, target, maxDepth - 1);
            }
            return found ? BSContainer::kAbort : BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1402cfe90
template <>
template <>
BSContainer::ForEachResult
BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::
SetForEachShimFunctor<HasChildFormFunctor>::operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&) {
    return (*functor)(akKey);
}
}   // namespace f4m_1402cfe90

// @f4 0x1402cfef0
namespace f4m_1402cfef0 {
extern "C" float FUN_1404bf060(void* self);

extern "C" int FUN_1402cfef0(void** self, void** param)
{
    void* value = *param;
    float* out = static_cast<float*>(*self);
    if (value != nullptr) {
        float result = FUN_1404bf060(value);
        float current = *out;
        if (!(current > result)) {
            current = result;
        }
        *out = current;
    }
    return 1;
}
}   // namespace f4m_1402cfef0

// @f4 0x1402cff40
namespace f4m_1402cff40 {
struct Handler { virtual void Method0(); virtual void Method1(); virtual void Method2(); virtual bool Test(float); };
struct Object { uint64_t a, b, c, d; Handler handler; };
struct State { float value; bool result; };
int FUN_1402cff40(State* state, Object* object)
{
    state->result = object && object->handler.Test(state->value);
    return state->result ? 0 : 1;
}
}   // namespace f4m_1402cff40

// @f4 0x1402cff90
namespace f4m_1402cff90 {
// src: PC_PDB_2019 0x1402cff90
struct BGSSoundDescriptorForm;

bool FUN_1404bf0b0(const BGSSoundDescriptorForm* apDescriptor, const void* apList, unsigned int auiLast);

struct HasChildFormFunctor {
    const void* pList;
    unsigned int uiCount;
    bool bFound;

    unsigned int FUN_1402cff90(const BGSSoundDescriptorForm* apDescriptor);
};

unsigned int HasChildFormFunctor::FUN_1402cff90(const BGSSoundDescriptorForm* apDescriptor)
{
    bFound = bFound || apDescriptor == pList;
    if (!bFound && apDescriptor && uiCount)
        bFound = FUN_1404bf0b0(apDescriptor, pList, uiCount - 1);
    return !bFound;
}
}   // namespace f4m_1402cff90

// @f4 0x1402cfff0
namespace f4m_1402cfff0 {
extern "C" float FUN_1404bf060(void* self);

extern "C" int FUN_1402cfff0(float* self, void* param)
{
    if (param != nullptr) {
        float value = FUN_1404bf060(param);
        float current = *self;
        if (!(current > value)) {
            current = value;
        }
        *self = current;
    }
    return 1;
}
}   // namespace f4m_1402cfff0
