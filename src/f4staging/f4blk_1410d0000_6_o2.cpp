// src/f4staging/f4blk_1410d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1410d6080
namespace f4m_1410d6080 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_1410cb940(Object* obj);

void FUN_1410d6080(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1410cb940(obj);
}
}   // namespace f4m_1410d6080

// @f4 0x1410d6120
namespace f4m_1410d6120 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1410d8d10(void* object);

void FUN_1410d6120(void* object) {
    PointerArray* children = FUN_1410d8d10(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410d6120

// @f4 0x1410d6180
namespace f4m_1410d6180 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1410d6180(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1410d6180

// @f4 0x1410d61e0
namespace f4m_1410d61e0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410d61e0_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410d61e0_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410d61e0_24 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint8_t unknown10[16];
    uint64_t field20;
};

void FUN_1410d61e0(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1410d61e0_24*>(value131)->Invoke(1);
        }
    }
    const uint64_t value381 = typed1->field8;
    if (!(value381 == 0)) {
        const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
        if (!(atomicValue471 != 0)) {
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1410d61e0_38*>(value381)->Invoke();
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1410d61e0_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace f4m_1410d61e0

// @f4 0x1410d6240
namespace f4m_1410d6240 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x18 (deleted through its first virtual, the deleting destructor).
struct RefPointerPaird6240
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	NiPointer<DeletedRefObject> m_second;  // 18

	void FUN_1410d6240();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPaird6240::FUN_1410d6240()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1410d6240

// @f4 0x1410d6290
namespace f4m_1410d6290 {
class CombatBlackboardEntry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Destroy(void* context);

    uint64_t unk08;
    uint32_t contextOffset;
};

struct CombatBlackboardEntryArray {
    CombatBlackboardEntry** items;
    uint64_t unk08;
    uint32_t count;
};

CombatBlackboardEntryArray* FUN_1410d8d10();

class CombatRefObject {
public:
    virtual void DestroyThis(int flags);
    virtual void DeleteThis();

    long refCount;
};

struct CombatAcquireObject {
    uint64_t unk00;
    uint64_t unk08;
    CombatRefObject* ref;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CombatBehaviorContextAcquireObject {
    CombatAcquireObject object;
    CombatAcquireObject secondaryObject;
    CombatRefObject* path;
};

void FUN_1410d6290(uint8_t* self)
{
    CombatBehaviorContextAcquireObject* context = (CombatBehaviorContextAcquireObject*)self;

    CombatRefObject* path = context->path;
    if (path != 0) {
        long remaining = _InterlockedDecrement(&path->refCount);
        if (remaining == 0)
            path->DeleteThis();
    }

    CombatRefObject* second = context->secondaryObject.ref;
    if (second != 0) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (remaining == 0)
            second->DestroyThis(1);
    }

    CombatRefObject* first = context->object.ref;
    if (first != 0) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (remaining == 0)
            first->DestroyThis(1);
    }

    CombatBlackboardEntryArray* entries = FUN_1410d8d10();
    uint32_t count = entries->count;
    if (count != 0) {
        for (uint32_t i = 0; i < entries->count; ++i) {
            CombatBlackboardEntry* entry = entries->items[i];
            entry->Destroy(self + entry->contextOffset);
        }
    }
}
}   // namespace f4m_1410d6290

// @f4 0x1410d6330
namespace f4m_1410d6330 {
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
void FUN_1410d5ea0(Object* apThis);

void FUN_1410d6330(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_1410d5ea0(apThis);
}
}   // namespace f4m_1410d6330

// @f4 0x1410d6380
namespace f4m_1410d6380 {
typedef void (*FUN_VTABLE_DTOR_1410d6380)(void*, int);

struct RefCounted_1410d6380 {
    void** vtable;
    volatile long refCount;
};

struct Object_1410d6380 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1410d6380* ptr10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1410d6380* ptr40;
};

extern "C" void FUN_1410d6380(Object_1410d6380* self)
{
    RefCounted_1410d6380* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            FUN_VTABLE_DTOR_1410d6380 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1410d6380>(p40->vtable[0]);
            dtor(p40, 1);
        }
    }
    RefCounted_1410d6380* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            FUN_VTABLE_DTOR_1410d6380 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1410d6380>(p10->vtable[0]);
            dtor(p10, 1);
        }
    }
}
}   // namespace f4m_1410d6380

// @f4 0x1410d63d0
namespace f4m_1410d63d0 {
class RefCounted_1410d63d0
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct Holder_1410d63d0
{
    void FUN_1410d63d0();

    char pad00[0x10];
    RefCounted_1410d63d0* first;    // 0x10
    char pad18[0x28];
    RefCounted_1410d63d0* second;   // 0x40
};

void Holder_1410d63d0::FUN_1410d63d0()
{
    RefCounted_1410d63d0* a = second;
    if (a && _InterlockedDecrement((long*)&a->refCount) == 0)
        a->Destroy(1);
    RefCounted_1410d63d0* b = first;
    if (b && _InterlockedDecrement((long*)&b->refCount) == 0)
        b->Destroy(1);
}
}   // namespace f4m_1410d63d0

// @f4 0x1410d6420
namespace f4m_1410d6420 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void FUN_1402f7c20(void*, void*);

Object* FUN_1410d6420(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_1402f7c20(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	return apThis;
}
}   // namespace f4m_1410d6420

// @f4 0x1410d64f0
namespace f4m_1410d64f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAcquireSearchDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatAcquireSearchDebugData> : public AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAcquireSearchDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAcquireSearchDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAcquireSearchDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d64f0

// @f4 0x1410d6540
namespace f4m_1410d6540 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6540

// @f4 0x1410d6590
namespace f4m_1410d6590 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6590

// @f4 0x1410d65e0
namespace f4m_1410d65e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d65e0

// @f4 0x1410d6630
namespace f4m_1410d6630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AIProcess;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void FUN_1410cb940(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VAIProcess@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6630

// @f4 0x1410d6690
namespace f4m_1410d6690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void FUN_1410cb940(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6690

// @f4 0x1410d66f0
namespace f4m_1410d66f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAcquireObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d66f0

// @f4 0x1410d6750
namespace f4m_1410d6750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireFurniture;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireFurniture@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6750

// @f4 0x1410d67b0
namespace f4m_1410d67b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireItem;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireItem@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d67b0

// @f4 0x1410d6810
namespace f4m_1410d6810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

class CombatBehaviorFollowPath;

class CombatPath;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class NiPointer;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFollowPath@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA?AV?$NiPointer@VCombatPath@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6810

// @f4 0x1410d6870
namespace f4m_1410d6870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRepeat;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorRepeat@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6870

// @f4 0x1410d68d0
namespace f4m_1410d68d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_1410cb940(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1410d68d0(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 40);
    FUN_1410cb940(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410d68d0

// @f4 0x1410d6940
namespace f4m_1410d6940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6940

// @f4 0x1410d69a0
namespace f4m_1410d69a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d69a0

// @f4 0x1410d6a00
namespace f4m_1410d6a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireFurniture@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6a00

// @f4 0x1410d6a60
namespace f4m_1410d6a60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireItem@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6a60

// @f4 0x1410d6ac0
namespace f4m_1410d6ac0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6ac0

// @f4 0x1410d6b20
namespace f4m_1410d6b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFollowPath@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6b20

// @f4 0x1410d6b80
namespace f4m_1410d6b80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6b80

// @f4 0x1410d6be0
namespace f4m_1410d6be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6be0

// @f4 0x1410d6c40
namespace f4m_1410d6c40 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// vtable of CombatAcquireSearchDebugData
extern const void* const DAT_142d66910;

struct CombatAcquireSearchDebugData {
    const void* vtable;
    void* unk08;
    uint8_t searchData[1];
};

void FUN_1410d5e10(void* searchData);
void FUN_14108a530(CombatAcquireSearchDebugData* debugData);

// src: RTTI (CombatAcquireSearchDebugData vtable slot 0, the scalar deleting destructor)
CombatAcquireSearchDebugData* CombatAcquireSearchDebugData_ScalarDeletingDestructor(CombatAcquireSearchDebugData* debugData,
                                                                                    uint32_t flags)
{
    debugData->vtable = &DAT_142d66910;
    FUN_1410d5e10(debugData->searchData);
    FUN_14108a530(debugData);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, debugData, 0);
    }
    return debugData;
}
}   // namespace f4m_1410d6c40

// @f4 0x1410d6cb0
namespace f4m_1410d6cb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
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

void* FUN_1410d6cb0(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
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
}   // namespace f4m_1410d6cb0

// @f4 0x1410d6d50
namespace f4m_1410d6d50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410d6d50(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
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
}   // namespace f4m_1410d6d50

// @f4 0x1410d6de0
namespace f4m_1410d6de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410d6290(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410d6de0(void* apArg1, int apArg2)
{
    FUN_1410d6290(apArg1, apArg2);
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
}   // namespace f4m_1410d6de0

// @f4 0x1410d6e40
namespace f4m_1410d6e40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1410d5ea0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1410d6e40(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_1410d5ea0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410d6e40

// @f4 0x1410d6eb0
namespace f4m_1410d6eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14116e6e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410d6eb0(void* apArg1, int apArg2)
{
    FUN_14116e6e0(apArg1, apArg2);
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
}   // namespace f4m_1410d6eb0

// @f4 0x1410d6f10
namespace f4m_1410d6f10 {
// src: PDB 1.10.155
struct TBO_InstanceData
{
	virtual ~TBO_InstanceData();       // vtable slot 0: scalar deleting destructor
	volatile long refCount;            // 0x08
};

// src: PDB 1.10.155
struct CombatAcquireSearchDebugData_ObjectData
{
	unsigned char pad00[0x10];             // 0x00
	TBO_InstanceData* pObjectData;         // 0x10 instance data of the primary object
	unsigned char pad18[0x28];             // 0x18
	TBO_InstanceData* pSecondaryData;      // 0x40 instance data of the secondary object
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(void* pBuffer, unsigned* puiInitFence);
extern void FUN_141b0f2e0(void* pBuffer, void* pMemory, bool bAligned);

// CombatAcquireSearchDebugData::ObjectData::`scalar deleting destructor'  // src: PDB 1.10.155
CombatAcquireSearchDebugData_ObjectData* FUN_1410d6f10(CombatAcquireSearchDebugData_ObjectData* pObjectData, int uiFlags)
{
	TBO_InstanceData* pInstanceData = pObjectData->pSecondaryData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	pInstanceData = pObjectData->pObjectData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	if ((uiFlags & 1) != 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(DAT_1438cc980, pObjectData, false);
	}
	return pObjectData;
}
}   // namespace f4m_1410d6f10

// @f4 0x1410d6fa0
namespace f4m_1410d6fa0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1410d6f10 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1410d6f10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1410d6f10* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1410d6f10* unk40;
};

extern "C" FUN_1410d6f10_Struct* FUN_1410d6fa0(FUN_1410d6f10_Struct* self, uint32_t flags)
{
    RefCounted_1410d6f10* p40 = self->unk40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_1410d6f10*, int)>(p40->vtable[0])(p40, 1);
        }
    }
    RefCounted_1410d6f10* p10 = self->unk10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_1410d6f10*, int)>(p10->vtable[0])(p10, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1410d6fa0
