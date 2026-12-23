// src/f4staging/f4blk_141bb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7060
namespace f4m_141bb7060 {
class NiParticles;

NiParticles* FUN_141bb7060(NiParticles* self)
{
    return self;
}
}   // namespace f4m_141bb7060

// @f4 0x141bb7070
namespace f4m_141bb7070 {
struct FUN_141bb7070_Data
{
    uint8_t  unk00[0x28];
    union
    {
        uint16_t flags; // 0x28
        struct
        {
            uint8_t enabled : 1;
            uint8_t unkBits : 7;
        };
    };
};

// Reasoned: whether the data (0x130) is enabled (bit 0) and has any of the mode bits 0x1e0.
struct FUN_141bb7070_Object
{
    bool FUN_141bb7070() const;

    uint8_t             unk00[0x130];
    FUN_141bb7070_Data* data; // 0x130
};

bool FUN_141bb7070_Object::FUN_141bb7070() const
{
    return data && data->enabled && (data->flags & 0x1e0);
}
}   // namespace f4m_141bb7070

// @f4 0x141bb70a0
namespace f4m_141bb70a0 {
extern long DAT_145c0a170;
extern float DAT_143848f0c;

// src: reasoned name from the atomic reset and squared count ratio.
void UpdateSquaredCountRatio(uint32_t count)
{
    const uint32_t accumulatedCount = static_cast<uint32_t>(_InterlockedExchange(&DAT_145c0a170, 0));
    if (accumulatedCount > count) {
        const float ratio = static_cast<float>(count) / static_cast<float>(accumulatedCount);
        DAT_143848f0c = ratio * ratio;
    } else {
        DAT_143848f0c = 1.0f;
    }
}
}   // namespace f4m_141bb70a0

// @f4 0x141bb70f0
namespace f4m_141bb70f0 {
// Adds the given count to the shared total at DAT_145c0a170 atomically, retrying while another thread changes it in
// between; a count of zero changes nothing.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


extern long DAT_145c0a170;

void FUN_141bb70f0(int32_t count)
{
    if (count)
    {
        long previous;
        do
        {
            previous = DAT_145c0a170;
        } while (_InterlockedCompareExchange(&DAT_145c0a170, previous + count, previous) != previous);
    }
}
}   // namespace f4m_141bb70f0

// @f4 0x141bb7200
namespace f4m_141bb7200 {
struct ParticleData;
struct ParticleBuffer;

struct ParticleGeometryState
{
    uint8_t kind;
    ParticleData* particles;
    ParticleBuffer* buffer;
};

struct ParticleGeometry
{
    const void* dispatch;

    uint64_t& SceneFlags()
    {
        const size_t sceneFlagsOffset = 0x108;
        return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + sceneFlagsOffset);
    }

    ParticleGeometryState& State()
    {
        const size_t stateOffset = 0x158;
        return *reinterpret_cast<ParticleGeometryState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    ParticleGeometry* FUN_141bb7200();
};

extern const void* const DAT_142e16e98[];
void FUN_141bb0bc0(ParticleGeometry* geometry);
void FUN_141bb1600(ParticleGeometry* geometry, uint64_t vertexDescription);

ParticleGeometry* ParticleGeometry::FUN_141bb7200()
{
    const uint64_t particleSceneFlag = uint64_t(1) << 34;
    const uint64_t particleVertexDescription = 0x0840200002000031ull;
    const uint8_t particleGeometryType = 1;

    FUN_141bb0bc0(this);
    dispatch = DAT_142e16e98;
    State().particles = 0;
    State().buffer = 0;
    SceneFlags() |= particleSceneFlag;
    State().kind = particleGeometryType;
    FUN_141bb1600(this, particleVertexDescription);
    return this;
}
}   // namespace f4m_141bb7200

// @f4 0x141bb72b0
namespace f4m_141bb72b0 {
// Smart pointer assignment from a raw pointer: takes a reference to the new object and releases the old one.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct NiRefPointer
{
	NiRefPointer& FUN_141bb72b0(NiRefObject* a_object);

	NiRefObject* object;  // 00
};

NiRefPointer& NiRefPointer::FUN_141bb72b0(NiRefObject* a_object)
{
	NiRefObject* old = object;
	if (old != a_object) {
		if (a_object)
			_InterlockedIncrement(&a_object->refCount);
		object = a_object;
		if (old && _InterlockedDecrement(&old->refCount) == 0)
			old->DeleteThis();
	}
	return *this;
}
}   // namespace f4m_141bb72b0

// @f4 0x141bb7310
namespace f4m_141bb7310 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct RenderGeometry;
struct RenderDevice
{
    typedef void (*GeometryOperation)(RenderDevice*, RenderGeometry*);
    const GeometryOperation* dispatch;

    void ReleaseParticleGeometry(RenderGeometry* geometry)
    {
        dispatch[17](this, geometry);
    }
};

struct ParticleBuffer
{
    virtual ~ParticleBuffer();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            DeleteThis();
    }
};

struct NiParticles
{
    const void* dispatch;
    uint8_t shapeData[0x140];
    RenderGeometry* geometry;
    uint64_t geometryDescriptor;
    void* particleData;
    ParticleBuffer* buffer;
};

extern const char DAT_142e16e98;
extern RenderDevice* DAT_145c08f08;

void FUN_141bb15e0(NiParticles*, RenderGeometry*);
void FUN_141bb0ca0(NiParticles*);

NiParticles* FUN_141bb7310(NiParticles* particles, uint32_t deletionFlags)
{
    RenderGeometry* geometry = particles->geometry;
    particles->dispatch = &DAT_142e16e98;
    if (geometry)
    {
        DAT_145c08f08->ReleaseParticleGeometry(geometry);
        FUN_141bb15e0(particles, 0);
    }

    if (particles->buffer)
        particles->buffer->Release();

    FUN_141bb0ca0(particles);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, particles, true);
    }
    return particles;
}
}   // namespace f4m_141bb7310

// @f4 0x141bb73d0
namespace f4m_141bb73d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a180;

class NiParticles {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticles::GetRTTI() const
{
    return &DAT_145c0a180;
}
}   // namespace f4m_141bb73d0

// @f4 0x141bb73e0
namespace f4m_141bb73e0 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* FUN_141bb73e0(Obj* self) { return self->m_value; }
}   // namespace f4m_141bb73e0

// @f4 0x141bb73f0
namespace f4m_141bb73f0 {
// FUN_141bb73f0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bb73f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bb73f0 {
    uint64_t unk00;  // 00

    void FUN_141bb73f0(Inner_141bb73f0* a_object);
};

void Object_141bb73f0::FUN_141bb73f0(Inner_141bb73f0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141bb73f0

// @f4 0x141bb7410
namespace f4m_141bb7410 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void FUN_141bb7410(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141bb7410

// @f4 0x141bb7420
namespace f4m_141bb7420 {
uint64_t FUN_141bb7420(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) | 0x400000000ULL);
        return 0x400000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) & 0xfffffffbffffffffULL);
    return 0xfffffffbffffffffULL;
}
}   // namespace f4m_141bb7420

// @f4 0x141bb7450
namespace f4m_141bb7450 {
uint64_t FUN_141bb75f0(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145c0a1a0;

uint64_t FUN_141bb7450(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = FUN_141bb75f0(value1, arg2, arg3, arg4);
    *reinterpret_cast<uint64_t*>(value2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x10) = static_cast<uint64_t>(0);
    return value2;
}
}   // namespace f4m_141bb7450

// @f4 0x141bb7480
namespace f4m_141bb7480 {
extern void* DAT_145c0a1a0;

void FUN_141bb76a0(void* arg);

void FUN_141bb7480()
{
    FUN_141bb76a0(DAT_145c0a1a0);
}
}   // namespace f4m_141bb7480

// @f4 0x141bb74a0
namespace f4m_141bb74a0 {
extern int DAT_1438cce00;
extern int DAT_145c0a1e8;
extern unsigned char DAT_142e170c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1438ccdb0;
extern void* DAT_145c0a1a0;
extern void* DAT_145c0a1b0;
void FUN_141b0f450(void*, void*);
void FUN_141b1be00(void*, void*, int, int);

void* FUN_141bb74a0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b1be00(&DAT_145c0a1b0, DAT_1438ccdb0, 0 + 0x18, 0);
    DAT_145c0a1e8 = 0;
    DAT_145c0a1b0 = DAT_142e170c0;
    DAT_145c0a1a0 = &DAT_145c0a1b0;
    return DAT_142e170c0;
}
}   // namespace f4m_141bb74a0

// @f4 0x141bb7510
namespace f4m_141bb7510 {
class DispatchSlots141bb7510 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_145c0a1a0;

uint64_t FUN_141bb7510(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = reinterpret_cast<DispatchSlots141bb7510*>(value1)->Invoke(0, arg3, arg4);
    DAT_145c0a1a0 = 0;
    return value2;
}
}   // namespace f4m_141bb7510

// @f4 0x141bb7540
namespace f4m_141bb7540 {
// src: RTTI (??_7?$TLockingUserPool@$0BI@UBSPointerAllocatorPageAllocator@?A0x79735cb7@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e170c0, the vtable installed here).
extern const void* const DAT_142e170c0;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x18, BSPointerAllocatorPageAllocator (anonymous namespace), BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141bb7540 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141bb7540* FUN_141bb7540(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x18-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141bb7540* LockingUserPool_141bb7540::FUN_141bb7540(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x18, a_flags);
	m_vtable = &DAT_142e170c0;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141bb7540

// @f4 0x141bb7590
namespace f4m_141bb7590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141bb7590(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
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
}   // namespace f4m_141bb7590

// @f4 0x141bb75f0
namespace f4m_141bb75f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSSmallBlockAllocatorUtil
{
    struct UserPoolBase
    {
        char pad00[0x28];
        void* freeList;
    };

    struct BSPointerAllocatorPageAllocator;

    template <typename Allocator>
    struct ExternalAllocHelper
    {
    };

    struct BSNonReentrantSpinLock
    {
        long value;
    };

    template <unsigned int BlockSize, typename Allocator, typename Lock>
    struct TLockingUserPool : UserPoolBase, ExternalAllocHelper<Allocator>
    {
        Lock MyLock;
        void* Allocate();
    };
}

extern "C" void* FUN_141b1be80(void* pool);
extern "C" void* FUN_141bb7750(void* lock, void* storage);

struct SpinGuard
{
    SpinGuard(void* lock) : lock(lock)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange((long*)lock, 0);
        }
    }
    void* lock;
};

// src: PC_PDB_2019 0x141bb75f0
void* BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSSmallBlockAllocatorUtil::BSPointerAllocatorPageAllocator, BSSmallBlockAllocatorUtil::BSNonReentrantSpinLock>::Allocate()
{
    void* lock = (uint8_t*)this + 0x38;
    SpinGuard guard(lock);
    if (*(void**)((uint8_t*)this + 0x28))
        return FUN_141b1be80(this);
    return FUN_141bb7750(lock, (uint8_t*)this + 8);
}
}   // namespace f4m_141bb75f0

// @f4 0x141bb76a0
namespace f4m_141bb76a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SpinGuardedQueue {
    void* vtable;
    char pending[0x20];
    void* activeList;
    char pad30[0x8];
    long lock;
};

void FUN_141b1bea0(SpinGuardedQueue* queue, void* item) throw();
void FUN_141bb77c0(long* lock, void* item, void* pending) throw();

struct SpinGuard {
    SpinGuard(long* lock) : lock(lock)
    {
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
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
    long* lock;
};

// src: reasoned name (adds the item under the queue's lock, to the active list when there is one)
void AddQueuedItem(SpinGuardedQueue* queue, void* item)
{
    long* lock = &queue->lock;
    SpinGuard guard(lock);
    if (queue->activeList)
        FUN_141b1bea0(queue, item);
    else
        FUN_141bb77c0(lock, item, queue->pending);
}
}   // namespace f4m_141bb76a0

// @f4 0x141bb7750
namespace f4m_141bb7750 {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* FUN_141b3d6c0(uint32_t size);
void* FUN_141b1b9b0(void* object, void* buffer);
int FUN_141b1bb40(void* object, void* target);

int FUN_141bb7750(Object* object, Object* source)
{
    Entry* target;
    if (source->unknown010 != 0)
    {
        target = source->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = source->unknown000;
    }
    else
    {
        Buffer* buffer = FUN_141b3d6c0(0x2000);
        target = &buffer->unknown1fe0;
        FUN_141b1b9b0(source, target);
    }
    if (target)
        return FUN_141b1bb40(source, target);
    return 0;
}
}   // namespace f4m_141bb7750

// @f4 0x141bb77c0
namespace f4m_141bb77c0 {
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc
// src: PC_PDB_2019 0x141bb77c0
void NiFree(void* apMem);

namespace BSSmallBlockAllocatorUtil {

struct BlockPage
{
    char* QBlockStartAddressExternal();
    BlockPage* pPrev;
    BlockPage* pNext; // +0x08
};

struct Pool
{
    bool DeallocateToPage(BlockPage* apPage, void* apPtr);
    void RemovePage(BlockPage* apPage);
    BlockPage* pPageList; // +0x00
    char pad08[0x18];
};

template <class PageAllocator> class ExternalAllocHelper
{
public:
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

}

namespace {
class BSPointerAllocatorPageAllocator {};
}

template <>
bool BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocator>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    if (pFirst)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = pPage->QBlockStartAddressExternal();
            if (apPtr >= pStart && apPtr < pStart + 0x2000)
            {
                if (arPool.DeallocateToPage(pPage, apPtr))
                {
                    arPool.RemovePage(pPage);
                    NiFree(pPage->QBlockStartAddressExternal());
                }
                return true;
            }
            pPage = pPage->pNext;
        } while (pPage != pFirst);
        return false;
    }
    return false;
}
}   // namespace f4m_141bb77c0

// @f4 0x141bb78a0
namespace f4m_141bb78a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb78a0
{
    explicit ScopedMemoryContext_141bb78a0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bb78a0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiNode (ctor at 0x141b98920, CopyMembers at 0x141b984c0)
class __declspec(align(16)) NiNode_FUN_141b98920
{
public:
    explicit NiNode_FUN_141b98920(uint32_t childCount) throw();
    virtual ~NiNode_FUN_141b98920() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    void FUN_141b984c0(NiNode_FUN_141b98920* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x140 - 0x8];
};

// src: RTTI
class NiBillboardNode : public NiNode_FUN_141b98920
{
public:
    NiBillboardNode() throw() : NiNode_FUN_141b98920(0), flags(1) {}
    virtual ~NiBillboardNode() throw();

    NiBillboardNode* FUN_141bb78a0(NiCloningProcess& cloning);   // CreateClone

    uint16_t flags;     // 0x140
};

NiBillboardNode* NiBillboardNode::FUN_141bb78a0(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141bb78a0 context(0x3b);
    NiBillboardNode* clone = new NiBillboardNode;
    FUN_141b984c0(clone, cloning);
    clone->flags = flags;
    return clone;
}
}   // namespace f4m_141bb78a0

// @f4 0x141bb7990
namespace f4m_141bb7990 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};

struct Arg1
{
	char pad00[0x140];
	unsigned short u140;
};

void FUN_141b984c0();

void FUN_141bb7990(Object* apThis, Arg1* apArg1)
{
	FUN_141b984c0();
	unsigned short v0 = apThis->u140;
	apArg1->u140 = (unsigned short)v0;
}
}   // namespace f4m_141bb7990

// @f4 0x141bb79d0
namespace f4m_141bb79d0 {
// Reads a billboard node: the node's own data, then its billboard mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void FUN_141b98560(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void FUN_141b986e0(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool FUN_141b98770(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode); the mode as the NIF format names it (NifTools nif.xml), its low three bits the
// billboard mode itself.
class NiBillboardNode : public NiNode
{
public:
    void FUN_141bb79d0(NiStream& stream);

    uint16_t billboardMode;
};

void NiBillboardNode::FUN_141bb79d0(NiStream& stream)
{
    NiNode::FUN_141b98560(stream);
    stream.istr->Read(&billboardMode, sizeof(billboardMode));
}
}   // namespace f4m_141bb79d0

// @f4 0x141bb7a20
namespace f4m_141bb7a20 {
void FUN_141b985b0();

void FUN_141bb7a20(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_141bb7a20

// @f4 0x141bb7a30
namespace f4m_141bb7a30 {
void FUN_141b98650();

void FUN_141bb7a30(void)
{
    FUN_141b98650();
    return;
}
}   // namespace f4m_141bb7a30

// @f4 0x141bb7a40
namespace f4m_141bb7a40 {
// Writes a billboard node: the node's own data, then its billboard mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void FUN_141b98560(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void FUN_141b986e0(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool FUN_141b98770(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode); the mode as the NIF format names it (NifTools nif.xml), its low three bits the
// billboard mode itself.
class NiBillboardNode : public NiNode
{
public:
    void FUN_141bb7a40(NiStream& stream);

    uint16_t billboardMode;
};

void NiBillboardNode::FUN_141bb7a40(NiStream& stream)
{
    NiNode::FUN_141b986e0(stream);
    stream.ostr->Write(&billboardMode, sizeof(billboardMode));
}
}   // namespace f4m_141bb7a40

// @f4 0x141bb7a90
namespace f4m_141bb7a90 {
// Equal when the base comparison holds and the low three bits of the field at +0x140 match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void FUN_141b98560(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void FUN_141b986e0(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool FUN_141b98770(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode)
class NiBillboardNode : public NiNode
{
public:
    bool FUN_141bb7a90(NiObject* object);

    uint16_t unknown140;
};

bool NiBillboardNode::FUN_141bb7a90(NiObject* object)
{
    if (!NiNode::FUN_141b98770(object))
        return false;
    NiBillboardNode* other = static_cast<NiBillboardNode*>(object);
    if ((unknown140 & 7) != (other->unknown140 & 7))
        return false;
    return true;
}
}   // namespace f4m_141bb7a90

// @f4 0x141bb7ae0
namespace f4m_141bb7ae0 {
struct NiBillboardNode {
    void* vtable;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142cbf678[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141b98920(void*, uint32_t) throw();
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_141bb7ae0()
{
    ContextGuard guard(0x3b);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NiBillboardNode* obj = (NiBillboardNode*)FUN_141b0efd0(DAT_1438cc980, 0x150, 0x10, true);
    if (obj)
    {
        FUN_141b98920(obj, 0);
        ((void**)obj)[0] = (void*)DAT_142cbf678;
        *(uint16_t*)((uint8_t*)obj + 0x140) = 1;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141bb7ae0

// @f4 0x141bb7c30
namespace f4m_141bb7c30 {
// src: PC_PDB_2019 0x141bb7c30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;
class NiNode;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;         // 00
    NiCamera* pCamera;   // 08
    uint8_t unknown010[0x10];
};

// src: PDB 1.10.155 (members; the destructor in slot 0)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t unknown008[0x20];
    NiNode* m_pkParent;     // 28
    NiTransform m_kLocal;   // 30
    NiTransform m_kWorld;   // 70
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (UpdateWorldData, RotateToCamera)
class NiBillboardNode : public NiNode
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

protected:
    void RotateToCamera(const NiCamera* apCamera);
};

// The world translation and scale from the parent's world transform (the local ones at the root); the rotation is
// the camera's, when the update has one.
void NiBillboardNode::UpdateWorldData(NiUpdateData* apData)
{
    if (m_pkParent)
    {
        m_kWorld.m_Translate = m_pkParent->m_kWorld * m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_pkParent->m_kWorld.m_fScale * m_kLocal.m_fScale;
    }
    else
    {
        m_kWorld.m_Translate = m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_kLocal.m_fScale;
    }

    if (apData && apData->pCamera)
        RotateToCamera(apData->pCamera);
}
}   // namespace f4m_141bb7c30
