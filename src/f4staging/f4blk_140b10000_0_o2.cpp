// src/f4staging/f4blk_140b10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140b100c0
namespace f4m_140b100c0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b100c0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140b100c0

// @f4 0x140b10180
namespace f4m_140b10180 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSGFxShaderFXTarget;

// src: PDB 1.10.155 (ContainerMenuBase::FXQuantityMenu)
struct FXQuantityMenu
{
    virtual ~FXQuantityMenu() {}
};

extern "C"
{
    void FUN_141b0f450(unsigned char* aBuffer, unsigned* aState);
    FXQuantityMenu* FUN_141b0efd0(unsigned char* aBuffer, unsigned aSize, int aAlign, int aClear);
    FXQuantityMenu* FUN_140b0c430(FXQuantityMenu* aSelf, BSGFxShaderFXTarget* aTarget, const char (*aName)[24]);
}

// BSGFxObject::make_unique_ptr<ContainerMenuBase::FXQuantityMenu,BSGFxShaderFXTarget,char const [24]>  // src: PDB 1.10.155
void FUN_140b10180(std::unique_ptr<FXQuantityMenu>* arPointer, BSGFxShaderFXTarget* arParam1, const char (*arParam2)[24])
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    FXQuantityMenu* allocated = FUN_141b0efd0(DAT_1438cc980, 0x2C0, 0, 0);
    FXQuantityMenu* created = allocated ? FUN_140b0c430(allocated, arParam1, arParam2) : nullptr;

    std::unique_ptr<FXQuantityMenu> local(created);
    *arPointer = std::move(local);
}
}   // namespace f4m_140b10180

// @f4 0x140b10240
namespace f4m_140b10240 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b10240(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b10240

// @f4 0x140b102b0
namespace f4m_140b102b0 {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b102b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::FUN_140b102b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b102b0

// @f4 0x140b10320
namespace f4m_140b10320 {
// FUN_140b10320: releases the three trailing subobjects, then the object itself.
// src: reasoned from the call pattern — FUN_1420f16d0 is called on self+0x210,
// self+0x160 and self+0xb0 before the tail call on self.
void FUN_1420f16d0(char* object);

void FUN_140b10320(char* self) {
    FUN_1420f16d0(self + 0x210);
    FUN_1420f16d0(self + 0x160);
    FUN_1420f16d0(self + 0xb0);
    FUN_1420f16d0(self);
}
}   // namespace f4m_140b10320

// @f4 0x140b10360
namespace f4m_140b10360 {
struct _140b10360_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140b10360_Ptr {
    _140b10360_Base* p;

    // src: reasoned name
    _140b10360_Ptr* __fastcall MoveAssign(_140b10360_Ptr* rhs);
};

_140b10360_Ptr* __fastcall _140b10360_Ptr::MoveAssign(_140b10360_Ptr* rhs) {
    if (this != rhs) {
        _140b10360_Base* np = rhs->p;
        rhs->p = 0;
        _140b10360_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140b10360

// @f4 0x140b10420
namespace f4m_140b10420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct InvInterfaceStateChangeEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UInvInterfaceStateChangeEvent@@@@)
template <>
class BSTEventSink<InvInterfaceStateChangeEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InvInterfaceStateChangeEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InvInterfaceStateChangeEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InvInterfaceStateChangeEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b10420

// @f4 0x140b10470
namespace f4m_140b10470 {
extern "C" void FUN_140b0a090(void *obj);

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
    void *FUN_140b10470(unsigned int flag);
};

void *ObjectStub::FUN_140b10470(unsigned int flag)
{
    FUN_140b0a090(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b10470

// @f4 0x140b104b0
namespace f4m_140b104b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
};
void FUN_1420f16d0(void* apThis);

Object* FUN_140b104b0(Object* apThis, unsigned int auiFlags)
{
	FUN_1420f16d0(&apThis->k210);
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
}   // namespace f4m_140b104b0

// @f4 0x140b10530
namespace f4m_140b10530 {
class TESBoundObject;

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>: the allocator block, a spare word, then the element count.
// src: modding community (array layout)
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
// src: BSTArray.h (the array clear shared by every element type)
void FUN_140b10530(TESBoundObjectPtrArray* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b10530

// @f4 0x140b10560
namespace f4m_140b10560 {
// The object whose field at +0xc0 is assigned.  src: reasoned name
struct Owner {
    char pad00[0xc0];
    char fieldC0;   // +0xc0
};

// The static fixed string storage and its guard.  src: reasoned name
extern "C" char DAT_1458d4170[];
extern "C" int DAT_1458d4178;

// The empty string literal and the destructor registration.  src: reasoned name
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142b57d10[];

void FUN_141b41d40(void* string, const char* text);
void FUN_142936bcc(void* destructor);
void FUN_141b41ed0(void* destination, void* source);

// Assigns the shared static name to the owner's field.  src: reasoned name
void FUN_140b10560(Owner* self)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    FUN_141b41ed0(&self->fieldC0, DAT_1458d4170);
}
}   // namespace f4m_140b10560

// @f4 0x140b10620
namespace f4m_140b10620 {
extern int DAT_145a67128;
extern unsigned char DAT_145a67120[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcbb80();

void* FUN_140b10620()
{
    if ((DAT_145a67128 & 1) == 0)
    {
        DAT_145a67128 = DAT_145a67128 | 1;
        FUN_141b41d40(DAT_145a67120, "RightStick");
        FUN_142936bcc(FUN_142bcbb80);
    }
    return DAT_145a67120;
}
}   // namespace f4m_140b10620

// @f4 0x140b10680
namespace f4m_140b10680 {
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
void FUN_140b10680(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140b10680

// @f4 0x140b10830
namespace f4m_140b10830 {
extern "C" void FUN_1420b9c80(void* a, void* b, void* c);

struct Cls_140b10830 {
    void* ptr00;
    uint32_t flags08;
    uint32_t pad0c;
    uint8_t byte10;
};

extern "C" void FUN_140b10830(Cls_140b10830* self, uint8_t arg)
{
    uint32_t eax = self->flags08;
    uint8_t bit = static_cast<uint8_t>(eax >> 6) & 1;
    if (bit) {
        FUN_1420b9c80(self->ptr00, self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
        self->ptr00 = nullptr;
        self->flags08 = 2;
        self->byte10 = arg;
        return;
    }
    self->flags08 = 2;
    self->byte10 = arg;
}
}   // namespace f4m_140b10830

// @f4 0x140b108c0
namespace f4m_140b108c0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetUInt  // src: modding community (Buffout 4 PDB)
    void FUN_140b108c0(uint32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::FUN_140b108c0(uint32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_UInt;
    mValue.UIValue = v;
}
}   // namespace f4m_140b108c0

// @f4 0x140b10920
namespace f4m_140b10920 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140aa5760(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b10920(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b10920(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140aa5760(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b10920

// @f4 0x140b10b20
namespace f4m_140b10b20 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_140b10b20(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140b10b20

// @f4 0x140b10bd0
namespace f4m_140b10bd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b10bd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b10bd0

// @f4 0x140b10c20
namespace f4m_140b10c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b10c20(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b10c20

// @f4 0x140b10c70
namespace f4m_140b10c70 {
class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class GameMenuBase_FUN_140b178e0 : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    GameMenuBase_FUN_140b178e0(uint32_t flag) throw();
    uint8_t pad[0x810 - 0x20];
};

class BSTArrayHeapAllocator_FUN_141b10fd0
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
    void* data;
    uint32_t capacity;
};

class BSTArrayBase_FUN_141b10d00
{
public:
    BSTArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

template <class T>
class Array_140b10c70 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

class CookingMenu : public GameMenuBase_FUN_140b178e0
{
public:
    CookingMenu() throw();
    virtual void Dummy2();

    Array_140b10c70<void*> items;   // 0x810
    uint8_t flags[2];             // 0x828
};

CookingMenu::CookingMenu() throw() : GameMenuBase_FUN_140b178e0(1)
{
    flags[0] = 0; flags[1] = 0;
}
}   // namespace f4m_140b10c70

// @f4 0x140b10d60
namespace f4m_140b10d60 {
class NiAVObject;
class ExamineMenu;

struct ExamineMenuVTable {
    void (*precedingSlots[51])();
    NiAVObject* (*getCurrent3D)(const ExamineMenu* menu);
};

class ExamineMenu {
public:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);

protected:
    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ExamineMenuVTable* const*>(this))->getCurrent3D(this);
    }

private:
    unsigned char menuState[0x558 - sizeof(void*)];

protected:
    bool highlightPending;
};

struct AddVatsHighlight {};
extern "C" int FUN_140b13a80(NiAVObject* root, const AddVatsHighlight& applyHighlight);

class CookingMenu : public ExamineMenu {
protected:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);
};

// src: PC_PDB_2019 0x140b10d60
void CookingMenu::AdvanceMovie(float seconds, uint64_t currentTime) {
    ExamineMenu::AdvanceMovie(seconds, currentTime);
    if (highlightPending) {
        if (NiAVObject* object = GetCurrent3D()) {
            FUN_140b13a80(object, AddVatsHighlight());
            highlightPending = false;
        }
    }
}
}   // namespace f4m_140b10d60

// @f4 0x140b10db0
namespace f4m_140b10db0 {
extern void FUN_140b1c4b0(void* context, unsigned int value);
void FUN_140b10db0(void* context)
{
    FUN_140b1c4b0(context, 0);
}
}   // namespace f4m_140b10db0
