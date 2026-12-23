// src/f4staging/f4blk_140be0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140be5010
namespace f4m_140be5010 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140be5010(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be5010

// @f4 0x140be5060
namespace f4m_140be5060 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140be5060(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be5060

// @f4 0x140be50b0
namespace f4m_140be50b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingVATSCritAnim@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be50b0

// @f4 0x140be5100
namespace f4m_140be5100 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d27ce8[];
void FUN_1420f0560(Object* apThis);

Object* FUN_140be5100(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d27ce8;
	FUN_1420f0560(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140be5100

// @f4 0x140be5160
namespace f4m_140be5160 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140be5f20(void*, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);

void* FUN_140be5160(Object* apArg1, int apArg2)
{
    FUN_140be5f20(apArg1, 1);
    FUN_141b10fc0(&apArg1->mb0);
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
}   // namespace f4m_140be5160

// @f4 0x140be51d0
namespace f4m_140be51d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class T> class BSTValueEventSource;

void FUN_140be4430(BSTValueEventSource<ShowingVATSCritAnim>* object);  // BSTValueEventSource<ShowingVATSCritAnim>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingVATSCritAnim>'s vtable, .?AV?$BSTValueEventSource@VShowingVATSCritAnim@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingVATSCritAnim>* object, unsigned int flags)
{
    FUN_140be4430(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be51d0

// @f4 0x140be5230
namespace f4m_140be5230 {
// src: reasoned (the Scaleform memory heap; Free is v-table slot 12)
class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* apMem);     // +0x60
};

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* DAT_146577eb0;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void FUN_14210ead0(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5230 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* FUN_140be5230(void* apThis, unsigned int auiFlags)
{
    FUN_14210ead0(apThis);

    if ((auiFlags & 1) != 0)
        DAT_146577eb0->Free(apThis);

    return apThis;
}
}   // namespace f4m_140be5230

// @f4 0x140be5270
namespace f4m_140be5270 {
// src: reasoned (the Scaleform memory heap; Free is v-table slot 12)
class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* apMem);     // +0x60
};

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* DAT_146577eb0;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void FUN_14210ead0(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5270 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* FUN_140be5270(void* apThis, unsigned int auiFlags)
{
    FUN_14210ead0(apThis);

    if ((auiFlags & 1) != 0)
        DAT_146577eb0->Free(apThis);

    return apThis;
}
}   // namespace f4m_140be5270

// @f4 0x140be52b0
namespace f4m_140be52b0 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140be52b0(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140be52b0

// @f4 0x140be5320
namespace f4m_140be5320 {
extern "C" void FUN_142110090(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140be5320(unsigned int flag);
};

void *ObjectStub::FUN_140be5320(unsigned int flag)
{
    FUN_142110090(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140be5320

// @f4 0x140be5360
namespace f4m_140be5360 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140be5360(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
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
}   // namespace f4m_140be5360

// @f4 0x140be5400
namespace f4m_140be5400 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void FUN_1420f16d0(void* apThis);

Object* FUN_140be5400(Object* apThis, unsigned int auiFlags)
{
	FUN_1420f16d0(&apThis->k160);
	FUN_1420f16d0(&apThis->kb0);
	FUN_1420f16d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140be5400

// @f4 0x140be5470
namespace f4m_140be5470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142d274e0[];
void FUN_14210ead0(Object*, int);

void* FUN_140be5470(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d274e0;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_140be5470

// @f4 0x140be54c0
namespace f4m_140be54c0 {
// src: PC_PDB_2019 0x140be54c0

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    extern char DAT_142c9c110[];        // ??_7IUIMessageData@@6B@
    void FUN_141b0f450(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void FUN_141b10fc0(void*);                  // BSTArrayBase::~BSTArrayBase
    void FUN_141b11be0(void*);                  // BSTSmallArrayHeapAllocatorCore::Deallocate
    void FUN_141b41e60(void*);                  // BSFixedString::~BSFixedString
    void FUN_142050260(void*);                  // UIMessage::~UIMessage
}

inline MemoryManager& MemMgr()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)DAT_1438cc980;
}

struct SmallAlloc
{
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[0x40];
    };
    unsigned int m_uiCount;   // +0x48 within the allocator = +0x70 on the object
};

struct Obj
{
    void* m_vptr;                 // +0x00
    char  m_pad08[0x10];          // +0x08
    void* m_name;                 // +0x18
    char  m_pad20[0x08];          // +0x20
    SmallAlloc SegmentWidths;     // +0x28
};

void* FUN_140be54c0(Obj* p, unsigned int flags)
{
    SmallAlloc* a = &p->SegmentWidths;
    void* data = (a->m_uiCapacity & 0x80000000u) ? (void*)a->m_pInline : a->m_pHeap;
    if (data != 0) {
        FUN_141b11be0(a);
        a->m_uiCount = 0;
    }
    FUN_141b10fc0(&a->m_uiCount);
    FUN_141b41e60(&p->m_name);
    p->m_vptr = DAT_142c9c110;
    FUN_142050260(p);
    if (flags & 1)
        MemMgr().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140be54c0

// @f4 0x140be5570
namespace f4m_140be5570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140be4670(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140be5570(void* apArg1, int apArg2)
{
    FUN_140be4670(apArg1, apArg2);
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
}   // namespace f4m_140be5570

// @f4 0x140be55d0
namespace f4m_140be55d0 {
struct RefCounted_140be55d0
{
    long refCount;
};

struct ManagedObject_140be55d0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_140be55d0* member;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401e7e60(RefCounted_140be55d0* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* object, bool releaseMemory);

ManagedObject_140be55d0* FUN_140be55d0(ManagedObject_140be55d0* object, uint32_t flags)
{
    RefCounted_140be55d0* member = object->member;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->refCount) == 0)
        {
            FUN_1401e7e60(member);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, member, false);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140be55d0

// @f4 0x140be5670
namespace f4m_140be5670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14210ead0(void*, int);

void* FUN_140be5670(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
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
}   // namespace f4m_140be5670

// @f4 0x140be56d0
namespace f4m_140be56d0 {
extern "C" void FUN_142110090(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140be56d0(unsigned int flag);
};

void *ObjectStub::FUN_140be56d0(unsigned int flag)
{
    FUN_142110090(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140be56d0

// @f4 0x140be5710
namespace f4m_140be5710 {
extern "C" void FUN_140bd3be0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140be5710(unsigned int flag);
};

void *ObjectStub::FUN_140be5710(unsigned int flag)
{
    FUN_140bd3be0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140be5710

// @f4 0x140be5750
namespace f4m_140be5750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace VATSMenuPrivate {
    class VatsMenuObj;
}

void FUN_140bd69b0(VATSMenuPrivate::VatsMenuObj* object);  // VATSMenuPrivate::VatsMenuObj's destructor

// src: RTTI (slot 0 of VATSMenuPrivate::VatsMenuObj's vtable, .?AVVatsMenuObj@VATSMenuPrivate@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSMenuPrivate::VatsMenuObj* object, unsigned int flags)
{
    FUN_140bd69b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be5750

// @f4 0x140be57c0
namespace f4m_140be57c0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140be57c0 {
    BSTSmallArrayHeapAllocator<0x40> allocator;  // 00
    BSTArrayBase base;                        // 48

    uint32_t FUN_140be57c0(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140be57c0::FUN_140be57c0(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140be57c0

// @f4 0x140be5840
namespace f4m_140be5840 {
// BSTTuple<TESObjectREFR*,BGSBodyPart*>
struct BSTTupleTESObjectREFRBGSBodyPart {
    BSTTupleTESObjectREFRBGSBodyPart(const BSTTupleTESObjectREFRBGSBodyPart& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESObjectREFRBGSBodyPart& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::Add(const BSTTupleTESObjectREFRBGSBodyPart& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESObjectREFRBGSBodyPart));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESObjectREFRBGSBodyPart*>(data)[index]) BSTTupleTESObjectREFRBGSBodyPart(item);
    }
    return index;
}
}   // namespace f4m_140be5840

// @f4 0x140be58b0
namespace f4m_140be58b0 {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}

namespace VATSMenuPrivate {  // src: PDB 1.10.155
    struct TESObjectREFR;
    struct BGSBodyPart;
    struct NiAVObject;

    template <class T>
    struct NiPointer {
        T* pObject;
    };

    // One entry of the VATS action list.
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  src: PDB 1.10.155
    struct ActionInfoArray {
        struct {  // BSTSmallArrayHeapAllocatorCore
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {  // the internal storage or the heap block
            ActionInfo internal[3];
            ActionInfo* pExternal;
        } buffer;
        BSTArrayBase base;  // size and the shared add logic
    };

    // The allocator callback value BSTArrayBase::AddUninitialized works through: the array's
    // interface pointer while it resolves, then the plain interface when the call returns.
    struct ActionInfoArrayFunctor {
        const void* vftable;
        void* allocator;
    };
}  // namespace VATSMenuPrivate

// The allocator callback's virtual table for BSTSmallArrayHeapAllocator<168>, and the vtable a
// freshly built BSTArrayBase::IAllocatorFunctor value starts with.
extern const unsigned char DAT_142d28040[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor

// VATSMenuPrivate::ActionInfo copy constructor.
void FUN_140be3750(VATSMenuPrivate::ActionInfo* self, VATSMenuPrivate::ActionInfo* value);

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add  // src: PDB 1.10.155
uint32_t FUN_140be58b0(VATSMenuPrivate::ActionInfoArray* array, VATSMenuPrivate::ActionInfo* value)
{
    VATSMenuPrivate::ActionInfoArrayFunctor arFunctor;

    arFunctor.allocator = array;
    arFunctor.vftable = DAT_142d28040;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));

    arFunctor.vftable = DAT_142c496c8;

    VATSMenuPrivate::ActionInfo* data;
    if (array->core.uiUsingInternalBuffer != 0) {  // the entry goes into the built-in storage
        data = &array->buffer.internal[0];
    } else {
        data = array->buffer.pExternal;
    }

    VATSMenuPrivate::ActionInfo* entry = data + index;
    if (entry != nullptr) {
        FUN_140be3750(entry, value);
    }
    return index;
}
}   // namespace f4m_140be58b0

// @f4 0x140be5940
namespace f4m_140be5940 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);

private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

namespace VATSMenuPrivate {
// src: PC_PDB_2019
struct ActionInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be5940
template <>
uint32_t BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168 >>::Add(const VATSMenuPrivate::ActionInfo& value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::ActionInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const VATSMenuPrivate::ActionInfo&>(index, 1, value);
    }
    return index;
}
}   // namespace f4m_140be5940

// @f4 0x140be5a60
namespace f4m_140be5a60 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetData() { return (capacity & kLocal) ? static_cast<void*>(&local) : heap; }
    uint32_t capacity;   // 00
    union {
        void* heap;
        struct { uint64_t q[N / 8]; } local;
    };                   // 08
};
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    uint32_t AddUninitialized() {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity & 0x7fffffff, sizeof(T));
    }
    void Add(const T& aItem) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(this->GetData())[uiIndex]) T(aItem);
    }
};
class HUDDataBase {
public:
    virtual ~HUDDataBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
class HUDActionPointData : public HUDDataBase {
public:
    void AddSegment(float afWidth);
    BSTSmallArray<float, 16> SegmentWidths;   // 28
};

// src: PC_PDB_2019 0x140be5a60
void HUDActionPointData::AddSegment(float afWidth) {
    if (SegmentWidths.size < 16)
        SegmentWidths.Add(afWidth);
}
}   // namespace f4m_140be5a60

// @f4 0x140be5ae0
namespace f4m_140be5ae0 {
// FUN_140be5ae0: adds one uninitialised 4-byte element to a small array with 0x40 bytes of inline
// storage and returns its index.

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity() const { return header & 0x7fffffff; }

    uint32_t header;
    unsigned char storage[N];
    unsigned char pad[0x4];
};

struct SmallUIntArray
{
    uint32_t FUN_140be5ae0();

    BSTSmallArrayHeapAllocator<0x40> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::FUN_140be5ae0()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    return base.AddUninitialized(functor, allocator.capacity(), sizeof(uint32_t));
}
}   // namespace f4m_140be5ae0

// @f4 0x140be5b20
namespace f4m_140be5b20 {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
}
}   // namespace f4m_140be5b20

// @f4 0x140be5b60
namespace f4m_140be5b60 {
struct VATSMenuPrivate_ActionInfo;  // VATSMenuPrivate::ActionInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>
struct VATSMenuPrivate_ActionInfoArraySmall168 : BSTSmallArrayHeapAllocator<168>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_ActionInfoArraySmall168::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::ActionInfo) */);
}
}   // namespace f4m_140be5b60

// @f4 0x140be5ba0
namespace f4m_140be5ba0 {
struct VATSMenuPrivate_PotentialVATSTarget;  // VATSMenuPrivate::PotentialVATSTarget

// BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>
struct VATSMenuPrivate_PotentialVATSTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PotentialVATSTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(VATSMenuPrivate::PotentialVATSTarget) */);
}
}   // namespace f4m_140be5ba0

// @f4 0x140be5be0
namespace f4m_140be5be0 {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace f4m_140be5be0

// @f4 0x140be5c20
namespace f4m_140be5c20 {
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfo;  // std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128 : BSTSmallArrayHeapAllocator<128>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>) */);
}
}   // namespace f4m_140be5c20

// @f4 0x140be5c60
namespace f4m_140be5c60 {
struct VATSMenuPrivate_PartInfo;  // VATSMenuPrivate::PartInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>
struct VATSMenuPrivate_PartInfoArraySmall896 : BSTSmallArrayHeapAllocator<896>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PartInfoArraySmall896::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::PartInfo) */);
}
}   // namespace f4m_140be5c60

// @f4 0x140be5cd0
namespace f4m_140be5cd0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140be5cd0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 26); }
}   // namespace f4m_140be5cd0

// @f4 0x140be5ce0
namespace f4m_140be5ce0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140be5ce0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 896); }
}   // namespace f4m_140be5ce0

// @f4 0x140be5cf0
namespace f4m_140be5cf0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140be5cf0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 168); }
}   // namespace f4m_140be5cf0

// @f4 0x140be5d00
namespace f4m_140be5d00 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140be5d00(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 2944); }
}   // namespace f4m_140be5d00

// @f4 0x140be5d10
namespace f4m_140be5d10 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140be5d10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x1a);
}
}   // namespace f4m_140be5d10

// @f4 0x140be5d20
namespace f4m_140be5d20 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140be5d20(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x380);
}
}   // namespace f4m_140be5d20

// @f4 0x140be5d30
namespace f4m_140be5d30 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140be5d30(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0xa8);
}
}   // namespace f4m_140be5d30

// @f4 0x140be5d40
namespace f4m_140be5d40 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140be5d40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0xb80);
}
}   // namespace f4m_140be5d40

// @f4 0x140be5d50
namespace f4m_140be5d50 {
void FUN_140be5d50(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    if (!(static_cast<int32_t>(arg2) >= static_cast<int32_t>(arg3))) {
        const uint32_t value111 = *reinterpret_cast<const uint32_t*>(arg1);
        if (!(static_cast<int32_t>(value111) >= static_cast<int32_t>(arg2))) {
            *reinterpret_cast<uint32_t*>(arg1) = ((arg3 - static_cast<uint32_t>((static_cast<int32_t>(((arg2 - value111) - 1)) % static_cast<int32_t>((arg3 - arg2))))) - 1);
        } else {
            if (!(static_cast<int32_t>(value111) < static_cast<int32_t>(arg3))) {
                *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint32_t>((static_cast<int32_t>((value111 - arg2)) % static_cast<int32_t>((arg3 - arg2)))) + arg2);
            }
        }
    }
}
}   // namespace f4m_140be5d50

// @f4 0x140be5da0
namespace f4m_140be5da0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65378;
extern char DAT_145a65410;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a7cea0(void* table, char* name);
void FUN_140be6d30(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140be5da0(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65378)
            DAT_145a65378 = FUN_140a7cea0(&DAT_145a65410, DAT_1458cec18 + 0x10);
        FUN_140be6d30(&DAT_145a65378->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65378)
            DAT_145a65378 = FUN_140a7cea0(&DAT_145a65410, DAT_1458cec18 + 0x10);
        FUN_140be6d30(&DAT_145a65378->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140be5da0

// @f4 0x140be5e70
namespace f4m_140be5e70 {
struct VirtualTable_140be5e70
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void FUN_140be5e70(void* self)
{
    VirtualTable_140be5e70* vtable = static_cast<VirtualTable_140be5e70*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140be5e70

// @f4 0x140be5e80
namespace f4m_140be5e80 {
// FUN_140be5e80: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be5e80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray_140be5e80 {
    void FUN_140be5e80(bool a_freeMemory);

    SmallArrayAllocator_140be5e80 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140be5e80::FUN_140be5e80(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be5e80

// @f4 0x140be5ec0
namespace f4m_140be5ec0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140be5ec0(bool enable);
};

void NiCamera::FUN_140be5ec0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140be5ec0

// @f4 0x140be5ef0
namespace f4m_140be5ef0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140be5ef0(bool enable);
};

void NiCamera::FUN_140be5ef0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140be5ef0

// @f4 0x140be5fe0
namespace f4m_140be5fe0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Shared_FUN_1401e7e60 {
    uint32_t refCount;
};

void FUN_1401e7e60(Shared_FUN_1401e7e60* object);

struct Entry_FUN_140be5fe0 {
    void* unk00;
    void* unk08;
    Shared_FUN_1401e7e60* object;
    void* unk18;
};

struct EntryArray_FUN_140be5fe0 : BSTArrayHeapAllocator, BSTArrayBase {};

void FUN_140be5fe0(EntryArray_FUN_140be5fe0* self, bool release)
{
    if (self->data) {
        uint32_t size = self->size;
        if (size) {
            Entry_FUN_140be5fe0* e = (Entry_FUN_140be5fe0*)self->data;
            size_t n = size;
            do {
                Shared_FUN_1401e7e60* object = e->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->refCount) == 0) {
                        FUN_1401e7e60(object);
                        HeapFree(object);
                    }
                }
                ++e;
                --n;
            } while (n);
        }
        if (release)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_140be5fe0
