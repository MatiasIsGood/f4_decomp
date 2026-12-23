// src/f4staging/f4blk_140a90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140a98030
namespace f4m_140a98030 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int hInvHandle;
    unsigned short usStackIndexA[4];
    unsigned char remainder[20];
};
class InventoryUserUIUtils {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sorterState[152];
        bool sortByCategory;
    };
};


// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}
template <class T, class F, class A, class V> unsigned int FindFirstGreaterEqualSorted(const BSTArray<T,A>&, const V&, const F&);

// src: PC_PDB_2019 0x140a98030
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, InventoryUserUIUtils::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const InventoryUserUIUtils::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace f4m_140a98030

// @f4 0x140a980e0
namespace f4m_140a980e0 {
class InventoryUserUIInterfaceEntry {
public:
    uint64_t hInvHandle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

namespace InventoryUserUIUtils {
class ItemSorter {
public:
    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 0x140a980e0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    int iFoundIndex = -1;
    unsigned int uiResult;
    if (arArray.size == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFoundIndex == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                iFoundIndex = iMid;
                arbFoundExact = true;
            }
        }
        if (iFoundIndex != -1) {
            uiResult = static_cast<unsigned int>(iFoundIndex);
        } else {
            uiResult = static_cast<unsigned int>(iLow);
        }
    }
    return uiResult;
}

template unsigned int FindFirstGreaterEqualSorted<
    InventoryUserUIInterfaceEntry,
    InventoryUserUIUtils::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const InventoryUserUIUtils::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace f4m_140a980e0

// @f4 0x140a98190
namespace f4m_140a98190 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140a96230(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140a98190(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140a96230(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a98190

// @f4 0x140a98200
namespace f4m_140a98200 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140a98190(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140a98200(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140a98190(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a98200

// @f4 0x140a98250
namespace f4m_140a98250 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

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
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace
{
    // Finds the power armor battery stack with the most charge.  src: PC_PDB_2019 (HealthiestBatteryCollector; layout
    // from its use: the current item at 0x10, the best charge at 0x18, the stack index at 0x1c)
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const BGSInventoryItem* pBestItem;
        unsigned int uiBestStackID;
        unsigned int uiPad0C;
        const BGSInventoryItem* pCurrItem;
        float fBestHealth;
        unsigned int uiStackID;
    };
}

extern const float DAT_14372a848;   // the full battery charge (100)

BSContainer::ForEachResult FUN_140a98c50(const BGSInventoryItem& arItem, HealthiestBatteryCollector& arFunctor);   // BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>

// Visits the item's stacks; stops once a full battery was found.
inline BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    FUN_140a98c50(arItem, *this);
    if (fBestHealth < DAT_14372a848)
        return BSContainer::Continue;
    return BSContainer::Stop;
}

// BSTArray<BGSInventoryItem>::ForEach<HealthiestBatteryCollector>: visits the items until the functor stops.
// src: PC_PDB_2019 0x140a98250
BSContainer::ForEachResult FUN_140a98250(const BSTArray<BGSInventoryItem>& arItems, HealthiestBatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a98250

// @f4 0x140a982d0
namespace f4m_140a982d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140a98250(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140a982d0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140a98250(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a982d0

// @f4 0x140a98320
namespace f4m_140a98320 {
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

uint32_t FUN_140a96230(void* owner, Target* target);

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
        result = FUN_140a96230(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140a98320(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140a98320

// @f4 0x140a983b0
namespace f4m_140a983b0 {
namespace BSContainer {enum ForEachResult{kStop,kContinue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;};
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
namespace {
class HealthiestBatteryCollector {
public:TESBoundObject* pBestObj;unsigned int uiBestStackID;const BGSInventoryItem* pCurrItem;float fBestHealth;unsigned int uiStackID;
};
}
// BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>, whose name is not yet bound.
BSContainer::ForEachResult FUN_140a98c50(const BGSInventoryItem*,HealthiestBatteryCollector&);
extern float DAT_14372a848;
struct ItemBatteryVisitor {
 mutable HealthiestBatteryCollector collector;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  collector.pCurrItem=&item;collector.uiStackID=0;
  FUN_140a98c50(&item,collector);
  return static_cast<BSContainer::ForEachResult>(DAT_14372a848>collector.fBestHealth);
 }
};
struct ContainerBatteryVisitor {
 BGSInventoryItem& item;ItemBatteryVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140a983b0
// src: reasoned name for the container battery visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerBatteryVisitor>(const ContainerBatteryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140a983b0

// @f4 0x140a98470
namespace f4m_140a98470 {
// FUN_140a98470: ExtraDataList::ForEachDroppedItem<lambda>  // src: PC_PDB_2019 0x140a98470

struct TESObjectREFR;

struct DropItemHandle
{
    unsigned int iBits;
};

typedef BSSimpleList<DropItemHandle> DroppedItemList;

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct DropItemFunc
{
    void* arContainer;
    bool* addedTempItem;
};

// BSHandleRefObject subobject of TESObjectREFR. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Layout of TESObjectREFR for the fields this walk touches. // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad0[0x10];
    unsigned int iFormFlags; // +0x10
    char pad1[0x0c];
    BSHandleRefObject handleRefObject; // +0x20
    char pad2[0xb0];
    void* dataObjectReference; // +0xe0
    char pad3[0x18];
    void* extraListPtr; // +0x100
};

struct BGSInventoryItem
{
    char itemData[0x10];
};

extern "C" {
DroppedItemList* FUN_14008cc40(void* extraDataList);
__declspec(noalias) void FUN_14000ab60(unsigned int* handle, BSPointerHandleSmartPointer* out);
bool FUN_14008d110(TESObjectREFR* object);
void FUN_1401a5db0(void* item, void* form, void* extraList, unsigned int count);
void FUN_1403fb9f0(void* container, void* item);
void FUN_1401a5f50(void* item);
void FUN_1400b4c40(void* list, void* unused1, void* unused2);
void FUN_141b0f450(void* cbuffer, unsigned int* fence);
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool useTempAllocator);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_140a98470(void* thisPtr, const DropItemFunc* arFunc)
{
    DroppedItemList* dropped = FUN_14008cc40(thisPtr);
    if (dropped != nullptr)
    {
        DropItemHandle href;
        BSPointerHandleSmartPointer spref;
        while (dropped != nullptr)
        {
            if (dropped->m_item.iBits == 0)
                break;

            href.iBits = dropped->m_item.iBits;
            spref.m_pObject = nullptr;
            FUN_14000ab60(&href.iBits, &spref);
            TESObjectREFR* object = spref.m_pObject;
            if (object != nullptr)
            {
                if (FUN_14008d110(object))
                {
                    unsigned int formFlags = object->iFormFlags;
                    unsigned char batteryFlag = (unsigned char)((formFlags >> 11) & 1);
                    unsigned char questFlag = (unsigned char)((formFlags >> 5) & 1);
                    if (batteryFlag == 0 && questFlag == 0)
                    {
                        BGSInventoryItem item;
                        FUN_1401a5db0(&item, object->dataObjectReference, object->extraListPtr, 1);
                        FUN_1403fb9f0(arFunc->arContainer, &item);
                        *arFunc->addedTempItem = true;
                        FUN_1401a5f50(&item);
                    }
                }

                dropped = dropped->m_pkNext;
                BSHandleRefObject* refObject = &object->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
            else
            {
                DroppedItemList* next = dropped->m_pkNext;
                if (next != nullptr)
                {
                    dropped->m_pkNext = next->m_pkNext;
                    dropped->m_item.iBits = next->m_item.iBits;
                    next->m_pkNext = nullptr;
                    FUN_1400b4c40(next, nullptr, nullptr);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, next, false);
                }
                else
                {
                    dropped->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140a98470

// @f4 0x140a985c0
namespace f4m_140a985c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140a985c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BGSInventoryInterface.  src: f4decomp_symbols.json (BGSInventoryInterface::IsValidHandle)
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const uint32_t& handle);
};

// A BSTSmallArray<unsigned short, 4>: the capacity with a "local storage" flag in the top bit, then the items.
struct Unknown140a985c0StackIndexArray {
    uint32_t capacityAndFlag;
    union {
        uint16_t* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};

// InventoryUserUIInterfaceEntry: an inventory handle and the indices of its stacks.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry (layout)
struct Unknown140a985c0Entry {
    uint32_t hInvHandle;
    Unknown140a985c0StackIndexArray usStackIndexA;
};

// A BSScrapArray<const InventoryUserUIInterfaceEntry*>.
class Unknown140a985c0EntryList : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown140a985c0Entry* const& item)
    {
        Unknown140a985c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const Unknown140a985c0Entry*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<const Unknown140a985c0Entry**>(pBuffer) + index) const Unknown140a985c0Entry*(item);
    }
};

// The lambda's capture: the list, by reference.
struct Unknown140a985c0Lambda {
    Unknown140a985c0EntryList& entries;
};

// A position in the array.
class Unknown140a985c0Iterator {
public:
    explicit Unknown140a985c0Iterator(Unknown140a985c0Entry* item) : item(item) {}
    Unknown140a985c0Entry& operator*() const { return *item; }
    Unknown140a985c0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a985c0Iterator& other) const { return item != other.item; }

    Unknown140a985c0Entry* item;
};

// A BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>.
class Unknown140a985c0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140a985c0Iterator begin()
    {
        Unknown140a985c0Entry* first = nullptr;
        if (size) {
            first = static_cast<Unknown140a985c0Entry*>(data);
        }
        return Unknown140a985c0Iterator(first);
    }
    Unknown140a985c0Iterator end()
    {
        Unknown140a985c0Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140a985c0Entry*>(data) + size;
        }
        return Unknown140a985c0Iterator(last);
    }
};

// A BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>.
class Unknown140a985c0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// BSTEventSource<InvInterfaceStateChangeEvent>: its lock, sinks, pending sinks and notification depth.
struct Unknown140a985c0EventSource {
    BSSpinLock lock;
    Unknown140a985c0SinkArray sinks;
    Unknown140a985c0SinkArray pendingRegisters;
    Unknown140a985c0SinkArray pendingUnregisters;
    int8_t notifying;
};

// InventoryUserUIInterface.  src: PC_PDB_2019 InventoryUserUIInterface (layout)
class InventoryUserUIInterface {
public:
    // InventoryUserUIInterface::ForEachEntry<lambda>  src: PC_PDB_2019 0x140a985c0
    void FUN_140a985c0(Unknown140a985c0Lambda& arForEachFunc);

    Unknown140a985c0EventSource eventSource;
    uint32_t hInventoryRef;
    Unknown140a985c0Array StackedEntriesA;
    bool bEntriesInvalid;
};

// Collects every entry with a valid handle, stopping when the entries become invalid.
void InventoryUserUIInterface::FUN_140a985c0(Unknown140a985c0Lambda& arForEachFunc)
{
    for (auto& entry : StackedEntriesA) {
        if (bEntriesInvalid) {
            break;
        }
        if (BGSInventoryInterface::IsValidHandle(entry.hInvHandle)) {
            arForEachFunc.entries.Add(&entry);
        }
    }
}
}   // namespace f4m_140a985c0

// @f4 0x140a98690
namespace f4m_140a98690 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* FUN_1401a3650(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void FUN_140a98af0(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

};

void FUN_140a98690(const InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
    const BGSInventoryItem* item = FUN_1401a3650(DAT_1458d4980, self->hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &self->hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        FUN_140a98af0(item, functor);
    }
}
}   // namespace f4m_140a98690

// @f4 0x140a98700
namespace f4m_140a98700 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* FUN_1401a3650(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void FUN_140a98ba0(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

    void ForEachEntryStack(const void* arFunctor) const;
};

// src: PC_PDB_2019 0x140a98700
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const void* arFunctor) const
{
    const BGSInventoryItem* item = FUN_1401a3650(DAT_1458d4980, hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        FUN_140a98ba0(item, functor);
    }
}
}   // namespace f4m_140a98700

// @f4 0x140a98af0
namespace f4m_140a98af0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140a95a50(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140a98af0(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140a95a50(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140a98af0

// @f4 0x140a98ba0
namespace f4m_140a98ba0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140a959a0(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140a98ba0(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140a959a0(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140a98ba0

// @f4 0x140a98cf0
namespace f4m_140a98cf0 {
extern unsigned char DAT_145a65b50[];
extern void* DAT_145a65b08;
void* FUN_140a9b970(void*, void*);

void FUN_140a98cf0(void* apArg1)
{
    if (DAT_145a65b08 == 0)
    {
        DAT_145a65b08 = FUN_140a9b970(DAT_145a65b50, apArg1);
    }
}
}   // namespace f4m_140a98cf0

// @f4 0x140a98d20
namespace f4m_140a98d20 {
extern unsigned char DAT_145a65ca0[];
extern void* DAT_145a65b20;
void* FUN_140a9ba20(void*, void*);

void FUN_140a98d20(void* apArg1)
{
    if (DAT_145a65b20 == 0)
    {
        DAT_145a65b20 = FUN_140a9ba20(DAT_145a65ca0, apArg1);
    }
}
}   // namespace f4m_140a98d20

// @f4 0x140a98d50
namespace f4m_140a98d50 {
extern unsigned char DAT_145a65d80[];
extern void* DAT_145a65b30;
void* FUN_140a9bad0(void*, void*);

void FUN_140a98d50(void* apArg1)
{
    if (DAT_145a65b30 == 0)
    {
        DAT_145a65b30 = FUN_140a9bad0(DAT_145a65d80, apArg1);
    }
}
}   // namespace f4m_140a98d50

// @f4 0x140a98d80
namespace f4m_140a98d80 {
extern unsigned char DAT_145a65c30[];
extern void* DAT_145a65b18;
void* FUN_140a9bb80(void*, void*);

void FUN_140a98d80(void* apArg1)
{
    if (DAT_145a65b18 == 0)
    {
        DAT_145a65b18 = FUN_140a9bb80(DAT_145a65c30, apArg1);
    }
}
}   // namespace f4m_140a98d80

// @f4 0x140a98db0
namespace f4m_140a98db0 {
extern unsigned char DAT_145a65e60[];
extern void* DAT_145a65b40;
void* FUN_140a9bc30(void*, void*);

void FUN_140a98db0(void* apArg1)
{
    if (DAT_145a65b40 == 0)
    {
        DAT_145a65b40 = FUN_140a9bc30(DAT_145a65e60, apArg1);
    }
}
}   // namespace f4m_140a98db0

// @f4 0x140a98de0
namespace f4m_140a98de0 {
extern unsigned char DAT_145a65d10[];
extern void* DAT_145a65b28;
void* FUN_140a9bce0(void*, void*);

void FUN_140a98de0(void* apArg1)
{
    if (DAT_145a65b28 == 0)
    {
        DAT_145a65b28 = FUN_140a9bce0(DAT_145a65d10, apArg1);
    }
}
}   // namespace f4m_140a98de0

// @f4 0x140a98e10
namespace f4m_140a98e10 {
struct KillSDMEventSource; // src: PDB 1.10.155

extern void* DAT_145a65b10;
extern unsigned char DAT_145a65bc0[];

void* FUN_140a9bd90(void* cBuffer, KillSDMEventSource* aArg1);

// src: PDB 1.10.155
// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>
void FUN_140a98e10(KillSDMEventSource* aArg1)
{
    if (DAT_145a65b10 == nullptr) {
        DAT_145a65b10 = FUN_140a9bd90(DAT_145a65bc0, aArg1);
    }
}
}   // namespace f4m_140a98e10

// @f4 0x140a98e40
namespace f4m_140a98e40 {
extern unsigned char DAT_145a65df0[];
extern void* DAT_145a65b38;
void* FUN_140a9be40(void*, void*);

void FUN_140a98e40(void* apArg1)
{
    if (DAT_145a65b38 == 0)
    {
        DAT_145a65b38 = FUN_140a9be40(DAT_145a65df0, apArg1);
    }
}
}   // namespace f4m_140a98e40

// @f4 0x140a98e70
namespace f4m_140a98e70 {
extern unsigned char DAT_145a65b50[];
extern void* DAT_145a65b08;
void* FUN_140a9b970(void*, void*);

void FUN_140a98e70(void* apArg1)
{
    if (DAT_145a65b08 == 0)
    {
        DAT_145a65b08 = FUN_140a9b970(DAT_145a65b50, apArg1);
    }
}
}   // namespace f4m_140a98e70

// @f4 0x140a98ea0
namespace f4m_140a98ea0 {
extern unsigned char DAT_145a65ca0[];
extern void* DAT_145a65b20;
void* FUN_140a9ba20(void*, void*);

void FUN_140a98ea0(void* apArg1)
{
    if (DAT_145a65b20 == 0)
    {
        DAT_145a65b20 = FUN_140a9ba20(DAT_145a65ca0, apArg1);
    }
}
}   // namespace f4m_140a98ea0

// @f4 0x140a98ed0
namespace f4m_140a98ed0 {
extern unsigned char DAT_145a65d80[];
extern void* DAT_145a65b30;
void* FUN_140a9bad0(void*, void*);

void FUN_140a98ed0(void* apArg1)
{
    if (DAT_145a65b30 == 0)
    {
        DAT_145a65b30 = FUN_140a9bad0(DAT_145a65d80, apArg1);
    }
}
}   // namespace f4m_140a98ed0

// @f4 0x140a98f00
namespace f4m_140a98f00 {
extern unsigned char DAT_145a65c30[];
extern void* DAT_145a65b18;
void* FUN_140a9bb80(void*, void*);

void FUN_140a98f00(void* apArg1)
{
    if (DAT_145a65b18 == 0)
    {
        DAT_145a65b18 = FUN_140a9bb80(DAT_145a65c30, apArg1);
    }
}
}   // namespace f4m_140a98f00

// @f4 0x140a98f30
namespace f4m_140a98f30 {
extern unsigned char DAT_145a65e60[];
extern void* DAT_145a65b40;
void* FUN_140a9bc30(void*, void*);

void FUN_140a98f30(void* apArg1)
{
    if (DAT_145a65b40 == 0)
    {
        DAT_145a65b40 = FUN_140a9bc30(DAT_145a65e60, apArg1);
    }
}
}   // namespace f4m_140a98f30

// @f4 0x140a98f60
namespace f4m_140a98f60 {
extern unsigned char DAT_145a65d10[];
extern void* DAT_145a65b28;
void* FUN_140a9bce0(void*, void*);

void FUN_140a98f60(void* apArg1)
{
    if (DAT_145a65b28 == 0)
    {
        DAT_145a65b28 = FUN_140a9bce0(DAT_145a65d10, apArg1);
    }
}
}   // namespace f4m_140a98f60

// @f4 0x140a98f90
namespace f4m_140a98f90 {
extern unsigned char DAT_145a65bc0[];
extern void* DAT_145a65b10;
void* FUN_140a9bd90(void*, void*);

void FUN_140a98f90(void* apArg1)
{
    if (DAT_145a65b10 == 0)
    {
        DAT_145a65b10 = FUN_140a9bd90(DAT_145a65bc0, apArg1);
    }
}
}   // namespace f4m_140a98f90

// @f4 0x140a98fc0
namespace f4m_140a98fc0 {
extern unsigned char DAT_145a65df0[];
extern void* DAT_145a65b38;
void* FUN_140a9be40(void*, void*);

void FUN_140a98fc0(void* apArg1)
{
    if (DAT_145a65b38 == 0)
    {
        DAT_145a65b38 = FUN_140a9be40(DAT_145a65df0, apArg1);
    }
}
}   // namespace f4m_140a98fc0

// @f4 0x140a98ff0
namespace f4m_140a98ff0 {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool FUN_140a98ff0(const RegistryEntries* entries, RegistryEntry* const& key)
{
    const uint32_t count = entries->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (entries->At(index) == key)
            match = index;
    }
    return match != -1;
}
}   // namespace f4m_140a98ff0
