// src/f4staging/f4blk_140e00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140e0a080
namespace f4m_140e0a080 {
// Visits the entries of an array until the visitor stops, for a visitor that looks for a matching entry kind.

enum ForEachResult_140e0a080 {
    kStop = 0,
    kContinue = 1
};

struct Owner_140e0a080 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t group;
};

struct Info_140e0a080 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t kind;
};

struct Entry_140e0a080 {
    Owner_140e0a080* owner;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Info_140e0a080* info;
};

struct EntryIterator_140e0a080 {
    explicit EntryIterator_140e0a080(Entry_140e0a080* entry) : current(entry) {}

    bool operator!=(const EntryIterator_140e0a080& other) const { return current != other.current; }
    EntryIterator_140e0a080& operator++()
    {
        ++current;
        return *this;
    }
    Entry_140e0a080& operator*() const { return *current; }

    Entry_140e0a080* current;
};

struct EntryArray_140e0a080 {
    EntryIterator_140e0a080 begin() const
    {
        return EntryIterator_140e0a080(!base.size ? 0 : static_cast<Entry_140e0a080*>(allocator.data));
    }
    EntryIterator_140e0a080 end() const
    {
        return EntryIterator_140e0a080(!base.size ? 0 : static_cast<Entry_140e0a080*>(allocator.data) + base.size);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Result_140e0a080 {
    bool** anyInRange;
};

struct Visitor_140e0a080 {
    static bool IsInRange(int32_t kind) { return static_cast<uint32_t>(kind - 1) <= 5; }

    static bool IsBlocking(int32_t kind)
    {
        bool blocking = false;
        if (static_cast<uint32_t>(kind - 1) <= 2) {
            blocking = true;
        } else if (kind == 6) {
            blocking = true;
        } else if (static_cast<uint32_t>(kind - 8) <= 4) {
            blocking = true;
        } else if (static_cast<uint32_t>(kind - 15) <= 1) {
            blocking = true;
        }
        return blocking;
    }

    ForEachResult_140e0a080 operator()(const Entry_140e0a080& entry) const
    {
        if (entry.owner->group == *group) {
            bool*& anyInRange = *result->anyInRange;
            int32_t kind = entry.info->kind;
            *anyInRange = *anyInRange || IsInRange(kind);
            if (kind != 0) {
                return IsBlocking(kind) ? kStop : kContinue;
            }
        }
        return kContinue;
    }

    const uint8_t* group;
    Result_140e0a080* result;
};

ForEachResult_140e0a080 FUN_140e0a080(EntryArray_140e0a080* entries, Visitor_140e0a080& visitor)
{
    ForEachResult_140e0a080 result = kContinue;
    EntryIterator_140e0a080 it = entries->begin();
    EntryIterator_140e0a080 last = entries->end();
    for (; it != last; ++it) {
        result = visitor(*it);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e0a080

// @f4 0x140e0a160
namespace f4m_140e0a160 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex DAT_1436e000c;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: the flag it sets.
struct CheckEquippedValueCaptures
{
    bool& rbFound;
};

// The value ranges this lambda tests (the meaning of the value is not known here).
inline bool IsValueInFirstRange(unsigned int auiValue)
{
    return auiValue >= 1 && auiValue <= 6;
}

inline bool IsValueInSecondRange(unsigned int auiValue)
{
    bool bResult = false;
    if (auiValue >= 1 && auiValue <= 2)
        bResult = true;
    else if (auiValue == 6)
        bResult = true;
    else if (auiValue >= 8 && auiValue <= 11)
        bResult = true;
    else if (auiValue == 15)
        bResult = true;
    return bResult;
}

// The lambda in Actor_Combat.cpp that checks the data value of the equipped items of a type.
class lambda_a2b391e2c34e60ccbd993f9af4797d0a
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const CheckEquippedValueCaptures* pCaptures = rpCaptures;
            const unsigned int uiValue = arItem.spData->uiValue;
            pCaptures->rbFound = pCaptures->rbFound || IsValueInFirstRange(uiValue);
            if (uiValue)
                return IsValueInSecondRange(uiValue) ? BSContainer::Stop : BSContainer::Continue;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const CheckEquippedValueCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a160
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_a2b391e2c34e60ccbd993f9af4797d0a>(
    const lambda_a2b391e2c34e60ccbd993f9af4797d0a& functor) const;
}   // namespace f4m_140e0a160

// @f4 0x140e0a240
namespace f4m_140e0a240 {
struct ActionTarget;
void FUN_140e08900(ActionTarget* target, uint32_t entryId, uint32_t status);

struct EntryDescriptor
{
    void** dispatch;
    void* owner;
    uint32_t identifier;
    uint32_t flags;
    uint16_t revision;
    uint8_t category;
};

struct EntryState
{
    uint64_t stateData[7];
    uint32_t status;
};

struct Entry
{
    EntryDescriptor* descriptor;
    void* source;
    void* target;
    uint32_t identifier;
    EntryState* state;
};

struct EntryArray
{
    Entry* entries;
    size_t capacity;
    uint32_t count;

    Entry* Begin() const { return count == 0 ? 0 : entries; }
    Entry* End() const { return count == 0 ? 0 : entries + count; }
};

struct ScanResult
{
    bool* hasActiveEntry;
    ActionTarget** target;
};

struct EntryVisitor
{
    const uint8_t* category;
    ScanResult** result;

    void Visit(const Entry& entry) const
    {
        if (entry.descriptor->category == *category)
        {
            ScanResult* output = *result;
            const uint32_t status = entry.state->status;
            *output->hasActiveEntry = (*output->hasActiveEntry || status - 1 <= 5) ? 1 : 0;
            if (status)
                FUN_140e08900(*output->target, entry.identifier, status);
        }
    }
};

uint32_t FUN_140e0a240(const EntryArray* source, const EntryVisitor& visitor)
{
    Entry* current = source->Begin();
    Entry* end = source->End();

    for (; current != end; ++current)
        visitor.Visit(*current);
    return 1;
}
}   // namespace f4m_140e0a240

// @f4 0x140e0a370
namespace f4m_140e0a370 {
struct Item;
struct Context;

uint32_t FUN_140e07cc0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140e0a370(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140e07cc0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140e0a370

// @f4 0x140e0a480
namespace f4m_140e0a480 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

struct EquippedItemData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t uiCategory;
};

struct EquippedItem
{
    TESForm* pObject;
    void* pInstanceData;
    void* pEquipSlot;
    uint32_t uiEquipIndex;
    uint32_t uiPad1C;
    EquippedItemData* pData;
};

extern "C" BSContainer::ForEachResult FUN_140e08330(void* apCallback, uint32_t auiCategory, const EquippedItem* apItem, uint32_t auiEquipIndex);

struct EquippedItemOuterCapture
{
    bool* pbHasMatchingCategory;
    void* pCallback;
};

struct EquippedItemLambda
{
    const uint8_t* pExpectedFormType;
    EquippedItemOuterCapture** ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pExpectedFormType)
        {
            EquippedItemOuterCapture* pOuter = *ppOuter;
            uint32_t uiCategory = arItem.pData->uiCategory;
            bool* pbFlag = pOuter->pbHasMatchingCategory;
            *pbFlag = *pbFlag || (uiCategory >= 1 && uiCategory <= 6);

            if (uiCategory != 0)
                return FUN_140e08330(pOuter->pCallback, uiCategory, &arItem, arItem.uiEquipIndex);
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    BSContainer::ForEachResult ForEach(const EquippedItemLambda& functor) const;
};

// src: PC_PDB_2019 0x140e0a480
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const EquippedItemLambda& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::FER_CONTINUE)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e0a480

// @f4 0x140e0a590
namespace f4m_140e0a590 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex DAT_1436e000c;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: where the equip index goes, and the value to look for.
struct FindEquipIndexCaptures
{
    BGSEquipIndex& rEquipIndex;
    const unsigned int& ruiValue;
};

// The lambda in Actor_Combat.cpp that finds the equip index of the equipped item of a type with the value.
class lambda_e04f30467662860a5a0c9295fbd50dfb
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const FindEquipIndexCaptures* pCaptures = rpCaptures;
            pCaptures->rEquipIndex = arItem.spData->uiValue == pCaptures->ruiValue ? arItem.kEquipIndex : BGSEquipIndex(DAT_1436e000c);
            return pCaptures->rEquipIndex.uiIndex == 0xffffffff ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const FindEquipIndexCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a590
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_e04f30467662860a5a0c9295fbd50dfb>(
    const lambda_e04f30467662860a5a0c9295fbd50dfb& functor) const;
}   // namespace f4m_140e0a590

// @f4 0x140e0a640
namespace f4m_140e0a640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    Object4* m0;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14;
};

extern "C" bool FUN_1401a6c20(void* a, int b);
extern "C" void* FUN_140e0c550(void* a, void* b);

int FUN_140e0a640(Object* apArg1, Object3* apArg2)
{
    void* value = 0;
    void* value2 = 0;
    if (apArg1->m10 != 0)
    {
        value2 = *(void**)((uint8_t*)apArg1 + 0x0);
        value = (uint8_t*)value2 + (((unsigned __int64)(unsigned int)apArg1->m10) << 4);
    }
    int result = 1;
    if ((void*)value2 != (void*)value)
    {
        Object2* cur = (Object2*)value2;
        do
        {
            int value9;
            if (FUN_1401a6c20(cur, 0))
            {
                Object5* value8 = apArg2->m0;
                Object4* rax = cur->m0;
                Object5* rdi = apArg2->m0;
                if (rax != 0 && rax->m1a == 0x2b)
                {
                    FUN_140e0c550(cur, rdi);
                }
                value9 = rdi->m14;
            }
            else
            {
                value9 = 1;
            }
            result = value9;
            if (result != 1)
            {
                break;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        } while (((void*)(cur)) != (void*)value);
    }
    return result;
}
}   // namespace f4m_140e0a640

// @f4 0x140e0a6f0
namespace f4m_140e0a6f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e0a6f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e0a6f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e0a6f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e0a6f0 {
    explicit ReadLockGuard140e0a6f0(ReadWriteLock140e0a6f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e0a6f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e0a6f0* lock;
};

struct Collection140e0a6f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e0a6f0 lock;  // 78

    void FUN_140e0a6f0(void* argument);
};
// Work on the items with `argument`.
void FUN_140e0a640(void* items, void* argument) throw();

// Run FUN_140e0a640 on the items under the read lock.
void Collection140e0a6f0::FUN_140e0a6f0(void* argument)
{
    ReadLockGuard140e0a6f0 guard(&lock);
    FUN_140e0a640(items, argument);
}
}   // namespace f4m_140e0a6f0

// @f4 0x140e0a740
namespace f4m_140e0a740 {
struct FormHeader {
    uint8_t header[0x1a];
    uint8_t formType;
};

struct EntryData {
    uint8_t header[0x38];
    uint32_t kind;
};

struct VisitEntry {
    FormHeader* form;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryData* data;
};

struct FoundFlag {
    bool* found;
};

// Visits entries of one form type: records whether any has kind 1-6 and stops at the first kind outside 8-12/15-16.
struct EntryKindVisitor {
    const uint8_t* formType;
    FoundFlag** result;

    int operator()(VisitEntry& entry) const {
        if (entry.form->formType == *formType) {
            FoundFlag& holder = **result;
            uint32_t kind = entry.data->kind;
            *holder.found = *holder.found || (kind >= 1 && kind <= 6);
            if (kind != 0) {
                bool allowed = false;
                if (kind >= 8 && kind <= 12)
                    allowed = true;
                else if (kind >= 15 && kind <= 16)
                    allowed = true;
                return allowed ? 0 : 1;
            }
        }
        return 1;
    }
};

struct VisitEntryArray {
    VisitEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    struct iterator {
        VisitEntry* ptr;
        iterator(VisitEntry* p) : ptr(p) {}
        VisitEntry& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    int FUN_140e0a740(const EntryKindVisitor& visitor);
};

int VisitEntryArray::FUN_140e0a740(const EntryKindVisitor& visitor) {
    int result = 1;
    for (VisitEntry& entry : *this) {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e0a740

// @f4 0x140e0a810
namespace f4m_140e0a810 {
struct EntryKind
{
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1A); }
};

struct EntryState
{
    uint32_t GetState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x38); }
};

// 40-byte entry.
struct ListedEntry
{
    EntryKind* kind;
    void* unk08;
    void* unk10;
    void* unk18;
    EntryState* state;
};

struct ResultSlot
{
    void* object;
};

struct ResultHolder
{
    ResultSlot* slot;
};

void FUN_1402f7c20(ResultSlot* slot, ListedEntry* entry);

// Captured state of the visitor: the kind to match and the holder of the result slot.
struct EntryVisitor
{
    const uint8_t* kind;
    ResultHolder** holder;

    int operator()(ListedEntry& entry) const
    {
        if (entry.kind->GetKind() == *kind)
        {
            ResultHolder* target = *holder;
            if (entry.state->GetState() - 1 <= 5)
                FUN_1402f7c20(target->slot, &entry);
            return target->slot->object == 0;
        }
        return 1;
    }
};

struct ListedEntryArray
{
    ListedEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    ListedEntry* begin() { return size == 0 ? 0 : data; }
    ListedEntry* end() { return size == 0 ? 0 : data + size; }

    int FUN_140e0a810(const EntryVisitor& visitor);
};

// Visits the entries until the visitor asks to stop.
int ListedEntryArray::FUN_140e0a810(const EntryVisitor& visitor)
{
    int result = 1;
    for (ListedEntry& entry : *this)
    {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e0a810

// @f4 0x140e0a8d0
namespace f4m_140e0a8d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex DAT_1436e000c;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: the flag it sets.
struct CheckEquippedValueCaptures
{
    bool& rbFound;
};

// The two value ranges this lambda tests.
inline bool IsValueInFirstRange(unsigned int auiValue)
{
    return auiValue >= 1 && auiValue <= 6;
}

inline bool IsValueInSecondRange(unsigned int auiValue)
{
    return auiValue >= 8 && auiValue <= 17;
}

// The lambda in Actor_Combat.cpp that checks the data value of the equipped items of a type.
class lambda_edd8ca5220e75b034eec8267266fd95e
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const CheckEquippedValueCaptures* pCaptures = rpCaptures;
            const unsigned int uiValue = arItem.spData->uiValue;
            pCaptures->rbFound = pCaptures->rbFound || IsValueInFirstRange(uiValue);
            if (uiValue)
                return IsValueInSecondRange(uiValue) ? BSContainer::Stop : BSContainer::Continue;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const CheckEquippedValueCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a8d0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_edd8ca5220e75b034eec8267266fd95e>(
    const lambda_edd8ca5220e75b034eec8267266fd95e& functor) const;
}   // namespace f4m_140e0a8d0

// @f4 0x140e0a970
namespace f4m_140e0a970 {
struct BSReadWriteLock140e0a970
{
    uint8_t data[0x10];
};

struct KnowledgeTarget140e0a970
{
    uint8_t pad00[0x20];
    float value;
};

struct KnowledgeEntry140e0a970
{
    uint8_t pad00[8];
    KnowledgeTarget140e0a970* target;
};

struct KnowledgeArray140e0a970
{
    KnowledgeEntry140e0a970* entries;
    uint8_t pad08[8];
    uint32_t count;
};

class AIProcess
{
public:
    uint8_t pad00[0x10];
    void* highProcess;

    void ForEachActorKnowledge_lambda_affc49e4fbab7821860d2e1a9c33f52e();
};

extern "C" BSReadWriteLock140e0a970* FUN_140e4ba40(AIProcess* self) throw();
extern "C" void FUN_141b10930(BSReadWriteLock140e0a970* lock) throw();
extern "C" KnowledgeArray140e0a970* FUN_140e4ba60(AIProcess* self) throw();
extern "C" void FUN_141b10bf0(BSReadWriteLock140e0a970* lock) throw();

struct ReadLockGuard140e0a970
{
    BSReadWriteLock140e0a970* lock;

    ReadLockGuard140e0a970(BSReadWriteLock140e0a970* target) : lock(target)
    {
        FUN_141b10930(lock);
    }

    ~ReadLockGuard140e0a970()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

static inline KnowledgeEntry140e0a970* KnowledgeBegin140e0a970(KnowledgeArray140e0a970* array, uint32_t count)
{
    KnowledgeEntry140e0a970* entries = 0;
    if (count)
        entries = array->entries;
    return entries;
}

static inline KnowledgeEntry140e0a970* KnowledgeEnd140e0a970(KnowledgeArray140e0a970* array, uint32_t count)
{
    KnowledgeEntry140e0a970* entries = 0;
    if (count)
        entries = array->entries + count;
    return entries;
}

// src: PC_PDB_2019 0x140e0a970
void FUN_140e0a970(AIProcess* self)
{
    if (!self->highProcess)
        return;

    ReadLockGuard140e0a970 guard(FUN_140e4ba40(self));
    KnowledgeArray140e0a970* array = FUN_140e4ba60(self);

    uint32_t count = array->count;
    KnowledgeEntry140e0a970* current = KnowledgeBegin140e0a970(array, count);
    KnowledgeEntry140e0a970* end = KnowledgeEnd140e0a970(array, count);

    for (; current != end; ++current)
        current->target->value = -3.402823466e+38f;
}
}   // namespace f4m_140e0a970

// @f4 0x140e0a9f0
namespace f4m_140e0a9f0 {
struct Ref_140e0a9f0 {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj_140e0a9f0 {
    uint64_t f00;
    Ref_140e0a9f0* sp08;
    ~Obj_140e0a9f0() {
        Ref_140e0a9f0* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor_140e0a9f0 {
    uint8_t* flagPtr;
    void** arg;
};

struct Wrapper_140e0a9f0 {
    uint8_t* typePtr;
    Functor_140e0a9f0** fnPtr;
};

extern "C" {
extern uint32_t DAT_1458e2998;
BSSpinLock* __fastcall FUN_140e7ace0(void* proc);
void* __fastcall FUN_140e7ad00(void* proc);
int __fastcall FUN_140e0a240(void* mh, Wrapper_140e0a9f0* w);
void __fastcall FUN_1402f7b50(Obj_140e0a9f0* obj, uint32_t a, uint32_t b);
void __fastcall FUN_140e08900(void* arg, uint32_t g, uint32_t bits);
}

class Actor_140e0a9f0 {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void** arArg);
};

// src: PC_PDB_2019 0x140e0a9f0
int __fastcall Actor_140e0a9f0::ForEachAttackState(void** arArg) {
    uint8_t local70 = 0;
    Wrapper_140e0a9f0 w;
    Functor_140e0a9f0 fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor_140e0a9f0* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(FUN_140e7ace0(p));
        void* mh = FUN_140e7ad00(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = FUN_140e0a240(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj_140e0a9f0 obj;
        FUN_1402f7b50(&obj, 0, 0);
        FUN_140e08900(*arArg, DAT_1458e2998, (f130 >> 0x19) & 7);
        return 1;
    }
    return res;
}
}   // namespace f4m_140e0a9f0

// @f4 0x140e0ac90
namespace f4m_140e0ac90 {
struct Ref_140e0ac90 {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj_140e0ac90 {
    uint64_t f00;
    Ref_140e0ac90* sp08;
    ~Obj_140e0ac90() {
        Ref_140e0ac90* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor_140e0ac90 {
    uint8_t* flagPtr;
    void* arg;
};

struct Wrapper_140e0ac90 {
    uint8_t* typePtr;
    Functor_140e0ac90** fnPtr;
};

extern "C" {
extern uint32_t DAT_1458e2998;
BSSpinLock* __fastcall FUN_140e7ace0(void* proc);
void* __fastcall FUN_140e7ad00(void* proc);
int __fastcall FUN_140e0a480(void* mh, Wrapper_140e0ac90* w);
void __fastcall FUN_1402f7b50(Obj_140e0ac90* obj, uint32_t a, uint32_t b);
int __fastcall FUN_140e08330(void* arg, uint32_t bits, Obj_140e0ac90* obj, uint32_t g);
}

class Actor_140e0ac90 {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void* arArg);
};

// src: PC_PDB_2019 0x140e0ac90
int __fastcall Actor_140e0ac90::ForEachAttackState(void* arArg) {
    uint8_t local70 = 0;
    Wrapper_140e0ac90 w;
    Functor_140e0ac90 fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor_140e0ac90* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(FUN_140e7ace0(p));
        void* mh = FUN_140e7ad00(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = FUN_140e0a480(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj_140e0ac90 obj;
        FUN_1402f7b50(&obj, 0, 0);
        res = FUN_140e08330(arArg, (f130 >> 0x19) & 7, &obj, DAT_1458e2998);
    }
    return res;
}
}   // namespace f4m_140e0ac90

// @f4 0x140e0aef0
namespace f4m_140e0aef0 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct EquippedItemState {
    uint8_t pad00[0x38];
    int iAttackState;
};

struct EquippedItem {
    TESForm* pObject;
    uint8_t pad08[0x18];
    EquippedItemState* pState;
};

struct EquippedItemArray;

class AIProcess {
public:
    BSSpinLock* GetEquippedItemLock();
    EquippedItemArray* GetEquippedItemArray();
};

BSSpinLock* FUN_140e7ace0(AIProcess* apProcess);
EquippedItemArray* FUN_140e7ad00(AIProcess* apProcess);

struct AttackFunctor {
    uint8_t pad[8];
};

struct AttackStateLambda {
    bool* pbFound;
    const AttackFunctor* pFunctor;
};

struct EquippedItemFilter {
    const uint8_t* pFormType;
    const AttackStateLambda* const* ppLambda;
};

class Actor {
public:
    uint8_t pad000[0x130];
    uint32_t uiActorStateFlags;
    uint8_t pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

BSContainer::ForEachResult FUN_140e0a080(EquippedItemArray* apArray, const EquippedItemFilter* apFilter);

// Real name Actor::ForEachAttackState<lambda> (PC_PDB_2019 0x140e0aef0); a placeholder is kept because the lambda type cannot be spelled.
BSContainer::ForEachResult FUN_140e0aef0(const Actor* self, const AttackFunctor& arFunctor)
{
    bool bfoundMeleeAttackState = false;
    AttackStateLambda lambda = { &bfoundMeleeAttackState, &arFunctor };
    uint8_t uiFormType = 0x2b;
    const AttackStateLambda* pLambda = &lambda;
    AIProcess* pProcess = self->pCurrentProcess;
    BSSpinLock* pLock = FUN_140e7ace0(pProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = FUN_140e7ad00(pProcess);
    BSContainer::ForEachResult result;
    if (pArray) {
        EquippedItemFilter filter = { &uiFormType, &pLambda };
        result = FUN_140e0a080(pArray, &filter);
    } else {
        result = BSContainer::kContinue;
    }
    if (pLock)
        pLock->Unlock();
    if (result == BSContainer::kContinue && !bfoundMeleeAttackState && (self->uiActorStateFlags & 0xe000000)) {
        BGSObjectInstance instance(0, 0);
        unsigned int uiState = (self->uiActorStateFlags >> 25) & 7;
        bool bMatch = false;
        if (uiState - 1 <= 2)
            bMatch = true;
        else if (uiState == 6)
            bMatch = true;
        else if (uiState - 8 <= 4)
            bMatch = true;
        else if (uiState - 0xf <= 1)
            bMatch = true;
        return bMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_140e0aef0
