// src/f4staging/f4blk_140410000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdint.h>

// @f4 0x14041f080
namespace f4m_14041f080 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESObject;

struct InventoryStack
{
    uint64_t vtable;
    uint64_t nextStack;
    uint64_t extra;
    uint64_t pad18;
    uint32_t uiCount;
};

struct BGSInventoryItem
{
    TESObject* pObject;
    InventoryStack* spStackData;

    void Set(TESObject* object, uint32_t count)
    {
        pObject = object;
        if (spStackData)
            spStackData->uiCount = count < 1 ? 1 : count;
    }

    uint32_t SumStackCounts() const;
};

struct ContainerObject
{
    uint32_t uiCount;
    TESObject* pObject;
};

struct GoldCountVisitor
{
    uint32_t& goldCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const;
};

struct ContainerGoldCountVisitor
{
    BGSInventoryItem& item;
    GoldCountVisitor& functor;

    BSContainer::ForEachResult operator()(ContainerObject& entry) const
    {
        item.Set(entry.pObject, entry.uiCount);
        return functor(item);
    }
};

struct TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    static bool IsGold(const TESObject* object);

    BSContainer::ForEachResult FUN_14041f080(const ContainerGoldCountVisitor& arFunc);
};

inline BSContainer::ForEachResult GoldCountVisitor::operator()(const BGSInventoryItem& item) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (TESContainer::IsGold(item.pObject))
    {
        goldCount = item.SumStackCounts();
        result = BSContainer::kStop;
    }
    return result;
}

BSContainer::ForEachResult TESContainer::FUN_14041f080(const ContainerGoldCountVisitor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pContainerObjectsA[i])
            eObjectResult = arFunc(*pContainerObjectsA[i]);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace f4m_14041f080

// @f4 0x14041f160
namespace f4m_14041f160 {
// src: PC_PDB_2019 0x14041f160 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and adds it to an inventory list, skipping equipped items
// unless they are wanted too.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    bool IsEquipped(uint32_t auiStackIndex) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: modding community (BGSInventoryList)
class BGSInventoryList
{
public:
    void AddItem(const BGSInventoryItem& arItem);
};

// The owner of the lambda (captured as this): whether equipped items are copied too, and the list to fill.
struct InventoryListFiller
{
    bool bIncludeEquipped;          // 00
    BGSInventoryList* pList;        // 08
};

// The lambda of the caller: captures the temporary item by reference and its owner.  Reasoned name.
struct ForEachContainerObjectAddToList
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            const InventoryListFiller* pFiller = pOwner;
            const BGSInventoryItem& rObjectItem = rItem;
            if (pFiller->bIncludeEquipped || !rObjectItem.IsEquipped(0))
                pFiller->pList->AddItem(rObjectItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const InventoryListFiller* pOwner;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectAddToList>(const ForEachContainerObjectAddToList&);
}   // namespace f4m_14041f160

// @f4 0x14041f220
namespace f4m_14041f220 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140428930(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140428930(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14041f220(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041f220

// @f4 0x14041f2b0
namespace f4m_14041f2b0 {
struct Form;
struct ExtraData;
struct InventoryEntry
{
    int32_t quantity;
    Form* item;
    ExtraData* extras;
};

struct InventoryTransfer
{
    Form* owner;
    InventoryEntry** entries;
    uint32_t count;
};

void FUN_1404298a0(InventoryTransfer* destination, Form* item, int32_t quantity,
                   ExtraData* extras, InventoryEntry** existing, uint32_t existingCount,
                   void* filter);

uint32_t FUN_14041f2b0(const InventoryTransfer* source, InventoryTransfer* destination)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        const InventoryEntry* entry = source->entries[index];
        FUN_1404298a0(destination, entry->item, entry->quantity, entry->extras,
                       destination->entries, destination->count, 0);
    }
    return 1;
}
}   // namespace f4m_14041f2b0

// @f4 0x14041f4f0
namespace f4m_14041f4f0 {
struct Attachment
{
    virtual ~Attachment();
    long references;
};

struct AttachmentResult
{
    void* data;
    Attachment* owner;

    void Release()
    {
        Attachment* object = owner;
        if (object && _InterlockedDecrement(&object->references) == 0)
        {
            delete object;
        }
    }
};

struct AttachmentSource
{
    void* data;
};

struct AttachmentTarget;
typedef void (*AttachmentMethod)(AttachmentTarget*, const AttachmentResult&, void*);

struct AttachmentTarget
{
    AttachmentMethod* dispatch;
};

struct AttachmentVisitor
{
    AttachmentTarget** target;
    AttachmentSource* source;
};

void* FUN_14013f6b0(AttachmentSource* source, uint32_t index);
void FUN_1402f7b50(AttachmentResult* result, void* data, uint32_t flags);

struct AttachmentMask
{
    uint32_t flags;
    uint32_t FUN_14041f4f0(const AttachmentVisitor& visitor);
};

uint32_t AttachmentMask::FUN_14041f4f0(const AttachmentVisitor& visitor)
{
    uint32_t slot = 0;
    uint32_t mask = 1;
    do
    {
        if (flags & mask)
        {
            void* sourceData = visitor.source->data;
            void* entry = FUN_14013f6b0(visitor.source, slot);
            AttachmentTarget** target = visitor.target;
            AttachmentResult result;
            FUN_1402f7b50(&result, sourceData, 0);
            AttachmentTarget* object = *target;
            object->dispatch[118](object, result, entry);
            result.Release();
        }
        mask = _rotl(mask, 1);
    }
    while (++slot < 3);
    return 1;
}
}   // namespace f4m_14041f4f0

// @f4 0x14041f770
namespace f4m_14041f770 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock14041f770 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock14041f770* lock) throw();
void FUN_141b10bf0(EntryLock14041f770* lock) throw();

struct ReadLockGuard14041f770 {
    EntryLock14041f770* lock;
    ReadLockGuard14041f770(EntryLock14041f770* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard14041f770()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry14041f770 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList14041f770 {
    uint8_t unk00[0x58];
    Entry14041f770* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock14041f770 lock;

    inline Entry14041f770* Begin() { return !count ? 0 : entries; }
    inline Entry14041f770* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner14041f770 {
    uint8_t unk00[0xf8];
    EntryList14041f770* list;
};

struct EntryVisitor14041f770;

bool FUN_1401a6c20(Entry14041f770* entry, void* filter) throw();
uint32_t FUN_1401ab2c0(EntryVisitor14041f770* visitor, Entry14041f770* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_14041f770(EntryOwner14041f770* owner, EntryVisitor14041f770* visitor)
{
    EntryList14041f770* list = owner->list;
    if (!list)
        return;
    ReadLockGuard14041f770 guard(&list->lock);
    struct { Entry14041f770* p; } it;
    it.p = list->Begin();
    Entry14041f770* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1401ab2c0(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_14041f770

// @f4 0x14041f820
namespace f4m_14041f820 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_14041b930(void* self, void* param);
extern "C" void FUN_141b10bf0(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_14041f820(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        FUN_141b10930(rbx);
        FUN_14041b930((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            FUN_141b10bf0(rbx);
        }
    }
}
}   // namespace f4m_14041f820

// @f4 0x14041f870
namespace f4m_14041f870 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock14041f870 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock14041f870* lock) throw();
void FUN_141b10bf0(EntryLock14041f870* lock) throw();

struct ReadLockGuard14041f870 {
    EntryLock14041f870* lock;
    ReadLockGuard14041f870(EntryLock14041f870* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard14041f870()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry14041f870 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList14041f870 {
    uint8_t unk00[0x58];
    Entry14041f870* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock14041f870 lock;

    inline Entry14041f870* Begin() { return !count ? 0 : entries; }
    inline Entry14041f870* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner14041f870 {
    uint8_t unk00[0xf8];
    EntryList14041f870* list;
};

struct EntryVisitor14041f870;

bool FUN_1401a6c20(Entry14041f870* entry, void* filter) throw();
uint32_t FUN_1404281f0(EntryVisitor14041f870* visitor, Entry14041f870* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_14041f870(EntryOwner14041f870* owner, EntryVisitor14041f870* visitor)
{
    EntryList14041f870* list = owner->list;
    if (!list)
        return;
    ReadLockGuard14041f870 guard(&list->lock);
    struct { Entry14041f870* p; } it;
    it.p = list->Begin();
    Entry14041f870* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1404281f0(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_14041f870

// @f4 0x14041f920
namespace f4m_14041f920 {
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        explicit const_iterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
        const_iterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }

        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

struct BGSInventoryItem
{
    struct Stack
    {
        void* pVtable;
        uint32_t uiRefCount;
        uint32_t uiPad0C;
        Stack* pNextStack;
        void* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    bool IsEquipped(uint32_t auiStackID) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

extern "C" bool FUN_1401a6c20(const BGSInventoryItem* apItem, uint32_t auiStackID);

struct BGSInventoryListEventSource
{
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BGSInventoryList
{
public:
    BGSInventoryListEventSource kEventSource;
    BSTArray<BGSInventoryItem> aData;
    uint32_t uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

struct TESObjectREFRBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

class TESObjectREFR
{
public:
    class IsObjectStackEquippedFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack)
        {
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            bool bAnyStack = uiStackID == (unsigned int)-1;
            if (!bAnyStack && uiStackID)
            {
                --uiStackID;
            }
            else
            {
                bEquipped = (apStack->usFlags & 7) != 0;
                if (bEquipped || !bAnyStack)
                    eResult = BSContainer::FER_STOP;
            }
            return eResult;
        }

        TESBoundObject* pObject;
        unsigned int uiStackID;
        bool bEquipped;
    };

    template <class T>
    void ForEachEquippedItem(T& arFunctor) const;

    TESObjectREFRBase kBase;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x14041f920
template <class T>
void TESObjectREFR::ForEachEquippedItem(T& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
    BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
    BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
    for (; it != itEnd; ++it)
    {
        if (FUN_1401a6c20(&*it, 0) && it->pObject == arFunctor.pObject)
        {
            BGSInventoryItem::Stack* pStack = it->pStackData;
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            for (; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
                eResult = arFunctor(pStack);
            break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>(TESObjectREFR::IsObjectStackEquippedFunctor&) const;
}   // namespace f4m_14041f920

// @f4 0x14041fa30
namespace f4m_14041fa30 {
class ExtraDataList {
public:
    void GetUniqueID(unsigned short& arID, unsigned int& arBaseID) const;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;
    uint32_t unk08;
    uint32_t uiSize0C;
    uint32_t uiFree10;
    uint32_t uiLastFree14;
    void* pSentinel18;
    uint64_t unk20;
    entry_type* pEntries28;
private:
    void Rehash();
    friend struct BSTScatterTableKernel<Traits>;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int aHash, const key_type& aKey, const value_type& aValue, F& arFunctor);

    static unsigned int CalcHash(const key_type& aKey) { unsigned int h; BSCRC32::GenerateCRC(h, aKey, 0); return h; }

    void Insert(const key_type& aKey, const value_type& aValue) {
        unsigned int hash = CalcHash(aKey);
        NoOpPreviousValueFunctor f;
        while (!SetAt(this->pEntries28, hash, aKey, aValue, f))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<unsigned short, bool, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, BSTScatterTableDefaultKVStorage> >, 8> UsedIDTraits;

struct BSTHashMap_U16Bool {
    uint64_t unk00;
    BSTScatterTableKernel<UsedIDTraits> kTable;
};

class CollectUsedUniqueIDsVisitor {
public:
    BSTHashMap_U16Bool UsedIDMap;

    bool operator()(const ExtraDataList* apList) {
        unsigned int baseID = 0;
        unsigned short id = 0;
        apList->GetUniqueID(id, baseID);
        if (id != 0)
            UsedIDMap.kTable.Insert(id, true);
        return true;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    struct Stack {
        void* vtbl00;
        uint32_t uiRefCount08;
        uint32_t unk0C;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

// src: PC_PDB_2019 0x14041fa30
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra) ? BSContainer::kContinue : BSContainer::kStop;
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_14041fa30

// @f4 0x14041fb30
namespace f4m_14041fb30 {
class TESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr_14000ac90& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct HandleRefObject_14041fb30
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_14041fb30
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    HandleRefObject_14041fb30 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_14041fb30* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr_14000ac90& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle_14000ac90(&this->bits, sp);
}

struct ListNode_14041fb30
{
    char pad00[0x10];
    ListNode_14041fb30* next;         // 0x10
    ExtraDataList* list;              // 0x18
};

struct Query_14041fb30
{
    uint32_t id;                      // 0x00
    char pad04;
    uint8_t found;                    // 0x05
};

struct Owner_14041fb30
{
    char pad00[8];
    ListNode_14041fb30* head;         // 0x08

    int FUN_14041fb30(Query_14041fb30* query);
};

int Owner_14041fb30::FUN_14041fb30(Query_14041fb30* query)
{
    int result = 1;
    ListNode_14041fb30* node = head;
    do
    {
        if (!node)
            break;
        SmartPtr_14000ac90 sp;
        node->list->GetOriginalReferenceHandle().Get(sp);
        TESObjectREFR_14041fb30* refr = sp.ptr;
        if (refr && refr->formID == query->id)
            query->found = 1;
        result = query->found == 0;
        if (refr)
        {
            HandleRefObject_14041fb30* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_14041fb30

// @f4 0x14041fbd0
namespace f4m_14041fbd0 {
namespace BSContainer { enum ForEachResult { kContinue = 0, kStop = 1 }; }
class BSReadWriteLock { public: unsigned int a; unsigned int b; void LockForRead() throw(); void UnlockRead() throw(); };
class BSExtraData { public: char unk00[0x18]; unsigned int iID; };
class BaseExtraList { public: char unk00[0x18]; bool HasExtra(unsigned char aeType) const throw(); };
class ExtraDataList { public: char unk00[8]; BaseExtraList extraData; BSReadWriteLock extraRWLock; };
struct BGSOutfit { char unk00[0x14]; unsigned int iFormID; };
struct FindOutfitFunctor { const BGSOutfit* rOutfit; void* pTargetObj; unsigned char bFound; };
struct Stack { char unk00[0x10]; Stack* spNext; ExtraDataList* spExtra; };
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList) throw();
class BGSInventoryItem
{
public:
    void* pObject;
    Stack* spStackData;
    template <class F> BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};
// src: PC_PDB_2019 0x14041fbd0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>(FindOutfitFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    Stack* pStack = spStackData;
    while (pStack)
    {
        ExtraDataList* pExtra = pStack->spExtra;
        BSReadWriteLock* pLock = &pExtra->extraRWLock;
        pLock->LockForRead();
        bool bHas = pExtra->extraData.HasExtra(0x8e);
        if (pLock)
            pLock->UnlockRead();
        int bFound;
        unsigned int uiID;
        if (bHas && (uiID = arFunctor.rOutfit->iFormID, GetOutfitItemExtraData(pExtra)->iID == uiID))
            bFound = true;
        else
            bFound = false;
        arFunctor.bFound = (unsigned char)bFound;
        pStack = pStack->spNext;
        eResult = ((unsigned char)bFound != 0) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult == BSContainer::kStop)
            continue;
        break;
    }
    return eResult;
}
}   // namespace f4m_14041fbd0

// @f4 0x14041fc80
namespace f4m_14041fc80 {
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    bool operator==(BSUntypedPointerHandle arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(T* apPtr);
};

extern "C" BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
};

class TESObjectREFR
{
public:
    class FindRefFunctor;

    uint8_t pad00[0x28];
    uint32_t uiRefCount;   // +0x28
};

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apPtr)
{
    if (apPtr && (apPtr->uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apPtr);
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

class TESObjectREFR::FindRefFunctor
{
public:
    BSContainer::ForEachResult operator()(ExtraDataList* apList)
    {
        BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
        if (apList->GetOriginalReferenceHandle() == MakeRefHandle(&rRef))
        {
            bFound = true;
            eResult = BSContainer::FER_STOP;
        }
        else
        {
            ++uiStackID;
        }
        return eResult;
    }

    TESObjectREFR& rRef;
    bool bFound;
    unsigned int uiStackID;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;

    void* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 0x14041fc80
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack->pExtra);
    return eResult;
}
}   // namespace f4m_14041fc80

// @f4 0x14041fd20
namespace f4m_14041fd20 {
// src: PC_PDB_2019 0x14041fd20
extern unsigned DAT_1438cce04;
struct Handle { explicit Handle(TESObjectREFR* ref); unsigned id; Handle() : id(DAT_1438cce04) {} Handle(const Handle& h) : id(h.id) {} };
Handle FUN_14000a8a0(TESObjectREFR*);
inline Handle fromRef(TESObjectREFR* ref) {
    if (ref && !(ref->m_uiRefCount & 1023)) return Handle();
    return FUN_14000a8a0(ref);
}
class ExtraDataList { public: Handle FUN_14008b620() const; };
class BSExtraData;
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList*);
namespace BSContainer { enum ForEachResult { Stop,Continue }; }
class FindTextDataFunctor {
public:
    TESObjectREFR* reference;
    BSExtraData* text;
    BSContainer::ForEachResult result;
    BSContainer::ForEachResult operator()(ExtraDataList* list) {
        unsigned target = fromRef(reference).id;
        if (list->FUN_14008b620().id == target) {
            text = GetTextDisplayDataExtraData(list);
            result = BSContainer::Stop;
        }
        return result;
    }
};
class BGSInventoryItem {
    struct Stack { char state[16]; Stack* next; ExtraDataList* extra; };
    void* form;
    Stack* stack;
public:
    template<class F> BSContainer::ForEachResult ForEachExtraList(F&) const;
};
template<> BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(FindTextDataFunctor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* node=stack; result == BSContainer::Continue && node; node=node->next) result = visit(node->extra);
    return result;
}
}   // namespace f4m_14041fd20

// @f4 0x14041fdc0
namespace f4m_14041fdc0 {
class TESBoundObject;
class TESObjectREFR;
class ExtraDataList;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14041fdc0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An extra data entry.  src: PC_PDB_2019 BSExtraData
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint32_t unk10;
};

// The outfit an item was equipped by.  src: PC_PDB_2019 ExtraOutfitItem
class ExtraOutfitItem : public BSExtraData {
public:
    uint32_t iID;
};

// src: f4decomp_symbols.json (GetOutfitItemExtraData)
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList);

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    BSTTuple(const T1& first, const T2& second) : first(first), second(second) {}

    T1 first;
    T2 second;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor (field type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A0, class A1>
    void Add(A0 a0, A1 a1)
    {
        Unknown14041fdc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(a0, a1);
        }
    }
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR {
public:
    // Collects the items of one outfit with their stack.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor
    class HandleOutfitItemsFunctor {
    public:
        // src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor::SecondData
        union SecondData {
            ExtraDataList* pExtra;
            uint32_t uiStackID;
        };

        virtual ~HandleOutfitItemsFunctor();

        BSContainer::ForEachResult operator()(ExtraDataList* apList)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSExtraData* pExtra = GetOutfitItemExtraData(apList);
            if (pExtra && static_cast<ExtraOutfitItem*>(pExtra)->iID == uiOutfitID) {
                SecondData kData;
                SetSecondDataFn(apList, uiStackIndex, kData);
                OutfitObjectCollectionA.Add(pCurrentObject, kData);
                result = BSContainer::kStop;
            } else {
                ++uiStackIndex;
            }
            return result;
        }

        BSTArray<BSTTuple<TESBoundObject*, SecondData> > OutfitObjectCollectionA;
        uint32_t uiStackIndex;
        uint32_t uiOutfitID;
        TESBoundObject* pCurrentObject;
        TESObjectREFR& rInventoryOwner;
        void (*SetSecondDataFn)(ExtraDataList* apList, uint32_t auiStackIndex, SecondData& arData);
    };
};

// An item in an inventory.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    // Visits the extra list of every stack.  src: PC_PDB_2019 0x14041fdc0
    BSContainer::ForEachResult FUN_14041fdc0(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

BSContainer::ForEachResult BGSInventoryItem::FUN_14041fdc0(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack) {
        result = arFunctor(pStack->spExtra);
    }
    return result;
}
}   // namespace f4m_14041fdc0

// @f4 0x14041fea0
namespace f4m_14041fea0 {
uint64_t FUN_1400989a0(uint64_t);

uint32_t FUN_14041fea0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    uint64_t loopValue9_1 = value151;
    uint32_t loopValue9_2 = 1;
    while (!(loopValue9_1 == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x18);
        loopValue9_2 = 1;
        const uint64_t callResult461 = FUN_1400989a0(value371);
        if (!(static_cast<uint8_t>(callResult461) == 0)) {
            *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(loopValue9_2);
            loopValue9_2 = 0;
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x10);
        loopValue9_1 = value601;
        if (loopValue9_2 == 1) {
            continue;
        } else {
            return loopValue9_2;
        }
    }
    return loopValue9_2;
}
}   // namespace f4m_14041fea0

// @f4 0x14041ff00
namespace f4m_14041ff00 {
enum ENUM_FORM_ID
{
    kNONE = 0,
    kKYWD = 4,
    kCMPO = 8,
};

class TESObject;
class BGSKeyword;
class BGSComponent;
class TESBoundObject;
class BaseFormComponent;

template <class T>
class BSScrapArray;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40();
    virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45();
    virtual bool IsBoundObject() const;      // slot 46

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    char pad08[0x1a - 0x08];
    unsigned char cFormType;                 // +1A
};

BaseFormComponent* FUN_140154b60(TESForm* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent

class TESContainer
{
public:
    int GetObjectCount(const TESObject* apObject) const;
};

class BGSInventoryList
{
public:
    unsigned int GetCount(const TESBoundObject* apObject) const;
};

class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abUnk, BSScrapArray<TESForm*>* apFoundItems) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abUnk) const;

    char pad00[0xe0];
    TESForm* pObjectReference;               // +E0 (data.pObjectReference)
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;        // +F8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator {
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// The lambda's captures (all by reference)
struct CountItemsInListFunctor
{
    __forceinline void operator()(TESForm* apForm) const
    {
        if (apForm->GetFormType() == kKYWD)
        {
            ruiCount += rRef.GetKeywordItemCount(reinterpret_cast<BGSKeyword*>(apForm), kNONE, false, 0);
        }
        else if (apForm->GetFormType() == kCMPO)
        {
            ruiCount += rRef.GetComponentItemCount(reinterpret_cast<BGSComponent*>(apForm), rbFlag);
        }
        else if (apForm->IsBoundObject())
        {
            unsigned int uiItemCount = 0;
            if (rRef.pInventoryList)
            {
                uiItemCount = rRef.pInventoryList->GetCount(reinterpret_cast<TESBoundObject*>(apForm));
            }
            else if (rRef.pObjectReference)
            {
                const TESContainer* pContainer = reinterpret_cast<TESContainer*>(FUN_140154b60(rRef.pObjectReference, 'TNCC'));
                if (pContainer)
                    uiItemCount = pContainer->GetObjectCount(reinterpret_cast<TESObject*>(apForm));
            }
            ruiCount += uiItemCount;
        }
    }

    unsigned int& ruiCount;
    TESObjectREFR& rRef;
    bool& rbFlag;
};

class BGSListForm
{
public:
    char pad00[0x20];
    BSTArray<TESForm*> ArrayOfForms;         // +20
};

// src: BGSListForm::ForEachInList<lambda> (PC_PDB_2019 0x14041ff00)
void FUN_14041ff00(BGSListForm* apList, const CountItemsInListFunctor& arFunc)
{
    for (TESForm* pForm : apList->ArrayOfForms)
        arFunc(pForm);
}
}   // namespace f4m_14041ff00
