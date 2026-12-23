// src/f4staging/f4blk_142260000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142260070
namespace f4m_142260070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142260090(void*, Object*);

void* FUN_142260070(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142260090(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260070

// @f4 0x142260090
namespace f4m_142260090 {
extern "C" void FUN_1420c6790(void* obj);
extern "C" void* FUN_1420abbf0(void* obj);
extern "C" void FUN_14224c420(void* self, const void* src);

namespace Scaleform {
namespace GFx {
struct DisplayObject;
namespace AS3 {

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display {

class LoaderInfo;
class DisplayObject
{
public:
    char m_pad58[0x58];
    SPtr<LoaderInfo> pLoaderInfo;
    void* pDispObj;
    char m_pad70[8];

    void loaderInfoGet(SPtr<LoaderInfo>& result);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct Node
{
    char m_pad6d[0x6d];
    unsigned char m_6d;
};

// src: PC_PDB_2019 0x142260090
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>& result)
{
    void* ptr = result.pObject;
    if (ptr)
    {
        if ((unsigned __int64)ptr & 1)
        {
            result.pObject = (LoaderInfo*)((char*)ptr - 1);
        }
        else
        {
            unsigned int* refs = (unsigned int*)((char*)ptr + 0x20);
            if ((*refs & 0x3fffff) != 0)
            {
                --*refs;
                FUN_1420c6790(ptr);
            }
        }
        result.pObject = 0;
    }

    void* src;
    if (pLoaderInfo.pObject)
    {
        src = &pLoaderInfo;
    }
    else
    {
        void* owner = pDispObj;
        void* basis = 0;
        if (owner)
        {
            unsigned __int64 shift = ((Node*)owner)->m_6d;
            basis = (char*)owner + shift * 4;
        }
        void* root = FUN_1420abbf0(basis);
        if (!root)
            return;
        unsigned __int64 shift2 = ((Node*)root)->m_6d;
        void* node = (char*)root + shift2 * 4;
        if (!node)
            return;
        src = *(void**)((char*)node + 0x10);
        if (!src)
            src = *(void**)((char*)node + 8);
        if ((unsigned __int64)src & 1)
            src = (void*)((unsigned __int64)src - 1);
        if (!src)
            return;
        src = (char*)src + 0x58;
    }
    FUN_14224c420(&result, src);
}
}   // namespace f4m_142260090

// @f4 0x1422601e0
namespace f4m_1422601e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142260200(void*, Object*);

void* FUN_1422601e0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142260200(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422601e0

// @f4 0x142260380
namespace f4m_142260380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422603a0(void*, Object*);

void* FUN_142260380(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422603a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260380

// @f4 0x142260510
namespace f4m_142260510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142260510()
{
}
}   // namespace f4m_142260510

// @f4 0x142260520
namespace f4m_142260520 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};
namespace GFx {
namespace AS3 {
template<int Stat> class RefCountBaseGC {
    unsigned char gcHeader[32];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
template<class T> class SPtr {
    T* pObject;
public:
    SPtr& SetPtr(T* object);
    void Clear() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* GetRawPtr() const { return pObject; }
    static T* Untag(T* object) {
        return reinterpret_cast<uintptr_t>(object) & 1
            ? reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(object) - 1) : object;
    }
};
template<int Stat> class PtrReleaseProxy;
namespace Instances { namespace fl_display { class DisplayObject; } }
class AvmDisplayObj {
    void* avmInterface;
    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const {
        Instances::fl_display::DisplayObject* object = pAS3CollectiblePtr.GetRawPtr();
        if (!object)
            object = pAS3Obj.GetRawPtr();
        return SPtr<Instances::fl_display::DisplayObject>::Untag(object);
    }
};
}
class DisplayObject {
    unsigned char displayState[109];
    unsigned char AvmObjOffset;
public:
    // src: PC_PDB_2019 0x1421e5df0 (GetMaskOwner)
    DisplayObject* FUN_1421e5df0() const;
    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
    }
    static AS3::AvmDisplayObj* ToAvm(DisplayObject* owner) {
        if (!owner)
            return 0;
        return owner->GetAvmObj();
    }
};
namespace AS3 { namespace Instances {
namespace fl_events {
class EventDispatcher : public RefCountBaseGC<328> { unsigned char eventState[52]; };
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void maskGet(SPtr<DisplayObject>& result);
};
// src: PC_PDB_2019 0x142260520
void DisplayObject::maskGet(SPtr<DisplayObject>& result) {
    result.Clear();
    if (pDispObj && pDispObj->FUN_1421e5df0()) {
        GFx::DisplayObject* owner = pDispObj->FUN_1421e5df0();
        AvmDisplayObj* avm = GFx::DisplayObject::ToAvm(owner);
        result.SetPtr(avm->GetAS3Obj());
    }
}
}
} }
}
}
}   // namespace f4m_142260520

// @f4 0x1422605c0
namespace f4m_1422605c0 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_1421e8e70(uint64_t, uint64_t);

void FUN_1422605c0(int64_t argument1,uint64_t argument2,int64_t *argument3)
{
  if (argument3 == (int64_t *)0x0) {
    FUN_1421e8e70((uint64_t)(*(uint64_t *)(argument1 + 0x60)), (uint64_t)(0));
    return;
  }
  if (argument3[0xc] == 0) {
    ((Callback1V)(*(uint64_t *)(*argument3 + 0xa0)))((uint64_t)(argument3));
  }
  FUN_1421e8e70((uint64_t)(*(uint64_t *)(argument1 + 0x60)), (uint64_t)(argument3[0xc]));
  return;
}
}   // namespace f4m_1422605c0

// @f4 0x1422607d0
namespace f4m_1422607d0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_1422607d0

// @f4 0x1422607f0
namespace f4m_1422607f0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.Stage)
void Stage::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_1422607f0

// @f4 0x142260810
namespace f4m_142260810 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142260810;
struct Object2_142260810;

struct Object_142260810
{
    uint8_t pad0[0x60];
    Object2_142260810* m60; // +0x60
};

struct Object2_142260810
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142260810(Object_142260810* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace f4m_142260810

// @f4 0x142260830
namespace f4m_142260830 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142260830;
struct Object2_142260830;

struct Object_142260830
{
    uint8_t pad0[0x60];
    Object2_142260830* m60; // +0x60
};

struct Object2_142260830
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142260830(Object_142260830* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace f4m_142260830

// @f4 0x142260850
namespace f4m_142260850 {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    bool IsInteractiveObject() const { return (objectFlags >> 7) & 1; }
    InteractiveObject* ToInteractiveObject();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t objectFlags;
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObject
{
public:
    enum { Flag_MouseDisabled = 0x1000 };

    bool IsMouseDisabled() const { return (interactiveFlags >> 12) & 1; }
    void SetMouseDisabled(bool disabled)
    {
        if (disabled)
            interactiveFlags |= Flag_MouseDisabled;
        else
            interactiveFlags &= ~Flag_MouseDisabled;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0;
    uint32_t interactiveFlags;
};

inline InteractiveObject* DisplayObject::ToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void mouseEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "mouseEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::mouseEnabledGet(bool& result)
{
    result = !pDispObj->ToInteractiveObject()->IsMouseDisabled();
}

}
}
}
}
}
}   // namespace f4m_142260850

// @f4 0x142260880
namespace f4m_142260880 {
template <class Enum, class Storage>
class EnumFlags
{
public:
    bool IsSet(Enum mask) const { return (Bits & mask) != 0; }

private:
    Storage Bits;
};

namespace Scaleform { namespace GFx {
class InteractiveObject;

class DisplayObjectBase
{
public:
    enum TypeMask { Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return TypeFlags.IsSet(Mask_InteractiveObject); }
    InteractiveObject* CharToInteractiveObject() { return IsInteractiveObject() ? reinterpret_cast<InteractiveObject*>(this) : 0; }

protected:
    unsigned char gap_00[0x6a];
    EnumFlags<TypeMask, unsigned short> TypeFlags;   // 0x6a
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Mask_MouseDisabled = 0x1000 };
    void SetMouseEnabled(bool enabled)
    {
        if (!enabled)
            Flags |= Mask_MouseDisabled;
        else
            Flags &= ~Mask_MouseDisabled;
    }

private:
    unsigned char gap_6c[0x4c];
    unsigned int Flags;   // 0xb8
};

namespace AS3 {
class Value;
namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    void mouseEnabledSet(const Value& result, bool value);

private:
    unsigned char gap_00[0x60];
    GFx::DisplayObjectBase* pDispObj;   // 0x60
};

// src: reasoned name, the setter of InteractiveObject.mouseEnabled
void InteractiveObject::mouseEnabledSet(const Value&, bool value)
{
    pDispObj->CharToInteractiveObject()->SetMouseEnabled(value);
}
}} // namespace Instances::fl_display
}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_142260880

// @f4 0x1422608c0
namespace f4m_1422608c0 {
class Unknown
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual double unknown188();
};

struct Holder
{
    uint8_t unknown000[0x60];
    Unknown* object;
};

void FUN_1422608c0(Holder* holder, double& result)
{
    result = holder->object->unknown188();
}
}   // namespace f4m_1422608c0

// @f4 0x1422608e0
namespace f4m_1422608e0 {
class FUN_1422608e0_Task
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual double unknown190();
};

struct FUN_1422608e0_Outer
{
    uint8_t unknown000[0x60];
    FUN_1422608e0_Task* task;
};

void FUN_1422608e0(FUN_1422608e0_Outer* object, double& result)
{
    result = object->task->unknown190();
}
}   // namespace f4m_1422608e0

// @f4 0x142260900
namespace f4m_142260900 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetDirtyFlag() throw();
    void InvalidateHitResult() const throw();
};

class DrawingContext
{
public:
    bool AcquirePath(bool newShapeFlag) throw();
    void MoveTo(float x, float y) throw();
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {

class Graphics
{
public:
    void moveTo(const Value& result, double x, double y);

    char pad00[0x40];
    DrawingContext* pDrawing;       // 0x40
    DisplayObjectBase* pDispObj;    // 0x48
};

// src: PC_PDB_2019 0x142260900
void Graphics::moveTo(const Value& result, double x, double y)
{
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(false);
    pDrawing->MoveTo((float)(x * 20.0), (float)(y * 20.0));
    pDispObj->InvalidateHitResult();
}

}}

} } }
}   // namespace f4m_142260900

// @f4 0x142260980
namespace f4m_142260980 {
void* FUN_1420ae1d0(void* self);
void FUN_142260900(void* self, void* context, float a, float b);

void FUN_142260980(void* self, float a, float b)
{
    void* context = FUN_1420ae1d0(self);
    FUN_142260900(self, context, a, b);
}
}   // namespace f4m_142260980

// @f4 0x1422609c0
namespace f4m_1422609c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    void PushBack(long value);
};

class Vector_double
{
public:
    void PushBack(double value);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

class GraphicsPath
{
public:
    uint8_t unknown000[0x40];
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* commands;
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* data;
    uint8_t unknown050[0x8];
};

}}}}}

void FUN_1422609c0(Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath* object, const Scaleform::GFx::AS3::Value& result, double x, double y)
{
    object->commands->PushBack(2);
    object->data->PushBack(x);
    object->data->PushBack(y);
}
}   // namespace f4m_1422609c0

// @f4 0x142260a90
namespace f4m_142260a90 {
struct RefCounted_142264f20;

struct RefCounted_142260a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_142260a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_142260a90* target;   
};
void FUN_1421aca00(RefCounted_142264f20*);

void FUN_142260a90(Owner_142260a90* owner, RefCounted_142260a90** slot)
{
    RefCounted_142260a90* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142260a90* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefCounted_142264f20*)previous);

    *slot = incoming;
}
}   // namespace f4m_142260a90

// @f4 0x142260b40
namespace f4m_142260b40 {
struct RefCounted_142264f20;

struct FlagObject_142260b40 {
    uint8_t unk00[0x88];                 
    uint16_t flags;                      
};

struct HolderObject_142260b40 {
    uint8_t unk00[0x80];                 
    void* item;                          
};

struct RefCounted_142260b40 {
    uint8_t unk00[0x18];                 
    uint32_t refCount;                   
};

struct LocalResult_142260b40 {
    uint64_t unk00;                      
    RefCounted_142260b40* refObj;        
};

struct Self_142260b40 {
    uint8_t unk00[0x28];                 
    HolderObject_142260b40* holder;      
    uint8_t unk30[0x30];                 
    FlagObject_142260b40* flagObj;       
};

void* FUN_14205fb80(LocalResult_142260b40* out, uint32_t code, void* item);
void FUN_1420d8800(void* item, void* result);
void FUN_1421aca00(RefCounted_142264f20*);
void FUN_1421e9890(FlagObject_142260b40* flagObj, void* arg);

void FUN_142260b40(Self_142260b40* self, void* arg2, void* arg3)
{
    FlagObject_142260b40* flagObj = self->flagObj;
    if ((flagObj->flags & 1) != 0)
    {
        HolderObject_142260b40* holder = self->holder;
        LocalResult_142260b40 local;
        void* item = holder->item;
        void* result = FUN_14205fb80(&local, 0x432, item);
        FUN_1420d8800(item, result);
        RefCounted_142260b40* refObj = local.refObj;
        if (--refObj->refCount == 0)
            FUN_1421aca00((RefCounted_142264f20*)refObj);
    }
    else
    {
        FUN_1421e9890(flagObj, arg3);
        self->flagObj->flags &= 0xfffd;
    }
}
}   // namespace f4m_142260b40

// @f4 0x142260bc0
namespace f4m_142260bc0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class NativeWindow; }
namespace fl_display {

class Stage
{
public:
    void nativeWindowGet(SPtr<fl_display::NativeWindow>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Stage::nativeWindowGet() is not implemented"
void Stage::nativeWindowGet(SPtr<fl_display::NativeWindow>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Stage::nativeWindowGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260bc0

// @f4 0x142260bf0
namespace f4m_142260bf0 {
struct State_142260bf0
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();
    virtual int unkd8();
    virtual int unke0();
    virtual int unke8();
    virtual int unkf0();
    virtual int unkf8();
    virtual int unk100();
    virtual int unk108();
    virtual int unk110();
    virtual int unk118();
    virtual int unk120();
    virtual int unk128();
    virtual int unk130();
    virtual int unk138();
    virtual int unk140();
    virtual int unk148();
    virtual int unk150();
    virtual int unk158();
    virtual int unk160();
    virtual int unk168();
    virtual int unk170();
    virtual int unk178();
    virtual int unk180();
    virtual int unk188();
    virtual int unk190();
    virtual int unk198();
    virtual int unk1a0();
    virtual int unk1a8();
    virtual int unk1b0();
    virtual int unk1b8();
    virtual int unk1c0();
    virtual int unk1c8();
    virtual int unk1d0();
    virtual int unk1d8();
    virtual int unk1e0();
    virtual int unk1e8();
    virtual int unk1f0();
    virtual int unk1f8();
    virtual int unk200();
    virtual int unk208();
    virtual int unk210();
    virtual int unk218();
    virtual int unk220();
    virtual int unk228();
    virtual int unk230();
    virtual int unk238();
    virtual int unk240();
    virtual int unk248();
    virtual int unk250();
    virtual int unk258();
    virtual int unk260();
    virtual int unk268();
    virtual int unk270();
    virtual int unk278();
    virtual int unk280();
    virtual int unk288();
    virtual int unk290();
    virtual int unk298();
    virtual int unk2a0();
    virtual int unk2a8();
    virtual int unk2b0();
    virtual int unk2b8();
    virtual int unk2c0();
    virtual int unk2c8();
    virtual int unk2d0();
    virtual int unk2d8();
    virtual int unk2e0();
    virtual int unk2e8();
    virtual int unk2f0();
    virtual int unk2f8();
    virtual int unk300();
    virtual int unk308();
    virtual int unk310();
    virtual int unk318();
    virtual int unk320();
    virtual int unk328();
    virtual int unk330();
    virtual int unk338();
    virtual int unk340();
    virtual int unk348();
    virtual int unk350();
    virtual int unk358();
    virtual int unk360();
    virtual int unk368();
    virtual void unk370(int value);
    virtual int unk378();
    virtual int unk380();
    virtual int unk388();
    virtual int unk390(int value);
};

struct Owner_142260bf0
{
    uint64_t unk00;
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
    State_142260bf0* state;
};

void FUN_142260bf0(Owner_142260bf0* owner)
{
    State_142260bf0* state = owner->state;

    const int limit = state->unk378();
    const int current = state->unk358();
    if (current < limit)
        state->unk370(current + 1);

    state->unk390(1);
}
}   // namespace f4m_142260bf0

// @f4 0x142260c50
namespace f4m_142260c50 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* FUN_1421fb720(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual unsigned GetFrameCount() const;
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void nextScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142260c50
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = FUN_1421fb720(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i + 1 < cnt) {
                const unsigned frameCount = sprite->GetFrameCount();
                if (scenes[i + 1].Offset < frameCount) {
                    sprite->GotoFrame(scenes[i + 1].Offset);
                    sprite->SetPlayState(0);
                }
            }
        }
    }
}
}   // namespace f4m_142260c50

// @f4 0x142260df0
namespace f4m_142260df0 {
struct Data_142260df0 { unsigned char unknown[0xe0]; unsigned value; };
struct Owner_142260df0 { unsigned char unknown[0x60]; Data_142260df0* data; };

void FUN_142260df0(const Owner_142260df0* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142260df0

// @f4 0x142260e00
namespace f4m_142260e00 {
struct Data_142260e00 { unsigned char unknown[0xe0]; unsigned value; };
struct Owner_142260e00 { unsigned char unknown[0x60]; Data_142260e00* data; };

void FUN_142260e00(const Owner_142260e00* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142260e00

// @f4 0x142260e10
namespace f4m_142260e10 {
struct Inner_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;   
};

struct Sub_142260e10 {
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
    virtual uint32_t unk50();   
};

struct Holder_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner_142260e10* inner;   
    uint64_t unk48;
};

struct Outer_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner_142260e10* inner;   
    uint8_t* unk48;           
};

void FUN_142260e10(Outer_142260e10* obj, uint32_t* out)
{
    if (obj->inner != 0) {
        *out = obj->inner->value;
        return;
    }
    Sub_142260e10* sub = *(Sub_142260e10**)(obj->unk48 + 0x110);
    *out = sub->unk50();
}
}   // namespace f4m_142260e10

// @f4 0x142260e50
namespace f4m_142260e50 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObject::opaqueBackgroundGet() is not implemented"
void DisplayObject::opaqueBackgroundGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260e50

// @f4 0x142260e80
namespace f4m_142260e80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_Undefined = 0, Kind_Null = 10, Kind_FirstObject = 12, Kind_LastObject = 15 };

    uint32_t GetKind() const { return flags & Kind_Mask; }
    bool IsObject() const { return GetKind() >= Kind_FirstObject && GetKind() <= Kind_LastObject; }
    bool IsUndefined() const { return GetKind() == Kind_Undefined; }
    bool IsNull() const { return (IsObject() || GetKind() == Kind_Null) && !pObject; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    uint64_t unk08;
    void* pObject;          // 0x10
    uint64_t unk18;
};

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "opaqueBackground" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::opaqueBackgroundSet(const Value&, const Value& value)
{
    if (!value.IsNullOrUndefined())
        pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260e80

// @f4 0x142260ed0
namespace f4m_142260ed0 {
struct RefCounted_142260ed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Owner_142260ed0
{
    uint64_t unk00;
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
    void* unk60;
};

struct Context_142260ed0
{
    uint64_t unk00;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    RefCounted_142260ed0* unk120;
};

void FUN_1421aca00(RefCounted_142260ed0* object);

void FUN_142260ed0(Owner_142260ed0* owner, RefCounted_142260ed0** slot)
{
    Context_142260ed0* context = (Context_142260ed0*)owner->unk60;
    RefCounted_142260ed0* incoming = context->unk120;
    ++incoming->refCount;

    RefCounted_142260ed0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_142260ed0

// @f4 0x142260f20
namespace f4m_142260f20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142260f40(void*, Object*);

void* FUN_142260f20(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142260f40(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260f20

// @f4 0x142260f40
namespace f4m_142260f40 {
struct RefCounted_142264a20;

struct RefObject_142260f40
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint32_t counter; 
};

struct Owner_142260f40
{
    uint64_t unk00;   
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
    uintptr_t boundObject; 
};
void FUN_1420c6790(RefCounted_142264a20*);

void FUN_142260f40(Owner_142260f40* owner, uintptr_t* slot)
{
    uintptr_t* p = slot;
    uintptr_t* dest = &owner->boundObject;
    if (dest == p)
        return;

    RefObject_142260f40* current = (RefObject_142260f40*)*dest;
    if (current)
        current->counter = (current->counter + 1) & 0x8fbfffff;

    uintptr_t incoming = *p;
    if (incoming) {
        if (incoming & 1) {
            *p = incoming - 1;
        } else {
            RefObject_142260f40* old = (RefObject_142260f40*)incoming;
            uint32_t count = old->counter;
            if (count & 0x3fffff) {
                old->counter = count - 1;
                FUN_1420c6790((RefCounted_142264a20*)old);
            }
        }
    }
    *slot = *dest;
}
}   // namespace f4m_142260f40

// @f4 0x142260fc0
namespace f4m_142260fc0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class DisplayObject
{
public:
    uint8_t pad0[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {
class Value;
class AvmButton;

namespace Instances {
namespace fl_display {
class DisplayObject
{
public:
    uint8_t pad0[0x58];
    void* pLoaderInfo;
    GFx::DisplayObject* pDispObj;
    void* pReleaseProxy;
};

class InteractiveObject : public DisplayObject
{
public:
    void* pad70;
};

class SimpleButton : public InteractiveObject
{
public:
    void overStateSet(const Value& result, DisplayObject* value);
    void* OverStateObject;
};
}
}
}
}
}

void FUN_1420d0f70(Scaleform::GFx::AS3::AvmButton*, Scaleform::GFx::DisplayObject*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);
void FUN_1420d18b0(void*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
// src: PC_PDB_2019 0x142260fc0
void SimpleButton::overStateSet(const Value& result, DisplayObject* value)
{
    AvmButton* avm;
    if (pDispObj == 0)
    {
        avm = 0;
    }
    else
    {
        avm = (AvmButton*)((uint8_t*)pDispObj + ((unsigned __int64)(unsigned int)pDispObj->AvmObjOffset) * 4);
    }
    FUN_1420d0f70(avm, value->pDispObj, value);
    FUN_1420d18b0(&OverStateObject, value);
}
}
}
}
}
}
}   // namespace f4m_142260fc0
