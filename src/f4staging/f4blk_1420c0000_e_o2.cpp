// src/f4staging/f4blk_1420c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420ce050
namespace f4m_1420ce050 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420ce050(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420ce050

// @f4 0x1420ce0c0
namespace f4m_1420ce0c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420ce0c0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420ce0c0

// @f4 0x1420ce1d0
namespace f4m_1420ce1d0 {
struct RefCounted_1420c65f0;

struct RefCounted_1420ce1d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  
};
void FUN_1420c6790(RefCounted_1420c65f0*);

struct Object_1420ce1d0
{
    uint64_t pointer;  
};

struct PtrLow_1420ce1d0
{
    uint32_t low;  
};

Object_1420ce1d0* FUN_1420ce1d0(Object_1420ce1d0* self, Object_1420ce1d0* other)
{
    if (other == self)
        return self;

    uint64_t oldPointer = self->pointer;
    if (oldPointer != 0)
    {
        uint64_t oldValue = oldPointer & 0xfffffffffffffff9;
        if (oldValue & 1)
        {
            uint64_t low = ((PtrLow_1420ce1d0*)self)->low;
            uint64_t adjust = (low & 6) - 1;
            self->pointer = oldValue + adjust;
        }
        else
        {
            RefCounted_1420ce1d0* object = (RefCounted_1420ce1d0*)oldValue;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790((RefCounted_1420c65f0*)object);
            }
        }
    }

    uint64_t newPointer = other->pointer;
    if (newPointer != 0)
    {
        RefCounted_1420ce1d0* object = (RefCounted_1420ce1d0*)(newPointer & 0xfffffffffffffff8);
        object->refCount = (object->refCount + 1) & 0x8fbfffff;
    }

    self->pointer = other->pointer;
    return self;
}
}   // namespace f4m_1420ce1d0

// @f4 0x1420ce250
namespace f4m_1420ce250 {
struct DisplayObject;
struct GFxDisplayObject;

struct GFxDisplayObject
{
    uint8_t pad0[0x38];
    void* field38;
};

struct AvmDisplayObj
{
    uint8_t pad0[0x8];
    DisplayObject* pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;
    GFxDisplayObject* pDispObj;
};

struct RefCountBaseGC_0ce250
{
    uint8_t pad0[0x20];
    int RefCount;
};

void FUN_1420c6790(void* obj);
DisplayObject* FUN_1420d18b0(DisplayObject** ptr, DisplayObject* value);

// src: PC_PDB_2019 0x1420ce250
void ScaleformGFxAS3AvmDisplayObjSetAS3Obj(AvmDisplayObj* obj, DisplayObject* p)
{
    AvmDisplayObj* self = obj;
    if (obj->pDispObj->field38 != 0)
    {
        FUN_1420d18b0(&obj->pAS3CollectiblePtr, p);
        self->pAS3RawPtr = 0;
        return;
    }
    self->pAS3RawPtr = p;
    void* old = self->pAS3CollectiblePtr;
    if (old != 0)
    {
        if ((((unsigned __int64)old) & 1) != 0)
        {
            self->pAS3CollectiblePtr = (DisplayObject*)((uint8_t*)old - 1);
        }
        else
        {
            RefCountBaseGC_0ce250* ref = (RefCountBaseGC_0ce250*)old;
            if ((ref->RefCount & 0x3fffff) != 0)
            {
                ref->RefCount = ref->RefCount - 1;
                FUN_1420c6790(old);
            }
        }
        self->pAS3CollectiblePtr = 0;
    }
}
}   // namespace f4m_1420ce250

// @f4 0x1420ce2d0
namespace f4m_1420ce2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void FUN_1420d18b0(void*);

void FUN_1420ce2d0(Object* apArg1)
{
    FUN_1420d18b0(&apArg1->m8);
    apArg1->m10 = 0;
}
}   // namespace f4m_1420ce2d0

// @f4 0x1420ce2f0
namespace f4m_1420ce2f0 {
struct DisplayObject_1420ce2f0;
struct RefCountBaseGC_1420ce2f0
{
    uint8_t pad0[0x20];
    int RefCount;
};

void FUN_1420c6790(void* obj);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class AvmDisplayObj
{
public:
    uint8_t pad0[8];
    RefCountBaseGC_1420ce2f0* pAS3CollectiblePtr;
    DisplayObject_1420ce2f0* pAS3RawPtr;

    void SetAS3ObjRaw(DisplayObject_1420ce2f0* p);
};
}
}
}

// src: PC_PDB_2019 0x1420ce2f0
void Scaleform::GFx::AS3::AvmDisplayObj::SetAS3ObjRaw(DisplayObject_1420ce2f0* p)
{
    this->pAS3RawPtr = p;
    RefCountBaseGC_1420ce2f0* obj = this->pAS3CollectiblePtr;
    if (obj != 0)
    {
        if ((((unsigned __int64)obj) & 1) != 0)
        {
            this->pAS3CollectiblePtr = (RefCountBaseGC_1420ce2f0*)((uint8_t*)obj - 1);
        }
        else
        {
            if ((obj->RefCount & 0x3fffff) != 0)
            {
                obj->RefCount = obj->RefCount - 1;
                FUN_1420c6790(obj);
            }
        }
        this->pAS3CollectiblePtr = 0;
    }
}
}   // namespace f4m_1420ce2f0

// @f4 0x1420ce350
namespace f4m_1420ce350 {
namespace Scaleform {
class SysAllocPaged;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    struct AllocInfo;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t newSize);
    virtual void Free(void* allocation);
};

extern MemoryHeap* DAT_146577eb0;

class RefCountNTSImplCore {
public:
    virtual ~RefCountNTSImplCore();

protected:
    mutable int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

class RefCountImpl;
}

extern "C" void FUN_14210ec90(const Scaleform::RefCountImpl* object);

namespace Scaleform {
template <class T>
class Ptr {
    T* pObject;

public:
    void SetPtr(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
    }
};

template <>
class Ptr<RefCountImpl> {
    RefCountImpl* pObject;

public:
    void Clear()
    {
        if (pObject)
            FUN_14210ec90(pObject);
        pObject = nullptr;
    }
};

namespace GFx {
class DisplayObject : public RefCountNTSImpl {};

class EventId {
public:
    EventId& operator=(const EventId& other)
    {
        Id = other.Id;
        WcharCode = other.WcharCode;
        KeyCode = other.KeyCode;
        AsciiCode = other.AsciiCode;
        RollOverCnt = other.RollOverCnt;
        ControllerIndex = other.ControllerIndex;
        KeysState = other.KeysState;
        MouseWheelDelta = other.MouseWheelDelta;
        return *this;
    }

private:
    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    union {
        uint8_t AsciiCode;
        uint8_t ButtonId;
        unsigned TouchID;
    };
    uint8_t RollOverCnt;
    int8_t ControllerIndex;
    uint8_t KeysState;
    int8_t MouseWheelDelta;
};

namespace AS3 {
template <int Stat>
class RefCountBaseGC {
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrevious;
    mutable unsigned RefCount;
    void ReleaseInternal() const;

public:
    virtual ~RefCountBaseGC();
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
    T* pObject;

public:
    void Clear()
    {
        if (pObject) {
            uintptr_t address = reinterpret_cast<uintptr_t>(pObject);
            if (address & 1)
                pObject = reinterpret_cast<T*>(address - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328> {};
}}
class Value;
}}}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);

namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    enum { KindMask = 0x1f, LastPrimitive = 9, WeakRefFlag = 0x200 };

    struct WeakRef {
        unsigned RefCount;
    };

    unsigned Flags;
    WeakRef* pWeakRef;
    void* ValueData;
    void* ValueDataAux;

    void ReleaseWeakRef()
    {
        WeakRef* weakRef = pWeakRef;
        if (--weakRef->RefCount == 0)
            DAT_146577eb0->Free(weakRef);
        Flags &= ~(KindMask | WeakRefFlag);
        pWeakRef = nullptr;
        ValueData = nullptr;
        ValueDataAux = nullptr;
    }

public:
    unsigned GetFlags() const { return Flags; }
    static bool IsRefCounted(unsigned flags) { return static_cast<int>(flags & KindMask) > LastPrimitive; }
    static bool IsWeakRef(unsigned flags) { return (static_cast<unsigned char>(flags >> 9) & 1) != 0; }
    void ReleaseStrongRef() { FUN_1420c6890(this); }
    void SetKindUndefined() { Flags &= ~KindMask; }
    friend class MovieRoot;
};

class MovieRoot {
public:
    struct ActionEntry {
        void SetAction(GFx::DisplayObject* target, const EventId& event);

    private:
        enum ActionType { Action_None, Action_Event, Action_Function, Action_Native };

        ActionEntry* pNextEntry;
        ActionType Type;
        Ptr<GFx::DisplayObject> pTarget;
        SPtr<Instances::fl_display::DisplayObject> pInstance;
        EventId Event;
        Value Function;
        void (*NativeFunction)(const ActionEntry&);
        Ptr<RefCountImpl> pFunctionOwner;
    };
};

// src: PC_PDB_2019 0x1420ce350
void MovieRoot::ActionEntry::SetAction(GFx::DisplayObject* target, const EventId& event)
{
    Type = Action_Event;
    pTarget.SetPtr(target);
    Event = event;
    NativeFunction = nullptr;
    pInstance.Clear();
    const unsigned flags = Function.GetFlags();
    if (Value::IsRefCounted(flags)) {
        if (Value::IsWeakRef(flags))
            Function.ReleaseWeakRef();
        else
            Function.ReleaseStrongRef();
    }
    Function.SetKindUndefined();
    pFunctionOwner.Clear();
}
}}}
}   // namespace f4m_1420ce350

// @f4 0x1420ce460
namespace f4m_1420ce460 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    Object3* m18; // +0x18
    uint8_t pad20[0x18];
    unsigned char m38; // +0x38
    uint8_t pad39[0x1f];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_142080fd0(void*, void*);
void FUN_1420c6790(void*);
void FUN_14210ec90(void*);
void FUN_14210ecb0(void*, Object2*, void*);

void FUN_1420ce460(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m8 = 2;
    if (apArg2 != 0)
    {
        ++apArg2->m8;
    }
    if (apArg1->m10 != 0)
    {
        FUN_14210ecb0(apArg1->m10, apArg2, apArg3);
    }
    apArg1->m10 = apArg2;
    FUN_142080fd0(&apArg1->m38, apArg3);
    (&apArg1->m58)[0] = 0;
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object3*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            if ((apArg1->m18->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m18;
                apArg1->m18->m20 = apArg1->m18->m20 - 1;
                FUN_1420c6790(value4);
            }
        }
        apArg1->m18 = 0;
    }
    if (apArg1->m60 != 0)
    {
        FUN_14210ec90(apArg1->m60);
    }
    apArg1->m60 = 0;
}
}   // namespace f4m_1420ce460

// @f4 0x1420ce500
namespace f4m_1420ce500 {
struct MemoryManagerVtbl_1420ce500;

struct MemoryManager_1420ce500
{
    MemoryManagerVtbl_1420ce500* vtbl;
};

struct MemoryManagerVtbl_1420ce500
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1420ce500* self, void* block);
};

struct RefCountedBlock_1420ce500
{
    int32_t refCount;
};

struct SharedHandle_1420ce500
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1420ce500* block;
};

extern MemoryManager_1420ce500* DAT_146577eb0;

RefCountedBlock_1420ce500* FUN_14210ec10(void* source);

void FUN_1420ce500(SharedHandle_1420ce500* handle, void* source)
{
    if (source != 0)
    {
        RefCountedBlock_1420ce500* incoming = FUN_14210ec10(source);
        RefCountedBlock_1420ce500* previous = handle->block;
        if (previous != 0 && --previous->refCount == 0)
            DAT_146577eb0->vtbl->unk60(DAT_146577eb0, previous);
        handle->block = incoming;
    }
    else
    {
        RefCountedBlock_1420ce500* previous = handle->block;
        if (previous != 0 && --previous->refCount == 0)
            DAT_146577eb0->vtbl->unk60(DAT_146577eb0, previous);
        handle->block = 0;
    }
}
}   // namespace f4m_1420ce500

// @f4 0x1420ce570
namespace f4m_1420ce570 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint8_t DAT_143866608[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VMAppDomain;

class AvmDisplayObj
{
public:
    void FUN_1420ce570(VMAppDomain& appDomain);

    uint8_t unknown000[0x28];
    VMAppDomain* AppDomain;
};
}
}
}

void Scaleform::GFx::AS3::AvmDisplayObj::FUN_1420ce570(VMAppDomain& appDomain)
{
    if (DAT_143866608[0] != 0)
    {
        AppDomain = &appDomain;
    }
}
}   // namespace f4m_1420ce570

// @f4 0x1420ce580
namespace f4m_1420ce580 {
// src: PC_PDB_2019 0x1420ce580

namespace Scaleform {

typedef uint64_t UPInt;

template<class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* pslot = Data + Size - 1;
        if (pslot)
            new (pslot) T(val);
    }
};

namespace GFx { namespace AS3 {

struct WeakProxy
{
    int32_t RefCount;
};

struct ASStringNode
{
    void* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;      // +0x18
};

struct RefCountBaseGC
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;      // +0x20

    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kMethodInd,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    struct VS
    {
        union
        {
            ASStringNode* VStr;
            RefCountBaseGC* VObj;
        } _1;
        union
        {
            RefCountBaseGC* VObj;
        } _2;
    };

    uint32_t Flags;
    WeakProxy* pWeakProxy;
    VS value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return (static_cast<uint8_t>(Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.GetKind() > kMethodInd)
        {
            if (other.IsWeakRef())
            {
                ++other.pWeakProxy->RefCount;
            }
            else
            {
                switch (other.GetKind())
                {
                case kString:
                    ++other.value._1.VStr->RefCount;
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    if (other.value._1.VObj)
                        other.value._1.VObj->AddRef();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    if (other.value._2.VObj)
                        other.value._2.VObj->AddRef();
                    break;
                default:
                    break;
                }
            }
        }
    }
};

class IntervalTimer
{
public:
    void* vtable;
    uint64_t unk08;
    Value Function;                 // +0x10
    void* TimerObj;                 // +0x30
    ArrayDataBase<Value, AllocatorLH<Value, 2>, ArrayDefaultPolicy> Params;    // +0x38

    void SetArguments(unsigned int num, const Value* argArr);
};

void IntervalTimer::SetArguments(unsigned int num, const Value* argArr)
{
    for (unsigned int i = 0; i < num; ++i)
    {
        ArrayDataBase<Value, AllocatorLH<Value, 2>, ArrayDefaultPolicy>& params = Params;
        params.ResizeNoConstruct(&params, params.Size + 1);
        Value* pslot = params.Data + params.Size - 1;
        if (pslot)
            new (pslot) Value(argArr[i]);
    }
}

} } }
}   // namespace f4m_1420ce580

// @f4 0x1420ce690
namespace f4m_1420ce690 {
extern void FUN_14219c890(uint64_t, uint64_t);

uint8_t FUN_1420ce690(uint64_t argument1,int64_t argument2,uint32_t argument3)
{
  FUN_14219c890((uint64_t)(argument2 + 0x40), (uint64_t)(argument3));
  return 1;
}
}   // namespace f4m_1420ce690

// @f4 0x1420ce790
namespace f4m_1420ce790 {
void FUN_1421e82e0(void*);
void FUN_1421e84a0(void*);

void FUN_1420ce790(void* apArg1)
{
    FUN_1421e82e0(apArg1);
    FUN_1421e84a0(apArg1);
}
}   // namespace f4m_1420ce790

// @f4 0x1420ce7d0
namespace f4m_1420ce7d0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
namespace Scaleform { namespace GFx { namespace AS3 {
struct WeakProxy { int RefCount; };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    enum { kKindMask = 0x1f, kWeakRefMask = 0x200 };
    union VU {
        VU() {}
        VU(bool v) : VBool(v) {}
        bool VBool;
        struct { void* _1; void* _2; } VS;
    };
    void SetBool(bool v);
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() {
        WeakProxy* p = Bonus.pWeakProxy;
        if (--p->RefCount == 0)
            DAT_146577eb0->Free(p);
        Bonus.pWeakProxy = 0;
        Flags &= ~(kKindMask | kWeakRefMask);
        value.VS._1 = 0;
        value.VS._2 = 0;
    }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
private:
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    union { WeakProxy* pWeakProxy; } Bonus;
    VU value;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ce7d0
void Value::SetBool(bool v) {
    Release();
    SetKind(kBoolean);
    value = VU(v);
}
}   // namespace f4m_1420ce7d0

// @f4 0x1420ce850
namespace f4m_1420ce850 {
struct Flags_1420ce850
{
    uint32_t flags;          
    uint32_t unk04;
    uint64_t unk08;
    uint64_t value10;        
    uint64_t value18;        
};

void FUN_1420ce850(Flags_1420ce850* object, uint8_t value)
{
    object->flags &= 0xffffffe1;
    object->flags |= 1;

    uint64_t packed[2];
    *reinterpret_cast<uint8_t*>(packed) = value;

    object->value10 = packed[0];
    object->value18 = packed[1];
}
}   // namespace f4m_1420ce850

// @f4 0x1420ceb30
namespace f4m_1420ceb30 {
struct Outer_1420c12a0;

struct Object_1420ceb30;

struct Object2_1420ceb30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(int arg);

    uint32_t field08;
    uint32_t unk0c;
    uint32_t field10;
    uint32_t unk14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
    uint32_t unk24;
    uint32_t field28;
    uint32_t unk2c;
    uint32_t field30;
};

struct Container_1420ceb30 {
    uint8_t unk00[0xd8];
    uint8_t unkD8[0x08];
    uint32_t count;     
    uint8_t unkE4[0x2a];
    uint8_t flags;      
};

struct Object_1420ceb30 {
    uint8_t unk00[0x18];
    Container_1420ceb30* container;
};

int64_t FUN_1422057b0(Container_1420ceb30* container);
void FUN_142207060(Container_1420ceb30* container, Container_1420ceb30* container2, int64_t index);
void FUN_142205410(Container_1420ceb30* container, Container_1420ceb30* container2, uint64_t index, Object2_1420ceb30* entry);
void FUN_14210ecb0(Outer_1420c12a0*);

bool FUN_1420ceb30(Object_1420ceb30* object, Object2_1420ceb30* entry, uint32_t index)
{
    Container_1420ceb30* container = object->container;
    if (index >= container->count)
        return false;

    Container_1420ceb30* base = (Container_1420ceb30*)((uint8_t*)container + 0xd8);

    int64_t slot = FUN_1422057b0(base);
    if (slot < 0)
        return false;

    if (entry)
        ++entry->field08;

    FUN_142207060(base, object->container, slot);
    FUN_142205410(base, object->container, index, entry);

    entry->unk1a8(0);
    entry->field30 = 0;
    entry->unk2c = 0xffffffff;
    *(uint8_t*)((uint8_t*)base + 0x2a) |= 3;
    FUN_14210ecb0((Outer_1420c12a0*)entry);
    return true;
}
}   // namespace f4m_1420ceb30

// @f4 0x1420cecb0
namespace f4m_1420cecb0 {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Class;
            class VM;
            class VTable;

            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                uint8_t unk00[0x20];
                mutable unsigned int RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Class : public GASRefCountBase
            {
            };

            template <typename T>
            class SPtr
            {
            public:
                SPtr& operator=(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<uintptr_t>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class Traits : public GASRefCountBase
            {
            protected:
                void SetConstructor(Pickable<Class> pc);

            public:
                uint8_t unk24[0x88 - 0x24];
                SPtr<Class> pConstructor;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420cecb0
void Scaleform::GFx::AS3::Traits::SetConstructor(Scaleform::Pickable<Scaleform::GFx::AS3::Class> pc)
{
    pConstructor = pc;
}
}   // namespace f4m_1420cecb0

// @f4 0x1420ced70
namespace f4m_1420ced70 {
struct Target_1420ced70
{
    uint8_t unk00[0x70];
    uint8_t flags;              
    uint8_t unk71[7];
    uint32_t kind;              
};

struct Source_1420ced70
{
    uint8_t unk00[0x28];
    Target_1420ced70* target;   
    uint8_t unk30[0x30];
    void* worker;               
};

struct Worker_1420ced70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(uint32_t flags);
};

void FUN_1421e8440(void* worker, void* arg);

bool FUN_1420ced70(void* unusedTag, Source_1420ced70* source, void* arg)
{
    Target_1420ced70* target = source->target;
    uint32_t kind = target->kind - 0x11;

    if (kind < 0xc)
    {
        uint8_t flagBits = target->flags >> 5;
        if (((uint8_t)~flagBits & 1) != 0)
        {
            void* worker = source->worker;
            FUN_1421e8440(worker, arg);

            ((Worker_1420ced70*)worker)->unk1a8(0);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1420ced70

// @f4 0x1420cede0
namespace f4m_1420cede0 {
// src: PC_PDB_2019 0x1420cede0
// Assigns the VM's default XML namespace smart pointer.

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void* vtable;
                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                mutable uint32_t RefCount;

                void AddRef() const
                {
                    RefCount = (RefCount + 1) & 0x8fbfffffu;
                }

                void Release() const
                {
                    if ((RefCount & 0x3fffffu) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            template <typename T>
            class SPtr
            {
            public:
                T* pObject;

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();

                        if (pObject)
                        {
                            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
                            if (raw & 1)
                            {
                                pObject = reinterpret_cast<T*>(raw - 1);
                            }
                            else
                            {
                                pObject->Release();
                            }
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
            };

            class VM
            {
            public:
                uint8_t pad00[0x280];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;

                void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns);
            };
        }
    }
}

void Scaleform::GFx::AS3::VM::SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns)
{
    DefXMLNamespace = ns;
}
}   // namespace f4m_1420cede0

// @f4 0x1420ceee0
namespace f4m_1420ceee0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    void* md0; // +0xd0
};


void FUN_1420ceee0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->mc8 = apArg2;
    apArg1->md0 = apArg3;
}
}   // namespace f4m_1420ceee0
