// src/f4staging/f4blk_1400e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x1400ed020
namespace f4m_1400ed020 {
struct RefCounted_1400ed020 {
    uint8_t unk00[0x28];
    long refCount28;
};

struct RefCounted2_1400ed020 {
    uint8_t unk00[0x30];
    long refCount30;
};

struct Source_1400ed020 {
    uint32_t value;
    uint32_t pad04;
    RefCounted_1400ed020* first;
    RefCounted2_1400ed020* second;
};

struct Dest_1400ed020 {
    uint32_t value;
    uint32_t pad04;
    RefCounted_1400ed020* first;
    RefCounted2_1400ed020* second;
};

struct Container_1400ed020 {
    uint8_t unk00[0x38];
    uint32_t count;
};

Dest_1400ed020* FUN_1400f2f70(Container_1400ed020* container);

uint32_t FUN_1400ed020(Container_1400ed020* container, Source_1400ed020* source)
{
    Dest_1400ed020* dest = FUN_1400f2f70(container);
    if (dest) {
        dest->value = source->value;
        dest->first = source->first;
        RefCounted_1400ed020* first = source->first;
        if (first)
            _InterlockedIncrement(&first->refCount28);
        dest->first = first;
        dest->second = source->second;
        RefCounted2_1400ed020* second = source->second;
        if (second)
            _InterlockedIncrement(&second->refCount30);
        dest->second = second;
    }
    return container->count - 1;
}
}   // namespace f4m_1400ed020

// @f4 0x1400ed090
namespace f4m_1400ed090 {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void FUN_1400ed090(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::FUN_1400ed090(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace f4m_1400ed090

// @f4 0x1400ed160
namespace f4m_1400ed160 {
// src: PC_PDB_2019 0x1400ed160 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,1024,0>::Add, Shared/FileIO/ModelLoader.cpp):
// reserves a slot on a fixed ring shared by several producers and consumers (sleeping while the ring is full), stores
// the element, then moves the end index past every slot that has been filled.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T, class RefCount>
class BSTSmartPointer;
class BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB
{
	namespace TRI
	{
		class TriData;
		struct DBTraits;
	}
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		void Add(T* apElement);

		T* QueueA[SIZE];                                        // 0000
		__declspec(align(128)) volatile long uiQueueStart;      // 2000
		__declspec(align(128)) volatile long uiQueueFetched;    // 2080
		__declspec(align(128)) volatile long uiQueueEnd;        // 2100
		__declspec(align(128)) volatile long uiQueueAlloced;    // 2180
	};

	template <class T, int SIZE, int FLAGS>
	void PtrMultiProdCons<T, SIZE, FLAGS>::Add(T* apElement)
	{
		long alloced = uiQueueAlloced;
		for (;;)
		{
			if ((((alloced + 1) ^ uiQueueFetched) & (SIZE - 1)) == 0)
			{
				Sleep(0);
				alloced = uiQueueAlloced;
			}
			else if (_InterlockedCompareExchange(&uiQueueAlloced, alloced + 1, alloced) == alloced)
			{
				break;
			}
			else
			{
				alloced = uiQueueAlloced;
			}
		}
		QueueA[alloced & (SIZE - 1)] = apElement;

		for (long end = uiQueueEnd; QueueA[end & (SIZE - 1)] != 0; end = uiQueueEnd)
		{
			if (uiQueueEnd == uiQueueAlloced)
				break;
			if (_InterlockedCompareExchange(&uiQueueEnd, end + 1, end) != end)
				break;
		}
	}
}

typedef BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> TriDB;
typedef BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
	BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, TriDB>::CArgs> TriEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<TriEntry, TriDB>, 512>::StreamRequest TriStreamRequest;

template void BSTLocklessQueue::PtrMultiProdCons<TriStreamRequest, 1024, 0>::Add(TriStreamRequest* apElement);
}   // namespace f4m_1400ed160

// @f4 0x1400ed230
namespace f4m_1400ed230 {
extern "C" void (__stdcall* DAT_142c175b8)(unsigned long dwMilliseconds);   // __imp_Sleep

template <class T> class NiPointer { public: T* m_pObject; };
class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource {
template <class T> class EntryDB {};
template <class T, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class T, class Traits> class Entry {};
template <class E, class DB> class RHandleType {};
template <class H, int N> struct StreamerTraits { struct StreamRequest {}; };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TexDB;
typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TexDB>::CArgs>, TexDB>, 1024>::StreamRequest TexRequest;
namespace BSTLocklessQueue {
template <class T, unsigned N, int I>
class PtrMultiProdCons {
public:
    enum { kMask = N - 1 };
    void Add(T* apElement);
    T* pData[N];                   // 0000
    uint64_t unk4000;
    uint64_t unk4008;
    uint64_t unk4010;
    uint64_t unk4018;
    uint64_t unk4020;
    uint64_t unk4028;
    uint64_t unk4030;
    uint64_t unk4038;
    uint64_t unk4040;
    uint64_t unk4048;
    uint64_t unk4050;
    uint64_t unk4058;
    uint64_t unk4060;
    uint64_t unk4068;
    uint64_t unk4070;
    uint64_t unk4078;
    volatile long uiReadIndex;     // 4080
    uint32_t unk4084;
    uint64_t unk4088;
    uint64_t unk4090;
    uint64_t unk4098;
    uint64_t unk40a0;
    uint64_t unk40a8;
    uint64_t unk40b0;
    uint64_t unk40b8;
    uint64_t unk40c0;
    uint64_t unk40c8;
    uint64_t unk40d0;
    uint64_t unk40d8;
    uint64_t unk40e0;
    uint64_t unk40e8;
    uint64_t unk40f0;
    uint64_t unk40f8;
    volatile long uiCommitIndex;   // 4100
    uint32_t unk4104;
    uint64_t unk4108;
    uint64_t unk4110;
    uint64_t unk4118;
    uint64_t unk4120;
    uint64_t unk4128;
    uint64_t unk4130;
    uint64_t unk4138;
    uint64_t unk4140;
    uint64_t unk4148;
    uint64_t unk4150;
    uint64_t unk4158;
    uint64_t unk4160;
    uint64_t unk4168;
    uint64_t unk4170;
    uint64_t unk4178;
    volatile long uiWriteIndex;    // 4180
    uint32_t unk4184;
    uint64_t unk4188;
    uint64_t unk4190;
    uint64_t unk4198;
    uint64_t unk41a0;
    uint64_t unk41a8;
    uint64_t unk41b0;
    uint64_t unk41b8;
    uint64_t unk41c0;
    uint64_t unk41c8;
    uint64_t unk41d0;
    uint64_t unk41d8;
    uint64_t unk41e0;
    uint64_t unk41e8;
    uint64_t unk41f0;
    uint64_t unk41f8;
};
}

// src: PC_PDB_2019 0x1400ed230
template <>
void BSTLocklessQueue::PtrMultiProdCons<TexRequest, 2048, 0>::Add(TexRequest* apElement) {
    unsigned long uiCur = uiWriteIndex;
    for (;;) {
        unsigned long uiNext = uiCur + 1;
        if (((uiReadIndex ^ uiNext) & kMask) == 0) {
            DAT_142c175b8(0);
            uiCur = uiWriteIndex;
            continue;
        }
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiWriteIndex, uiNext, uiCur)) == uiCur)
            break;
        uiCur = uiWriteIndex;
    }
    pData[uiCur & kMask] = apElement;
    unsigned long uiCommit = uiCommitIndex;
    while (pData[uiCommit & kMask]) {
        if (uiCommitIndex == uiWriteIndex)
            break;
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiCommitIndex, uiCommit + 1, uiCommit)) != uiCommit)
            break;
        uiCommit = uiCommitIndex;
    }
}
}   // namespace f4m_1400ed230

// @f4 0x1400ed300
namespace f4m_1400ed300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1300];
    Object2* m1300; // +0x1300
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141ca2240(void*);
void FUN_141ca2640(void*);

void FUN_1400ed300(Object* apArg1)
{
    void* value = apArg1->m1300;
    FUN_141ca2640(&apArg1->m1300->m100);
    FUN_141ca2240(value);
}
}   // namespace f4m_1400ed300

// @f4 0x1400ed330
namespace f4m_1400ed330 {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence (uiinitFence)

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

typedef BSSimpleList<const char*> StringList;

// A list node built by new BSSimpleList<const char*>(item): the shared template has no constructor yet.
struct StringListNode : StringList
{
    StringListNode(const char* const& arItem)
    {
        m_item = arItem;
        m_pkNext = 0;
    }
};

// src: PC_PDB_2019 0x1400ed330: BSSimpleList<const char*>::AddHead(const char* const& item,
// BSSimpleList<const char*>* (*)(const char*, void*), void* apArg) (Shared/FileIO/ModelLoader.cpp), a member of the
// shared template written free. A non-empty head moves into a new second node (made by the callback when one is
// given), then the item becomes the head.
void FUN_1400ed330(StringList* apList, const char* const& arItem, StringList* (*apCreateFn)(const char*, void*), void* apArg)
{
    if (!arItem)
        return;

    if (!apList->m_item) {
        apList->m_item = arItem;
    } else {
        StringList* pNode = apCreateFn ? apCreateFn(apList->m_item, apArg)
                                       : new (MemoryManager::GetSingleton().Allocate(sizeof(StringList), 0, false)) StringListNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = arItem;
    }
}
}   // namespace f4m_1400ed330

// @f4 0x1400ed3e0
namespace f4m_1400ed3e0 {
// src: PC_PDB_2019 0x1400ed3e0

namespace Scaleform
{
    class SysAllocMalloc;
}

// The process-wide memory manager. It keeps its state in a static buffer and a
// one-time initialisation fence, and records each request's size and alignment
// in a single byte each.
class MemoryManager
{
    friend class Scaleform::SysAllocMalloc;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool irremovable);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace Scaleform
{
    class SysAllocMalloc
    {
    public:
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    };

    void* SysAllocMalloc::Alloc(unsigned __int64 size, unsigned __int64 align)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate((unsigned char)size, (unsigned char)align, true);
    }
}
}   // namespace f4m_1400ed3e0

// @f4 0x1400ed430
namespace f4m_1400ed430 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1400ed430(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator::FUN_1400ed430(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry), 0, false);
}
}   // namespace f4m_1400ed430

// @f4 0x1400ed510
namespace f4m_1400ed510 {
struct Page
{
    unsigned char data[0xc00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0xc00 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_1400ed510(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_1400ed510(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_1400ed510

// @f4 0x1400ed580
namespace f4m_1400ed580 {
struct Page
{
    unsigned char data[0x30];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x30 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_1400ed580(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_1400ed580(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_1400ed580

// @f4 0x1400ed670
namespace f4m_1400ed670 {
// A pointer wrapper passed by value.  src: reasoned name
struct TargetRef {
    void* m_pTarget;   // +0x00
};

// Applies the operation to the shifted target.  src: traced callee
extern "C" void FUN_141c95ac0(void* pTarget, void* pArg, void* pValue,
                              void* pExtra);

// Forwards the operation to the target at offset 0x20 of the last argument.
// src: reasoned name
void FUN_1400ed670(void* unused, void* pTarget, void* pArg, void* pValue,
                   TargetRef ref)
{
    (void)unused;

    FUN_141c95ac0(pTarget, pArg, pValue, (char*)ref.m_pTarget + 0x20);
}
}   // namespace f4m_1400ed670

// @f4 0x1400ed6a0
namespace f4m_1400ed6a0 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void FUN_14035c350(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void FUN_1400ed6a0(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    FUN_14035c350(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace f4m_1400ed6a0

// @f4 0x1400ed6d0
namespace f4m_1400ed6d0 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void FUN_14066b550(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void FUN_1400ed6d0(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    FUN_14066b550(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace f4m_1400ed6d0

// @f4 0x1400ed700
namespace f4m_1400ed700 {
struct TimeBudget {
    int64_t startedAt;
    int64_t duration;
};
extern int64_t FUN_141b158f0();
// src: reasoned — tests the signed elapsed time against a stored duration.
bool HasExceededTimeBudget(const TimeBudget* budget)
{
    return FUN_141b158f0() - budget->startedAt > budget->duration;
}
}   // namespace f4m_1400ed700

// @f4 0x1400ed810
namespace f4m_1400ed810 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObjA_1400ed810 {
    virtual void Destroy(uint32_t flags);
    uint8_t pad08[0x28];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct RefSubB_1400ed810 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        long prev = _InterlockedExchangeAdd(&refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct RefObjB_1400ed810 {
    uint8_t pad00[0x20];
    RefSubB_1400ed810 sub;

    void DecRef() {
        sub.DecRef();
    }
};

struct Item_1400ed810 {
    uint64_t f00;
    RefObjB_1400ed810* pB;
    RefObjA_1400ed810* pA;

    ~Item_1400ed810() {
        if (pA) {
            pA->DecRef();
        }
        if (pB) {
            pB->DecRef();
        }
    }
};

struct Page_1400ed810 {
    Item_1400ed810 items[128];
    Page_1400ed810* next;
};

struct ChunkQueue_1400ed810 {
    uint64_t unk00;
    Page_1400ed810* head;
    Page_1400ed810** tailNext;
    Page_1400ed810* tail;
    Page_1400ed810* freeList;
    Item_1400ed810* headPtr;
    Item_1400ed810* curItem;
    uint32_t count;

    void PopFrontPage(Page_1400ed810* cur, Page_1400ed810* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1400ed810
void ChunkQueue_1400ed810::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1400ed810();
        Page_1400ed810* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page_1400ed810* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1400ed810

// @f4 0x1400ed9a0
namespace f4m_1400ed9a0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60();
    const char* data;
};

struct Block_1400ed9a0
{
    BSFixedString_FUN_141b41e60* Items() { return (BSFixedString_FUN_141b41e60*)items; }

    uint64_t items[6];              // 0x00
    Block_1400ed9a0* next;          // 0x30
};

struct StringQueue_1400ed9a0
{
    void* unk00;                                // 0x00
    Block_1400ed9a0* head;                      // 0x08
    Block_1400ed9a0** tailLink;                 // 0x10
    Block_1400ed9a0* tail;                      // 0x18
    Block_1400ed9a0* freeList;                  // 0x20
    BSFixedString_FUN_141b41e60* writePtr;      // 0x28
    BSFixedString_FUN_141b41e60* readPtr;       // 0x30
    uint32_t count;                             // 0x38

    void FUN_141b138c0(Block_1400ed9a0* block);

    void PopBlock(bool freeBlock)
    {
        Block_1400ed9a0* next = head->next;
        if (head == tail)
        {
            writePtr = 0;
            readPtr = 0;
            tailLink = &head;
            tail = 0;
        }
        else
            readPtr = next->Items();
        if (freeBlock)
            FUN_141b138c0(head);
        else
        {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void FUN_1400ed9a0(bool freeBlocks);
};

void StringQueue_1400ed9a0::FUN_1400ed9a0(bool freeBlocks)
{
    while (count)
    {
        readPtr->~BSFixedString_FUN_141b41e60();
        Block_1400ed9a0* block = head;
        ++readPtr;
        if (readPtr >= (BSFixedString_FUN_141b41e60*)&block->next)
            PopBlock(freeBlocks);
        --count;
    }
    while (head)
        PopBlock(freeBlocks);
    tail = 0;
    writePtr = 0;
    readPtr = 0;
    tailLink = &head;
    if (freeBlocks)
    {
        while (freeList)
        {
            Block_1400ed9a0* next = freeList->next;
            FUN_141b138c0(freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1400ed9a0

// @f4 0x1400edb70
namespace f4m_1400edb70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object6* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void FUN_1400f2a10(Object*, int);

void FUN_1400edb70(Object* abFreeMemory, unsigned char apArg1)
{
    Object2* value4 = abFreeMemory->m30;
    if (abFreeMemory->m30->m10 != 0)
    {
        void* value = abFreeMemory->m30;
        Object3* value2 = abFreeMemory->m30->m10;
        long count0 = _InterlockedDecrement((long*)&abFreeMemory->m30->m10->m30);
        if (count0 == 0)
        {
            value2->vf0(-1 + 2);
        }
        value4 = (Object2*)value;
    }
    int value8 = -1;
    if (value4->m8 != 0)
    {
        Object5* sub = (Object5*)&value4->m8->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = result2;
    }
    Object6* value9 = abFreeMemory->m8;
    (*(__int64*)&abFreeMemory->m30) += 0x18;
    if ((void*)abFreeMemory->m30 >= (void*)&value9->mc00)
    {
        FUN_1400f2a10(abFreeMemory, apArg1);
    }
    --abFreeMemory->m38;
}
}   // namespace f4m_1400edb70

// @f4 0x1400edc10
namespace f4m_1400edc10 {
// FUN_141b41e60 is a one-instruction thunk to FUN_141b42fd0 in the executable.
extern "C" void FUN_141b41e60(void* item);
extern "C" void FUN_1400f2a90(void* self, bool flag);

// A fixed-size window of eight-byte entries with a move-on helper.
struct Owner {
    uint64_t unk00;   // 0x00
    uint8_t* data;    // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint8_t* cursor;  // 0x30
    uint32_t count;   // 0x38
};

void FUN_1400edc10(Owner* self, bool flag)
{
    FUN_141b41e60(self->cursor);
    self->cursor += 8;
    if (self->cursor >= self->data + 0x30)
        FUN_1400f2a90(self, flag);
    --self->count;
}
}   // namespace f4m_1400edc10
