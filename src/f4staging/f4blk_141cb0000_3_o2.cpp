// src/f4staging/f4blk_141cb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <Windows.h>

// @f4 0x141cb3010
namespace f4m_141cb3010 {
extern "C" void FUN_141cb3630(void* self);

extern "C" void FUN_141cb3010(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        FUN_141cb3630(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141cb3010

// @f4 0x141cb3520
namespace f4m_141cb3520 {
struct BSFixedString
{
    ~BSFixedString();
};

void FUN_141b10bf0(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void FUN_141cb3520(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        FUN_141b10bf0(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb3520

// @f4 0x141cb35a0
namespace f4m_141cb35a0 {
struct EntryNode_141cb35a0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_141cb35a0* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_141cb35a0* apEntry);

struct QueueSlot_141cb35a0 {
    EntryNode_141cb35a0* pHead;
    EntryNode_141cb35a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141cb35a0* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_141cb35a0 {
    QueueSlot_141cb35a0 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141cb35a0* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_141cb35a0 {
    uint64_t aHeader[17632];
    BucketQueue_141cb35a0 ReleaseQueue;
};

extern "C" EntryDBMgr_141cb35a0* DAT_1458d0800;

struct RHandle_141cb35a0 {
    EntryNode_141cb35a0* pEntry;
    ~RHandle_141cb35a0();
};

// src: PC_PDB_2019 0x141cb35a0
RHandle_141cb35a0::~RHandle_141cb35a0() {
    EntryNode_141cb35a0* entry = pEntry;
    if (entry) {
        EntryDBMgr_141cb35a0* db = DAT_1458d0800;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141cb35a0

// @f4 0x141cb3600
namespace f4m_141cb3600 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_141cb2dd0(void* apThis);
extern void* DAT_142e2ef68[];

void FUN_141cb3600(Object* apThis)
{
	FUN_141cb2dd0(&apThis->k18);
	apThis->pVtable = DAT_142e2ef68;
}
}   // namespace f4m_141cb3600

// @f4 0x141cb36f0
namespace f4m_141cb36f0 {
struct BSFixedString
{
    ~BSFixedString();
};

void FUN_141b10c00(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void FUN_141cb36f0(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        FUN_141b10c00(link);
    object->string.~BSFixedString();
}
}   // namespace f4m_141cb36f0

// @f4 0x141cb3770
namespace f4m_141cb3770 {
// One 0x18-byte inline element of the record.  src: reasoned name
struct Entry
{
    uint64_t field0;    // +0x00
    uint32_t field8;    // +0x08
    uint32_t fieldc;    // +0x0c
    uint16_t field10;   // +0x10
    uint16_t field12;   // +0x12
    uint32_t pad14;     // +0x14

    Entry& operator=(const Entry& other)
    {
        field0 = other.field0;
        field8 = other.field8;
        fieldc = other.fieldc;
        field10 = other.field10;
        field12 = other.field12;
        return *this;
    }
};

// The 0x80-byte record copied here.  src: reasoned name
struct Record
{
    uint32_t field0;        // +0x00
    uint32_t field4;        // +0x04
    uint32_t field8;        // +0x08
    uint8_t  fieldc;        // +0x0c
    uint8_t  count;         // +0x0d
    uint16_t offset;        // +0x0e
    uint8_t  field10[8];    // +0x10
    uint8_t  inlineData[0x60];   // +0x18
    void*    ref;           // +0x78
};

extern "C" void* FUN_141b41ed0(void* dest, const void* source);

// Copies one record, including its inline element array.  src: reasoned name
Record* FUN_141cb3770(Record* self, const Record* source)
{
    self->field8 = source->field8;

    uint64_t packed = ((uint64_t)source->field4 << 32) | source->field0;
    self->field0 = (uint32_t)packed;
    self->field4 = (uint32_t)(packed >> 32);

    self->fieldc = source->fieldc;
    self->count = source->count;
    self->offset = source->offset;
    *(uint64_t*)self->field10 = *(const uint64_t*)source->field10;
    self->field10[7] = 0;

    FUN_141b41ed0(&self->ref, &source->ref);

    Entry* destEntry = (Entry*)((char*)self + self->offset);
    const Entry* srcEntry = (const Entry*)((const char*)source + source->offset);
    uint32_t count = source->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        *destEntry++ = *srcEntry++;
    }

    return self;
}
}   // namespace f4m_141cb3770

// @f4 0x141cb39f0
namespace f4m_141cb39f0 {
uint64_t FUN_141cb5540(uint64_t, uint64_t, uint64_t);
uint64_t FUN_141cb5bb0(uint64_t, uint64_t, uint64_t);

uint32_t FUN_141cb39f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    const uint64_t callResult1 = FUN_141cb5540((value2 + 0x999f8), value3, arg2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    FUN_141cb5bb0((value5 + 0x999f8), value7, value6);
    return 1;
}
}   // namespace f4m_141cb39f0

// @f4 0x141cb3a64
namespace f4m_141cb3a64 {
namespace BSTextureStreamer {

struct ManagerPrimaryBase_141cb3a64 {
    virtual ~ManagerPrimaryBase_141cb3a64();
    char pad[0x48];
};

struct ManagerSecondaryBase_141cb3a64 {
    virtual ~ManagerSecondaryBase_141cb3a64();
};

class Manager : public ManagerPrimaryBase_141cb3a64, public ManagerSecondaryBase_141cb3a64 {
public:
    // src: RTTI 0x141cb3a64
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable_141cb3a64() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141cb3a64<BSTextureStreamer::Manager>();
}   // namespace f4m_141cb3a64

// @f4 0x141cb3a70
namespace f4m_141cb3a70 {
namespace BSResource
{
    struct NameFoundEvent;
    namespace Archive2
    {
        class RegisteredEvent;
    }
}

// src: RTTI, thread state inferred from the event sink base offsets
class BSThread
{
public:
    virtual ~BSThread();

private:
    CRITICAL_SECTION lock;
    HANDLE thread;
    DWORD ownerThreadID;
    DWORD threadID;
    bool running;
    const char* name;
};

// src: RTTI
namespace BSTextureStreamer
{
    class ManagerThread : public BSThread
    {
        BSTEventSink<BSResource::NameFoundEvent> nameFoundSink;
    };

    class Manager : public ManagerThread,
                    public BSTEventSink<BSResource::Archive2::RegisteredEvent>
    {
    public:
        virtual ~Manager();
        Manager();
    };
}

// src: PC_PDB_2019 0x141cb3a70
// src: RTTI, the event sink bases share Manager's virtual destructor.
BSTextureStreamer::Manager::Manager()
{
}
}   // namespace f4m_141cb3a70

// @f4 0x141cb3a7c
namespace f4m_141cb3a7c {
namespace BSTextureStreamer {

struct ManagerPrimaryBase_141cb3a7c {
    virtual ~ManagerPrimaryBase_141cb3a7c();
    char pad[0x58];
};

struct ManagerSecondaryBase_141cb3a7c {
    virtual ~ManagerSecondaryBase_141cb3a7c();
};

class Manager : public ManagerPrimaryBase_141cb3a7c, public ManagerSecondaryBase_141cb3a7c {
public:
    // src: RTTI 0x141cb3a7c
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable_141cb3a7c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141cb3a7c<BSTextureStreamer::Manager>();
}   // namespace f4m_141cb3a7c

// @f4 0x141cb3a90
namespace f4m_141cb3a90 {
namespace BSTextureStreamer
{
	struct NativeDesc
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
		uint64_t q8, q9, q10, q11, q12, q13, q14, q15;
	};

	struct TextureRequest
	{
		TextureRequest(bool abForceSRGB = true);

		NativeDesc Desc;
		uint32_t uiUncompressedSizes0;
		uint32_t uiUncompressedSizes1;
		uint32_t uiUncompressedSizes2;
		uint32_t uiUncompressedSizes3;
		uint64_t uiParentAndBlack;
		TextureRequest* pLeft;
		TextureRequest* pRight;
		TextureRequest** ppRoot;
		TextureRequest* pNext;
		TextureRequest* pAuxBatchLink;
		uint64_t Handle;
		void* spTexture;
		const char* Name;
		volatile uint32_t* puiUserTag;
		void* pInputBuffer;
		uint32_t uiMinLODOrSlice;
		uint32_t uiPriority;
		uint32_t uiReqID;
		uint32_t uiTotalLoadSize;
		volatile uint32_t uiIoTag;
		uint32_t uiIoTagValue;
		uint16_t usFirstDesiredChunk;
		uint16_t usLastDesiredChunk;
		uint32_t eType;
		bool bForceSRGB;
		bool bAllowDegrade;
		bool bEscalated;
		bool bQueueAllocated;
		bool bNeedTagSignal;
		bool bDegradeInProgress;
	};
}

// src: PC_PDB_2019 0x141cb3a90
BSTextureStreamer::TextureRequest g_textureRequests[2];
}   // namespace f4m_141cb3a90

// @f4 0x141cb3b40
namespace f4m_141cb3b40 {
// src: PC_PDB_2019 0x141cb3b40
// BSMain/BSTextureStreamer.cpp: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

void* FUN_141cb3b40(StreamPointer* pPointer, unsigned int uiFlags)
{
    pPointer->~StreamPointer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pPointer, false);
    return pPointer;
}
}   // namespace f4m_141cb3b40

// @f4 0x141cb3bd0
namespace f4m_141cb3bd0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141cb3bd0 {
    uint8_t unk00[0x78];
};

extern "C" Cls_141cb3bd0* FUN_141cb3bd0(Cls_141cb3bd0* self, uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x78);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cb3bd0

// @f4 0x141cb3c30
namespace f4m_141cb3c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cb30c0(void*, int);

void* FUN_141cb3c30(void* apArg1, int apArg2)
{
    FUN_141cb30c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cb3c30

// @f4 0x141cb3c90
namespace f4m_141cb3c90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141cb3c90(void** self, uint32_t flags) {
    *self = DAT_142e2ef88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3c90

// @f4 0x141cb3ce0
namespace f4m_141cb3ce0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef68[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141cb3ce0(void** self, uint32_t flags) {
    *self = DAT_142e2ef68;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3ce0

// @f4 0x141cb3d30
namespace f4m_141cb3d30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_141cb2dd0(void* apThis);
extern void* DAT_142e2ef68[];

Object* FUN_141cb3d30(Object* apThis, unsigned int auiFlags)
{
	FUN_141cb2dd0(&apThis->k18);
	apThis->pVtable = DAT_142e2ef68;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cb3d30

// @f4 0x141cb3da0
namespace f4m_141cb3da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cb3630(void*, int);

void* FUN_141cb3da0(void* apArg1, int apArg2)
{
    FUN_141cb3630(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cb3da0

// @f4 0x141cb3e00
namespace f4m_141cb3e00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141cb3e00(void** self, uint32_t flags) {
    *self = DAT_142e2ef88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3e00

// @f4 0x141cb3e50
namespace f4m_141cb3e50 {
struct RefObject {
    char pad[0xc];
    volatile long refs;

    void AddRef() {
        long seen = refs;
        long expected;
        do {
            expected = seen;
            seen = _InterlockedCompareExchange(&refs, expected + 0x1000, expected);
        } while (seen != expected);
    }
};

struct RefArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
    RefObject** items() { return (RefObject**)data; }
};

uint32_t FUN_141cb3e50(RefArray* self, RefObject** item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xFFFFFFFF) {
        RefObject** slot = self->items() + index;
        if (slot) {
            *slot = *item;
            RefObject* obj = *item;
            if (obj)
                obj->AddRef();
        }
    }
    return index;
}
}   // namespace f4m_141cb3e50

// @f4 0x141cb3ed0
namespace f4m_141cb3ed0 {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct ConcurrentRing
{
    QueueItem* slots[64];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void FUN_141cb3ed0(ConcurrentRing* queue, QueueItem* item)
{
    long position = queue->reserved.index;
    for (;;)
    {
        const long next = position + 1;
        if (((queue->consumed.index ^ next) & 0x3f) == 0)
        {
            Sleep(0);
        }
        else if (_InterlockedCompareExchange(&queue->reserved.index, next, position) == position)
        {
            break;
        }
        position = queue->reserved.index;
    }

    position &= 0x3f;
    queue->slots[position] = item;
    long published = queue->published.index;
    uint32_t slot = published & 0x3f;
    while (queue->slots[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, published + 1, published) == published)
    {
        published = queue->published.index;
        slot = published & 0x3f;
    }
}
}   // namespace f4m_141cb3ed0

// @f4 0x141cb3f90
namespace f4m_141cb3f90 {
struct LockFreeQueue_141cb3f90 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_141cb3f90(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141cb3f90::FUN_141cb3f90(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_141cb3f90
