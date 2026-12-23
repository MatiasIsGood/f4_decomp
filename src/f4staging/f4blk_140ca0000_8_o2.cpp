// src/f4staging/f4blk_140ca0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140ca8170
namespace f4m_140ca8170 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Form base: the first 58 virtual slots are not used here.
class TESForm
{
public:
    virtual void FormVirtual00();
    virtual void FormVirtual01();
    virtual void FormVirtual02();
    virtual void FormVirtual03();
    virtual void FormVirtual04();
    virtual void FormVirtual05();
    virtual void FormVirtual06();
    virtual void FormVirtual07();
    virtual void FormVirtual08();
    virtual void FormVirtual09();
    virtual void FormVirtual10();
    virtual void FormVirtual11();
    virtual void FormVirtual12();
    virtual void FormVirtual13();
    virtual void FormVirtual14();
    virtual void FormVirtual15();
    virtual void FormVirtual16();
    virtual void FormVirtual17();
    virtual void FormVirtual18();
    virtual void FormVirtual19();
    virtual void FormVirtual20();
    virtual void FormVirtual21();
    virtual void FormVirtual22();
    virtual void FormVirtual23();
    virtual void FormVirtual24();
    virtual void FormVirtual25();
    virtual void FormVirtual26();
    virtual void FormVirtual27();
    virtual void FormVirtual28();
    virtual void FormVirtual29();
    virtual void FormVirtual30();
    virtual void FormVirtual31();
    virtual void FormVirtual32();
    virtual void FormVirtual33();
    virtual void FormVirtual34();
    virtual void FormVirtual35();
    virtual void FormVirtual36();
    virtual void FormVirtual37();
    virtual void FormVirtual38();
    virtual void FormVirtual39();
    virtual void FormVirtual40();
    virtual void FormVirtual41();
    virtual void FormVirtual42();
    virtual void FormVirtual43();
    virtual void FormVirtual44();
    virtual void FormVirtual45();
    virtual void FormVirtual46();
    virtual void FormVirtual47();
    virtual void FormVirtual48();
    virtual void FormVirtual49();
    virtual void FormVirtual50();
    virtual void FormVirtual51();
    virtual void FormVirtual52();
    virtual void FormVirtual53();
    virtual void FormVirtual54();
    virtual void FormVirtual55();
    virtual void FormVirtual56();
    virtual void FormVirtual57();
    virtual void* GetPrimaryKeywordForm();
};

class BGSKeyword : public TESForm
{
};

// Interface that answers whether a keyword is present.
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apCache) const;
};

// Owner whose keyword form sits at +0x50.
struct KeywordOwner
{
    uint8_t pad00[0x50];
    BGSKeywordForm keywordForm;
};

// The closure that records the first keyword the owner has.
struct FindOwnedKeyword
{
    KeywordOwner* pOwner;
    BGSKeyword** ppFound;

    BSContainer::ForEachResult operator()(BGSKeyword* const& rpKeyword) const
    {
        BGSKeyword* pKeyword = rpKeyword;
        if (pKeyword && pKeyword->GetPrimaryKeywordForm() && pOwner->keywordForm.HasKeyword(pKeyword, 0))
            *ppFound = pKeyword;
        return static_cast<BSContainer::ForEachResult>(*ppFound == 0);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ca8170
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSKeyword*, BSTArrayHeapAllocator>::ForEach<FindOwnedKeyword>(const FindOwnedKeyword& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSKeyword* const& rpKeyword : *this)
    {
        eResult = functor(rpKeyword);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ca8170

// @f4 0x140ca8230
namespace f4m_140ca8230 {
struct Cls_140ca8230 {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

struct Item_140ca8230 {
    void* unk00;
    uint32_t unk08;
};

extern "C" int FUN_140ca8230(Cls_140ca8230* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    Item_140ca8230* rdi = reinterpret_cast<Item_140ca8230*>(self->unk30);
    uint8_t* rbp = rbx + 0x200;
    void* r14 = arg;
    if (esi != 0) {
        do {
            void** rcx = *reinterpret_cast<void***>(r14);
            void* rdx = rdi->unk00;
            float xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            void** vtbl = reinterpret_cast<void**>(rcx[0xb]);
            void* obj = reinterpret_cast<uint8_t*>(rcx) + 0x58;
            --esi;
            reinterpret_cast<void(*)(void*, void*, float)>(vtbl[5])(obj, rdx, xmm2);
            rdi = reinterpret_cast<Item_140ca8230*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            if (reinterpret_cast<uint8_t*>(rdi) >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x200);
                if (rbx != nullptr) {
                    rdi = reinterpret_cast<Item_140ca8230*>(rbx);
                    rbp = rbx + 0x200;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace f4m_140ca8230

// @f4 0x140ca8420
namespace f4m_140ca8420 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140ca9a60(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140ca9a60(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140ca8420(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ca8420

// @f4 0x140ca84b0
namespace f4m_140ca84b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca84b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ca84b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ca84b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca84b0 {
    explicit ReadLockGuard140ca84b0(ReadWriteLock140ca84b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca84b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ca84b0* lock;
};

struct Collection140ca84b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca84b0 lock;  // 78

    void FUN_140ca84b0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ca8420(void* items, void* argument) throw();

// Run FUN_140ca8420 on the items under the read lock.
void Collection140ca84b0::FUN_140ca84b0(void* argument)
{
    ReadLockGuard140ca84b0 guard(&lock);
    FUN_140ca8420(items, argument);
}
}   // namespace f4m_140ca84b0

// @f4 0x140ca8500
namespace f4m_140ca8500 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140ca7670(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140ca7670(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140ca8500(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ca8500

// @f4 0x140ca8590
namespace f4m_140ca8590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca8590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ca8590* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ca8590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca8590 {
    explicit ReadLockGuard140ca8590(ReadWriteLock140ca8590* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca8590() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ca8590* lock;
};

struct Collection140ca8590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca8590 lock;  // 78

    void FUN_140ca8590(void* argument);
};
// Work on the items with `argument`.
void FUN_140ca8500(void* items, void* argument) throw();

// Run FUN_140ca8500 on the items under the read lock.
void Collection140ca8590::FUN_140ca8590(void* argument)
{
    ReadLockGuard140ca8590 guard(&lock);
    FUN_140ca8500(items, argument);
}
}   // namespace f4m_140ca8590

// @f4 0x140ca85e0
namespace f4m_140ca85e0 {
// src: PC_PDB_2019 0x140ca85e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

extern "C" void FUN_140ca8d60(void* a, void* b);

bool HasIndexedStackActivity(void const*, unsigned int);

class TBO_InstanceData {
public:
    char pad[0x30];
    void* pair;
};

struct ItemVTable {
    char pad[0x2b8];
    TBO_InstanceData* (*getInst)(void* self);
};

class TESBoundObject {
public:
    ItemVTable* vt;
    char pad[0x12];
    unsigned char type;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stackData;
    TBO_InstanceData* GetInstanceData(unsigned int) const;
};

class Functor {
public:
    void* target;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140ca85e0(BSTArrayT<BGSInventoryItem, BSTArrayHeapAllocator> const* self, Functor const& functor)
{
    BGSInventoryItem* it = self->begin();
    BGSInventoryItem* last = self->end();
    for (; it != last; ++it) {
        if (HasIndexedStackActivity(it, 0)) {
            TESBoundObject* obj = it->object;
            void* target = functor.target;
            if (obj && obj->type == 0x1d) {
                TBO_InstanceData* data = it->GetInstanceData(0);
                if (!data) {
                    data = ((ItemVTable*)obj->vt)->getInst(obj);
                }
                if (data) {
                    FUN_140ca8d60(target, data->pair);
                }
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140ca85e0

// @f4 0x140ca86a0
namespace f4m_140ca86a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca86a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ca86a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ca86a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca86a0 {
    explicit ReadLockGuard140ca86a0(ReadWriteLock140ca86a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca86a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ca86a0* lock;
};

struct Collection140ca86a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca86a0 lock;  // 78

    void FUN_140ca86a0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ca85e0(void* items, void* argument) throw();

// Run FUN_140ca85e0 on the items under the read lock.
void Collection140ca86a0::FUN_140ca86a0(void* argument)
{
    ReadLockGuard140ca86a0 guard(&lock);
    FUN_140ca85e0(items, argument);
}
}   // namespace f4m_140ca86a0

// @f4 0x140ca86f0
namespace f4m_140ca86f0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140ca8870(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140ca86f0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140ca8870(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ca86f0

// @f4 0x140ca8870
namespace f4m_140ca8870 {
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
uint32_t FUN_140ca8870(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140ca8870(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140ca8870

// @f4 0x140ca8940
namespace f4m_140ca8940 {
// src: PC_PDB_2019 (BGSDamageType, a form of type 0xc)
class BGSDamageType : public TESForm
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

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
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// src: PC_PDB_2019 (TESObjectARMO::InstanceData: the damage types with their values at 0x30; other fields assumed)
struct TESObjectARMOInstanceData
{
    char cInstanceData[0x30];
    BSTArray<BSTTuple<BGSDamageType*, unsigned int> >* pDamageTypes;   // 0x30
};

namespace
{
    // src: PC_PDB_2019 (DamageResistanceCollector: sums the values of the damage types; fields assumed)
    struct DamageResistanceCollector
    {
        void operator()(const BGSDamageType* apDamageType, unsigned int auiValue)
        {
            if (apDamageType->cFormType == 0xc)   // a damage type
                fResistance += auiValue;
        }

        void* pUnknown00;
        float fResistance;   // 0x08
    };
}

namespace
{
    // Passes an entry to the caller's functor when it has a damage type and a value.
    template <class F>
    struct DamageTypeVisitor
    {
        explicit DamageTypeVisitor(F& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const BSTTuple<BGSDamageType*, unsigned int>& arEntry)
        {
            BGSDamageType* const pDamageType = arEntry.first;
            const unsigned int uiValue = arEntry.second;
            if (pDamageType && uiValue)
                rFunctor(pDamageType, uiValue);
            return BSContainer::Continue;
        }

        F& rFunctor;
    };
}

// TESObjectARMO::InstanceData::ForEachDamageType<DamageResistanceCollector> (the instance data is its first
// parameter): passes each damage type that has a value to the functor.
// src: PC_PDB_2019 0x140ca8940
void FUN_140ca8940(const TESObjectARMOInstanceData* apInstanceData, DamageResistanceCollector& arFunc)
{
    if (apInstanceData->pDamageTypes)
    {
        DamageTypeVisitor<DamageResistanceCollector> kVisitor(arFunc);
        apInstanceData->pDamageTypes->ForEach(kVisitor);
    }
}
}   // namespace f4m_140ca8940

// @f4 0x140ca89b0
namespace f4m_140ca89b0 {
struct Obj {
    char m_pad_0[0x30];
    void* m_v;
};

extern "C" void FUN_140ca8d60(unsigned __int64, void*);
void FUN_140ca89b0(Obj* self, unsigned __int64 a) { FUN_140ca8d60(a, self->m_v); }
}   // namespace f4m_140ca89b0

// @f4 0x140ca89c0
namespace f4m_140ca89c0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140ca89c0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140ca89c0* lock) throw();
void FUN_141b10bf0(EntryLock140ca89c0* lock) throw();

struct ReadLockGuard140ca89c0 {
    EntryLock140ca89c0* lock;
    ReadLockGuard140ca89c0(EntryLock140ca89c0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca89c0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140ca89c0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140ca89c0 {
    uint8_t unk00[0x58];
    Entry140ca89c0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140ca89c0 lock;

    inline Entry140ca89c0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca89c0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140ca89c0 {
    uint8_t unk00[0xf8];
    EntryList140ca89c0* list;
};

struct EntryVisitor140ca89c0;

bool FUN_1401a6c20(Entry140ca89c0* entry, void* filter) throw();
uint32_t FUN_140ca9a60(EntryVisitor140ca89c0* visitor, Entry140ca89c0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140ca89c0(EntryOwner140ca89c0* owner, EntryVisitor140ca89c0* visitor)
{
    EntryList140ca89c0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140ca89c0 guard(&list->lock);
    struct { Entry140ca89c0* p; } it;
    it.p = list->Begin();
    Entry140ca89c0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140ca9a60(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140ca89c0

// @f4 0x140ca8a70
namespace f4m_140ca8a70 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_140ca85e0(void* self, void* param);
extern "C" void FUN_141b10bf0(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140ca8a70(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        FUN_141b10930(rbx);
        FUN_140ca85e0((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            FUN_141b10bf0(rbx);
        }
    }
}
}   // namespace f4m_140ca8a70

// @f4 0x140ca8ac0
namespace f4m_140ca8ac0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140ca8ac0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140ca8ac0* lock) throw();
void FUN_141b10bf0(EntryLock140ca8ac0* lock) throw();

struct ReadLockGuard140ca8ac0 {
    EntryLock140ca8ac0* lock;
    ReadLockGuard140ca8ac0(EntryLock140ca8ac0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca8ac0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140ca8ac0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140ca8ac0 {
    uint8_t unk00[0x58];
    Entry140ca8ac0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140ca8ac0 lock;

    inline Entry140ca8ac0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca8ac0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140ca8ac0 {
    uint8_t unk00[0xf8];
    EntryList140ca8ac0* list;
};

struct EntryVisitor140ca8ac0;

bool FUN_1401a6c20(Entry140ca8ac0* entry, void* filter) throw();
uint32_t FUN_140ca7670(EntryVisitor140ca8ac0* visitor, Entry140ca8ac0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140ca8ac0(EntryOwner140ca8ac0* owner, EntryVisitor140ca8ac0* visitor)
{
    EntryList140ca8ac0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140ca8ac0 guard(&list->lock);
    struct { Entry140ca8ac0* p; } it;
    it.p = list->Begin();
    Entry140ca8ac0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140ca7670(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140ca8ac0

// @f4 0x140ca8c40
namespace f4m_140ca8c40 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140ca8b70(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140ca8c40(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140ca8b70(process, 0x2b, &slot);
}
}   // namespace f4m_140ca8c40

// @f4 0x140ca8c60
namespace f4m_140ca8c60 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140ca7450(void* context, void* item);

void FUN_140ca8c60(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140ca7450(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140ca8c60

// @f4 0x140ca8d60
namespace f4m_140ca8d60 {
extern "C" int FUN_140ca9b80(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140ca8d60(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140ca9b80(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140ca8d60

// @f4 0x140ca8dd0
namespace f4m_140ca8dd0 {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner_140ca8dd0
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal_140ca8dd0
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray_140ca8dd0
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda_140ca8dd0
{
    Owner_140ca8dd0* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void FUN_140ca8dd0(const Lambda_140ca8dd0& arFunc, const PairArray_140ca8dd0<SharedVal_140ca8dd0>* apArray)
{
    if (apArray)
    {
        for (SharedVal_140ca8dd0* it = apArray->begin(), *last = apArray->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace f4m_140ca8dd0

// @f4 0x140ca8e90
namespace f4m_140ca8e90 {
// src: PC_PDB_2019 0x140ca8e90
struct PairVal { void* form; uint32_t value; };
template <class T, class Alloc> struct BSTArray { T* data; uint64_t _pad; uint32_t size; };
struct Lambda { void* p0; void* p8; };
struct FormHeader { char _pad[0x1a]; unsigned char formType; };
extern "C" { extern const float DAT_142c48d60; extern const float DAT_142c4b1f0; }
struct Range { PairVal* it; PairVal* end; };

// The target's indirect call takes four arguments: this(+0x58), 1, the form
// pointer, and the scaled value -- form lands in r8 and the float in xmm3.
void FUN_140ca8e90(Lambda const& arFunc, BSTArray<PairVal, BSTArrayHeapAllocator> const* apPairs)
{
    if (!apPairs) return;
    Range r; r.end = 0; r.it = r.end;
    if (apPairs->size) { r.it = apPairs->data; r.end = r.it + apPairs->size; }
    PairVal* it = r.it; PairVal* end = r.end;
    if (it != end) {
        float f0 = DAT_142c48d60; float f1 = DAT_142c4b1f0;
        do {
            void* form = it->form;
            uint32_t value = it->value;
            if (form && ((FormHeader*)form)->formType == 0x62 && value)
            {
                bool flag = *(unsigned char*)arFunc.p8 != 0;
                float factor = flag ? f0 : f1;
                void* obj = arFunc.p0;
                void** vtable = *(void***)((char*)obj + 0x58);
                float scaled = (float)value * factor;
                ((void (__fastcall *)(void*, int, void*, float))vtable[6])((char*)obj + 0x58, 1, form, scaled);
            }
            it = it + 1;
        } while (it != end);
    }
}
}   // namespace f4m_140ca8e90

// @f4 0x140ca8f50
namespace f4m_140ca8f50 {
// An empty tag object.
struct Tag140ca8f50 {
};
void FUN_140ca8870(void* a, const Tag140ca8f50& tag, void* b);

void FUN_140ca8f50(void* a, void* b)
{
    FUN_140ca8870(a, Tag140ca8f50(), b);
}
}   // namespace f4m_140ca8f50

// @f4 0x140ca8fc0
namespace f4m_140ca8fc0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140ca8fc0(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140ca8fc0
