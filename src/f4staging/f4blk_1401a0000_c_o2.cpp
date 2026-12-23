// src/f4staging/f4blk_1401a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401ac270
namespace f4m_1401ac270 {
// Same code as 0x1401ac290 (matched). Original name unknown.

void FUN_1401ac0a0(void*, void (*)());
void FUN_1401adec0();

void FUN_1401ac270(void* apArg1)
{
    FUN_1401ac0a0(apArg1, FUN_1401adec0);
}
}   // namespace f4m_1401ac270

// @f4 0x1401ac290
namespace f4m_1401ac290 {
void FUN_1401ac0a0(void*, void (*)());
void FUN_1401adee0();

void FUN_1401ac290(void* apArg1)
{
    FUN_1401ac0a0(apArg1, FUN_1401adee0);
}
}   // namespace f4m_1401ac290

// @f4 0x1401ac2b0
namespace f4m_1401ac2b0 {
void FUN_1401ac0a0(void*, void (*)());
void FUN_1401adef0();

void FUN_1401ac2b0(void* apArg1)
{
    FUN_1401ac0a0(apArg1, FUN_1401adef0);
}
}   // namespace f4m_1401ac2b0

// @f4 0x1401ac2d0
namespace f4m_1401ac2d0 {
// Sets the time left on the first stack of the first matching item (form type 0x22)
// in an inventory list, under the list's read lock.
// The callees are declared throw(): the game was built without exception unwinding,
// so the lock guard needs no unwind state.

extern uint32_t DAT_1438cce04;
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct TESForm
{
	char pad00[0x1A];
	uint8_t formType;
};

struct StackDataCompareFunctor
{
	virtual bool Compare(void* a_stack) const;
};

struct StackDataWriteFunctor
{
	StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
	virtual void Write(void* a_owner, void* a_stack);

	bool shouldSplitStacks;
	bool transferEquippedToSplitStack;
};

struct BGSInventoryItem
{
	struct CheckStackIDFunctor : StackDataCompareFunctor
	{
		CheckStackIDFunctor(uint32_t a_id) : stackID(a_id) {}
		virtual bool Compare(void* a_stack) const;

		uint32_t stackID;
	};

	bool FUN_1401a6c20(uint32_t a_stackID) throw();
	void FUN_1401a84b0(const StackDataCompareFunctor& a_compare, StackDataWriteFunctor& a_write, void* a_owner, uint32_t* a_handle) throw();

	TESForm* object;
	void* stackData;
};

struct SetTimeLeftFunctor : StackDataWriteFunctor
{
	SetTimeLeftFunctor(float a_time) : timeLeft(a_time) {}
	virtual void Write(void* a_owner, void* a_stack);

	float timeLeft;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
	struct iterator
	{
		iterator(BGSInventoryItem* a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		BGSInventoryItem* operator->() const { return ptr; }
		BGSInventoryItem* ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (BGSInventoryItem*)data); }
	iterator end() { return iterator(size == 0 ? 0 : (BGSInventoryItem*)data + size); }
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { FUN_141b10930(lock); }
	~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
	void* lock;
};

struct BGSInventoryList
{
	char pad00[0x58];
	ItemArray data;
	char pad70[0x8];
	char rwLock[8];

	void FUN_1401ac2d0(float a_timeLeft);
};

void BGSInventoryList::FUN_1401ac2d0(float a_timeLeft)
{
	ReadLocker locker(rwLock);


	for (ItemArray::iterator it = data.begin(), last = data.end(); it != last; ++it) {
		if (it->object && it->object->formType == 0x22 && it.ptr->FUN_1401a6c20(0)) {
			BGSInventoryItem::CheckStackIDFunctor compare(0);
			SetTimeLeftFunctor write(a_timeLeft);
			uint32_t handle = DAT_1438cce04;
			it.ptr->FUN_1401a84b0(compare, write, 0, &handle);
			break;
		}
	}
}
}   // namespace f4m_1401ac2d0

// @f4 0x1401ac760
namespace f4m_1401ac760 {
class TESBoundObject;
class EnchantmentItem;

struct BSReadWriteLock1401ac760 {
    uint8_t data[8];
};

struct BGSInventoryItem1401ac760 {
    TESBoundObject* target;
    uint8_t pad08[8];
};

struct BGSInventoryList1401ac760 {
    uint8_t pad00[0x58];
    BGSInventoryItem1401ac760* items;
    uint8_t pad60[8];
    int32_t count;
    uint8_t pad6c[0xc];
    BSReadWriteLock1401ac760 lock;
};

void FUN_141b10930(BSReadWriteLock1401ac760* lock) throw();
void FUN_141b10bf0(BSReadWriteLock1401ac760* lock) throw();
void FUN_1401a77e0(BGSInventoryItem1401ac760* item, EnchantmentItem* enchantment) throw();

struct ReadLockGuard1401ac760 {
    explicit ReadLockGuard1401ac760(BSReadWriteLock1401ac760* held) : lock(held)
    {
        FUN_141b10930(lock);
    }
    ~ReadLockGuard1401ac760()
    {
        if (0 != lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock1401ac760* lock;
};

class BGSInventoryList
{
public:
    void EnchantObject(TESBoundObject* apTargetObj, EnchantmentItem* apEnchantment);
};

// src: PC_PDB_2019 0x1401ac760
void BGSInventoryList::EnchantObject(TESBoundObject* apTargetObj, EnchantmentItem* apEnchantment)
{
    BGSInventoryList1401ac760* self = reinterpret_cast<BGSInventoryList1401ac760*>(this);
    ReadLockGuard1401ac760 guard(&self->lock);

    BGSInventoryItem1401ac760* end = nullptr;
    BGSInventoryItem1401ac760* begin = nullptr;
    unsigned int count = self->count;
    if (count) {
        begin = self->items;
        end = count + begin;
    }

    for (BGSInventoryItem1401ac760* item = begin; item != end; ++item) {
        if (item->target == apTargetObj) {
            FUN_1401a77e0(item, apEnchantment);
            break;
        }
    }
}
}   // namespace f4m_1401ac760

// @f4 0x1401ac880
namespace f4m_1401ac880 {
// addr: 0x1401ac880
// src: public symbol PC_PDB_2019 0x1401ac880
// BGSInventoryList::FindAndWriteStackDataForItem(arCompareFunc, arWriteFunc, abAlwaysContinue)

extern uint32_t DAT_145aa4390;
extern uint32_t DAT_1438cce04;

class BSReadWriteLock_1401ac880;
class BSPointerHandle_1401ac880;
class BGSInventoryItem_1401ac880;
class StackDataCompareFunctor_1401ac880;
class StackDataWriteFunctor_1401ac880;

// BSReadWriteLock::LockForRead, UnlockRead, BGSInventoryItem::FindAndWriteStackData
extern void FUN_141b10930(BSReadWriteLock_1401ac880* self) throw();
extern void FUN_141b10bf0(BSReadWriteLock_1401ac880* self) throw();
extern bool FUN_1401a84b0(BGSInventoryItem_1401ac880* self, StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abCheckStackData, BSPointerHandle_1401ac880 ahOwner) throw();

class BSReadWriteLock_1401ac880 {
public:
    void LockForRead() throw() { FUN_141b10930(this); }
    void UnlockRead() throw() { FUN_141b10bf0(this); }
    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class BSAutoReadLock_1401ac880 {
public:
    BSAutoReadLock_1401ac880(BSReadWriteLock_1401ac880* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1401ac880() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_1401ac880* lock;
};

class BSPointerHandle_1401ac880 {
public:
    BSPointerHandle_1401ac880() {}
    BSPointerHandle_1401ac880(const BSPointerHandle_1401ac880& o) : m_value(o.m_value) {}
    uint32_t m_value;
};

class BGSInventoryItem_1401ac880 {
public:
    bool FindAndWriteStackData(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abCheckStackData, BSPointerHandle_1401ac880 ahOwner) throw()
    {
        return FUN_1401a84b0(this, arCompareFunc, arWriteFunc, abCheckStackData, ahOwner);
    }
    void* pObject;
    void* pStackData;
};

class Iter_1401ac880 {
public:
    Iter_1401ac880(BGSInventoryItem_1401ac880* p) throw() : ptr(p) {}
    bool operator!=(const Iter_1401ac880& o) const throw() { return ptr != o.ptr; }
    Iter_1401ac880& operator++() throw() { ++ptr; return *this; }
    BGSInventoryItem_1401ac880* ptr;
};

class BGSInventoryList_1401ac880 {
public:
    void FUN_1401ac880(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abAlwaysContinue) throw();

    BGSInventoryItem_1401ac880* begin() throw() { BGSInventoryItem_1401ac880* p = 0; if (size) p = data; return p; }
    BGSInventoryItem_1401ac880* end() throw() { BGSInventoryItem_1401ac880* p = 0; if (size) p = data + size; return p; }

    uint8_t pad00[0x58];
    BGSInventoryItem_1401ac880* data;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t size;
    uint32_t pad6c;
    float fCachedWeight;
    BSPointerHandle_1401ac880 hOwner;
    BSReadWriteLock_1401ac880 RWLock;
};

void BGSInventoryList_1401ac880::FUN_1401ac880(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abAlwaysContinue) throw()
{
    BSPointerHandle_1401ac880 owner;
    owner.m_value = (hOwner.m_value == DAT_145aa4390) ? DAT_145aa4390 : DAT_1438cce04;
    BSAutoReadLock_1401ac880 guard(&RWLock);
    Iter_1401ac880 it = begin();
    Iter_1401ac880 last = end();
    for (; it != last; ++it) {
        if (it.ptr->FindAndWriteStackData(arCompareFunc, arWriteFunc, false, owner) && !abAlwaysContinue)
            break;
    }
}
}   // namespace f4m_1401ac880

// @f4 0x1401aca10
namespace f4m_1401aca10 {
struct BSReadWriteLock_1401aca10
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_1401aca10
{
    ReadLocker_1401aca10(BSReadWriteLock_1401aca10* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_1401aca10()
    {
        if (lock)
        {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock_1401aca10* lock;
};

class TESForm;

// src: RTTI
class BGSInventoryItem
{
public:
    // src: RTTI
    class CheckStackIDFunctor
    {
    public:
        CheckStackIDFunctor(uint32_t stackID) : stackID(stackID) {}
        virtual bool operator()(void* stack);

        uint32_t stackID; // 0x08
    };
};

// The base of the stack-writing functors.  src: modding community (BGSInventoryItem::StackDataWriteFunctor)
class StackDataWriteFunctor_1401aca10
{
public:
    StackDataWriteFunctor_1401aca10() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
    virtual bool operator()(void* stack);

    bool shouldSplitStacks;            // 0x08
    bool transferEquippedToSplitStack; // 0x09
};

// src: RTTI
class SetItemOwnershipFunctor : public StackDataWriteFunctor_1401aca10
{
public:
    SetItemOwnershipFunctor(TESForm* owner) : owner(owner) {}
    virtual bool operator()(void* stack);

    TESForm* owner; // 0x10
};

class TESBoundObject;

// The item, the stack test and the change to apply, as one request.
struct StackRequest_1401aca10
{
    TESBoundObject**                       item;   // 0x00
    BGSInventoryItem::CheckStackIDFunctor* check;  // 0x08
    SetItemOwnershipFunctor*               change; // 0x10
};

struct Items_1401aca10
{
    void FUN_1401af4e0(StackRequest_1401aca10* request) throw(); // applies the change to matching stacks
};

struct InventoryList_1401aca10
{
    void FUN_1401aca10(TESBoundObject* item, uint32_t stackID, TESForm* owner);

    uint8_t                   unk00[0x58];
    Items_1401aca10           items; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_1401aca10 lock;  // 0x78
};

// Sets the owner of the item's stack with the ID, under the read lock.
void InventoryList_1401aca10::FUN_1401aca10(TESBoundObject* item, uint32_t stackID, TESForm* owner)
{
    BGSInventoryItem::CheckStackIDFunctor check(stackID);
    SetItemOwnershipFunctor change(owner);
    StackRequest_1401aca10 request;
    request.item = &item;
    request.check = &check;
    request.change = &change;
    ReadLocker_1401aca10 locker(&lock);
    items.FUN_1401af4e0(&request);
}
}   // namespace f4m_1401aca10

// @f4 0x1401acb20
namespace f4m_1401acb20 {
class BGSSaveFormBuffer;
class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 0x1401a65e0
class BGSInventoryItem {
public:
    void SaveGame(BGSSaveFormBuffer* saveBuffer) const throw(); // Q14: Keep the lock cleanup in the normal path.

private:
    class Stack;
    TESBoundObject* object; // src: modding community
    Stack* stackData; // src: modding community
};

// src: PC_PDB_2019 0x140026fa0
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* first = nullptr) : item(first) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : item(other.item) {}
    const T& operator*() const { return *item; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

private:
    const T* item;
};

// src: PC_PDB_2019 0x1401acb20 for the array and allocator types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return this->size; }
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const
    {
        const_iterator result;
        if (this->size)
            result = const_iterator(static_cast<const T*>(this->data));
        return result;
    }

    // Q14: Construct the end iterator from its selected pointer.
    const_iterator end() const
    {
        return const_iterator(this->size ? static_cast<const T*>(this->data) + this->size : nullptr);
    }
};

// src: modding community
template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

namespace BGSInventoryListEvent {
    struct Event; // src: PC_PDB_2019 0x1401acb20
}

// src: PC_PDB_2019 0x140d0a110 for ExpandBuffer. Field names describe the write cursor and capacity.
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm() const; // src: reasoned from the form restored after saving.

    void SaveData(const void* source, uint32_t size)
    {
        // Q14: Preserve a single word across buffer expansion.
        const bool isWord = size == sizeof(uint32_t);
        const uint32_t word = isWord ? *static_cast<const uint32_t*>(source) : 0;
        const uint32_t end = position + size;
        if (end > capacity)
            ExpandBuffer(end);

        if (isWord)
            *reinterpret_cast<uint32_t*>(buffer + position) = word;
        else
            memmove(buffer + position, source, size);
        position = end;
    }

protected:
    void ExpandBuffer(uint32_t capacity);

private:
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

// src: PC_PDB_2019 0x140d09510
struct BGSChangeFlags {
    uint32_t bits;
};

// src: PC_PDB_2019 0x1401acb20 for the header type. Field names follow the change-form record.
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint16_t formIDLow;
    uint8_t formIDHigh;
    BGSChangeFlags changeFlags;
    uint8_t formType;
    uint32_t dataLength;
    uint32_t uncompressedLength;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x1401acb20
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PC_PDB_2019 0x141b10930 and 0x141b10bf0. The field names describe the lock state.
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

// src: reasoned name for the scoped lock's read operations.
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 0x1401acb20 for the class and fields.
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401acb20
void BGSInventoryList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    TESForm* const savedForm = apSaveGameBuffer->GetForm();
    const BGSChangeFlags savedChangeFlags = apSaveGameBuffer->Header.changeFlags;
    const BGSChangeFlags inventoryChangeFlags = {0x400};
    apSaveGameBuffer->Header.changeFlags = inventoryChangeFlags;
    apSaveGameBuffer->pForm = nullptr;

    int32_t ilistSize = static_cast<int32_t>(DataA.GetSize());
    apSaveGameBuffer->SaveData(&ilistSize, sizeof(ilistSize));

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        for (const BGSInventoryItem& item : DataA)
            item.SaveGame(apSaveGameBuffer);
    }

    // Q14: Restore the form and its change flags in separate assignments.
    apSaveGameBuffer->pForm = savedForm;
    apSaveGameBuffer->Header.changeFlags = savedChangeFlags;
}
}   // namespace f4m_1401acb20
