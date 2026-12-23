// src/f4staging/f4blk_1424a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <Windows.h>
#include "BSScrapArray.h"
#include <windows.h>
#include <string.h>

// @f4 0x1424aa230
namespace f4m_1424aa230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302e348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424aa230(void** self, uint32_t flags) {
    self[1424] = nullptr;
    self[0] = DAT_14302e348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424aa230

// @f4 0x1424aa290
namespace f4m_1424aa290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302e348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424aa290(void** self, uint32_t flags) {
    *self = DAT_14302e348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424aa290

// @f4 0x1424aa2e0
namespace f4m_1424aa2e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Owner_1424aa2e0;

void FUN_1424abb20(Owner_1424aa2e0* owner); // forgets the registration

struct Registration_1424aa2e0
{
    Registration_1424aa2e0* FUN_1424aa2e0(uint32_t flags);

    uint64_t         unk00;
    Owner_1424aa2e0* owner; // 0x08
    void*            unk10; // 0x10
};

// Deleting destructor: clears the registration and frees it when bit 0 is set.
Registration_1424aa2e0* Registration_1424aa2e0::FUN_1424aa2e0(uint32_t flags)
{
    unk10 = NULL;
    FUN_1424abb20(owner);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1424aa2e0

// @f4 0x1424aa350
namespace f4m_1424aa350 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_1424a53b0(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_1424aa350(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_1424aa350(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_1424a53b0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1424aa350

// @f4 0x1424aa3f0
namespace f4m_1424aa3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411eabd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1424aa3f0(void* apArg1, int apArg2)
{
    FUN_1411eabd0(apArg1, apArg2);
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
}   // namespace f4m_1424aa3f0

// @f4 0x1424aa450
namespace f4m_1424aa450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411eac40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1424aa450(void* apArg1, int apArg2)
{
    FUN_1411eac40(apArg1, apArg2);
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
}   // namespace f4m_1424aa450

// @f4 0x1424aa4b0
namespace f4m_1424aa4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424a6cd0(void*, int);

void* FUN_1424aa4b0(void* apArg1, int apArg2)
{
    FUN_1424a6cd0(apArg1, apArg2);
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
}   // namespace f4m_1424aa4b0

// @f4 0x1424aa510
namespace f4m_1424aa510 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* pObject, uint32_t* puiState);
extern "C" void FUN_1424abb20(void* pObject);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// The refcounted pointer held by the object.  src: reasoned name
struct RefCounted;

// The owning object.  src: reasoned name
struct Owner
{
    RefCounted* m_pRef;  // 0x00
};

// Releases the member and optionally frees the object.  src: reasoned name
void* FUN_1424aa510(Owner* pOwner, uint32_t uiFlags)
{
    FUN_1424abb20(pOwner->m_pRef);
    if ((uiFlags & 1) != 0)
        GetMemoryManager()->Deallocate(pOwner, false);
    return pOwner;
}
}   // namespace f4m_1424aa510

// @f4 0x1424aa570
namespace f4m_1424aa570 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302e330[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_1424aa570(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302e330;
    CloseHandle(apArg1->m68);
    CloseHandle(apArg1->m60);
    FUN_141b159c0(apArg1);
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
}   // namespace f4m_1424aa570

// @f4 0x1424aa5f0
namespace f4m_1424aa5f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424a53b0(void*, int);

void* FUN_1424aa5f0(void* apArg1, int apArg2)
{
    FUN_1424a53b0(apArg1, apArg2);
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
}   // namespace f4m_1424aa5f0

// @f4 0x1424aa660
namespace f4m_1424aa660 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPath* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathPtrArray::Add(BSRayCastPath* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPath*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPath**>(data)[index]) BSRayCastPath*(item);
    }
    return index;
}
}   // namespace f4m_1424aa660

// @f4 0x1424aa6c0
namespace f4m_1424aa6c0 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPathRequest* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathRequestPtrArray::Add(BSRayCastPathRequest* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPathRequest*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPathRequest**>(data)[index]) BSRayCastPathRequest*(item);
    }
    return index;
}
}   // namespace f4m_1424aa6c0

// @f4 0x1424aa720
namespace f4m_1424aa720 {
extern void* DAT_142c6ca70;
extern uint32_t FUN_141b10d80(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_1424aa720 {
    void* vftable;
    void* alloc;
};

struct Elem_1424aa720 {
    uint32_t m_o00;
    uint32_t m_o04;
    void* m_o08;
    void* m_o10;
};

uint32_t FUN_1424aa720(void* rcx, Elem_1424aa720* rdx) {
    uint32_t cap = *(uint32_t*)rcx & 0x7FFFFFFFu;
    Functor_1424aa720 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.alloc = rcx;
    uint32_t idx = FUN_141b10d80((char*)rcx + 0x20, &functor, cap, 0x18);
    if (idx != 0xFFFFFFFFu) {
        void* buf = (*(uint32_t*)rcx & 0x80000000u) ? (void*)((char*)rcx + 8) : *(void**)((char*)rcx + 8);
        Elem_1424aa720* dst = (Elem_1424aa720*)((char*)buf + (uint64_t)idx * 0x18);
        if (dst) {
            dst->m_o00 = rdx->m_o00;
            dst->m_o08 = rdx->m_o08;
            if (rdx->m_o08) {
                _InterlockedIncrement((long*)((char*)rdx->m_o08 + 8));
            }
            dst->m_o10 = rdx->m_o10;
            if (rdx->m_o10) {
                _InterlockedIncrement((long*)rdx->m_o10);
            }
        }
    }
    return idx;
}
}   // namespace f4m_1424aa720

// @f4 0x1424aa7c0
namespace f4m_1424aa7c0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

struct Functor_1424aa7c0 {
    void* vftable;
    void* m_o08;
};

struct Elem_1424aa7c0 {
    uint8_t m_o00[0x48];
};

struct Array_1424aa7c0 {
    uint8_t m_o00[8];
    Elem_1424aa7c0* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

extern uint32_t FUN_141b10d80(void* a1, Functor_1424aa7c0* a2, uint32_t a3, uint32_t a4);
extern void FUN_1424cac90(void* a1, const void* a2);

uint32_t FUN_1424aa7c0(Array_1424aa7c0* a1, const void* a2) {
    Functor_1424aa7c0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_o08 = a1;
    uint32_t idx = FUN_141b10d80(a1->m_o18, &functor, a1->m_o10, 0x48);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_1424aa7c0* dst = a1->m_o08 + idx;
        if (dst) {
            FUN_1424cac90(dst, a2);
        }
    }
    return idx;
}
}   // namespace f4m_1424aa7c0

// @f4 0x1424aa840
namespace f4m_1424aa840 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	volatile long u0;
};



unsigned int FUN_1424aa840(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1424aa840

// @f4 0x1424aa8c0
namespace f4m_1424aa8c0 {
struct RefCountedValue_1424aa8c0
{
    long refCount;
};

struct RefHolder_1424aa8c0
{
    RefCountedValue_1424aa8c0* value;
};

struct Owner_1424aa8c0
{
    uint8_t unk00[0x38];
    uint32_t count;
};

RefCountedValue_1424aa8c0** FUN_1424abd60(void* context);

uint32_t FUN_1424aa8c0(Owner_1424aa8c0* owner, RefHolder_1424aa8c0* source)
{
    RefCountedValue_1424aa8c0** slot = FUN_1424abd60(owner);
    if (slot)
    {
        *slot = source->value;
        if (source->value)
            _InterlockedIncrement(&source->value->refCount);
    }
    return owner->count - 1;
}
}   // namespace f4m_1424aa8c0

// @f4 0x1424aa900
namespace f4m_1424aa900 {
struct LockFreeQueue_1424aa900 {
    void* items[0x200];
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

    void FUN_1424aa900(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1424aa900::FUN_1424aa900(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = item;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}
}   // namespace f4m_1424aa900

// @f4 0x1424aa9d0
namespace f4m_1424aa9d0 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPath*));
}
}   // namespace f4m_1424aa9d0

// @f4 0x1424aaa10
namespace f4m_1424aaa10 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPathRequest*));
}
}   // namespace f4m_1424aaa10

// @f4 0x1424aaa50
namespace f4m_1424aaa50 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_1424aaa50();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424aaa50()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1424aaa50

// @f4 0x1424aaa90
namespace f4m_1424aaa90 {
struct BSPathingNode;  // BSPathingNode
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(BSPathingNode) */);
}
}   // namespace f4m_1424aaa90

// @f4 0x1424aaad0
namespace f4m_1424aaad0 {
struct PathManagerMessage;  // PathManagerMessage

// BSTArray<PathManagerMessage, BSTArrayHeapAllocator>
struct PathManagerMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathManagerMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(PathManagerMessage) */);
}
}   // namespace f4m_1424aaad0

// @f4 0x1424aab20
namespace f4m_1424aab20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1424aab20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1424aab20

// @f4 0x1424aab70
namespace f4m_1424aab70 {
struct Item_1424aab70
{
    long refCount;
    uint8_t unk04[0x1c];
    Item_1424aab70* next;
    uint8_t unk28[0x43];
    uint8_t unk6b;
    uint8_t unk6c;
};

struct State_1424aab70
{
    uint8_t unk00[0x58];
    Item_1424aab70** tail;
    HANDLE event;
    uint8_t unk68[0x08];
    long lock;
    uint8_t enabled;
};

bool FUN_1424aab70(State_1424aab70* state, Item_1424aab70** item)
{
    bool acquired;
    if (state->enabled)
        acquired = _InterlockedCompareExchange(&state->lock, 1, 0) == 0;
    else
        acquired = false;

    if (acquired)
    {
        _mm_mfence();
        _InterlockedIncrement(&(*item)->refCount);
        (*item)->next = 0;
        (*item)->unk6b = 0;
        *state->tail = *item;
        state->tail = &(*item)->next;
        (*item)->unk6c = 0;
        _mm_mfence();
        _InterlockedExchange(&state->lock, 0);
        SetEvent(state->event);
    }
    else
    {
        (*item)->unk6c = 1;
    }
    return acquired;
}
}   // namespace f4m_1424aab70

// @f4 0x1424aac00
namespace f4m_1424aac00 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1424aac00(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424aac00

// @f4 0x1424aacb0
namespace f4m_1424aacb0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned __int64 FUN_141b158f0();

unsigned char FUN_1424aacb0(Object* apThis)
{
	if (apThis->u10)
	{
	unsigned __int64 r0 = FUN_141b158f0();
	unsigned __int64 v0 = r0 - apThis->u8;
	if ((__int64)(v0) > (__int64)apThis->u10)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1424aacb0

// @f4 0x1424aace0
namespace f4m_1424aace0 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424aace0

// @f4 0x1424aad10
namespace f4m_1424aad10 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424aad10

// @f4 0x1424aad40
namespace f4m_1424aad40 {
extern "C" void FUN_1424abb20(void* obj);

struct Element_1424aad40 {
    void* ptr;
    uint64_t unk08;
};

struct Array_1424aad40 {
    Element_1424aad40* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void FUN_1424aad40(Array_1424aad40* self, uint8_t deallocate)
{
    Element_1424aad40* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1424aad40* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                FUN_1424abb20(p->ptr);
                ++p;
            }
        }
        if (deallocate != 0) {
            reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_1424aad40

// @f4 0x1424aadb0
namespace f4m_1424aadb0 {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The data of one pathing task.  src: PC_PDB_2019 (class name)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    // PathingTaskData::~PathingTaskData  // src: PC_PDB_2019 0x1424a53b0
    ~PathingTaskData();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1424aadb0
template <>
void BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_1424aadb0

// @f4 0x1424aaf40
namespace f4m_1424aaf40 {
// FUN_1424aaf40: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1424aaf40 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1424aaf40 {
    void FUN_1424aaf40();

    uint64_t       table[0x200];  // 0
    Bucket_1424aaf40 buckets[4];    // 1000
};

void Object_1424aaf40::FUN_1424aaf40()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1424aaf40

// @f4 0x1424aaf80
namespace f4m_1424aaf80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1424a53b0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424abc90(void*, uint8_t);
extern "C" long _InterlockedDecrement(long volatile*);

struct Queue {
    uint8_t pad0[0x8];
    uint8_t* base;
    uint8_t pad10[0x20];
    long** cur;
    uint32_t count;
};

struct Container {
    uint64_t unk0;
    uint64_t limit;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    long** cur;
    uint32_t count;
};

void FUN_1424aaf80(Container* self, uint8_t flag)
{
    long* obj = *self->cur;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(obj) == 0)
        {
            FUN_1424a53b0(obj);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        }
    }
    self->cur = self->cur + 1;
    if ((uint64_t)self->cur >= self->limit + 0x100)
    {
        FUN_1424abc90(self, flag);
    }
    self->count--;
}
}   // namespace f4m_1424aaf80
