// src/f4staging/f4blk_142060000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14206c170
namespace f4m_14206c170 {
struct Scaleform_Render_Image // src: reasoned
{
    void* vtable;
};

struct ImageDelegate // src: PDB 1.10.155
{
    char pad_0[0x28];
    Scaleform_Render_Image* pImage;
};

void __fastcall FUN_142137e00(ImageDelegate* thisPtr); // src: PDB 1.10.155

void __fastcall FUN_14206c170(ImageDelegate* thisPtr) // src: PDB 1.10.155
{
    Scaleform_Render_Image* pObject = thisPtr->pImage;
    if (pObject != nullptr)
    {
        ((void(__fastcall*)(Scaleform_Render_Image*))((void**)pObject->vtable)[2])(pObject);
    }
    FUN_142137e00(thisPtr);
}
}   // namespace f4m_14206c170

// @f4 0x14206c1a0
namespace f4m_14206c1a0 {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C170)(void*);
    void FUN_142137e00(void* param);
}

void FUN_14206c1a0(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x28);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C170 func = (FUN_VTABLE_CALL_14206C170)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    FUN_142137e00(self);
}
}   // namespace f4m_14206c1a0

// @f4 0x14206c1d0
namespace f4m_14206c1d0 {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void FUN_14210eae0(void* param);
}

void FUN_14206c1d0(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x10);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    FUN_14210eae0(self);
}
}   // namespace f4m_14206c1d0

// @f4 0x14206c290
namespace f4m_14206c290 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char DAT_142eaf930[];
void FUN_14208f7d0(unsigned __int64, Object*);
void FUN_14206ce30(Object*);

void FUN_14206c290(Object* apThis)
{
	apThis->p0 = DAT_142eaf930;
	FUN_14208f7d0(apThis->u28 & 0xfffffffffffffffe, apThis);
	FUN_14206ce30(apThis);
}
}   // namespace f4m_14206c290

// @f4 0x14206c2c0
namespace f4m_14206c2c0 {
class DispatchInterface14206c2c0_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206c2c0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14206c2c0(uint64_t arg1)
{
    const uint64_t value1 = DAT_146577eb0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface14206c2c0_17*>(value1)->Invoke(value3);
    const uint64_t value5 = DAT_146577eb0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    return reinterpret_cast<DispatchInterface14206c2c0_2c*>(value5)->Invoke(value6);
}
}   // namespace f4m_14206c2c0

// @f4 0x14206c310
namespace f4m_14206c310 {
// src: PC_PDB_2019 0x14206c310
// virtual Scaleform::GFx::AS3::IntervalTimer::~IntervalTimer() (Scaleform/GFx/AS3/AS3_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (MemoryHeap; overloaded virtuals in reverse vtable order)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Scaleform SDK (ConstructorMov)
template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, UPInt count);
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
    static void Free(void* p) { Memory::Free(p); }
};

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;             // 00
    UPInt Size;          // 08
    SizePolicy Policy;   // 10
};

// src: Scaleform SDK (ArrayLH)
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> Data;
};

void FUN_14210ead0(void* object) throw();   // the reference-counted base destructor

extern void* DAT_142eb0db0[];   // ASIntervalTimerIntf vftable

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::ASIntervalTimerIntf, reduced)
class __declspec(novtable) ASIntervalTimerIntf
{
public:
    virtual ~ASIntervalTimerIntf() throw()
    {
        *(void***)this = DAT_142eb0db0;
        FUN_14210ead0(this);
    }

    int RefCount;   // 08
};

namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();   // Value::ReleaseInternal

// src: Scaleform SDK (WeakProxy)
struct WeakProxy
{
    int RefCount;
};

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

private:
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = pWeakProxy;
        if (--proxy->RefCount == 0)
            Memory::Free(proxy);
        pWeakProxy = 0;
        pObject = 0;
        pExtra = 0;
        flags &= ~0x21f;
    }

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    WeakProxy* pWeakProxy;  // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

// src: Scaleform SDK (RefCountBaseGC<Stat>)
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    void* pRCC;              // 00 (reduced: collector links before the count)
    void* pNext;             // 08
    void* pPrev;             // 10
    void* pRCCRaw;           // 18
    mutable unsigned int RefCount;   // 20
};

namespace Instances { namespace fl_utils {
// src: PC_PDB_2019
class Timer : public RefCountBaseGC<328>
{
};
} }

// src: Scaleform SDK (AS3 SPtr: bit 0 set = not owned)
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::IntervalTimer)
class __declspec(novtable) IntervalTimer : public ASIntervalTimerIntf
{
public:
    virtual ~IntervalTimer() throw();

    Value Function;                                         // 10
    SPtr<Instances::fl_utils::Timer> TimerObj;              // 30
    ArrayLH<Value, 2, ArrayDefaultPolicy> Params;           // 38
    unsigned int CurrentCount;                              // 50
    unsigned int RepeatCount;                               // 54
    unsigned long Interval;                                 // 58
    unsigned __int64 InvokeTime;                            // 60
    int Id;                                                 // 68
    bool Active;                                            // 6c
    bool Timeout;                                           // 6d
};

// src: PC_PDB_2019 0x14206c310
IntervalTimer::~IntervalTimer() throw()
{
}

}
}
}
}   // namespace f4m_14206c310

// @f4 0x14206c3d0
namespace f4m_14206c3d0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject14206c3d0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject14206c3d0* object);

struct Owner14206c3d0 {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void FUN_1421aca00(Owner14206c3d0* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value14206c3d0 {
    Owner14206c3d0* owner;  // 00
    uintptr_t object;       // 08

    void FUN_14206c3d0();
};

// Release the held object and the owner.
void Value14206c3d0::FUN_14206c3d0()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject14206c3d0* gcObject = reinterpret_cast<GcObject14206c3d0*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                FUN_1420c6790(gcObject);
            }
        }
    }
    Owner14206c3d0* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        FUN_1421aca00(valueOwner);
    }
}
}   // namespace f4m_14206c3d0

// @f4 0x14206c420
namespace f4m_14206c420 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject14206c420 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject14206c420* object);

struct Owner14206c420 {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void FUN_1421aca00(Owner14206c420* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value14206c420 {
    Owner14206c420* owner;  // 00
    uintptr_t object;       // 08

    void FUN_14206c420();
};

// Release the held object and the owner.
void Value14206c420::FUN_14206c420()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject14206c420* gcObject = reinterpret_cast<GcObject14206c420*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                FUN_1420c6790(gcObject);
            }
        }
    }
    Owner14206c420* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        FUN_1421aca00(valueOwner);
    }
}
}   // namespace f4m_14206c420

// @f4 0x14206c490
namespace f4m_14206c490 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object4* m28; // +0x28
    Object3* m30; // +0x30
    Object2* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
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
    virtual void vf12(Object5*);
};


extern Object6* DAT_146577eb0;
extern unsigned char DAT_142eb0d88[];
extern unsigned char DAT_142eb1fd0[];
void* FUN_142068580(void*);
void* FUN_1420c6790(void*);
void* FUN_14210ec90(void*);

void FUN_14206c490(Object* apArg1)
{
    apArg1->m0 = DAT_142eb1fd0;
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50);
        apArg1->m50 = 0;
    }
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50);
    }
    FUN_142068580(&apArg1->m40);
    if (apArg1->m38 != 0)
    {
        if ((((unsigned __int64)apArg1->m38) & 1) != 0)
        {
            apArg1->m38 = (Object2*)((uint8_t*)apArg1->m38 - 1);
        }
        else
        {
            if ((apArg1->m38->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m38;
                apArg1->m38->m20 = apArg1->m38->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    if (apArg1->m30 != 0)
    {
        if ((((unsigned __int64)apArg1->m30) & 1) != 0)
        {
            apArg1->m30 = (Object3*)((uint8_t*)apArg1->m30 - 1);
        }
        else
        {
            if ((apArg1->m30->m20 & 0x3fffff) != 0)
            {
                void* value8 = apArg1->m30;
                apArg1->m30->m20 = apArg1->m30->m20 - 1;
                FUN_1420c6790(value8);
            }
        }
    }
    if (apArg1->m28 != 0)
    {
        if ((((unsigned __int64)apArg1->m28) & 1) != 0)
        {
            apArg1->m28 = (Object4*)((uint8_t*)apArg1->m28 - 1);
        }
        else
        {
            if ((apArg1->m28->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m28;
                apArg1->m28->m20 = apArg1->m28->m20 - 1;
                FUN_1420c6790(value11);
            }
        }
    }
    unsigned __int64 value13 = ((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc;
    apArg1->m0 = DAT_142eb0d88;
    Object5* sub = (Object5*)value13;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
        return;
    }
}
}   // namespace f4m_14206c490

// @f4 0x14206c5c0
namespace f4m_14206c5c0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char DAT_142eb1fd8[];
void FUN_14210ec90(unsigned __int64);
void FUN_142272810(Object*);

void FUN_14206c5c0(Object* apThis)
{
	apThis->p0 = DAT_142eb1fd8;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_142272810(apThis);
}
}   // namespace f4m_14206c5c0

// @f4 0x14206c600
namespace f4m_14206c600 {
// src: PC_PDB_2019 0x14206c600

namespace Scaleform {

// Stand-in for the refcounted string payload pointer.
struct String {
    void* data;
};

} // namespace Scaleform

// Vtable of the global allocator; slot 12 (+0x60) frees a block.
struct ReleaseVTable {
    void* entries[16];
};

struct Allocator {
    ReleaseVTable* vtable;
};

extern Allocator* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace URLBuilder {

struct LocationInfo {
    int64_t use;
    Scaleform::String FileName;
    Scaleform::String ParentPath;

    ~LocationInfo();
};

LocationInfo::~LocationInfo()
{
    uintptr_t parentRaw = (uintptr_t)ParentPath.data & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(parentRaw + 8)) == 0) {
        ReleaseVTable* vt = DAT_146577eb0->vtable;
        ((void (*)(Allocator*, void*))vt->entries[12])(DAT_146577eb0, (void*)parentRaw);
    }

    uintptr_t fileRaw = (uintptr_t)FileName.data & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(fileRaw + 8)) == 0) {
        ReleaseVTable* vt = DAT_146577eb0->vtable;
        ((void (*)(Allocator*, void*))vt->entries[12])(DAT_146577eb0, (void*)fileRaw);
    }
}

} // namespace URLBuilder
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14206c600

// @f4 0x14206c660
namespace f4m_14206c660 {
extern "C" void FUN_14209e170(void* self, int32_t a, int32_t b);
extern "C" void FUN_14210ec90(void* self);

extern "C" void FUN_14206c660(void** self)
{
    void* obj = *self;
    FUN_14209e170(*(void**)((uint8_t*)obj + 0x20), 0, 1);
    void* p = *self;
    if (p != nullptr) {
        FUN_14210ec90(p);
    }
}
}   // namespace f4m_14206c660

// @f4 0x14206c6e0
namespace f4m_14206c6e0 {
extern "C" void* DAT_146577eb0;

struct Container_14206c6e0 {
    void** data;
    uint64_t count;
};

struct VTable_14206c6e0 {
    void* pad[12];
    void (*func60)(void*, void*);
};

extern "C" void FUN_14206c6e0(Container_14206c6e0* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            if (item != nullptr) {
                VTable_14206c6e0* vt = *reinterpret_cast<VTable_14206c6e0**>(DAT_146577eb0);
                vt->func60(DAT_146577eb0, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x10));
                vt = *reinterpret_cast<VTable_14206c6e0**>(DAT_146577eb0);
                vt->func60(DAT_146577eb0, item);
            }
            ++i;
        } while (i < self->count);
    }
    VTable_14206c6e0* vt = *reinterpret_cast<VTable_14206c6e0**>(DAT_146577eb0);
    vt->func60(DAT_146577eb0, self->data);
}
}   // namespace f4m_14206c6e0

// @f4 0x14206c760
namespace f4m_14206c760 {
extern "C" void* DAT_146577eb0;

struct FUN_14206c760_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void FUN_14206c760(FUN_14206c760_Struct* self)
{
    void* obj = DAT_146577eb0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->unk20));
    obj = DAT_146577eb0;
    vtable = *reinterpret_cast<void***>(obj);
    f = reinterpret_cast<Func>(vtable[0x60 / 8]);
    f(obj, reinterpret_cast<void*>(self->unk08));
}
}   // namespace f4m_14206c760

// @f4 0x14206c7a0
namespace f4m_14206c7a0 {
extern "C" void* DAT_146577eb0;

struct FUN_14206c7a0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

extern "C" void FUN_14206c7a0(FUN_14206c7a0_Struct* self)
{
    void** obj = reinterpret_cast<void**>(DAT_146577eb0);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*FreeFunc)(void*, void*);
    FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk40));
    obj = reinterpret_cast<void**>(DAT_146577eb0);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk28));
    obj = reinterpret_cast<void**>(DAT_146577eb0);
    vtable = reinterpret_cast<void**>(*obj);
    freeFunc = reinterpret_cast<FreeFunc>(vtable[0xC]);
    freeFunc(obj, reinterpret_cast<void*>(self->unk10));
}
}   // namespace f4m_14206c7a0

// @f4 0x14206c7f0
namespace f4m_14206c7f0 {
extern "C" void* DAT_146577eb0;

struct Cls_14206c7f0 {
    void** data;
    uint64_t size;
};

struct Elem_14206c7f0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
};

extern "C" void FUN_14206c7f0(Cls_14206c7f0* self)
{
    uint64_t i = 0;
    if (self->size > 0) {
        do {
            Elem_14206c7f0* elem = static_cast<Elem_14206c7f0*>(self->data[i]);
            if (elem != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, elem->unk40);
                void** vtbl2 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(DAT_146577eb0, elem->unk28);
                void** vtbl3 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(DAT_146577eb0, elem->unk10);
                void** vtbl4 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(DAT_146577eb0, elem);
            }
            ++i;
        } while (i < self->size);
    }
    void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, self->data);
}
}   // namespace f4m_14206c7f0

// @f4 0x14206c890
namespace f4m_14206c890 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void* DAT_146577eb0;

struct Cls_14206c890 {
    void** data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_14206c890(Cls_14206c890* self)
{
    if (self->unk18 != nullptr) {
        FUN_14210ecb0(self->unk18);
    }
    uint64_t count = self->count;
    void** ptr = self->data + (count - 1);
    if (count != 0) {
        do {
            if (*ptr != nullptr) {
                FUN_14210ecb0(*ptr);
            }
            --ptr;
            --count;
        } while (count != 0);
    }
    void* mgr = DAT_146577eb0;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void**)>(vtbl[0xc])(mgr, self->data);
}
}   // namespace f4m_14206c890

// @f4 0x14206c900
namespace f4m_14206c900 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* p);
};

// The global heap.
extern MemoryHeap* DAT_146577eb0;

class RefCountVImpl {
public:
    void FUN_14210ec90();
};

namespace GFx {
namespace AS3 {

// Garbage-collected object: the low 22 bits of the count at +0x20 are the references.
class VMAbcFile {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void FUN_1420c6790() const;

    void Release()
    {
        uint32_t count = RefCount;
        if ((count & 0x3fffff) != 0) {
            RefCount = count - 1;
            FUN_1420c6790();
        }
    }
};

// Pointer to a collected object; bit 0 marks a pointer that holds no reference.
struct AbcFilePtr {
    VMAbcFile* pObject;

    void ReleaseObject()
    {
        if (reinterpret_cast<uintptr_t>(pObject) & 1)
            pObject = reinterpret_cast<VMAbcFile*>(reinterpret_cast<uintptr_t>(pObject) - 1);
        else
            pObject->Release();
    }

    void SetNull()
    {
        if (pObject) {
            ReleaseObject();
            pObject = 0;
        }
    }

    void Destroy()
    {
        if (pObject)
            ReleaseObject();
    }
};

struct AbcFileArray {
    AbcFilePtr* Data;
    uintptr_t Size;
    uintptr_t Policy;

    void Destroy()
    {
        AbcFilePtr* item = Data + Size - 1;
        for (uintptr_t count = Size; count; --count) {
            item->Destroy();
            --item;
        }
        DAT_146577eb0->Free(Data);
    }
};

// Vtables of AS3::MovieDefRootNode and GFx::MovieDefRootNode.
extern const void* DAT_142eb2000[];
extern const void* DAT_142eb0d90[];

class MovieDefRootNode {
public:
    const void* const* vtable;
    uint8_t unk08[0x30];
    RefCountVImpl* pMovieDef;  // 38
    AbcFileArray AbcFiles;     // 40

    void FUN_14206c900();
};

// Destructor: drops every ABC file reference, frees the array, then runs the base destructor.
void MovieDefRootNode::FUN_14206c900()
{
    vtable = DAT_142eb2000;
    for (intptr_t i = static_cast<intptr_t>(AbcFiles.Size) - 1; i >= 0; --i)
        AbcFiles.Data[i].SetNull();
    AbcFiles.Destroy();
    const void* const** slot = &vtable;
    *slot = DAT_142eb0d90;
    if (pMovieDef)
        pMovieDef->FUN_14210ec90();
}

}
}
}
}   // namespace f4m_14206c900

// @f4 0x14206ca20
namespace f4m_14206ca20 {
struct Object;
struct RefObj;
struct Object8;
struct Object9;
struct Object10;

struct RefObj
{
    void* m0;
};

struct Object
{
    void* m0;
    bool pad8[0x10];
    void* m18;
    int8_t pad20[0x8];
    void* __restrict m28;
    int8_t pad30[0x8];
    void* m38;
    Object10* __restrict m40;
    Object9* __restrict m48;
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    Object8* m60;
    void* m68;
    void* __restrict m70;
    uint8_t pad78[0x10];
    unsigned char m88;
    bool pad89[0xaf];
    RefObj* __restrict m138;
    uint8_t pad140[0x10];
    bool m150;
    uint8_t pad151[0x7];
    void* m158;
    unsigned char m160;
    uint8_t pad161[0x207];
    void* m368;
    uint8_t pad370[0x10];
    void* __restrict m380;
    unsigned __int64 m388;
    uint8_t pad390[0x8];
    void* m398;
    uint8_t pad3a0[0xc8];
    uint8_t m468;
    uint8_t pad469[0xf];
    RefObj* m478;
    unsigned char m480;
    uint8_t pad481[0x7];
    RefObj* m488;
    unsigned char m490;
    uint8_t pad491[0x7];
    RefObj* m498;
    unsigned char m4a0;
};

struct Object3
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
    virtual void* vf12(void*) throw();
};

struct Object8
{
    int m0;
};

struct Object9
{
    virtual void* vf0(int);
};

struct Object10
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object3* DAT_146577eb0;
extern uint8_t DAT_142eaf348[];
extern unsigned char DAT_142eaf9d0[];
extern unsigned char DAT_142eaff90[];
extern unsigned char DAT_142eb2020[];
extern unsigned char DAT_142eb2218[];
extern uint8_t DAT_142eb2230[];
void* FUN_142068fd0(void*);
void* FUN_142069210(void*);
void FUN_14206b480(void*);
void* FUN_142084af0(void*);
void* FUN_14209e170(void*, int, int);
void FUN_1420c6890(void*);
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_14210ecb0(void*);
void* FUN_1421ac9b0(void*, void*, int);

void FUN_14206ca20(Object* apArg1)
{
    RefObj* obj498;
    RefObj* obj488;
    RefObj* obj478;

    apArg1->m0 = DAT_142eb2020;
    apArg1->m28 = DAT_142eb2218;
    (&apArg1->m38)[0] = DAT_142eb2230;

    obj498 = apArg1->m498;
    if (obj498)
    {
        if (apArg1->m4a0 != 0)
        {
            apArg1->m4a0 = 0;
            DAT_146577eb0->vf12((obj498->m0));
            DAT_146577eb0->vf12(obj498);
        }
        apArg1->m498 = 0;
    }
    (&apArg1->m4a0)[0] = 0;

    obj488 = apArg1->m488;
    if (obj488 != 0)
    {
        if (apArg1->m490 != 0)
        {
            apArg1->m490 = 0;
            DAT_146577eb0->vf12(obj488->m0);
            DAT_146577eb0->vf12(obj488);
        }
        apArg1->m488 = 0;
    }
    (&apArg1->m490)[0] = 0;

    obj478 = apArg1->m478;
    if (obj478 != 0)
    {
        if (apArg1->m480 != 0)
        {
            apArg1->m480 = 0;
            DAT_146577eb0->vf12(obj478->m0);
            DAT_146577eb0->vf12(obj478);
        }
        apArg1->m478 = 0;
    }
    apArg1->m480 = 0;

    FUN_142069210(&apArg1->m468);

    if (apArg1->m398 != 0)
    {
        auto t1 = apArg1->m398;
        FUN_14210ecb0(t1);
    }

    unsigned __int64 count = apArg1->m388;
    RefObj** cur = (RefObj**)apArg1->m380 + (count - 1);
    while (0 != count)
    {
        if (*cur != 0)
        {
            FUN_14210ecb0(*cur);
        }
        --cur;
        --count;
    }

    DAT_146577eb0->vf12(apArg1->m380);

    FUN_1421ac9b0(apArg1->m368, &apArg1->m160, 0x41);

    if (apArg1->m158 != 0)
    {
        FUN_14210ecb0((apArg1->m158));
    }

    FUN_142068fd0(&apArg1->m150);

    FUN_142084af0(&apArg1->m88);

    RefObj* node = apArg1->m138;
    while (node != 0)
    {
        RefObj* next = (RefObj *)(node->m0);
        FUN_14206b480(node);
        DAT_146577eb0->vf12(node);
        node = next;
    }

    unsigned int flags;
    flags = apArg1->m58;
    if ((int)(0x1f & flags) > 9)
    {
        if ((((uint8_t)(flags >> 9) & 1)) != 0)
        {
            Object8* value38 = apArg1->m60;
            if (--value38->m0 == 0)
            {
                DAT_146577eb0->vf12(value38);
            }
            apArg1->m58 &= -0x220;
            apArg1->m60 = 0;
            apArg1->m68 = 0;
            apArg1->m70 = 0;
        }
        else
        {
            FUN_1420c6890(&apArg1->m58);
        }
    }

    if (apArg1->m48)
    {
        if (apArg1->m50)
        {
            apArg1->m50 = 0;
            (apArg1->m48)->vf0(1);
        }
        apArg1->m48 = 0;
    }
    (&apArg1->m50)[0] = 0;

    FUN_14209e170(apArg1->m40->m20, 0, 1);
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }

    apArg1->m38 = DAT_142eaf348;
    apArg1->m28 = DAT_142eaf9d0;
    (&apArg1->m0)[0] = DAT_142eaff90;

    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }

    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14206ca20

// @f4 0x14206cd90
namespace f4m_14206cd90 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_142067720(Object* obj);
void FUN_14206bfe0(Object* obj);

void FUN_14206cd90(Object* obj)
{
    FUN_142067720(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_14206bfe0(obj);
}
}   // namespace f4m_14206cd90

// @f4 0x14206cdb0
namespace f4m_14206cdb0 {
extern "C" {
    void FUN_1421cc050(void* param);
    void FUN_14213e730(void* param);
}

void FUN_14206cdb0(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        FUN_1421cc050(rcx_ptr);
    }
    FUN_14213e730(param);
}
}   // namespace f4m_14206cdb0

// @f4 0x14206cde0
namespace f4m_14206cde0 {
extern "C" void* DAT_142eaff20;
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);

struct FUN_14206cde0_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* unk90;
};

extern "C" void FUN_14206cde0(FUN_14206cde0_Struct* self)
{
    self->unk00 = &DAT_142eaff20;
    void* p = self->unk90;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*Func)(void*);
        Func fn = reinterpret_cast<Func>(vtable[2]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    if (self->unk40 != 0) {
        FUN_1421cc050(reinterpret_cast<uint8_t*>(self) + 0x40);
    }
    FUN_14213e730(self);
}
}   // namespace f4m_14206cde0

// @f4 0x14206ce30
namespace f4m_14206ce30 {
struct DisplayInstance;
struct DisplayContext;

struct Movie
{
    virtual void Release();
    virtual void Detach(void* registration, DisplayInstance* display);
};

struct MovieBinding
{
    void* registration;
    Movie* movie;
};

struct MovieAllocator
{
    typedef void (*ReleaseBinding)(MovieAllocator*, MovieBinding*);
    ReleaseBinding* dispatch;

    void Free(MovieBinding* binding)
    {
        dispatch[12](this, binding);
    }
};

struct DisplayResource
{
    const void* dispatch;
    void* collector;
    DisplayResource* previous;
    DisplayResource* next;
    uint32_t references;
};

struct DisplayInstance
{
    const void* dispatch;
    void* context;
    void* parent;
    void* displayList;
    uint32_t flags;
    uintptr_t resource;
    void* name;
    MovieBinding* binding;
};

extern const void* DAT_142eaf400[];
extern MovieAllocator* DAT_146577eb0;

void FUN_1421097a0(Movie* movie, void* context, void* owner, bool enabled);
void FUN_1420692a0(void** name);
void FUN_1420c6790(DisplayResource* resource);
void FUN_14206bfe0(DisplayInstance* display);

void FUN_14206ce30(DisplayInstance* display)
{
    MovieBinding* binding = display->binding;
    display->dispatch = DAT_142eaf400;
    if (binding)
    {
        if (binding->movie)
        {
            FUN_1421097a0(binding->movie, 0, 0, false);
            binding->movie->Detach(binding->registration, display);
            binding->movie = 0;
        }
        if (display->binding)
            DAT_146577eb0->Free(display->binding);
    }
    FUN_1420692a0(&display->name);

    const uintptr_t resource = display->resource;
    if (resource)
    {
        if (resource & 1)
        {
            display->resource = resource - 1;
            return FUN_14206bfe0(display);
        }
        DisplayResource* object = reinterpret_cast<DisplayResource*>(resource);
        const uint32_t references = object->references;
        if (references & 0x3fffff)
        {
            object->references = references - 1;
            FUN_1420c6790(object);
        }
    }
    FUN_14206bfe0(display);
}
}   // namespace f4m_14206ce30

// @f4 0x14206cf00
namespace f4m_14206cf00 {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void FUN_14206dde0(void* object);
void FUN_1421aca00(RefCounted* object);

void FUN_14206cf00(Object* object)
{
    FUN_14206dde0(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        FUN_1421aca00(refCounted);
}
}   // namespace f4m_14206cf00

// @f4 0x14206cf30
namespace f4m_14206cf30 {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void FUN_14206dde0(void* object);
void FUN_1421aca00(RefCounted* object);

void FUN_14206cf30(Object* object)
{
    FUN_14206dde0(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        FUN_1421aca00(refCounted);
}
}   // namespace f4m_14206cf30

// @f4 0x14206cf60
namespace f4m_14206cf60 {
class Allocator_14206cf60
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14206cf60* DAT_146577eb0;

struct Value_14206cf60
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void FUN_1420c6890(Value_14206cf60* value);

struct Owner_14206cf60
{
    char pad00[0x10];
    Value_14206cf60 value;  // 0x10

    void FUN_14206cf60();
};

void Owner_14206cf60::FUN_14206cf60()
{
    Value_14206cf60* v = &value;
    uint32_t f = v->flags;
    if (Value_14206cf60::Kind(f) > 9)
    {
        if (Value_14206cf60::IsOwned(f))
        {
            int* shared = v->shared;
            if (--*shared == 0)
                DAT_146577eb0->Free(shared);
            v->shared = 0;
            v->second = 0;
            v->third = 0;
            v->flags &= 0xfffffde0;
        }
        else
        {
            FUN_1420c6890(v);
        }
    }
}
}   // namespace f4m_14206cf60

// @f4 0x14206cfd0
namespace f4m_14206cfd0 {
struct Traits {
    const void* const* vtable;
    void* unk08;
    Traits* owner;
    int32_t refCount;

    void FUN_1421aca00();
};

struct GCObject {
    const void* const* vtable;
    uintptr_t next;
    void* unk10;
    void* unk18;
    uint32_t refCount;

    void FUN_1420c6790();
    void Release()
    {
        uint32_t count = refCount;
        if (count & 0x3fffff) {
            refCount = count - 1;
            FUN_1420c6790();
        }
    }
};

// Tagged pointer: bit 0 set means a weak reference that holds no count.
struct GCPointer {
    GCObject* object;

    void Reset()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<GCObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }
};

extern const void* DAT_142eaf730[];
extern const void* DAT_142eaf630[];

struct ClassObject {
    const void* const* vtable;

    GCPointer& GetPrototype() { return *reinterpret_cast<GCPointer*>(reinterpret_cast<uint8_t*>(this) + 0xc8); }
    Traits*& GetTraits() { return *reinterpret_cast<Traits**>(reinterpret_cast<uint8_t*>(this) + 0xd0); }

    void FUN_14206e3c0();
    void FUN_14206cfd0();
};

// Destructor body: drops the traits reference and the prototype, then runs the base part.
void ClassObject::FUN_14206cfd0()
{
    vtable = DAT_142eaf730;
    Traits* traits = GetTraits();
    if (--traits->refCount == 0) {
        traits->FUN_1421aca00();
    }
    vtable = DAT_142eaf630;
    GetPrototype().Reset();
    FUN_14206e3c0();
}
}   // namespace f4m_14206cfd0
