// src/f4staging/f4blk_1420a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420aa200
namespace f4m_1420aa200 {
// src: PC_PDB_2019 0x1420aa200
namespace Scaleform { namespace GFx {

namespace AS3 { class MovieRoot; }

class Value
{
public:
    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();
        void* pMovieRoot; // +0x08
        bool GetParent(void* pdata, Value* pparent) const;
    };
    void* pObjectInterface;
    unsigned int Type;   // +0x08
    void* mValue;
    void* DataAux;
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    __forceinline void SetNull()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 1;
    }
protected:
    void ReleaseManagedValue();
};

namespace AS3 {

class MovieRoot
{
public:
    bool CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj);
    char pad[0x10];
    struct MovieImplHolder { char pad[0x38]; Value::ObjectInterface* pObjectInterface; }* pMovieImpl; // +0x10
};

struct Traits_1420aa200
{
    char pad[0x70];
    unsigned char Flags;   // +0x70
    char pad71[7];
    int TraitsType;        // +0x78
    bool IsNotInterface() const { unsigned char f = Flags >> 5; return (unsigned char)~f & 1; }
};

struct DisplayObject_1420aa200
{
    char pad[0x8];
    void* AvmObj[4];          // +0x08
    char pad28[0x10];
    DisplayObject_1420aa200* pParent; // +0x38
    char pad40[0x2d];
    unsigned char AvmObjOffset;  // +0x6d
    void* GetAvmObjImpl() const
    {
        void* p = *(void**)((char*)this + AvmObjOffset * 4 + 0x10);
        if (!p)
            p = *(void**)((char*)this + AvmObjOffset * 4 + 0x8);
        return p;
    }
};

struct Object_1420aa200
{
    char pad[0x28];
    Traits_1420aa200* pTraits;            // +0x28
    char pad30[0x30];
    DisplayObject_1420aa200* pDispObj;    // +0x60
};

}

struct MovieImpl_1420aa200
{
    char pad[0x18];
    AS3::MovieRoot* pASMovieRoot; // +0x18
};

bool Value::ObjectInterface::GetParent(void* pdata, Value* pparent) const
{
    AS3::Object_1420aa200* pobj = (AS3::Object_1420aa200*)pdata;
    AS3::Traits_1420aa200* ptraits = pobj->pTraits;
    if ((unsigned)(ptraits->TraitsType - 0x11) < 0xc && ptraits->IsNotInterface())
    {
        AS3::DisplayObject_1420aa200* pdobj = pobj->pDispObj;
        if (pdobj)
        {
            AS3::DisplayObject_1420aa200* pparentObj = pdobj->pParent;
            if (pparentObj)
            {
            AS3::MovieRoot* proot = ((MovieImpl_1420aa200*)pMovieRoot)->pASMovieRoot;
            unsigned __int64 avm = (unsigned __int64)pparentObj->GetAvmObjImpl();
            if (avm & 1)
                avm--;
            return proot->CreateObjectValue(pparent, proot->pMovieImpl->pObjectInterface, (void*)avm, true);
            }
            pparent->SetNull();
            return true;
        }
    }
    return false;
}

}}
}   // namespace f4m_1420aa200

// @f4 0x1420aa300
namespace f4m_1420aa300 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1420aa300(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1420aa300

// @f4 0x1420aa310
namespace f4m_1420aa310 {
struct Obj_1420aa310
{
    char pad[64];
    void* f;
    void* FUN_1420aa310();
};

void* Obj_1420aa310::FUN_1420aa310()
{
    return f;
}
}   // namespace f4m_1420aa310

// @f4 0x1420aa320
namespace f4m_1420aa320 {
struct Object_1420aa320
{
    uint8_t unk00[0xc8];   
    void* unkC8;           
};

Object_1420aa320* FUN_1420ccf50(void* arg);

void* FUN_1420aa320(void* arg)
{
    Object_1420aa320* obj = FUN_1420ccf50(arg);
    if (obj != 0)
        return obj->unkC8;
    return 0;
}
}   // namespace f4m_1420aa320

// @f4 0x1420aa360
namespace f4m_1420aa360 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1420aa360()
{
    return 1;
}
}   // namespace f4m_1420aa360

// @f4 0x1420aa370
namespace f4m_1420aa370 {
struct Obj_1420aa370
{
    char pad[64];
    int f;
};

int FUN_1420aa370(Obj_1420aa370* p)
{
    return p->f;
}
}   // namespace f4m_1420aa370

// @f4 0x1420aa380
namespace f4m_1420aa380 {
struct Obj_1420aa380
{
    void* f;
};

void* FUN_1420aa380(Obj_1420aa380* p)
{
    return p->f;
}
}   // namespace f4m_1420aa380

// @f4 0x1420aa390
namespace f4m_1420aa390 {
// src: PC_PDB_2019 0x1420aa390
namespace Scaleform {
namespace GFx {
class MouseState {
public:
    unsigned int GetPrevButtonsState() const;
};
}
}

unsigned int Scaleform::GFx::MouseState::GetPrevButtonsState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x34);
}
}   // namespace f4m_1420aa390

// @f4 0x1420aa3a0
namespace f4m_1420aa3a0 {
struct Object_1420aa3a0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
};

struct Container_1420aa3a0
{
    uint64_t unk00;              
    Object_1420aa3a0* entries;    
};

uint64_t FUN_1420aa3a0(Container_1420aa3a0* container, uint64_t index)
{
    return container->entries[index].unk08;
}
}   // namespace f4m_1420aa3a0

// @f4 0x1420aa3b0
namespace f4m_1420aa3b0 {
uint64_t FUN_1420aa3b0(uint64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = *argument1;
  while (argument2 < value1) {
    argument1 = (uint64_t *)argument1[1];
    value1 = *argument1;
  }
  return *(uint64_t *)((argument2 - *argument1) * 0x38 + 8 + argument1[2]);
}
}   // namespace f4m_1420aa3b0

// @f4 0x1420aa3d0
namespace f4m_1420aa3d0 {
// src: PC_PDB_2019 0x1420aa3d0
namespace Scaleform { namespace Render {

template <class T> class Matrix4x4
{
public:
    T M[4][4];
};

template <class T> class Matrix3x4
{
public:
    T M[3][4];
};

}}

namespace Scaleform { namespace GFx { namespace Value {

class DisplayInfo
{
public:
    double X, Y, Rotation, XScale, YScale, Alpha, Z, XRotation, YRotation, ZScale, FOV;
    __int64 unk58;
    Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
    Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
    int EdgeAAMode;
    unsigned short VarsSet;
    bool Visible;

    const Scaleform::Render::Matrix4x4<float>* GetProjectionMatrix3D() const;
};

}}}

const Scaleform::Render::Matrix4x4<float>* Scaleform::GFx::Value::DisplayInfo::GetProjectionMatrix3D() const
{
    const bool isSet = (VarsSet >> 12) & 1;
    if (isSet)
        return &ProjectionMatrix3D;
    return 0;
}
}   // namespace f4m_1420aa3d0

// @f4 0x1420aa3f0
namespace f4m_1420aa3f0 {
namespace Scaleform
{
// src: reasoned from the heap interface and its virtual Free call.
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct AllocInfo;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* address, size_t size) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
    virtual void* AllocSysDirect(size_t size) = 0;
    virtual __declspec(nothrow) void Free(void* address) = 0; // Q14: The heap release is nonthrowing.
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
// src: reasoned from the string payload and its reference count.
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

namespace AS3
{
class Multiname;
class Object;
class VM;
class VTable;

// Q14: The inline value operations use nonthrowing declarations.
// src: PC_PDB_2019 0x1420aa3f0
class CheckResult
{
public:
    __declspec(nothrow) CheckResult(bool result) : Result(result) {}
    __declspec(nothrow) operator bool() const { return Result; }

private:
    bool Result;
};

// src: reasoned from the collector's object links and reference count.
class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

    __declspec(nothrow) void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffffUL;
    }

private:
    void* pCollector;
    GASRefCountBase* pNext;
    GASRefCountBase* pPrev;
    mutable unsigned long RefCount;
};

// src: reasoned from the shared weak reference counter in Value.
struct WeakRefProxy
{
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420aa3f0
class Value
{
public:
    __declspec(nothrow) Value() : Flags(kUndefined) { Bonus.Proxy = NULL; }
    __declspec(nothrow) explicit Value(Object* object);
    __declspec(nothrow) ~Value() { Release(); }

    __declspec(nothrow) bool IsUndefined() const { return GetKind() == kUndefined; }

    __forceinline __declspec(nothrow) void Assign(const Value& source)
    {
        if (&source != this)
        {
            _mm_prefetch(reinterpret_cast<const char*>(&source), _MM_HINT_T1);
            Release();
            memcpy(this, &source, sizeof(Value));
            AddRef();
        }
    }

    __declspec(nothrow) void Assign(GASRefCountBase* object)
    {
        Release();
        Flags = kObject;
        VU payload;
        payload.Object = object;
        value = payload;
        if (object)
            object->AddRef();
    }

    // Q14: The receiver is a strong reference for the duration of lookup.
    __declspec(nothrow) void ReleaseStrong()
    {
        ReleaseInternal();
        Flags = kUndefined;
    }

private:
    enum Kind
    {
        kUndefined = 0,
        kLastPrimitive = 9,
        kString = 10,
        kObject = 12,
        kLastObject = 15,
        kLastClosure = 17
    };

    enum
    {
        KindMask = 0x1f,
        WeakRefFlag = 1 << 9
    };

    union Extra
    {
        WeakRefProxy* Proxy;
        uintptr_t Bits;
    };

    struct VU
    {
        union
        {
            GASRefCountBase* Object;
            ASStringNode* String;
        };
        void* Closure;
    };

    __declspec(nothrow) Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    __declspec(nothrow) bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

public:
    __declspec(nothrow) void Swap(Value& other)
    {
        const unsigned long flags = Flags;
        const Extra bonus = Bonus;
        const VU payload = value;

        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;

        other.Flags = flags;
        other.Bonus = bonus;
        other.value = payload;
    }

private:
    __declspec(nothrow) void ReleaseInternal(); // Q14: Releasing a reference is nonthrowing.

    __forceinline __declspec(nothrow) void Release()
    {
        if (GetKind() > kLastPrimitive)
        {
            if (IsWeakRef())
            {
                WeakRefProxy* proxy = Bonus.Proxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= ~(KindMask | WeakRefFlag);
                Bonus.Proxy = NULL;
                value.Object = NULL;
                value.Closure = NULL;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    __declspec(nothrow) void AddRef() const
    {
        const int kind = GetKind();
        if (kind > kLastPrimitive)
        {
            if (IsWeakRef())
                ++Bonus.Proxy->RefCount;
            else
            {
                switch (kind)
                {
                case kString:
                    ++value.String->RefCount;
                    break;
                case 16:
                case kLastClosure:
                    if (value.Closure)
                        static_cast<GASRefCountBase*>(value.Closure)->AddRef();
                    break;
                case 11:
                case kObject:
                case 13:
                case 14:
                case kLastObject:
                    if (value.Object)
                        value.Object->AddRef();
                    break;
                }
            }
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420ac900
class SlotInfo
{
public:
    enum ValTarget { TargetValue };

    __declspec(nothrow) CheckResult GetSlotValueUnsafe(VM& vm, Value& result, const Value& receiver,
                                   const VTable* vtable, ValTarget target) const; // Q14: Slot lookup returns a status.
};

// src: PC_PDB_2019 0x142073a70
class PropRef
{
public:
    __declspec(nothrow) PropRef() : Target(0), Index(0) {}

    __declspec(nothrow) operator bool() const
    {
        const unsigned char tag = static_cast<unsigned char>(Target);
        if (Receiver.IsUndefined())
            return false;
        if ((tag & ValueTag) != 0 && (Target & ~uintptr_t(ValueTag)) == 0)
            return false;
        const unsigned char objectTag = static_cast<unsigned char>(Target >> 1);
        return (objectTag & 1) == 0 || (Target & ~uintptr_t(ObjectTag)) != 0;
    }

    __forceinline __declspec(nothrow) CheckResult GetSlotValueUnsafe(VM& vm, Value& result, SlotInfo::ValTarget target) const
    {
        switch (Target & TagMask)
        {
        case 0:
            return CheckResult(static_cast<bool>(
                reinterpret_cast<const SlotInfo*>(Target)->GetSlotValueUnsafe(
                    vm, result, Receiver, NULL, target)));
        case ValueTag:
            result.Assign(*reinterpret_cast<const Value*>(Target & ~uintptr_t(ValueTag)));
            break;
        case ObjectTag:
            result.Assign(reinterpret_cast<GASRefCountBase*>(Target & ~uintptr_t(ObjectTag)));
            break;
        }
        return true;
    }

private:
    enum { ValueTag = 1, ObjectTag = 2, TagMask = ValueTag | ObjectTag };
    uintptr_t Target;
    size_t Index;
    Value Receiver;
};

enum FindPropAttr { FindPropertyForGet };

// src: PC_PDB_2019 0x14209b410
__declspec(nothrow) void FindObjProperty(PropRef& prop, VM& vm, const Value& receiver,
                     const Multiname& name, FindPropAttr attr); // Q14: Property lookup reports failure through the property reference.

// src: reasoned from the slot containers and VM reference used by traits.
class Traits : public GASRefCountBase
{
    struct SlotContainer
    {
        void* pEntries;
        size_t Size;
        size_t Capacity;
        void* pNameIndex;
    };

    SlotContainer Slots;
    SlotContainer DynamicSlots;
    const Traits* pParent;
    VTable* pVTable;
    uintptr_t Flags;

public:
    VM* pVM;
};

// src: PC_PDB_2019 0x1420aa3f0
class Object : public GASRefCountBase
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

private:
    Traits* pTraits;
    void* DynAttrs;
    class UserDataHolder* pUserDataHolder;
};

inline Value::Value(Object* object) : Flags(kObject)
{
    Bonus.Proxy = NULL;
    value.Object = object;
    if (object)
        object->AddRef();
}

// src: PC_PDB_2019 0x1420aa3f0
CheckResult Object::GetProperty(const Multiname& prop_name, Value& value)
{
    VM& vm = *pTraits->pVM;
    PropRef prop;
    {
        Value receiver(this);
        FindObjProperty(prop, vm, receiver, prop_name, FindPropertyForGet);
        receiver.ReleaseStrong();
    }
    if (prop)
    {
        Value v;
        if (prop.GetSlotValueUnsafe(vm, v, SlotInfo::TargetValue))
        {
            v.Swap(value);
            return true;
        }
    }
    return false;
}
}
}
}
}   // namespace f4m_1420aa3f0

// @f4 0x1420aab10
namespace f4m_1420aab10 {
namespace Scaleform {

template<typename T>
struct Pickable {
    T* pV;
};

namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<typename T>
struct SPtr {
    T* pObject;

    void Pick(Pickable<T> p) {
        if (p.pV != pObject) {
            if (pObject) {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p.pV;
        }
    }
};

struct LazyObj {
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0; virtual void v88() = 0; virtual void v90() = 0; virtual void v98() = 0;
    virtual void va0() = 0; virtual void va8() = 0; virtual void vb0() = 0;
    virtual void InitObj(RefCountBaseGC<328>* obj) = 0;
    virtual Pickable<RefCountBaseGC<328> > MakeObj() = 0;

    char pad08[0x40];
    SPtr<RefCountBaseGC<328> > Obj;
};

RefCountBaseGC<328>* FUN_1420aab10(LazyObj* apThis) {
    if (!apThis->Obj.pObject) {
        apThis->Obj.Pick(apThis->MakeObj());
        apThis->InitObj(apThis->Obj.pObject);
    }
    return apThis->Obj.pObject;
}

}
}
}
}   // namespace f4m_1420aab10
