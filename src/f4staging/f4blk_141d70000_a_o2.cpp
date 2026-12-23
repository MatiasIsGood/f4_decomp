// src/f4staging/f4blk_141d70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141d7a050
namespace f4m_141d7a050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141d6e3b0(void*, int);

void* FUN_141d7a050(void* apArg1, int apArg2)
{
    FUN_141d6e3b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141d7a050

// @f4 0x141d7a0b0
namespace f4m_141d7a0b0 {
void FUN_141dcee20(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    FUN_141dcee20(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d7a0b0

// @f4 0x141d7a110
namespace f4m_141d7a110 {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index
extern void* DAT_1465434b8;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() { }
};

class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        DAT_1465434b8 = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace f4m_141d7a110

// @f4 0x141d7a180
namespace f4m_141d7a180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[2];
    unsigned short ma; // +0xa
    uint8_t padc[0x6dc];
    unsigned char m6e8; // +0x6e8
    uint8_t pad6e9[0x2f];
    void* m718; // +0x718
    int m720; // +0x720
    int m724; // +0x724
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf1() throw();
    virtual void vf0();
    virtual void* vf2(void*, int);
};

extern int32_t DAT_145b02960;
extern unsigned char DAT_142e3d540[];
extern bool DAT_14382a4d0[];
void* FUN_140639f50(void*);
void* FUN_1414bbf50(void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_141d7a180(Object* apArg1, unsigned int apArg2)
{
    apArg1->m0 = DAT_142e3d540;
    if (0 == ((&apArg1->m720)[0] & 0x80000000))
    {
        auto t1 = (Object2*)DAT_14382a4d0;
        auto t2 = apArg1->m718;
        (t1)->vf2(t2, apArg1->m724 * 8 + 8);
    }
    FUN_140639f50(&apArg1->m6e8);
    FUN_1414bbf50(apArg1);
    int value7 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x730;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* __restrict result4 = (Object3*)TlsGetValue(DAT_145b02960);
        result4->m58->vf2(apArg1, value4);
        value7 = value4;
    }
    return apArg1;
}
}   // namespace f4m_141d7a180

// @f4 0x141d7a230
namespace f4m_141d7a230 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6e00;
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141d7a230(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6e00 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141d7a230

// @f4 0x141d7a280
namespace f4m_141d7a280 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_141d7a280(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141d7a280

// @f4 0x141d7a360
namespace f4m_141d7a360 {
extern "C" void* DAT_142c6b140;
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

struct Cls_141d7a360 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" void FUN_141d7a360(Cls_141d7a360* self, const __m128* item)
{
    struct {
        void* vtable;
        Cls_141d7a360* allocator;
    } functor;
    functor.vtable = &DAT_142c6b140;
    functor.allocator = self;
    uint32_t index = FUN_141b10d80(&self->base, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), self->capacity, 0x20);
    __m128* dest = reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 5));
    if (dest != nullptr) {
        __m128 a = item[0];
        dest[0] = a;
        __m128 b = item[1];
        dest[1] = b;
    }
}
}   // namespace f4m_141d7a360

// @f4 0x141d7a3c0
namespace f4m_141d7a3c0 {
class hknpBSWorld;

struct __declspec(align(16)) hknpSetBodyPositionCommand {
    uint32_t m0;
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    __m128 m4;
};

namespace DeferredPhysicsWorld {
template <class T>
struct Command {
    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};
}

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};

typedef DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> Cmd;
typedef BSTAlignedHeapArrayAllocator<16>::Allocator Alloc;
typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor Functor;

// BSTArray layout: the allocator is the primary base at offset 0; BSTArrayBase is the
// secondary base at offset 16 (the vptr and data pointer occupy the first 16 bytes).
struct MyArray : Alloc, BSTArrayBase {
    uint32_t Add(Cmd&& amValue);
};

// src: PC_PDB_2019 0x141d7a3c0
uint32_t MyArray::Add(Cmd&& amValue)
{
    Functor functor(static_cast<Alloc*>(this));
    uint32_t index = this->BSTArrayBase::AddUninitialized(functor, capacity, sizeof(Cmd));
    Cmd* item = (Cmd*)data + index;
    if (item) {
        memcpy(&item->NPCommand.m0, &amValue.NPCommand.m0, 16);
        item->NPCommand.m4 = amValue.NPCommand.m4;
        item->pPhysicsWorld = amValue.pPhysicsWorld;
    }
    return index;
}
}   // namespace f4m_141d7a3c0

// @f4 0x141d7a440
namespace f4m_141d7a440 {
class hkCommand {
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<enum PrimaryType,unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};
struct hknpBodyId { unsigned int m_serialAndIndex; };
class hknpApiCommand : public hkCommand { public: hknpBodyId m_bodyId; };


namespace hknpActivationBehavior { enum Enum { ACTIVATE=0 }; }
struct hknpSetBodyTransformCommand : hknpApiCommand {
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};
class hknpBSWorld;
class DeferredPhysicsWorld { public: template<class T> struct Command { T NPCommand; hknpBSWorld* pPhysicsWorld; }; };
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* value):allocator(value){}
        bool Allocate(unsigned int count,unsigned int itemSize);
        bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public: void* data; unsigned int capacity;
};
template<class T,class Allocator> class BSTArray : public Allocator, public BSTArrayBase { public: unsigned int Add(T&& amValue); };
// src: PC_PDB_2019 0x141d7a440
template<> unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&& amValue) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
    const unsigned int index=AddUninitialized(allocator,capacity,sizeof(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>));
    new (static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>*>(data)+index)
        DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>(static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&&>(amValue));
    return index;
}


}   // namespace f4m_141d7a440

// @f4 0x141d7a4e0
namespace f4m_141d7a4e0 {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* data;             // 0x00
        uint32_t capacity;      // 0x08
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

struct hkVector4f
{
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpBSWorld;

struct hknpSetBodyVelocityCommand
{
    hknpSetBodyVelocityCommand(const hknpSetBodyVelocityCommand& o) throw()
        : m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_linearVelocity(o.m_linearVelocity), m_angularVelocity(o.m_angularVelocity) {}
    uint32_t m_a;                   // 0x00
    uint32_t m_b;                   // 0x04
    uint32_t m_c;                   // 0x08
    hkVector4f m_linearVelocity;    // 0x10
    hkVector4f m_angularVelocity;   // 0x20
};

namespace DeferredPhysicsWorld
{
    template <class T>
    struct Command
    {
        Command(const Command& o) throw() : NPCommand(o.NPCommand), pPhysicsWorld(o.pPhysicsWorld) {}
        T NPCommand;                // 0x00
        hknpBSWorld* pPhysicsWorld; // 0x30
    };
}

template <class T, class A>
class BSTArray : public A
{
public:
    uint32_t Add(T&& amValue);
    BSTArrayBase base;      // 0x10
};

// src: PC_PDB_2019 0x141d7a4e0
template <class T, class A>
uint32_t BSTArray<T, A>::Add(T&& amValue)
{
    typename BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    T* p = &static_cast<T*>(this->data)[index];
    new (p) T(amValue);
    return index;
}

template class BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>;
}   // namespace f4m_141d7a4e0

// @f4 0x141d7a570
namespace f4m_141d7a570 {
struct LockFreeQueue_141d7a570 {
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

    void FUN_141d7a570(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d7a570::FUN_141d7a570(void* item) {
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
}   // namespace f4m_141d7a570

// @f4 0x141d7a650
namespace f4m_141d7a650 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkIWorldStepListenerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7a650

// @f4 0x141d7a690
namespace f4m_141d7a690 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a690

// @f4 0x141d7a6d0
namespace f4m_141d7a6d0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize20(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x20);
}
}   // namespace f4m_141d7a6d0

// @f4 0x141d7a710
namespace f4m_141d7a710 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace f4m_141d7a710

// @f4 0x141d7a750
namespace f4m_141d7a750 {
// Heap block of a BSTArray aligned to N bytes.  src: RTTI
template <uint32_t N>
class BSTAlignedHeapArrayAllocator
{
public:
	struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor  // src: RTTI
	{
		AllocatorFunctor(BSTAlignedHeapArrayAllocator* a_allocator) : allocator(a_allocator) {}
		bool Allocate(uint32_t count, uint32_t itemSize);
		bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
		void Deallocate();

		BSTAlignedHeapArrayAllocator* allocator;
	};

	void*    data;      // 00
	uint32_t capacity;  // 08
};

// src: reasoned - BSTArray of 0x60-byte elements (16-byte aligned heap): append one uninitialized element.
struct AlignedElementArray
{
	uint32_t FUN_141d7a750();

	BSTAlignedHeapArrayAllocator<16> allocator;  // 00
	BSTArrayBase                     base;       // 10
};

uint32_t AlignedElementArray::FUN_141d7a750()
{
	uint32_t capacity = allocator.capacity;
	BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
	return base.AddUninitialized(functor, capacity, 0x60);
}
}   // namespace f4m_141d7a750

// @f4 0x141d7a790
namespace f4m_141d7a790 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40_141d7a790(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a790

// @f4 0x141d7a810
namespace f4m_141d7a810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141d7a810(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141d7a810

// @f4 0x141d7a970
namespace f4m_141d7a970 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharProxyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a970

// @f4 0x141d7a9a0
namespace f4m_141d7a9a0 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharRigidBodyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9a0

// @f4 0x141d7a9d0
namespace f4m_141d7a9d0 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkIWorldStepListenerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9d0

// @f4 0x141d7aa00
namespace f4m_141d7aa00 {
typedef uint64_t code_t(...);


void FUN_141b11720(uint64_t);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141d7aa00(int64_t *a1,char a2)
{

  int64_t *pl2;
  int64_t *pl3;
  uint64_t u4;


  
  if (*a1 != 0) {
    if (*(uint32_t *)(a1 + 2) != 0) {
      pl3 = (int64_t *)(*a1 + 0x20);
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        pl2 = (int64_t *)*pl3;
        if ((pl2 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl2);
        }
        *pl3 = 0;
        pl3 = pl3 + 8;
        u4 = u4 - 1;
      } while (u4 != 0);
    }
    if (a2 != '\0') {
      FUN_141b11720((uint64_t)(a1));
    }
    *(uint32_t *)(a1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_141d7aa00

// @f4 0x141d7aab0
namespace f4m_141d7aab0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7aab0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aab0

// @f4 0x141d7aae0
namespace f4m_141d7aae0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7aae0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aae0

// @f4 0x141d7ab10
namespace f4m_141d7ab10 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ab10(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab10

// @f4 0x141d7ab40
namespace f4m_141d7ab40 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ab40(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab40

// @f4 0x141d7ab70
namespace f4m_141d7ab70 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ab70(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab70

// @f4 0x141d7aba0
namespace f4m_141d7aba0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7aba0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aba0

// @f4 0x141d7abd0
namespace f4m_141d7abd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void* FUN_141b11720(Object*);

void FUN_141d7abd0(Object* apArg1, unsigned char apArg2)
{
    Object3* value9 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m14;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                int value5 = ((Object3*)((uint8_t*)cur - 0xc))->mc;
                ((Object3*)((uint8_t*)cur - 0xc))->m8 = 0;
                if (value5 >= 0)
                {
                    ((Object4*)DAT_14382a4d0)->vf4(((Object3*)((uint8_t*)cur - 0xc))->m0, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
                }
                ((Object3*)((uint8_t*)cur - 0xc))->m0 = 0;
                ((Object3*)((uint8_t*)cur - 0xc))->mc = 0x80000000;
                cur = (Object3*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b11720(apArg1);
        }
        apArg1->m10 = 0;
        value9 = value7;
    }
}
}   // namespace f4m_141d7abd0

// @f4 0x141d7ac80
namespace f4m_141d7ac80 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ac80(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ac80

// @f4 0x141d7acb0
namespace f4m_141d7acb0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7acb0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7acb0

// @f4 0x141d7ace0
namespace f4m_141d7ace0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ace0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ace0

// @f4 0x141d7ad10
namespace f4m_141d7ad10 {
extern "C" void FUN_141d787c0(void*);
extern "C" void FUN_141b11720(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_141d7ad10(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141d787c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b11720(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad10

// @f4 0x141d7ad80
namespace f4m_141d7ad80 {
extern "C" void FUN_141d78870(void*);
extern "C" void FUN_141b11720(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_141d7ad80(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141d78870(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b11720(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad80

// @f4 0x141d7adf0
namespace f4m_141d7adf0 {
// DeferredPhysicsWorld::ThreadLocalCommands (168 bytes)
struct DeferredPhysicsWorld_ThreadLocalCommands {
    // DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands  // src: modding community (Buffout 4 PDB)
    void FUN_141d78900();

    uint8_t bytes[168];
};

// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>
struct DeferredPhysicsWorld_ThreadLocalCommandsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void DeferredPhysicsWorld_ThreadLocalCommandsArray::Clear(bool freeMemory)
{
    if (data) {
        DeferredPhysicsWorld_ThreadLocalCommands* items = static_cast<DeferredPhysicsWorld_ThreadLocalCommands*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_141d78900();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7adf0

// @f4 0x141d7ae60
namespace f4m_141d7ae60 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141d7ae60(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ae60

// @f4 0x141d7ae90
namespace f4m_141d7ae90 {
struct Entry;

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;

    void FUN_141d7ae90(bool releaseStorage);
};

void FUN_141d7b5e0(EntryArray* array, uint32_t first, uint32_t count);
void FUN_141b111f0(Entry** entries);

void EntryArray::FUN_141d7ae90(bool releaseStorage)
{
    if (entries)
    {
        FUN_141d7b5e0(this, 0, size);
        if (releaseStorage)
            FUN_141b111f0(&entries);
        size = 0;
    }
}
}   // namespace f4m_141d7ae90

// @f4 0x141d7aed0
namespace f4m_141d7aed0 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray_141d7aed0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141d7aed0(RefCountedArray_141d7aed0* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141d7aed0

// @f4 0x141d7afa0
namespace f4m_141d7afa0 {
// FUN_141d7afa0: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d7afa0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d7afa0 {
    void FUN_141d7afa0();

    uint64_t       table[0x1000];  // 0
    Bucket_141d7afa0 buckets[4];    // 8000
};

void Object_141d7afa0::FUN_141d7afa0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d7afa0

// @f4 0x141d7aff0
namespace f4m_141d7aff0 {
extern char DAT_143852000[];
void FUN_141b114f0(void* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

struct SubArrayAllocator141d7aff0
{
    void* data;
    uint32_t capacity;
};

struct SubArray141d7aff0
{
    SubArray141d7aff0()
    {
        FUN_141b114f0(&allocator);
        FUN_141b10d00(&base);
    }
    SubArrayAllocator141d7aff0 allocator;
    BSTArrayBase base;
};

struct Entry141d7aff0
{
    Entry141d7aff0() : count(0), flags(0), reserved(0), owner(DAT_143852000), extra(0) {}
    SubArray141d7aff0 array0;
    SubArray141d7aff0 array1;
    SubArray141d7aff0 array2;
    SubArray141d7aff0 array3;
    SubArray141d7aff0 array4;
    char pad78[0xc];
    uint32_t count;
    uint32_t flags;
    uint32_t reserved;
    void* owner;
    char pad98[8];
    void* extra;
};

struct EntryArray141d7aff0
{
    Entry141d7aff0* data;
};

// Constructs count entries in place, starting at index.
void FUN_141d7aff0(EntryArray141d7aff0* array, uint32_t index, uint32_t count)
{
    Entry141d7aff0* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (entry) Entry141d7aff0;
        ++entry;
    }
}
}   // namespace f4m_141d7aff0
