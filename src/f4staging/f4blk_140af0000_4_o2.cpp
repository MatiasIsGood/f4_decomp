// src/f4staging/f4blk_140af0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140af4000
namespace f4m_140af4000 {
struct TESBoundObject;
struct BSTEventSink;
class BGSInventoryInterface;

// A heap allocated engine array: a block, its capacity and the element count.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The predicate closure of a partial inventory update: the list of objects the
// update touches and the two flags its checks switch on.
struct UpdateInventoryPartialFunc
{
    const BSTArray<TESBoundObject const*>* arUpdateItemsA; // 0x00
    bool* shouldUpdateWeaponData;                          // 0x08
    bool* shouldUpdateArmorData;                           // 0x10
};

// State change event of the inventory user interface.
struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ET_ENTRY_ADDED = 0x0,
        ET_ENTRY_REMOVED = 0x1,
    };
    EVENT_TYPE eType;         // 0x00
    unsigned int uiItemIndex; // 0x04
};

// Publisher of InvInterfaceStateChangeEvent, first base of the interface itself.
class BSTEventSource
{
public:
    BSSpinLock mLock;                             // 0x00
    BSTArray<BSTEventSink*> pSinksA;              // 0x08
    BSTArray<BSTEventSink*> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink*> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                     // 0x50
};

// One walked entry of the removal pass.
struct InventoryUserUIInterfaceEntry
{
    const UpdateInventoryPartialFunc* arRemovalFunc; // 0x00
    unsigned int* puiRemovalIndex;                   // 0x08
    BSTEventSource* pEventSource;                    // 0x10
};

extern BGSInventoryInterface* DAT_1458d4980;

TESBoundObject* FUN_1401a3740(BGSInventoryInterface* apInterface, const unsigned int* puiHandle);
bool FUN_140af01b0(const TESBoundObject* apObject,
                   const BSTArray<TESBoundObject const*>& arUpdateItems,
                   bool shouldUpdateWeaponData,
                   bool shouldUpdateArmorData);
void FUN_140aa25e0(BSTEventSource* apSource, const InvInterfaceStateChangeEvent* apEvent);

// <lambda of InventoryUserUIInterface::RemoveEntries>::operator()
// src: PDB 1.10.155
// Drops one walked entry from the partial update: an object that keeps a partial
// update is only counted, one that is dropped publishes a removal event.
unsigned int FUN_140af4000(const InventoryUserUIInterfaceEntry* iter,
                           const unsigned int* puiHandle,
                           bool* abPartialUpdate)
{
    const UpdateInventoryPartialFunc* arRemovalFunc = iter->arRemovalFunc;
    bool* shouldUpdateArmorData = arRemovalFunc->shouldUpdateArmorData;
    bool* shouldUpdateWeaponData = arRemovalFunc->shouldUpdateWeaponData;
    const TESBoundObject* apObject = FUN_1401a3740(DAT_1458d4980, puiHandle);
    bool bPartialUpdate = FUN_140af01b0(apObject, *arRemovalFunc->arUpdateItemsA,
                                        *shouldUpdateWeaponData, *shouldUpdateArmorData);
    *abPartialUpdate = bPartialUpdate;
    if (bPartialUpdate)
    {
        unsigned int uiItemIndex = *iter->puiRemovalIndex;
        InvInterfaceStateChangeEvent event;
        event.eType = InvInterfaceStateChangeEvent::ET_ENTRY_REMOVED;
        event.uiItemIndex = uiItemIndex;
        FUN_140aa25e0(iter->pEventSource, &event);
    }
    else
    {
        ++*iter->puiRemovalIndex;
    }
    return 1;
}
}   // namespace f4m_140af4000

// @f4 0x140af4960
namespace f4m_140af4960 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140af4960 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_140af4960(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140af4960::FUN_140af4960(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140af4960

// @f4 0x140af4ff0
namespace f4m_140af4ff0 {
class TESForm;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<float, TESForm*> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140af4ff0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_140af4ff0
