// src/f4staging/f4blk_141cd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <DirectXMath.h>

// @f4 0x141cd0180
namespace f4m_141cd0180 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void* DAT_146098e30;   // singleton instance

void FUN_141b50370(void* worker);
void FUN_141ccfeb0(void* member);
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct Array_141cd0180
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Service_141cd0180
{
public:
    ~Service_141cd0180();

    void* vtable00;                    // 0x00
    char member08[0x18];               // 0x08
    Array_141cd0180 items;             // 0x20
    void* handle;                      // 0x38
    char worker40[0x8];                // 0x40
};

// Stops the worker, closes the handle, tears down the item array and the member at 0x08, and clears the singleton.
Service_141cd0180::~Service_141cd0180()
{
    FUN_141b50370(worker40);
    CloseHandle(handle);
    Array_141cd0180* array = &items;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
    FUN_141ccfeb0(member08);
    DAT_146098e30 = 0;
}
}   // namespace f4m_141cd0180

// @f4 0x141cd0210
namespace f4m_141cd0210 {
extern "C" void FUN_141b13f30(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e28;
}

extern "C" void FUN_141cd0210(void* self)
{
    
    
    
    
    
    FUN_141b13f30((uint8_t*)self + 8);
    DAT_146098e28 = 0;
}
}   // namespace f4m_141cd0210

// @f4 0x141cd0230
namespace f4m_141cd0230 {
extern "C" void FUN_141b13f30(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e38;
}

extern "C" void FUN_141cd0230(void* self)
{
    
    
    
    
    
    FUN_141b13f30((uint8_t*)self + 8);
    DAT_146098e38 = 0;
}
}   // namespace f4m_141cd0230

// @f4 0x141cd0250
namespace f4m_141cd0250 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141cd0250(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141cd0250

// @f4 0x141cd0290
namespace f4m_141cd0290 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141cd0290(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141cd0290

// @f4 0x141cd0500
namespace f4m_141cd0500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141cd0500(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cd0500

// @f4 0x141cd0550
namespace f4m_141cd0550 {
// The culling process's virtual table.
extern const void* const DAT_142e31158[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct CullingSubobject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct DeletingMember
{
    virtual ~DeletingMember();
};

struct RefCountedHandle;

// A culling process: holds the scene culler state and releases it when destroyed.
struct BSCullingProcess
{
    const void* const* vtable; // 0x000
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CullingSubobject unk128;   // 0x128
    DeletingMember* unk150;    // 0x150
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    RefCountedHandle* unk190;  // 0x190
};

struct RefCountedHandle
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

void FUN_141ccffe0(CullingSubobject* subobject);
void FUN_141bc4a40(BSCullingProcess* object);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, BSCullingProcess* object, int mode);

void* FUN_141cd0550(BSCullingProcess* object, uint32_t flags)
{
    object->vtable = DAT_142e31158;

    if (object->unk150)
        delete object->unk150;

    RefCountedHandle* handle = object->unk190;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->DeleteThis();

    FUN_141ccffe0(&object->unk128);
    FUN_141bc4a40(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141cd0550

// @f4 0x141cd05f0
namespace f4m_141cd05f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cd0180(void*, int);

void* FUN_141cd05f0(void* apArg1, int apArg2)
{
    FUN_141cd0180(apArg1, apArg2);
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
}   // namespace f4m_141cd05f0

// @f4 0x141cd0650
namespace f4m_141cd0650 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};


Object* FUN_141cd0650(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cd0650

// @f4 0x141cd06c0
namespace f4m_141cd06c0 {
// Deleting destructor of a singleton: destroys the member at +0x08, clears the singleton pointer and, when bit 0 of
// the flags is set, frees the object to the game heap; returns the object.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Member08
{
	void FUN_141b13f30();
};

struct Singleton141cd06c0
{
	Singleton141cd06c0* FUN_141cd06c0(uint32_t a_flags);

	uint64_t unk00;   // 00
	Member08 unk08;   // 08
};

extern Singleton141cd06c0* DAT_146098e28;

Singleton141cd06c0* Singleton141cd06c0::FUN_141cd06c0(uint32_t a_flags)
{
	unk08.FUN_141b13f30();
	DAT_146098e28 = 0;
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, false);
	}
	return this;
}
}   // namespace f4m_141cd06c0

// @f4 0x141cd0730
namespace f4m_141cd0730 {
extern "C" void FUN_141b13f30(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_146098e38;

extern "C" void* FUN_141cd0730(void* self, uint32_t flags)
{
    FUN_141b13f30(static_cast<uint8_t*>(self) + 8);
    DAT_146098e38 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cd0730

// @f4 0x141cd07b0
namespace f4m_141cd07b0 {
// Two flags that start as set and clear.  src: reasoned (stored as one 16-bit 1)
struct BatchFlags {
    BatchFlags() : enabled(true), flag2(false) {}

    bool enabled;
    bool flag2;
};

// CullingJob::BatchCull::BatchParam  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BatchParam {
    BatchParam() : object0(0), object1(0), object2(0), object3(0), object4(0), object5(0), object6(0), object7(0), object8(0), object9(0), object10(0), object11(0),
        count(0) {}

    void* object0;  // src: reasoned (cleared)
    void* object1;  // src: reasoned (cleared)
    void* object2;  // src: reasoned (cleared)
    void* object3;  // src: reasoned (cleared)
    void* object4;  // src: reasoned (cleared)
    void* object5;  // src: reasoned (cleared)
    void* object6;  // src: reasoned (cleared)
    void* object7;  // src: reasoned (cleared)
    void* object8;  // src: reasoned (cleared)
    void* object9;  // src: reasoned (cleared)
    void* object10;  // src: reasoned (cleared)
    void* object11;  // src: reasoned (cleared)
    uint32_t count;  // src: reasoned (0)
    BatchFlags flags;  // src: reasoned
};

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BatchParamArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BatchParam));
    if (index != (uint32_t)-1) {
        new (&static_cast<BatchParam*>(data)[index]) BatchParam;
    }
    return index;
}
}   // namespace f4m_141cd07b0

// @f4 0x141cd0840
namespace f4m_141cd0840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141cd0840();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141cd0840()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace f4m_141cd0840

// @f4 0x141cd0880
namespace f4m_141cd0880 {
typedef uint64_t code_t(...);

extern "C" uint64_t FUN_141cd07b0(int64_t *a1);

void FUN_141cd0880(int64_t a1, uint64_t a2, uint8_t a3, uint8_t a4,
                   int64_t *a5, uint64_t a6, uint64_t a7)
{
    uint32_t u3;
    uint64_t *pu4;
    int64_t *pl2;

    if (*(uint32_t *)(a1 + 0x18) < *(uint32_t *)(a1 + 0x10)) {
        u3 = (uint32_t)FUN_141cd07b0((int64_t *)(a1 + 8));
        pu4 = (uint64_t *)((uint64_t)u3 * 0x68 + *(int64_t *)(a1 + 8));
        *(pu4 + 1) = a6;
        *pu4 = a2;
        *(pu4 + 2) = a7;
        pl2 = (int64_t *)pu4[3];
        if (pl2 != a5) {
            if (a5 != (int64_t *)0) {
                _InterlockedIncrement((long *)((uint8_t *)a5 + 8));
            }
            pu4[3] = (uint64_t)a5;
            if (pl2 != (int64_t *)0) {
                long refCount = _InterlockedDecrement((long *)((uint8_t *)pl2 + 8));
                if (refCount == 0) {
                    (**(code_t **)(*pl2 + 8))();
                }
            }
        }
        *(uint8_t *)((uint8_t *)pu4 + 0x65) = a3;
        *(uint8_t *)((uint8_t *)pu4 + 0x64) = a4;
    }
}
}   // namespace f4m_141cd0880

// @f4 0x141cd0920
namespace f4m_141cd0920 {
struct Entry_141cd0920
{
    char pad00[0x10];
    void* target;               // 0x10
    uint32_t flags;             // 0x18
    uint32_t pad1c;

    bool Skip() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Source_141cd0920
{
    char pad00[0x168];
    Entry_141cd0920* entries;   // 0x168
    uint32_t pad170[2];
    uint32_t count;             // 0x178

    Entry_141cd0920* begin() { return count == 0 ? 0 : entries; }
    Entry_141cd0920* end() { return count == 0 ? 0 : entries + count; }
};

void FUN_1427d25f0(Source_141cd0920* source, bool flag) throw();

struct Owner_141cd0920
{
    void FUN_141cd0920(Source_141cd0920* source, void* extra);
    void FUN_141ccdcc0(void* target, Entry_141cd0920* entry, bool a, bool b, bool c, void* extra);
};

void Owner_141cd0920::FUN_141cd0920(Source_141cd0920* source, void* extra)
{
    FUN_1427d25f0(source, true);
    Entry_141cd0920* it = source->begin();
    Entry_141cd0920* last = source->end();
    for (; it != last; ++it)
    {
        if (!it->Skip())
            FUN_141ccdcc0(it->target, it, it->Bit2(), it->Bit4(), it->Bit3(), extra);
    }
}
}   // namespace f4m_141cd0920

// @f4 0x141cd09e0
namespace f4m_141cd09e0 {
extern "C" void FUN_141ccf370(void* arg2, void* context, void* arg3);

// src: reasoned name
struct Context
{
    void* m_pSelf;  // 0x00
    void* m_pArgs;  // 0x08
};

// src: reasoned name
void FUN_141cd09e0(void* self, void* arg2, void* arg3)
{
    Context context;
    context.m_pSelf = self;
    context.m_pArgs = &arg3;
    FUN_141ccf370(arg2, &context, arg3);
}
}   // namespace f4m_141cd09e0

// @f4 0x141cd0a10
namespace f4m_141cd0a10 {
struct CullingJob_BatchCull_BatchParam;  // CullingJob::BatchCull::BatchParam

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_BatchParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CullingJob::BatchCull::BatchParam) */);
}
}   // namespace f4m_141cd0a10

// @f4 0x141cd0a50
namespace f4m_141cd0a50 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_CullParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CullingJob::BatchCull::CullParam) */);
}
}   // namespace f4m_141cd0a50

// @f4 0x141cd0a90
namespace f4m_141cd0a90 {
extern "C" void* FUN_141cd2f40();

struct Node_141cd0a90 {
    uint64_t unk00;
    Node_141cd0a90* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t pad34;
    uint64_t unk38;
};

extern "C" Node_141cd0a90* FUN_141cd0a90()
{
    Node_141cd0a90* node = static_cast<Node_141cd0a90*>(FUN_141cd2f40());
    uint64_t zero = 0;
    if (node != nullptr) {
        node->unk00 = zero;
        node->unk08 = node;
        node->unk10 = zero;
        node->unk18 = zero;
        node->unk20 = zero;
        node->unk28 = zero;
        node->unk30 = static_cast<uint32_t>(zero);
        node->unk38 = zero;
    } else {
        node = nullptr;
    }
    return node;
}
}   // namespace f4m_141cd0a90

// @f4 0x141cd0ad0
namespace f4m_141cd0ad0 {
class CullingJob {
public:
    struct SubGroupAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    void* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x141cd0ad0
template <> BSCuller* BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace f4m_141cd0ad0

// @f4 0x141cd0b30
namespace f4m_141cd0b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141cd0b30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141cd0b30

// @f4 0x141cd0b80
namespace f4m_141cd0b80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void FUN_141b13f70(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t items;
    uint8_t pad9[0x8f];
    long lock;

    void Process(uint32_t value);
};

void Container::Process(uint32_t value)
{
    long* lockPtr = &lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_141b13f70(&items, (uint64_t)value, 0x10);
    if (lockPtr) {
        _mm_mfence();
        _InterlockedExchange(lockPtr, 0);
    }
}
}   // namespace f4m_141cd0b80

// @f4 0x141cd0c10
namespace f4m_141cd0c10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void FUN_141b13f70(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t body;
    uint8_t pad9[0x8f];
    long lockWord;

    void Run(uint32_t value);
};

void Container::Run(uint32_t value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_141b13f70(&body, (uint64_t)value, 0x10);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd0c10

// @f4 0x141cd0ca0
namespace f4m_141cd0ca0 {
extern "C" void FUN_141ccd520(void* a, void* b);

struct RefCounted_141cd0ca0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_141cd0ca0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_141cd0ca0* unk18;
};

extern "C" void FUN_141cd0ca0(Obj_141cd0ca0* self)
{
    FUN_141ccd520(self->unk00, self->unk18);
    RefCounted_141cd0ca0* p = self->unk18;
    if (p != nullptr) {
        self->unk18 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(RefCounted_141cd0ca0*)>(vt[1])(p);
        }
    }
}
}   // namespace f4m_141cd0ca0

// @f4 0x141cd0ce0
#pragma push_macro("NDEBUG")
namespace f4m_141cd0ce0 {
#ifndef NDEBUG
#define NDEBUG
#endif

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
    void Set(const NiFrustum& akFrustum, const NiTransform& akTransform);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// Partial layout: the world transform and the view frustum.
class NiCamera
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
    uint8_t unknown0B0[0xB0];
    NiFrustum m_kViewFrustum;
};

namespace BSPreCulledObjects
{
    bool QEnabled();
}

struct BSCompoundFrustum;

class CullingJob
{
public:
    class BatchCull
    {
    public:
        static void BatchCullP1Arena(void* apData);
    };
};

class BSCuller
{
    friend class CullingJob::BatchCull;

private:
    void ProcessCompoundFrustum(bool abFlag);
    void ProcessVectorFrustum(bool abFlag);

public:
    DirectX::XMFLOAT4A kPlanes[6];
    uint8_t unknown060[0x3A00];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    uint8_t unknown3A6C[3];
    bool bIgnorePrecull;
};

struct BSCompoundFrustum
{
    uint8_t unknown000[0xC4];
    unsigned int uiNumOps;
};

struct SubGroupAlloc {};

template <class T, class Alloc, unsigned N>
struct BSTObjectArena : Alloc
{
    struct Page
    {
        T items[N];
        Page* next;
    };

    struct Iterator
    {
        Iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        Iterator(const Iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}
        Iterator& operator=(const Iterator& aRhs)
        {
            pPos = aRhs.pPos;
            pPage = aRhs.pPage;
            return *this;
        }

        T* pPos;
        Page* pPage;

        bool operator==(const Iterator& aRhs) const { return pPos == aRhs.pPos; }
        bool operator!=(const Iterator& aRhs) const { return pPos != aRhs.pPos; }

        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->items + N) {
                pPage = pPage->next;
                if (pPage)
                    pPos = pPage->items;
            }
            return *this;
        }
    };

    Iterator End() const
    {
        T* pos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pos >= pCurr->items + N && pCurr->next)
            pos = pCurr->next->items;
        return Iterator(pos, 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSCuller, SubGroupAlloc, 1> SubGroupArena;

// Partial layout: one sub group's cullers.
struct SubGroup
{
    SubGroupArena kCullers;
    uint8_t unknown038[8];
};

typedef BSTObjectArena<SubGroup, SubGroupAlloc, 16> GroupArena;

// Partial layout.
struct ArenaOwner
{
    uint8_t unknown000[0x60];
    GroupArena kArena;
};

// Partial layout: the job data shared by the arena cull jobs.
struct ArenaCullData
{
    ArenaOwner* pOwner;
    const NiCamera* pCamera;
    const NiPlane* pPlanes;
    void* unknown018;
    GroupArena::Iterator kGroupIter;
    GroupArena::Iterator kGroupEnd;
    SubGroupArena::Iterator kCullerIter;
    SubGroupArena::Iterator kCullerEnd;
    long lLock;
};

// src: PC_PDB_2019 0x141cd0ce0
void CullingJob::BatchCull::BatchCullP1Arena(void* apData)
{
    ArenaCullData* pData = static_cast<ArenaCullData*>(apData);
    DirectX::XMFLOAT4A f4planes[6];
    bool bPlanes = false;

    if (pData->pCamera) {
        NiFrustumPlanes kcamplanes;
        kcamplanes.Set(pData->pCamera->m_kViewFrustum, pData->pCamera->m_kWorld);
        bPlanes = true;
        for (int i = 0; i < 6; ++i)
            f4planes[i] = reinterpret_cast<const DirectX::XMFLOAT4A&>(kcamplanes.m_akCullingPlanes[i]);
    }

    if (pData->pPlanes) {
        for (int i = 0; i < 6; ++i)
            _mm_store_ps(&f4planes[i].x, _mm_loadu_ps(&pData->pPlanes[i].m_kNormal.x));
        bPlanes = true;
    }

    for (;;) {
        if (_InterlockedIncrement(&pData->lLock) == 1) {

        if (!pData->kGroupIter.pPos) {
            pData->kGroupIter = pData->pOwner->kArena.Begin();
            pData->kGroupEnd = pData->pOwner->kArena.End();
            pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
            pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
        } else if (pData->kCullerIter == pData->kCullerEnd && pData->kGroupIter != pData->kGroupEnd) {
            if (++pData->kGroupIter != pData->kGroupEnd) {
                pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
                pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
            }
        }

        BSCuller* pCuller = pData->kCullerIter.pPos;
        if (pCuller == pData->kCullerEnd.pPos) {
            _InterlockedDecrement(&pData->lLock);
            return;
        }
        ++pData->kCullerIter;
        _InterlockedDecrement(&pData->lLock);

        if (bPlanes) {
            for (int i = 0; i < 6; ++i)
                _mm_store_ps(&pCuller->kPlanes[i].x, _mm_load_ps(&f4planes[i].x));
        }

        if (pCuller->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || pCuller->bIgnorePrecull)) {
            if (pCuller->pCompoundFrustum && pCuller->pCompoundFrustum->uiNumOps != 0)
                pCuller->ProcessCompoundFrustum(false);
            else
                pCuller->ProcessVectorFrustum(false);
        }
        } else {
            _InterlockedDecrement(&pData->lLock);
        }
    }
}
}   // namespace f4m_141cd0ce0
#pragma pop_macro("NDEBUG")
