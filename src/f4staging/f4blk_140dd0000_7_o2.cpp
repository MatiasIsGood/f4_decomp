// src/f4staging/f4blk_140dd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140dd7100
namespace f4m_140dd7100 {
// addr: 0x140dd7100
// src: public symbol name, PC_PDB_2019 0x140dd7100
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140dd7100 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140dd7100;

struct TESForm_140dd7100 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140dd7100 {
	TESForm_140dd7100* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140dd7100 {
	EquippedItem_140dd7100* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140dd7100 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140dd7100 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140dd7100* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140dd7100* thisPtr);
EquippedItemArray_140dd7100* __fastcall FUN_140e7ad00(AIProcess_140dd7100* thisPtr);

BSContainer::ForEachResult_140dd7100 __fastcall FUN_140dc72b0(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140dd7100* arFunctor,
	EquippedItem_140dd7100* arItem);

BSContainer::ForEachResult_140dd7100 __fastcall FUN_140dd7100(
	AIProcess_140dd7100* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140dd7100& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140dd7100* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140dd7100 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140dd7100* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140dd7100* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140dc72b0(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140dd7100

// @f4 0x140dd7280
namespace f4m_140dd7280 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dc6520(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dd7280(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140dc6520(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140dd7280

// @f4 0x140dd7370
namespace f4m_140dd7370 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* FUN_140e7ace0(void* container);
EntryArray* FUN_140e7ad00(void* container);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140011500(void* target, ListEntry* entry);

int FUN_140dd7370(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = FUN_140e7ace0(container);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    EntryArray* entries = FUN_140e7ad00(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                FUN_140011500(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140dd7370

// @f4 0x140dd7450
namespace f4m_140dd7450 {
// AIProcess::ForEachEquippedItem<lambda> from Game/AI/Actor.cpp, written as a plain member taking a named functor
// (the lambda type cannot be named). src: PC_PDB_2019 0x140dd7450
// Under the equipped-items lock, calls the functor for every equipped item whose form has the given type; here the
// functor takes every equipped torch off the actor.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size ? (T*)data : 0; }
    T* end() const { return size ? (T*)data + size : 0; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    void* vtable;                 // 00
    char pad08[0x12];             // 08
    unsigned char formType;       // 1a
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;   // 00
};

struct RemoveTorchFunctor;

// src: PC_PDB_2019 (Actor, reduced)
class Actor
{
    friend struct RemoveTorchFunctor;

protected:
    void RemoveTorch(BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 (EquippedItem)
struct EquippedItem
{
    TESForm* pObject;                  // 00 BGSObjectInstance::pObject
    void* spInstanceData;              // 08 BGSObjectInstance::spInstanceData
    const void* pEquipSlot;            // 10
    BGSEquipIndex equipIndex;          // 18
    void* spData;                      // 20
};

// The lambda's captures: the actor losing its torches.
struct RemoveTorchFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        pActor->RemoveTorch(arItem.equipIndex);
    }

    Actor* pActor;   // 00
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    BSSpinLock* FUN_140e7ace0() const;                        // GetEquippedItemArray (its lock)
    const BSTArray<EquippedItem>* FUN_140e7ad00() const;      // GetEquippedItemArray

    BSContainer::ForEachResult FUN_140dd7450(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const;
};

BSContainer::ForEachResult AIProcess::FUN_140dd7450(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const
{
    BSSpinLock* pLock = FUN_140e7ace0();
    if (pLock)
        pLock->Lock();
    const BSTArray<EquippedItem>* pItems = FUN_140e7ad00();
    if (pItems)
    {
        EquippedItem* pItem = !pItems->size ? 0 : (EquippedItem*)pItems->data;
        EquippedItem* pEnd = !pItems->size ? 0 : (EquippedItem*)pItems->data + pItems->size;
        for (; pItem != pEnd; ++pItem)
        {
            if (pItem->pObject->formType == aeFormType)
                arFunctor(*pItem);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace f4m_140dd7450

// @f4 0x140dd7530
namespace f4m_140dd7530 {
struct RecursiveSpinLock
{
    uint32_t owner;
    long depth;

    void Release()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(RecursiveSpinLock* lock, uint32_t spinCount);

struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct Target;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t flags;
    Target* target;
};

struct FormEntryArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* Iterator(uint32_t index)
    {
        if (!count)
        {
            return 0;
        }
        return entries + index;
    }
};

struct Object;
struct FormCollection;
struct FormRegistry;

extern FormRegistry* DAT_145ac64f0;
RecursiveSpinLock* FUN_140e7ace0(FormCollection* collection);
FormEntryArray* FUN_140e7ad00(FormCollection* collection);
void FUN_140d5b220(FormRegistry* registry, Object* target, Form* form, uint32_t flags);

uint32_t FUN_140dd7530(FormCollection* collection, uint8_t type, Object* const& target)
{
    RecursiveSpinLock* lock = FUN_140e7ace0(collection);
    if (lock)
    {
        FUN_1400244d0(lock, 0);
    }

    FormEntryArray* array = FUN_140e7ad00(collection);
    if (array)
    {
        FormEntry* entry = array->Iterator(0);
        FormEntry* end = array->Iterator(array->count);
        for (FormEntry* current = entry; current != end; ++current)
        {
            Form* form = current->form;
            if (form->type == type)
            {
                FUN_140d5b220(DAT_145ac64f0, target, form, current->flags);
            }
        }
    }

    if (lock)
    {
        lock->Release();
    }
    return 1;
}
}   // namespace f4m_140dd7530

// @f4 0x140dd7620
namespace f4m_140dd7620 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140dd7620
{
	explicit BSAutoLock_140dd7620(BSSpinLock* lock) throw() : lock(lock) { if (lock) FUN_1400244d0(lock, 0); }
	~BSAutoLock_140dd7620() throw()
	{
		if (lock)
		{
			uint32_t expected = lock->lockCount;
			uint32_t count = expected - 1;
			if (count == 0)
			{
				lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
			}
			else
			{
				_InterlockedDecrement((long*)&lock->lockCount);
			}
		}
	}

	BSSpinLock* lock;
};

extern float DAT_145b5b6d0;

struct Target_140dd7620;
void FUN_1408422f0(Target_140dd7620* target, float value) throw();

struct EntryInfo_140dd7620
{
	char pad00[0x1a];
	uint8_t kind;           // 0x1a
};

struct EntryTarget_140dd7620
{
	char pad00[0x20];
	Target_140dd7620* target;   // 0x20
};

struct Entry_140dd7620
{
	EntryInfo_140dd7620* info;      // 0x00
	char pad08[0x20 - 0x08];
	EntryTarget_140dd7620* owner;   // 0x20
};

struct EntryList_140dd7620
{
	Entry_140dd7620* data;      // 0x00
	uint32_t capacity;          // 0x08
	uint32_t pad0c;
	uint32_t size;              // 0x10

	Entry_140dd7620* begin() { return size == 0 ? 0 : data; }
	Entry_140dd7620* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_140dd7620;
BSSpinLock* FUN_140e7ace0(Owner_140dd7620* self) throw();
EntryList_140dd7620* FUN_140e7ad00(Owner_140dd7620* self) throw();

int FUN_140dd7620(Owner_140dd7620* self, uint8_t kind)
{
	BSAutoLock_140dd7620 guard(FUN_140e7ace0(self));
	EntryList_140dd7620* list = FUN_140e7ad00(self);
	if (list)
	{
		Entry_140dd7620* it = list->begin();
		Entry_140dd7620* last = list->end();
		for (; it != last; ++it)
		{
			if (it->info->kind == kind)
			{
				Target_140dd7620* target = it->owner->target;
				if (target)
					FUN_1408422f0(target, DAT_145b5b6d0);
			}
		}
	}
	return 1;
}
}   // namespace f4m_140dd7620

// @f4 0x140dd77d0
namespace f4m_140dd77d0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140dd3030(void* object, PointerPair* pair);

uint32_t FUN_140dd77d0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140dd3030(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140dd77d0

// @f4 0x140dd7880
namespace f4m_140dd7880 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct TypedEntryInfo140dd7880 {
    uint8_t unknown00[0x1a];
    uint8_t type;
};

struct TypedEntry140dd7880 {
    TypedEntryInfo140dd7880* info;
    uint8_t unknown08[0x20];
};

struct TypedEntryArray140dd7880 {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        TypedEntry140dd7880* current;
        Iterator(TypedEntry140dd7880* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        TypedEntry140dd7880* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry140dd7880*>(entries.data)); }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry140dd7880*>(entries.data) + entryCount.size);
    }
};

struct TypedEntrySink140dd7880 {
    void** target;
};

BSSpinLock* FUN_140e7ace0(void* owner) throw();
TypedEntryArray140dd7880* FUN_140e7ad00(void* owner) throw();
void FUN_1400115b0(void* target, TypedEntry140dd7880* entry) throw();

// src: reasoned name (under the owner's lock, passes every entry of the given type to the sink's target)
int CollectEntriesOfType_140dd7880(void* owner, uint8_t type, TypedEntrySink140dd7880* sink)
{
    BSAutoLock guard(FUN_140e7ace0(owner));
    TypedEntryArray140dd7880* array = FUN_140e7ad00(owner);
    if (array) {
        for (TypedEntryArray140dd7880::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            TypedEntry140dd7880* entry = *it;
            if (entry->info->type == type)
                FUN_1400115b0(*sink->target, entry);
        }
    }
    return 1;
}
}   // namespace f4m_140dd7880

// @f4 0x140dd7960
namespace f4m_140dd7960 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140dd2680(void* object, PointerPair* pair);

uint32_t FUN_140dd7960(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140dd2680(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140dd7960

// @f4 0x140dd7a10
namespace f4m_140dd7a10 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dceb90(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dd7a10(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140dceb90(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140dd7a10

// @f4 0x140dd7ce0
namespace f4m_140dd7ce0 {
struct InventoryLists;
struct ReadWriteLock;
struct InventoryEntry;

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
void FUN_140dd2c20(InventoryLists* lists, InventoryEntry* const& entry);

struct Inventory
{
    InventoryLists& GetLists()
    {
        return *reinterpret_cast<InventoryLists*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    }

    ReadWriteLock* GetLock()
    {
        return reinterpret_cast<ReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x78);
    }
};

struct InventoryOwner
{
    Inventory* GetInventory()
    {
        return *reinterpret_cast<Inventory**>(reinterpret_cast<uint8_t*>(this) + 0xf8);
    }
};

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(Inventory* inventory)
    {
        lock = inventory->GetLock();
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_140dd7ce0(InventoryOwner* owner, InventoryEntry* entry)
{
    Inventory* inventory = owner->GetInventory();
    if (inventory)
    {
        InventoryEntry* entryToAdd = entry;
        InventoryReadScope scope;
        scope.Enter(inventory);
        FUN_140dd2c20(&inventory->GetLists(), entryToAdd);
        scope.Leave();
    }
}
}   // namespace f4m_140dd7ce0

// @f4 0x140dd7d30
namespace f4m_140dd7d30 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dc7390(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dd7d30(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140dc7390(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140dd7d30

// @f4 0x140dd7e20
namespace f4m_140dd7e20 {
// Holds the spin lock (if any) for its scope.
struct BSAutoLock_140dd7e20
{
    explicit BSAutoLock_140dd7e20(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock_140dd7e20() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Target_140dd7e20
{
    char pad00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Handler_140dd7e20
{
    void FUN_140e6f680(int arg) throw();
};

struct Entry_140dd7e20
{
    Target_140dd7e20* target;       // 0x00
    char pad08[0x18];
    Handler_140dd7e20* handler;     // 0x20
};

struct EntryArray_140dd7e20
{
    Entry_140dd7e20* begin() { return size == 0 ? 0 : data; }
    Entry_140dd7e20* end() { return size == 0 ? 0 : data + size; }

    Entry_140dd7e20* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

struct Owner_140dd7e20
{
    BSSpinLock* FUN_140e7ace0() throw();
    EntryArray_140dd7e20* FUN_140e7ad00() throw();

    int FUN_140dd7e20(uint8_t type);
};

// Under the owner's lock, notifies the handler of every entry whose target has this type.
int Owner_140dd7e20::FUN_140dd7e20(uint8_t type)
{
    BSAutoLock_140dd7e20 guard(FUN_140e7ace0());
    EntryArray_140dd7e20* entries = FUN_140e7ad00();
    if (entries)
    {
        Entry_140dd7e20* it = entries->begin();
        Entry_140dd7e20* last = entries->end();
        for (; it != last; ++it)
        {
            if (it->target->type == type)
                it->handler->FUN_140e6f680(0);
        }
    }
    return 1;
}
}   // namespace f4m_140dd7e20

// @f4 0x140dd7f00
namespace f4m_140dd7f00 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140dd3100(void* object, PointerPair* pair);

uint32_t FUN_140dd7f00(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140dd3100(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140dd7f00
