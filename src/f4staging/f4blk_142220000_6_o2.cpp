// src/f4staging/f4blk_142220000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142226010
namespace f4m_142226010 {
// src: PC_PDB_2019 0x142226010

extern "C" {
void FUN_1420c6790(void* self);                 // RefCountBaseGC::ReleaseInternal
void FUN_14221df10(void* self, void* result);   // Event::Clone
void FUN_1422253d0(void* self, void* object);   // SPtr<Event>::SetPtr
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T> class SPtr;

namespace Instances {
namespace fl_events {

class Event;

// The GC header at the start of every collectable object.
struct GcHeader {
    char           pad[0x20];
    unsigned int   refCount;   // +0x20
};

class Event : public GcHeader {
    char pad[0x3c];            // up to the AccelerometerEvent fields at +0x60
};

class AccelerometerEvent : public Event {
public:
    double accelerationX;      // +0x60
    double accelerationY;      // +0x68
    double accelerationZ;      // +0x70
    double timestamp;          // +0x78

    void clone(SPtr<Event>& result);
};

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// A copied reference to the cloned object; releasing it mirrors SPtr's lifetime.
struct ClonedRef {
    void* pObject;

    ~ClonedRef()
    {
        void* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1)
            return;
        unsigned int& count = ((GcHeader*)p)->refCount;
        if (!(count & 0x3fffff))
            return;
        --count;
        FUN_1420c6790(p);
    }
};

void AccelerometerEvent::clone(SPtr<Event>& result)
{
    ClonedRef p;
    FUN_14221df10(this, &p);

    AccelerometerEvent* dst = (AccelerometerEvent*)p.pObject;
    dst->timestamp     = timestamp;
    dst->accelerationX = accelerationX;
    dst->accelerationY = accelerationY;
    dst->accelerationZ = accelerationZ;

    FUN_1422253d0(&result, p.pObject);
}
}   // namespace f4m_142226010

// @f4 0x142226090
namespace f4m_142226090 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual Object3* vf22(void*);
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

void FUN_1420c6790(Object4*);
void FUN_1422253d0(Object*, void*);

Object* FUN_142226090(Object2* apArg1, Object* apArg2)
{
    Object4* tmp;
    apArg2->m0 = 0;
    Object3* result = (Object3*)apArg1->vf22(&tmp);
    FUN_1422253d0(apArg2, result->m0);
    Object4* value = tmp;
    if (value != 0 && (((unsigned __int64)value) & 1) == 0 && (value->m20 & 0x3fffff) != 0)
    {
        value->m20 = value->m20 - 1;
        FUN_1420c6790(value);
    }
    return apArg2;
}
}   // namespace f4m_142226090

// @f4 0x142226340
namespace f4m_142226340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142226360(void*, Object*);

void* FUN_142226340(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142226360(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142226340

// @f4 0x142226360
namespace f4m_142226360 {
__int64 FUN_1420c6790(__int64);
void FUN_14221df10(__int64, __int64);
__int64 FUN_1422253d0(__int64, __int64, __int64);

__int64 FUN_142226360(__int64 obj, __int64 value)
{
    __int64 ptr;
    FUN_14221df10(obj, (__int64)&ptr);
    __int64 value2 = *(__int64*)((char*)obj + 0x60);
    __int64 ptr2 = ptr;
    *(__int64*)((char*)ptr2 + 0x60) = value2;
    *(__int64*)((char*)ptr2 + 0x68) = *(__int64*)((char*)obj + 0x68);
    *(__int64*)((char*)ptr2 + 0x70) = *(__int64*)((char*)obj + 0x70);
    *(__int64*)((char*)ptr2 + 0x78) = *(__int64*)((char*)obj + 0x78);
    *(__int64*)((char*)ptr2 + 0x80) = *(__int64*)((char*)obj + 0x80);
    *(__int64*)((char*)ptr2 + 0x88) = *(__int64*)((char*)obj + 0x88);
    *(__int64*)((char*)ptr2 + 0x90) = *(__int64*)((char*)obj + 0x90);
    *(__int64*)((char*)ptr2 + 0x98) = *(__int64*)((char*)obj + 0x98);
    __int64 result = FUN_1422253d0(value, ptr, ptr2);
    __int64 ptr3 = ptr;
    if (ptr3 != 0) {
        if (((unsigned char)ptr3 & 1) == 0) {
            result = (unsigned int)*(int*)((char*)ptr3 + 0x20);
            if (((unsigned int)result & 4194303) != 0) {
                *(int*)((char*)ptr3 + 0x20) = (unsigned int)result - 1;
                result = FUN_1420c6790(ptr3);
            }
        }
    }
    return result;
}
}   // namespace f4m_142226360

// @f4 0x1422264e0
namespace f4m_1422264e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1422264e0()
{
}
}   // namespace f4m_1422264e0

// @f4 0x142226a20
namespace f4m_142226a20 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    char pad00[0x20];
    mutable uint32_t RefCount;      // 0x20

private:
    void ReleaseInternal() const;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
};

} }

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    SPtr& SetPtr(T* p) throw();

    T* pObject;
};

namespace Instances { namespace fl_events {

class StatusEvent : public Event
{
public:
    virtual ~StatusEvent();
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    void clone(SPtr<Event>& result);

    virtual SPtr<Event> CreateEvent();
};

// src: PC_PDB_2019 0x142226a20
void StatusEvent::clone(SPtr<Event>& result)
{
    result.SetPtr(CreateEvent().pObject);
}

} }

} } }
}   // namespace f4m_142226a20

// @f4 0x142226b20
namespace f4m_142226b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422261f0(void*, Object*);

void* FUN_142226b20(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422261f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142226b20

// @f4 0x142226b40
namespace f4m_142226b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1422261f0();

void FUN_142226b40(void)
{
    FUN_1422261f0();
    return;
}
}   // namespace f4m_142226b40

// @f4 0x142226b50
namespace f4m_142226b50 {
// src: PC_PDB_2019 0x142226b50
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void FUN_1420c6790(const void* p) throw();
void FUN_1422253d0(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                FUN_1420c6790(o);
            }
        }
    }
};
class TouchEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TouchEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    FUN_1422253d0(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace f4m_142226b50

// @f4 0x142226bb0
namespace f4m_142226bb0 {
// void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226bb0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TouchEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226bb0
void TouchEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace f4m_142226bb0

// @f4 0x142226c00
namespace f4m_142226c00 {
// src: PC_PDB_2019 0x142226c00
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void FUN_1420c6790(const void* p) throw();
void FUN_1422253d0(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                FUN_1420c6790(o);
            }
        }
    }
};
class TransformGestureEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TransformGestureEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    FUN_1422253d0(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace f4m_142226c00

// @f4 0x142226c60
namespace f4m_142226c60 {
// void Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226c60
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TransformGestureEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226c60
void TransformGestureEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace f4m_142226c60

// @f4 0x142226cb0
namespace f4m_142226cb0 {
struct RefCounted_14222d0b0;

struct RefCounted_142226cb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_142226cb0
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
    RefCounted_142226cb0* target;   
};
void FUN_1421aca00(RefCounted_14222d0b0*);

void FUN_142226cb0(Owner_142226cb0* owner, RefCounted_142226cb0** slot)
{
    RefCounted_142226cb0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142226cb0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefCounted_14222d0b0*)previous);

    *slot = incoming;
}
}   // namespace f4m_142226cb0

// @f4 0x142226cf0
namespace f4m_142226cf0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void FUN_142226cf0(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace f4m_142226cf0

// @f4 0x142226d20
namespace f4m_142226d20 {
struct Record_142226d20
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void FUN_142226d20(const Record_142226d20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d20

// @f4 0x142226d30
namespace f4m_142226d30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeyGet(bool& result)
{
    result = (flags & Flag_CommandKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226d30

// @f4 0x142226d40
namespace f4m_142226d40 {
struct Record_142226d40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226d40(const Record_142226d40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d40

// @f4 0x142226d50
namespace f4m_142226d50 {
struct Record_142226d50
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void FUN_142226d50(const Record_142226d50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d50

// @f4 0x142226d60
namespace f4m_142226d60 {
struct Record_142226d60
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void FUN_142226d60(Record_142226d60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d60

// @f4 0x142226d70
namespace f4m_142226d70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CommandKey;
    else
        flags &= ~Flag_CommandKey;
}

}
}
}
}
}
}   // namespace f4m_142226d70

// @f4 0x142226d80
namespace f4m_142226d80 {
struct Record_142226d80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226d80(Record_142226d80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d80

// @f4 0x142226d90
namespace f4m_142226d90 {
struct Record_142226d90
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void FUN_142226d90(Record_142226d90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d90

// @f4 0x142226da0
namespace f4m_142226da0 {
struct Record_142226da0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void FUN_142226da0(const Record_142226da0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226da0

// @f4 0x142226db0
namespace f4m_142226db0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeyGet(bool& result)
{
    result = (flags & Flag_ControlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226db0

// @f4 0x142226dc0
namespace f4m_142226dc0 {
struct Record_142226dc0
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226dc0(const Record_142226dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dc0

// @f4 0x142226dd0
namespace f4m_142226dd0 {
struct Record_142226dd0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void FUN_142226dd0(const Record_142226dd0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dd0

// @f4 0x142226de0
namespace f4m_142226de0 {
struct Record_142226de0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void FUN_142226de0(Record_142226de0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226de0

// @f4 0x142226df0
namespace f4m_142226df0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ControlKey;
    else
        flags &= ~Flag_ControlKey;
}

}
}
}
}
}
}   // namespace f4m_142226df0

// @f4 0x142226e00
namespace f4m_142226e00 {
struct Record_142226e00
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226e00(Record_142226e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e00

// @f4 0x142226e10
namespace f4m_142226e10 {
struct Record_142226e10
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void FUN_142226e10(Record_142226e10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e10

// @f4 0x142226e20
namespace f4m_142226e20 {
struct Record_142226e20
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void FUN_142226e20(const Record_142226e20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e20

// @f4 0x142226e30
namespace f4m_142226e30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeyGet(bool& result)
{
    result = (flags & Flag_CtrlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226e30

// @f4 0x142226e40
namespace f4m_142226e40 {
struct Record_142226e40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226e40(const Record_142226e40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e40

// @f4 0x142226e50
namespace f4m_142226e50 {
struct Record_142226e50
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void FUN_142226e50(const Record_142226e50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e50

// @f4 0x142226e60
namespace f4m_142226e60 {
struct Record_142226e60
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void FUN_142226e60(Record_142226e60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e60

// @f4 0x142226e70
namespace f4m_142226e70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CtrlKey;
    else
        flags &= ~Flag_CtrlKey;
}

}
}
}
}
}
}   // namespace f4m_142226e70

// @f4 0x142226e80
namespace f4m_142226e80 {
struct Record_142226e80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void FUN_142226e80(Record_142226e80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e80

// @f4 0x142226e90
namespace f4m_142226e90 {
struct Record_142226e90
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void FUN_142226e90(Record_142226e90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e90

// @f4 0x142226ea0
namespace f4m_142226ea0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void currentTargetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    fl::Object* currentTarget;
};

// src: STRING "currentTarget" (property getter of the ActionScript class flash.events.Event)
void Event::currentTargetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(currentTarget);
}

}
}
}
}
}
}   // namespace f4m_142226ea0

// @f4 0x142226eb0
namespace f4m_142226eb0 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void FUN_142226eb0(unsigned long& result);
};

void Vector_uint::FUN_142226eb0(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142226eb0

// @f4 0x142226ec0
namespace f4m_142226ec0 {
struct Record_142226ec0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void FUN_142226ec0(Record_142226ec0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142226ec0

// @f4 0x142226ed0
namespace f4m_142226ed0 {
namespace Scaleform {
namespace GFx {

class ASString;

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

namespace Instances {
namespace fl_events {

class FocusEvent
{
public:
    void directionGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionGet() is not implemented"
void FocusEvent::directionGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142226ed0

// @f4 0x142226f00
namespace f4m_142226f00 {
namespace Scaleform {
namespace GFx {

class ASString;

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
namespace fl_events {

class FocusEvent
{
public:
    void directionSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionSet() is not implemented"
void FocusEvent::directionSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142226f00
