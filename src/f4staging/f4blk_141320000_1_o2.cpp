// src/f4staging/f4blk_141320000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141321100
namespace f4m_141321100 {
char* FUN_1426ff5d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141321100(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* result2 = FUN_1426ff5d0(value1);
    char* result3 = FUN_1426ff5d0((arg1 + 0x8));
    char* value4 = *reinterpret_cast<char**>(result2);
    char* value5 = *reinterpret_cast<char**>(result3);
    char* value6 = *reinterpret_cast<char**>(arg0);
    bool value7 = value5 == value4;
    *reinterpret_cast<uint8_t*>(value6) = value7;
    char* value8 = *reinterpret_cast<char**>(arg0);
    uint8_t value9 = *reinterpret_cast<uint8_t*>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace f4m_141321100

// @f4 0x141321170
namespace f4m_141321170 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    unsigned char stateBeforePriorityQueue[0x200];

    ResourcePriorityQueue* PriorityQueue()
    {
        return reinterpret_cast<ResourcePriorityQueue*>(stateBeforePriorityQueue + sizeof(stateBeforePriorityQueue));
    }
};

extern ResourceManager* DAT_1438ccfd0;
void FUN_140006a20(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool FUN_141321170(Resource* const& entry) const;
};

bool SetResourcePriority::FUN_141321170(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        FUN_140006a20(DAT_1438ccfd0->PriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141321170

// @f4 0x1413211f0
namespace f4m_1413211f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1413211f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413211f0

// @f4 0x141321280
namespace f4m_141321280 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141321280 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141321280 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141321280* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141321280* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141321280(void* context, Entry141321280** item)
{
    EntryManager141321280* manager = DAT_1438ccfd0;
    Entry141321280* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141321280

// @f4 0x1413212d0
namespace f4m_1413212d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413212d0(ManagedObject* const& object)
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
}   // namespace f4m_1413212d0

// @f4 0x141321350
namespace f4m_141321350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141321350(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141321350

// @f4 0x141321370
namespace f4m_141321370 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_141321370(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141321370

// @f4 0x1413213c0
namespace f4m_1413213c0 {
// One pending object bind: the script object plus its bound script info.  // src: PDB 1.10.155
struct MergedBoundScript
{
    char pad[16];
};

// A queued object bind.  // src: PDB 1.10.155
struct QueuedObject
{
    void* kCreatedObject;           // src: PDB 1.10.155
    MergedBoundScript kBoundInfo;   // src: PDB 1.10.155
};

// Small array that keeps one element inline and moves to the heap from two on.  // src: PDB 1.10.155
struct QueuedObjectArray
{
    unsigned int uiSize;   // src: PDB 1.10.155
    union
    {
        QueuedObject* pExternalStorage;   // src: PDB 1.10.155
        QueuedObject local;
    };
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_1413237a0(void* pItem, const void* arItemInitializer1, const void* arItemInitializer2);
void* FUN_141b0efd0(void* aBuffer, size_t uiSize, void* pArg, unsigned char aFlag);
void FUN_141b0f2e0(void* aBuffer, void* pBlock, unsigned char aFlag);
void FUN_141b0f450(void* aBuffer, void* pState);

// Appends one element, growing the storage when a second element arrives.
// QueuedObjectArray::Add  // src: PDB 1.10.155
void FUN_1413213c0(QueuedObjectArray* array, const void* arItemInitializer1, const void* arItemInitializer2)
{
    unsigned int uiSize = array->uiSize;
    if (uiSize == 0)
    {
        QueuedObject* pLocal = &array->local;
        if (pLocal != nullptr)
            FUN_1413237a0(pLocal, arItemInitializer1, arItemInitializer2);
        array->uiSize = 1;
        return;
    }

    size_t uiNewSize = uiSize + 1;
    array->uiSize = (unsigned int)uiNewSize;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    size_t uiByteSize = uiNewSize * sizeof(QueuedObject);
    QueuedObject* pNew = (QueuedObject*)FUN_141b0efd0(DAT_1438cc980, uiByteSize, nullptr, false);
    if (uiSize == 1)
    {
        memcpy_s(pNew, uiByteSize, &array->local, sizeof(QueuedObject));
    }
    else
    {
        memcpy_s(pNew, uiByteSize, array->pExternalStorage, (size_t)uiSize * sizeof(QueuedObject));
        QueuedObject* pExternalStorage = array->pExternalStorage;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pExternalStorage, false);
    }

    QueuedObject* pItem = &pNew[uiSize];
    if (pItem != nullptr)
        FUN_1413237a0(pItem, arItemInitializer1, arItemInitializer2);
    array->pExternalStorage = pNew;
}
}   // namespace f4m_1413213c0

// @f4 0x141321510
namespace f4m_141321510 {
// src: PC_PDB_2019 0x141321510

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject {
    unsigned char pad[8];
    ~QueuedObject();
};
}
}

typedef GameScript::ObjectBindPolicy::QueuedObject QueuedObject;

template <class T>
class BSTSmallSharedArray {
public:
    unsigned int m_count;
    unsigned char _pad0[4];
    T m_elem;
    unsigned char _pad1[0x10];

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& other);
};

static inline void releaseValue(BSTSmallSharedArray<QueuedObject>* p)
{
    if (p->m_count == 1)
        p->m_elem.~QueuedObject();
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage { K key; V value; };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor {
        mapped_type* m_pDest;
        bool operator()(const entry_type& e) {
            *m_pDest = e.value;
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
        bool bRemoved = false;
        if (apTable) {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == arKey && arFunctor(*pEntry)) {
                        bRemoved = true;
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                        } else {
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    } else {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSTSmallSharedArray<QueuedObject>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
    8
> ObjectBindTraits;

typedef BSTScatterTableKernel<ObjectBindTraits> ObjectBindKernel;

template bool ObjectBindKernel::ConditionalRemoveAt<ObjectBindKernel::AlwaysMatchExtractValueFunctor>(
    BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned __int64 const&,
    ObjectBindKernel::AlwaysMatchExtractValueFunctor&
);
}   // namespace f4m_141321510

// @f4 0x141321670
namespace f4m_141321670 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141321670(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141321670

// @f4 0x1413216c0
namespace f4m_1413216c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1413216c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1413216c0

// @f4 0x141321710
namespace f4m_141321710 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue_141321710 { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is FUN_141320500
struct Functor_141321710
{
    BSContainer::ForEachResult FUN_141320500(SimpleValue_141321710& value) const;
};

struct BSScrapArrayAllocator_141321710
{
    void* allocator;                 // 0x00
    SimpleValue_141321710* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array_141321710 : BSScrapArrayAllocator_141321710, BSTArrayBase
{
    SimpleValue_141321710* begin() { return size == 0 ? 0 : data; }
    SimpleValue_141321710* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor_141321710& functor);
};

// src: PC_PDB_2019 0x141321710
BSContainer::ForEachResult Array_141321710::ForEach(const Functor_141321710& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue_141321710* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.FUN_141320500(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_141321710

// @f4 0x141321790
namespace f4m_141321790 {
struct Elem_141321790
{
    char pad00[8];
    uint64_t key;               // 0x08
    char pad10[8];
};

struct Pad_141321790
{
    uint64_t value;
};

struct SmallArray_141321790
{
    uint32_t size;              // 0x00
    char pad04[4];
    Elem_141321790* external;   // 0x08 (inline storage starts here when size <= 1)

    Elem_141321790* data() { return size > 1 ? external : (Elem_141321790*)&external; }

    int FUN_141321790(void* visitor);
};

struct Visitor_141321790
{
    bool* out;                  // 0x00
    void* key;                  // 0x08
};

uint64_t* FUN_1426ff5d0(void* p) throw();

int SmallArray_141321790::FUN_141321790(void* visitorPtr)
{
    Visitor_141321790* visitor = (Visitor_141321790*)visitorPtr;
    Elem_141321790* base = data();
    int result = 1;
    for (uint32_t i = 0; i < size && result == 1; ++i)
    {
        uint64_t* wanted = FUN_1426ff5d0(visitor->key);
        uint64_t* actual = FUN_1426ff5d0(&base[i].key);
        *visitor->out = *actual == *wanted;
        result = *visitor->out == 0;
    }
    return result;
}
}   // namespace f4m_141321790

// @f4 0x141321870
namespace f4m_141321870 {
class Node;

extern "C" void FUN_14131bee0(void* object, Node* element);

class NodeArray
{
public:
    uint32_t FUN_141321870(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::FUN_141321870(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        FUN_14131bee0(*(void**)target, *current);
    return 1;
}
}   // namespace f4m_141321870

// @f4 0x1413218d0
namespace f4m_1413218d0 {
namespace GameScript {
struct ObjectBindPolicy { void InitScripts(uint64_t a_uiKey); };
struct InitQueuedObjects {
    ObjectBindPolicy& rObjBindPolicy;
    void operator()(uint64_t key) const { rObjBindPolicy.InitScripts(key); }
};
}

struct ScatterEntry { uint64_t key; uint64_t value; };
struct SetBase {
    char pad00[0xc];
    uint32_t count;
    char pad10[0x18];
    ScatterEntry* entries;
};

// src: PC_PDB_2019 0x1413218d0
void FUN_1413218d0(SetBase const* _this, GameScript::InitQueuedObjects& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->entries) {
        p = _this->entries;
        end1 = _this->entries + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->value != 0) { done = true; break; }
            ++p;
        } while (!done);
    }
    ScatterEntry* end2 = _this->entries ? _this->entries + _this->count : 0;
    if (p != end2) {
        do {
            arFunctor(p->key);
            do { ++p; } while (p < end1 && p->value == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_1413218d0

// @f4 0x141321970
namespace f4m_141321970 {
struct BGSBaseAlias;
struct ObjectBindPolicy;

struct ObjectHandlePolicy {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

void FUN_1426e39a0(ObjectBindPolicy* apPolicy, uint64_t auiHandle);

struct RemoveDiskLoadedAliasFunctor {
    ObjectBindPolicy* pBindPolicy;
    ObjectHandlePolicy* pHandlePolicy;
};

struct AliasArray {
    BGSBaseAlias** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;

    BGSBaseAlias** begin() const {
        return uiSize == 0 ? 0 : pData;
    }

    BGSBaseAlias** end() const {
        return uiSize == 0 ? 0 : pData + uiSize;
    }

    int32_t FUN_141321970(RemoveDiskLoadedAliasFunctor& arFunctor);
};

int32_t AliasArray::FUN_141321970(RemoveDiskLoadedAliasFunctor& arFunctor) {
    BGSBaseAlias** pCur = begin();
    BGSBaseAlias** pEnd = end();
    for (; pCur != pEnd; ++pCur) {
        BGSBaseAlias* pAlias = *pCur;
        if (pAlias) {
            uint64_t uiHandle = arFunctor.pHandlePolicy->GetHandleForObject(0xa0, pAlias);
            FUN_1426e39a0(arFunctor.pBindPolicy, uiHandle);
        }
    }
    return 1;
}
}   // namespace f4m_141321970

// @f4 0x1413219f0
namespace f4m_1413219f0 {
struct Item_1413219f0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ItemList_1413219f0 {
    uint32_t count;
    uint8_t unk04[4];
    union {
        Item_1413219f0* items;
        Item_1413219f0 inlineItem;
    };
};

struct Callback_1413219f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void invoke(void* context, Item_1413219f0* item, void** values, bool flag) = 0;
};

struct Target_1413219f0 {
    void* unk00;
    Callback_1413219f0* unk08;
};

// src: PC_PDB_2019 0x1413219f0
int FUN_1413219f0(ItemList_1413219f0* list, Target_1413219f0* target)
{
    uint32_t count = list->count;
    Item_1413219f0* items;
    if (count > 1)
        items = list->items;
    else
        items = &list->inlineItem;

    for (uint32_t index = 0; index < list->count; ++index) {
        Item_1413219f0* item = &items[index];
        if (item->unk00 != 0) {
            void** values = &item->unk08;
            if (values[0] != 0 || values[1] != 0)
                target->unk08->invoke(target->unk00, item, values, false);
        }
    }
    return 1;
}
}   // namespace f4m_1413219f0

// @f4 0x141321aa0
namespace f4m_141321aa0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6431ab121f50d37dcf41edb9deea62fc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141321aa0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6431ab121f50d37dcf41edb9deea62fc_: the work done on each property (its type has no name in C++).
struct Work6431ab12 {
    // _lambda_6431ab121f50d37dcf41edb9deea62fc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_141320a90(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return FUN_141320a90(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::FUN_141321aa0<Work6431ab12>(Work6431ab12& functor)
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
}   // namespace f4m_141321aa0

// @f4 0x141321b40
namespace f4m_141321b40 {
extern void FUN_14131bee0(void* apPolicy, uint64_t auiHandle);

namespace {

struct ScatterEntry {
    uint64_t uiKey;
    ScatterEntry* pNext;
};

struct ScatterIterator {
    ScatterEntry* pCurrent;
    ScatterEntry* pEnd;

    ScatterIterator() : pCurrent(0), pEnd(0) {}

    void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
        pCurrent = apFirst;
        pEnd = apLast;
        bool bFound = false;
        while (!bFound && pCurrent < pEnd) {
            if (pCurrent->pNext) {
                bFound = true;
            } else {
                ++pCurrent;
            }
        }
    }

    void Advance() {
        do {
            ++pCurrent;
        } while (pCurrent < pEnd && pCurrent->pNext == 0);
    }
};

struct InitQueuedObjectsFunctor {
    void* pPolicy;

    void operator()(uint64_t auiHandle) const {
        FUN_14131bee0(pPolicy, auiHandle);
    }
};

struct SetForEachShimFunctor {
    InitQueuedObjectsFunctor* pInner;
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t uiPad08[3];
    ScatterEntry* pEntries;

    ScatterIterator Begin() const {
        ScatterIterator kIter;
        if (pEntries) {
            kIter.Start(pEntries, pEntries + uiCapacity);
        }
        return kIter;
    }

    ScatterEntry* End() const {
        return pEntries ? pEntries + uiCapacity : 0;
    }
};

}  // namespace

void FUN_141321b40(const ScatterTable* apTable, SetForEachShimFunctor* apFunctor) {
    ScatterIterator kIter;
    if (apTable->pEntries) {
        kIter.Start(apTable->pEntries, apTable->pEntries + apTable->uiCapacity);
    }
    ScatterEntry* pEnd = apTable->pEntries ? apTable->pEntries + apTable->uiCapacity : 0;
    while (kIter.pCurrent != pEnd) {
        (*apFunctor->pInner)(kIter.pCurrent->uiKey);
        kIter.Advance();
    }
}
}   // namespace f4m_141321b40

// @f4 0x141321be0
namespace f4m_141321be0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::ConvertPropertyFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141321be0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Converts each property.  src: modding community (Buffout 4 PDB, name)
struct ConvertPropertyFunctor {
    // ConvertPropertyFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_14131f2f0(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return FUN_14131f2f0(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::FUN_141321be0<GameScript::ConvertPropertyFunctor>(GameScript::ConvertPropertyFunctor& functor)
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
}   // namespace f4m_141321be0

// @f4 0x141321c80
namespace f4m_141321c80 {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

template <class T> class BSTSmallSharedArray { public: unsigned char _pad[0x20]; };

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject { unsigned char _pad[8]; };
struct ResolveObjectListFunctor {
    void* rObjBindPolicy;
    BSContainer::ForEachResult operator()(unsigned __int64, BSTSmallSharedArray<QueuedObject> const&);
};
}
}

struct ScatterEntry {
    unsigned __int64 key;                          // +0x00
    BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> value; // +0x08 .. 0x27
    unsigned __int64 hash;                         // +0x28
};                                                 // 0x30

struct Table {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned char _pad1[0x18];// +0x08..0x1f
    ScatterEntry* pTable;     // +0x20
};

// src: PC_PDB_2019 0x141321c80
void FUN_141321c80(Table const* _this, GameScript::ObjectBindPolicy::ResolveObjectListFunctor& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->hash != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    ScatterEntry* end2 = _this->pTable ? _this->pTable + _this->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = arFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->hash == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_141321c80

// @f4 0x141321d30
namespace f4m_141321d30 {
struct Visitor_141321d30;

struct Elem_141321d30
{
    char pad00[8];
    char payload[0x18];             // 0x08
};

int FUN_14131f2f0(Visitor_141321d30* visitor, Elem_141321d30* elem, void* payload);

struct List_141321d30
{
    char pad00[0x10];
    uint32_t sizeBytes;               // 0x10
    char pad14[4];
    Elem_141321d30 elems[1];          // 0x18

    int FUN_141321d30(Visitor_141321d30* visitor);
};

int List_141321d30::FUN_141321d30(Visitor_141321d30* visitor)
{
    uint32_t count = sizeBytes >> 3;
    int result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
    {
        Elem_141321d30* e = &elems[i];
        result = FUN_14131f2f0(visitor, e, e->payload);
    }
    return result;
}
}   // namespace f4m_141321d30

// @f4 0x141321da0
namespace f4m_141321da0 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_141321da0(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_141321da0

// @f4 0x141321e10
namespace f4m_141321e10 {
// Value stored in the table (32 bytes); assigned through its copy routine.
struct TableValue
{
    uint64_t data[4];
};

void FUN_141323f50(TableValue* dest, const TableValue* source);

struct TableEntry
{
    uint64_t    key;    // 00
    TableValue  value;  // 08
    TableEntry* next;   // 28
};

// Hash table with chained entries (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t    unk00;      // 00
    uint32_t    capacity;   // 04
    uint64_t    unk08;      // 08
    TableEntry* sentinel;   // 10

    bool FUN_141321e10(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const;
};

// Looks up key in its hash chain and copies the value out when found.
bool ScatterTable::FUN_141321e10(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        FUN_141323f50(&value, &found->value);
    return ok;
}
}   // namespace f4m_141321e10

// @f4 0x141321e80
namespace f4m_141321e80 {
struct Heap;
struct ScatterKey {
    const void* name;
    void FUN_141b41e60();
};
struct ScatterValue {
    uint64_t content[3];
    void FUN_1426fd350();
};
struct ScatterEntry;
struct ScatterLink {
    ScatterValue value;
    ScatterEntry* next;
};
struct ScatterEntry {
    ScatterKey key;
    ScatterLink link;
};

void FUN_141b14580(Heap*, ScatterEntry* entries);
typedef void (*EntryCleanup)(ScatterKey* key, ScatterValue* value);

struct ScatterTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    Heap* heap;
    ScatterEntry* entries;

    void FUN_141321e80(EntryCleanup cleanup, bool releaseStorage);
};

void ScatterTable::FUN_141321e80(EntryCleanup cleanup, bool releaseStorage)
{
    ScatterLink* link;
    ScatterEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        if (remaining) {
            link = &entry->link;
            do {
                --remaining;
                if (link->next) {
                    cleanup(&entry->key, &link->value);
                    link->next = 0;
                    link->value.FUN_1426fd350();
                    entry->key.FUN_141b41e60();
                }
                ++entry;
                link = reinterpret_cast<ScatterLink*>(
                    reinterpret_cast<char*>(link) + sizeof(ScatterEntry));
            } while (remaining);
        }
        if (releaseStorage) {
            FUN_141b14580(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSlotHint = capacity;
}
}   // namespace f4m_141321e80

// @f4 0x141321f40
namespace f4m_141321f40 {
struct Variable;

// A script value. src: reasoned name
struct Variable_141321f40
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
};
void FUN_141b41e60(void** string);
void FUN_1426f0960(Variable*);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry_141321f40
{
    void* key;                      // 0x00
    Variable_141321f40 value;       // 0x08
    MapEntry_141321f40* next;       // 0x18
};

// src: reasoned name
struct HashMap_141321f40
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141321f40* buckets;    // 0x20
};

typedef void (*EntryCallback_141321f40)(MapEntry_141321f40* entry, Variable_141321f40* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_141321f40(HashMap_141321f40* map, EntryCallback_141321f40 callback, bool freeBuckets)
{
    MapEntry_141321f40* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    FUN_1426f0960((Variable*)&entry->value);
                    FUN_141b41e60(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141321f40
