// src/f4staging/f4blk_1401a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1401ab030
namespace f4m_1401ab030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401ab030(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401ab030

// @f4 0x1401ab040
namespace f4m_1401ab040 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401ab040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ab040

// @f4 0x1401ab090
namespace f4m_1401ab090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401ab090(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401ab090

// @f4 0x1401ab0e0
namespace f4m_1401ab0e0 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator { BSTArrayHeapAllocator_FUN_141b10fd0() throw(); };

struct BSSpinLockInit : BSSpinLock
{
    BSSpinLockInit() throw() { owningThread = 0; lockCount = 0; }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writeThread;
    volatile uint32_t lock;
};

struct WriteLockGuard
{
    explicit WriteLockGuard(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~WriteLockGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct BSTArrayStandIn
{
    BSTArrayHeapAllocator_FUN_141b10fd0 alloc;
    BSTArrayBase_FUN_141b10d00 base;
    uint32_t pad;
};

// src: PC_PDB_2019
class BSTEventSource_InventoryListEvent
{
public:
    BSSpinLockInit lock;                // 0x00
    BSTArrayStandIn sinks;              // 0x08
    BSTArrayStandIn pendingRegisters;   // 0x20
    BSTArrayStandIn pendingUnregisters; // 0x38
    bool notifying;                     // 0x50
    BSTEventSource_InventoryListEvent() throw() : notifying(false) {}
};

class TESContainer;

struct BSPointerHandle_TESObjectREFR
{
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& other) throw() : native(other.native) {}
    uint32_t native;
};

class BGSInventoryList;
struct InventoryListCapture
{
    BGSInventoryList* self;
};
void FUN_1401afc60(const TESContainer* apContainer, InventoryListCapture* lambda) throw();

// src: PC_PDB_2019
class BGSInventoryList : public BSTEventSource_InventoryListEvent
{
public:
    BGSInventoryList(const TESContainer* apContainer, BSPointerHandle_TESObjectREFR ahOwner);

    BSTArrayStandIn DataA;                      // 0x58
    float fCachedWeight;                        // 0x70
    BSPointerHandle_TESObjectREFR hOwner;       // 0x74
    BSReadWriteLock RWLock;                     // 0x78
};

// src: PC_PDB_2019 0x1401ab0e0
BGSInventoryList::BGSInventoryList(const TESContainer* apContainer, BSPointerHandle_TESObjectREFR ahOwner)
    : fCachedWeight(-1.0f), hOwner(ahOwner)
{
    if (apContainer)
    {
        WriteLockGuard guard(&RWLock);
        InventoryListCapture capture = { this };
        FUN_1401afc60(apContainer, &capture);
    }
}
}   // namespace f4m_1401ab0e0

// @f4 0x1401ab250
namespace f4m_1401ab250 {
class DispatchInterface1401ab250_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual float Invoke() = 0;
};

uint32_t FUN_1401ab250(uint64_t arg1)
{
    const float callResult1 = reinterpret_cast<DispatchInterface1401ab250_c*>(arg1)->Invoke();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (callResult1 + value3);
    return 1;
}
}   // namespace f4m_1401ab250

// @f4 0x1401ab280
namespace f4m_1401ab280 {
extern "C" uint8_t FUN_1401a6390(void* self, uint32_t value);

struct FUN_1401ab280_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" uint32_t FUN_1401ab280(FUN_1401ab280_Struct* self, FUN_1401ab280_Struct* other)
{
    if (*(uint64_t*)other == self->unk00) {
        self->unk0c = FUN_1401a6390(other, self->unk08);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ab280

// @f4 0x1401ab2c0
namespace f4m_1401ab2c0 {
struct Node_1401ab2c0 {
    char pad00[0x10];
    Node_1401ab2c0* next;       // 0x10
    void* ref;                  // 0x18
    char pad20[4];
    uint16_t flags;             // 0x24
};

struct Group_1401ab2c0 {
    void* key;                  // 0x00
    Node_1401ab2c0* first;      // 0x08
};

void* FUN_14008a430(void* ref);

struct Matcher_1401ab2c0 {
    void* key;                  // 0x00
    void* target;               // 0x08
    int bit;                    // 0x10
    uint8_t result;             // 0x14

    int FUN_1401ab2c0(Group_1401ab2c0* group);
};

int Matcher_1401ab2c0::FUN_1401ab2c0(Group_1401ab2c0* group)
{
    int keepGoing = 1;
    if (group->key == key) {
        Node_1401ab2c0* node = group->first;
        do {
            if (!node)
                break;
            void* ref = target;
            if (FUN_14008a430(node->ref) == ref && (node->flags & (1 << bit))) {
                uint32_t f = node->flags;
                f >>= 3;
                result = (uint8_t)(~f & 1);
                keepGoing = 0;
            }
            node = node->next;
        } while (keepGoing == 1);
        return 0;
    }
    return keepGoing;
}
}   // namespace f4m_1401ab2c0

// @f4 0x1401ab3b0
namespace f4m_1401ab3b0 {
struct InventoryStack;
struct ItemForm;
struct InventoryEventSink;
struct InventoryEventSinkArray
{
    InventoryEventSink** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
};
struct InventoryEventSource
{
    InventoryEventSinkArray sinks;
    InventoryEventSinkArray pendingAdds;
    InventoryEventSinkArray pendingRemovals;
    uint32_t lockOwner;
    uint32_t lockDepth;
    bool dispatching;
};
struct InventoryItem
{
    ItemForm* form;
    InventoryStack* stack;
};
struct InventoryWriteLock
{
    uint32_t ownerThread;
    uint32_t lockState;
};
struct Inventory
{
    InventoryEventSource events;
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
    uint32_t flags;
    float cachedWeight;
    uint32_t ownerHandle;
    InventoryWriteLock writeLock;
};

bool FUN_141b10c30(InventoryWriteLock* lock);
void FUN_141b109b0(InventoryWriteLock* lock);
void FUN_141b10c00(InventoryWriteLock* lock);
void FUN_1401ad640(Inventory* inventory, ItemForm* form, InventoryStack* stack,
                   uint32_t* oldCount, uint32_t* newCount);

void FUN_1401ab3b0(Inventory* inventory, ItemForm* form, InventoryStack* stack,
                   uint32_t* oldCount, uint32_t* newCount)
{
    InventoryWriteLock* lock = &inventory->writeLock;
    if (FUN_141b10c30(lock))
    {
        FUN_1401ad640(inventory, form, stack, oldCount, newCount);
    }
    else
    {
        FUN_141b109b0(lock);
        FUN_1401ad640(inventory, form, stack, oldCount, newCount);
        if (lock)
            FUN_141b10c00(lock);
    }
}
}   // namespace f4m_1401ab3b0

// @f4 0x1401aba00
namespace f4m_1401aba00 {
class TESBoundObject;
class ExtraDataList;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

class BSIntrusiveRefCounted {
protected:
    uint32_t refCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class Visitor>
    BSContainer::ForEachResult ForEachStack(Visitor& visitor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        const Stack* stack = spStackData.get();
        while (result == BSContainer::kContinue && stack) {
            result = visitor(*stack);
            stack = stack->spNextStack.get();
        }
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryList {
public:
    void AddItem(const BGSInventoryItem& arItem);
    void AddItem(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, unsigned int* apStackID,
                 unsigned int* apIndex);
};

void BGSInventoryList::AddItem(const BGSInventoryItem& arItem)  // src: PC_PDB_2019 0x1401aba00
{
    auto addStack = [this, &arItem](const BGSInventoryItem::Stack& stack) {
        AddItem(arItem.pObject, stack, nullptr, nullptr);
        return BSContainer::kContinue;
    };
    arItem.ForEachStack(addStack);
}
}   // namespace f4m_1401aba00

// @f4 0x1401abc40
namespace f4m_1401abc40 {
class TESBoundObject;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>: the read-lock policy of the scoped guard).
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class ExtraDataList
{
public:
	bool HasQuestObjectAlias() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t QSize() const { return size; }
	T& operator[](uint32_t uiIndex) { return ((T*)this->data)[uiIndex]; }
	const T& operator[](uint32_t uiIndex) const { return ((const T*)this->data)[uiIndex]; }
};

template <class Event> class BSTEventSink;

// src: PC_PDB_2019 (BSTEventSource<Event>, 0x58 bytes: three sink arrays, the lock, the notifying flag).
template <class Event>
class BSTEventSource
{
public:
	BSTArray<BSTEventSink<Event>*> Sinks;
	BSTArray<BSTEventSink<Event>*> PendingRegisters;
	BSTArray<BSTEventSink<Event>*> PendingUnregisters;
	BSSpinLock Lock;
	bool bNotifying;
};

namespace BGSInventoryListEvent { struct Event; }

// src: PC_PDB_2019 (class BGSInventoryItem, 0x10 bytes: the object, then its stack list).
class BGSInventoryItem
{
public:
	// src: PC_PDB_2019 (BGSInventoryItem::Stack: vtable, ref count, next stack at 0x10, extra list at 0x18, count at 0x20).
	class Stack
	{
	public:
		virtual ~Stack();

		uint32_t uiRefCount;
		Stack* spNextStack;
		ExtraDataList* spExtra;
		uint32_t iCount;
		uint16_t usFlags;
	};

	TESBoundObject* pObject;
	Stack* spStackData;
};

// src: PC_PDB_2019 (class BGSInventoryList, 0x80 bytes).
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
	unsigned int FindItemIndex(const TESBoundObject* apObject) const;
	unsigned int GetQuestItemCount(const TESBoundObject* apObject) const;

	BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
	float fCachedWeight;
	uint32_t hOwner;
	mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401abc40
unsigned int BGSInventoryList::FindItemIndex(const TESBoundObject* apObject) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
	unsigned int uiIndex = (unsigned int)-1;
	const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& rData = DataA;
	for (unsigned int i = 0; i < rData.QSize() && uiIndex == (unsigned int)-1; ++i)
	{
		if (rData[i].pObject == apObject)
			uiIndex = i;
	}
	return uiIndex;
}
}   // namespace f4m_1401abc40

// @f4 0x1401abde0
namespace f4m_1401abde0 {
struct BoundObject;
struct InventoryItem {
    BoundObject* object;
    void* stack;
};
struct InventoryReadLock {
    uint32_t writer;
    uint32_t state;
};

void FUN_141b10930(InventoryReadLock*);
void FUN_141b10bf0(InventoryReadLock*);
void FUN_1401a6e90(InventoryItem*, bool);

struct ReadAccess {
    InventoryReadLock* lock;

    void Enter(InventoryReadLock& target)
    {
        lock = &target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct InventoryList {
    uint8_t eventState[0x58];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocation;
    uint32_t count;
    uint32_t revision;
    float cachedWeight;
    uint32_t owner;
    InventoryReadLock lock;

    InventoryItem* Iterator(uint32_t index, uint32_t itemCount)
    {
        InventoryItem* result = 0;
        if (itemCount)
            result = items + index;
        return result;
    }

    void FUN_1401abde0(BoundObject* object, bool locked);
};

void InventoryList::FUN_1401abde0(BoundObject* object, bool locked)
{
    ReadAccess access;
    access.Enter(lock);
    const uint32_t itemCount = count;
    InventoryItem* current = Iterator(0, itemCount);
    InventoryItem* end = Iterator(itemCount, itemCount);
    for (; current != end; ++current) {
        if (current->object == object) {
            FUN_1401a6e90(current, locked);
            break;
        }
    }
    access.Leave();
}
}   // namespace f4m_1401abde0
