// src/f4staging/f4blk_141b70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b7a3d0
namespace f4m_141b7a3d0 {

struct Cursor;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

void FUN_141b7b400(void* array, unsigned int index, unsigned int count);
void FUN_141b76110(Cursor* cursor, int flags);

struct ThreadEvent {
    void* pThread;
    unsigned int eInstance;
};

struct CursorArray {
    Cursor** pBuffer;
    unsigned int capacity;
    unsigned int reserved0;
    unsigned int size;
    unsigned int reserved1;
};

struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

struct ThreadCursor {
    virtual void* ProcessEvent(const ThreadEvent& arEvent, void* formal);

    char base[4];
    BSNonReentrantSpinLock Lock;
    CursorArray CursorA;
    unsigned int TlsSlot;
};

// src: PC_PDB_2019 0x141b7a3d0
void* ThreadCursor::ProcessEvent(const ThreadEvent& arEvent, void* )
{
    if (arEvent.eInstance == 1)
    {

    unsigned long tlsSlot = TlsSlot;
    void* raw = TlsGetValue(tlsSlot);
    Cursor* cursor = (Cursor*)raw;
    if (cursor != nullptr)
    {

    BSNonReentrantSpinLock* pLock = &Lock;
    unsigned int spins = 0;
    while (_InterlockedCompareExchange((long*)&pLock->uiLock, 1, 0) != 0)
    {
        if (spins < 0x2710)
        {
            ++spins;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    CursorArray& pArray = CursorA;
    unsigned int found = 0xFFFFFFFFu;
    for (unsigned int index = 0; index < pArray.size && found == 0xFFFFFFFFu; ++index)
    {
        if (pArray.pBuffer[index] == cursor)
            found = index;
    }
    if (found != 0xFFFFFFFFu)
        FUN_141b7b400(&pArray, found, 1);
    if (pLock != nullptr)
    {
        _mm_mfence();
        _InterlockedExchange((long*)&pLock->uiLock, 0);
    }
    if (found != 0xFFFFFFFF)
        FUN_141b76110(cursor, 1);
    }
    }
    return nullptr;
}
}   // namespace f4m_141b7a3d0

// @f4 0x141b7a6a0
namespace f4m_141b7a6a0 {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint64_t Key() const { return ((uint64_t)uiExt << 32) | uiFile; }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
        bool operator==(const ID& r) const { return (uiDir == r.uiDir) & (Key() == r.Key()); }
        bool operator<(const ID& r) const { return ((Key() < r.Key()) & (uiDir == r.uiDir)) | (uiDir < r.uiDir); }
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            Key KeyA[204];
            uint64_t uiPageIndexA[205];
        };

        struct InteriorPage
        {
            InteriorNode Node;
            uint32_t uiPad;
            uint32_t uiCount;
        };

        static unsigned int QPosForKey(const InteriorNode* apNode, const Key& arKey);
    };

    template <class Key, unsigned int PAGE_SIZE>
    unsigned int PageBasics<Key, PAGE_SIZE>::QPosForKey(const InteriorNode* apNode, const Key& arKey)
    {
        const InteriorPage* pPage = (const InteriorPage*)apNode;
        unsigned int uiLow = 0;
        unsigned int uiHigh = pPage->uiCount;
        while (uiLow < uiHigh)
        {
            unsigned int uiMid = (uiLow + uiHigh) >> 1;
            const Key& rKey = apNode->KeyA[uiMid];
            if (arKey == rKey)
            {
                uiHigh = uiMid;
                break;
            }
            if (arKey < rKey)
                uiHigh = uiMid;
            else
                uiLow = uiMid + 1;
        }
        return uiHigh;
    }
}

// src: PC_PDB_2019 0x141b7a6a0
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QPosForKey(const BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode* apNode, const BSResource::ID& arKey);
}   // namespace f4m_141b7a6a0

// @f4 0x141b7ad40
namespace f4m_141b7ad40 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b7ad40(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b7ad40

// @f4 0x141b7aef0
namespace f4m_141b7aef0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b7aef0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b7aef0
