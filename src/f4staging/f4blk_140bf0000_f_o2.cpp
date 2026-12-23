// src/f4staging/f4blk_140bf0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140bff060
namespace f4m_140bff060 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual void Unk_00(int);
};

void FUN_1402e6910(__int64, unsigned char);
void FUN_141b10fc0(__int64);
void FUN_141b6d090(__int64);
__int64 FUN_141ca7c70(__int64);

__int64 FUN_140bff060(__int64 obj, unsigned char unused)
{
    int value;
    __int64 ptr = *(__int64*)((char*)obj + 0xc8);
    if (ptr != 0) {
        value = _InterlockedDecrement((long*)((char*)ptr + 0x30));
        if (value == 0) {
            ((VObject*)ptr)->Unk_00(1);
        }
    }
    __int64 ptr2 = *(__int64*)((char*)obj + 0xc0);
    if (ptr2 != 0) {
        if (_InterlockedDecrement((long*)((char*)ptr2 + 0x30)) == 0) {
            ((VObject2*)ptr2)->Unk_00(1);
        }
    }
    FUN_1402e6910(obj + 136, 1);
    FUN_141b10fc0(obj + 168);
    FUN_141b6d090(obj + 96);
    return FUN_141ca7c70(obj);
}
}   // namespace f4m_140bff060

// @f4 0x140bff0e0
namespace f4m_140bff0e0 {
void FUN_140821720(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bff0e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
        }
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value5 != 0) {
        long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
        if (value6 == 0) {
            char* value7 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*)>(value5))[1](value5);
        }
    }
    FUN_140821720(arg0);
}
}   // namespace f4m_140bff0e0

// @f4 0x140bff150
namespace f4m_140bff150 {
// A reference-counted object with a virtual destructor; the count lives at +0x18.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x10];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140bff150(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140bff150(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140bff150

// @f4 0x140bff190
namespace f4m_140bff190 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140bff190(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140bff190

// @f4 0x140bff1d0
namespace f4m_140bff1d0 {
struct _140bff1d0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140bff1d0_Ptr {
    _140bff1d0_Base* p;

    // src: reasoned name
    _140bff1d0_Ptr* __fastcall MoveAssign(_140bff1d0_Ptr* rhs);
};

_140bff1d0_Ptr* __fastcall _140bff1d0_Ptr::MoveAssign(_140bff1d0_Ptr* rhs) {
    if (this != rhs) {
        _140bff1d0_Base* np = rhs->p;
        rhs->p = 0;
        _140bff1d0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140bff1d0

// @f4 0x140bff450
namespace f4m_140bff450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct BuildableAreaEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBuildableAreaEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::BuildableAreaEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::BuildableAreaEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::BuildableAreaEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::BuildableAreaEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff450

// @f4 0x140bff4a0
namespace f4m_140bff4a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct PlacementStatusEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPlacementStatusEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::PlacementStatusEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::PlacementStatusEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::PlacementStatusEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff4a0

// @f4 0x140bff4f0
namespace f4m_140bff4f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class UserEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VUserEventEnabledEvent@@@@)
template <>
class BSTEventSink<UserEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<UserEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<UserEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<UserEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff4f0

// @f4 0x140bff540
namespace f4m_140bff540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141289d20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140bff540(void* apArg1, int apArg2)
{
    FUN_141289d20(apArg1, apArg2);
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
}   // namespace f4m_140bff540

// @f4 0x140bff5a0
namespace f4m_140bff5a0 {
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

void* FUN_140bff5a0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bff5a0

// @f4 0x140bff610
namespace f4m_140bff610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140bfecf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140bff610(void* apArg1, int apArg2)
{
    FUN_140bfecf0(apArg1, apArg2);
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
}   // namespace f4m_140bff610

// @f4 0x140bff670
namespace f4m_140bff670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class NewInventoryMenuItemLoadTask;
}

void FUN_140bff060(nsInventory3DManager::NewInventoryMenuItemLoadTask* object);  // nsInventory3DManager::NewInventoryMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::NewInventoryMenuItemLoadTask's vtable, .?AVNewInventoryMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::NewInventoryMenuItemLoadTask* object, unsigned int flags)
{
    FUN_140bff060(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff670

// @f4 0x140bff6d0
namespace f4m_140bff6d0 {
extern "C" void FUN_140bef1e0(void *obj);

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
    void *FUN_140bff6d0(unsigned int flag);
};

void *ObjectStub::FUN_140bff6d0(unsigned int flag)
{
    FUN_140bef1e0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bff6d0

// @f4 0x140bff710
namespace f4m_140bff710 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140821720(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140bff710(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_140821720(apArg1);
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
}   // namespace f4m_140bff710

// @f4 0x140bff7a0
namespace f4m_140bff7a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

void FUN_14128e120(nsInventory3DManager::WorkshopMenuItemLoadTask* object);  // nsInventory3DManager::WorkshopMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::WorkshopMenuItemLoadTask's vtable, .?AVWorkshopMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::WorkshopMenuItemLoadTask* object, unsigned int flags)
{
    FUN_14128e120(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff7a0

// @f4 0x140bff800
namespace f4m_140bff800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsWorkshopMenu {
    class WorkshopMenuPromptRequest;
}

void FUN_140ba8af0(nsWorkshopMenu::WorkshopMenuPromptRequest* object);  // nsWorkshopMenu::WorkshopMenuPromptRequest's destructor

// src: RTTI (slot 0 of nsWorkshopMenu::WorkshopMenuPromptRequest's vtable, .?AVWorkshopMenuPromptRequest@nsWorkshopMenu@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsWorkshopMenu::WorkshopMenuPromptRequest* object, unsigned int flags)
{
    FUN_140ba8af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff800

// @f4 0x140bff860
namespace f4m_140bff860 {
extern "C" bool FUN_140153cc0(void* self);
extern "C" void FUN_140d14a80(void* self, void* arg);
extern "C" void* DAT_1458d0788;

extern "C" void* FUN_140bff860(void* self)
{
    if (self != nullptr) {
        if (FUN_140153cc0(self)) {
            if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1A) == 0x30) {
                FUN_140d14a80(DAT_1458d0788, self);
            }
        }
    }
    return self;
}
}   // namespace f4m_140bff860

// @f4 0x140bff8c0
namespace f4m_140bff8c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140bff8c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140bff8c0

// @f4 0x140bff9f0
namespace f4m_140bff9f0 {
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
	unsigned int uc;
	unsigned int u10;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
};

struct Type3_0
{
	char pad00[0x30];
	volatile long u30;
};



unsigned int FUN_140bff9f0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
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
	_InterlockedIncrement(&v3->u30);
	}
	v2->p0 = v3;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	}
	}
	return v1;
}
}   // namespace f4m_140bff9f0

// @f4 0x140bffa80
namespace f4m_140bffa80 {
struct BGSPerk;  // BGSPerk
class ScrapHeap;

// BSTArray<BGSPerk*, BSScrapArrayAllocator>
struct BGSPerkPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace f4m_140bffa80

// @f4 0x140bffac0
namespace f4m_140bffac0 {
struct BSTTupleDisplayItemModelTESObjectREFR;  // BSTTuple<DisplayItemModel,TESObjectREFR*>

// BSTArray<BSTTuple<DisplayItemModel,TESObjectREFR*>, BSTArrayHeapAllocator>
struct BSTTupleDisplayItemModelTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleDisplayItemModelTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSTTuple<DisplayItemModel,TESObjectREFR*>) */);
}
}   // namespace f4m_140bffac0

// @f4 0x140bffb00
namespace f4m_140bffb00 {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace f4m_140bffb00

// @f4 0x140bffb40
namespace f4m_140bffb40 {
// Reasoned: hands the object at 0x20 to FUN_14081dbb0 (with the flag set) when there is one.
struct FUN_140bffb40_Owner
{
    void FUN_14081dbb0(void* object, bool flag);
    void FUN_140bffb40();

    uint8_t unk00[0x20];
    void*   object; // 0x20
};

void FUN_140bffb40_Owner::FUN_140bffb40()
{
    if (object)
        FUN_14081dbb0(object, true);
}
}   // namespace f4m_140bffb40

// @f4 0x140bffb60
namespace f4m_140bffb60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140bffb60(bool enable);
};

void NiCamera::FUN_140bffb60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140bffb60

// @f4 0x140bffb90
namespace f4m_140bffb90 {
extern "C" void FUN_141289d20(void*);
extern "C" void FUN_141b111f0(void*);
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
void FUN_140bffb90(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141289d20(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bffb90

// @f4 0x140bffc00
namespace f4m_140bffc00 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NewInventoryMenuItemLoadTask
{
public:
    virtual ~NewInventoryMenuItemLoadTask();

    char pad08[0x30 - 0x8];
    volatile long refCount;           // 0x30
};

struct ItemTuple
{
    NewInventoryMenuItemLoadTask* task;   // 0x00
    NiPoint3 position;                    // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void FUN_140bffc00(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x140bffc00 (BSTArray<...>::Clear)
template <class T, class Allocator>
void BSTArray<T, Allocator>::FUN_140bffc00(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                NewInventoryMenuItemLoadTask* task = it->task;
                if (task && AtomicDecrement(&task->refCount) == 0)
                    delete task;
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}

template class BSTArray<ItemTuple, BSTArrayHeapAllocator>;
}   // namespace f4m_140bffc00

// @f4 0x140bffc80
namespace f4m_140bffc80 {
// Interface embedded in the manager at 0x128; slot 36 reports a count of pending items.
class PendingSource
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
    virtual void Function13();
    virtual void Function14();
    virtual void Function15();
    virtual void Function16();
    virtual void Function17();
    virtual void Function18();
    virtual void Function19();
    virtual void Function20();
    virtual void Function21();
    virtual void Function22();
    virtual void Function23();
    virtual void Function24();
    virtual void Function25();
    virtual void Function26();
    virtual void Function27();
    virtual void Function28();
    virtual void Function29();
    virtual void Function30();
    virtual void Function31();
    virtual void Function32();
    virtual void Function33();
    virtual void Function34();
    virtual void Function35();
    virtual int GetPendingCount();
};

struct PromptManager
{
    uint8_t pad000[0x128];
    PendingSource pending;  // 0x128
};

extern PromptManager* DAT_145aa4388;

struct WorkshopMenuPromptRequest;

bool FUN_1402107a0(WorkshopMenuPromptRequest* request);

// The workshop prompt may open when the base check passes and nothing is pending.
bool FUN_140bffc80(WorkshopMenuPromptRequest* request)
{
    return FUN_1402107a0(request) && DAT_145aa4388->pending.GetPendingCount() == 0;
}
}   // namespace f4m_140bffc80

// @f4 0x140bffd50
namespace f4m_140bffd50 {
struct Element96_140bffd50 { char bytes[0x60]; };
void FUN_141289d20(Element96_140bffd50* e);
struct Element96Array_140bffd50 { Element96_140bffd50* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_140bffd50::DestroyRange(uint32_t index, uint32_t count) { Element96_140bffd50* p = data + index; for (uint32_t i = 0; i < count; i++) FUN_141289d20(&p[i]); }
}   // namespace f4m_140bffd50

// @f4 0x140bffd90
namespace f4m_140bffd90 {
class RefCounted {
public:
    virtual void DeleteThis(int32_t flags);
    uint8_t m_pad08[0x28];
    long m_count;
};
struct Element { RefCounted* m_pRef; uint8_t m_pad08[0x10]; };
struct ElementArray { Element* m_pData; };

void ReleaseRange(ElementArray* self, uint32_t index, uint32_t count)
{
    Element* element = self->m_pData + index;
    if (count == 0)
        return;
    size_t remaining = count;
    do {
        RefCounted* ref = element->m_pRef;
        if (ref != NULL) {
            long left = _InterlockedDecrement(&ref->m_count);
            if (left == 0)
                ref->DeleteThis(1);
        }
        element = (Element*)((char*)element + 0x18);
    } while (--remaining);
}
}   // namespace f4m_140bffd90

// @f4 0x140bffde0
namespace f4m_140bffde0 {
extern "C" float FUN_140bffe60(void* self);

extern "C" void FUN_140bffde0(void* self, float* out)
{
    float t = FUN_140bffe60(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 4);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    *out = lo + (hi - lo) * t;
}
}   // namespace f4m_140bffde0

// @f4 0x140bffe60
namespace f4m_140bffe60 {
extern uint64_t DAT_145b5b6d8;

class GetCurrentPositionFunctor {};
class EaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return cosf((pi - fraction * pi) * 0.5f);
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140bffe60
template<>
float BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(DAT_145b5b6d8);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace f4m_140bffe60

// @f4 0x140bfff60
namespace f4m_140bfff60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140bfff60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140bfff60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 96);
}
}   // namespace f4m_140bfff60

// @f4 0x140bfffb0
namespace f4m_140bfffb0 {
struct BSTTupleDisplayItemModelTESObjectREFR;  // BSTTuple<DisplayItemModel,TESObjectREFR*>

// BSTArray<BSTTuple<DisplayItemModel,TESObjectREFR*>, BSTArrayHeapAllocator>
struct BSTTupleDisplayItemModelTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleDisplayItemModelTESObjectREFRArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 96  /* sizeof(BSTTuple<DisplayItemModel,TESObjectREFR*>) */);
}
}   // namespace f4m_140bfffb0

// @f4 0x140bfffe0
namespace f4m_140bfffe0 {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace f4m_140bfffe0
