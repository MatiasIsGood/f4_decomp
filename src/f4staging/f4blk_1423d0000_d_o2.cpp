// src/f4staging/f4blk_1423d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x1423dd030
namespace f4m_1423dd030 {
uint64_t FUN_14206c290(uint64_t);
class DispatchInterface1423dd030_64 {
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
uint64_t FUN_14210ec90(uint64_t);
uint64_t FUN_1420c6790(uint64_t);

extern uint64_t DAT_146577eb0;

uint64_t FUN_1423dd030(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value131 == 0)) {
        if (!((static_cast<uint8_t>(value131) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value131 - 0x1;
        } else {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(value131 + 0x20);
            if (!((value391 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value131 + 0x20) = (value391 - 1);
                FUN_1420c6790(value131);
            }
        }
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value591 == 0)) {
        FUN_14210ec90(value591);
    }
    FUN_14206c290(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = DAT_146577eb0;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface1423dd030_64*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_1423dd030

// @f4 0x1423dd0b0
namespace f4m_1423dd0b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423dd0b0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd0b0

// @f4 0x1423dd120
namespace f4m_1423dd120 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423dd120(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423dd120

// @f4 0x1423dd160
namespace f4m_1423dd160 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423dd160(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd160

// @f4 0x1423dd1d0
namespace f4m_1423dd1d0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dd1d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd1d0

// @f4 0x1423dd210
namespace f4m_1423dd210 {
struct Attachment;
struct Object;

struct Allocator
{
    virtual void Destroy();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void* Allocate(size_t bytes);
    virtual void* AllocateAligned(size_t bytes, size_t alignment);
    virtual void* Reallocate(void* memory, size_t bytes);
    virtual void FreeAligned(void* memory);
    virtual size_t AllocationSize(const void* memory);
    virtual void Collect();
    virtual void Lock();
    virtual void Unlock();
    virtual void Report();
    virtual void Free(void* memory);
};

extern Allocator* DAT_146577eb0;
void FUN_14210ec90(Attachment* attachment);
void FUN_14206c290(Object* object);

Object* FUN_1423dd210(Object* object, uint32_t flags)
{
    const size_t attachmentOffset = 0x40;
    Attachment* attachment = *reinterpret_cast<Attachment**>(
        reinterpret_cast<unsigned char*>(object) + attachmentOffset);
    if (attachment)
        FUN_14210ec90(attachment);
    FUN_14206c290(object);
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd210

// @f4 0x1423dd260
namespace f4m_1423dd260 {
// FUN_1423dd260: releases a tagged reference held by an owner and notifies the tracking manager.

void FUN_14206e3c0(void* self);
void FUN_1420c6790(void* ref);

// Object whose intrusive reference count lives at offset 0x20.
struct RefCounted {
    uint32_t unk00, unk04, unk08, unk0c;
    uint32_t unk10, unk14, unk18, unk1c;
    uint32_t refCount; // +0x20
};

// Manager notified when a reference is dropped; the notification is virtual slot 0x60.
class RefManager {
public:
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
    virtual void NotifyDropped(void* owner); // +0x60
};

extern RefManager* DAT_146577eb0;

struct Owner {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8;
    uint64_t unkc0;
    RefCounted* ref; // +0xc8
};

Owner* FUN_1423dd260(Owner* self, int notify) {
    RefCounted* ref = self->ref;
    if (ref) {
        if ((uintptr_t)ref & 1) {
            self->ref = (RefCounted*)((uintptr_t)ref - 1);
        } else if (ref->refCount & 0x3fffff) {
            --ref->refCount;
            FUN_1420c6790(ref);
        }
    }
    FUN_14206e3c0(self);
    if (notify & 1)
        DAT_146577eb0->NotifyDropped(self);
    return self;
}
}   // namespace f4m_1423dd260

// @f4 0x1423dd2d0
namespace f4m_1423dd2d0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dd2d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd2d0

// @f4 0x1423dd310
namespace f4m_1423dd310 {
void FUN_14210ec90(void* object);

class Allocator_1423dd310
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator_1423dd310* DAT_146577eb0;

class Base_FUN_14206c290
{
public:
    ~Base_FUN_14206c290() throw();
    char pad[0x40];
};

class Obj_1423dd310 : public Base_FUN_14206c290
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_1423dd310(uint32_t flags);

    void* child;   // 0x40
};

void* Obj_1423dd310::FUN_1423dd310(uint32_t flags)
{
    if (child)
        FUN_14210ec90(child);
    this->Base_FUN_14206c290::~Base_FUN_14206c290();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1423dd310

// @f4 0x1423dd360
namespace f4m_1423dd360 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423dd360(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd360

// @f4 0x1423dd3d0
namespace f4m_1423dd3d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423dd3d0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423dd3d0

// @f4 0x1423dd440
namespace f4m_1423dd440 {
// Scaleform AS3 reference-counted object; a stored pointer with bit 0 set is a weak
// (non-owning) reference and is released by clearing that bit.  // src: PDB 1.10.155
struct InstanceTraits
{
    void** vfTable;
    void* pRCC;
    InstanceTraits* pNext;
    InstanceTraits* pPrev;
    unsigned int RefCount;
};

// Class-traits object: its payload holds the instance traits at 0xc8.  // src: PDB 1.10.155
struct ClassTraits
{
    unsigned char traitsData[0xc8];
    InstanceTraits* ITraits;
};

// Scaleform memory heap; Free is virtual slot 12 (offset 0x60).  // src: PDB 1.10.155
class MemoryHeap
{
public:
    virtual void Destroy() = 0;
    virtual void CreateArena(unsigned __int64 arena, void* allocator) = 0;
    virtual void DestroyArena(unsigned __int64 arena) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64 arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(unsigned __int64 limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info) = 0;
    virtual void* AllocNoAlign(unsigned __int64 size, const void* info) = 0;
    virtual void* Realloc(void* pMem, unsigned __int64 size) = 0;
    virtual void Free(void* pMem) = 0;
};

extern MemoryHeap* DAT_146577eb0;  // src: PDB 1.10.155 pGlobalHeap

void FUN_14206e3c0(ClassTraits* self);      // src: PDB 1.10.155 Traits::~Traits
void FUN_1420c6790(InstanceTraits* self);   // src: PDB 1.10.155 ReleaseInternal

// Scalar deleting destructor of the ShaderFilter class traits.  // src: PDB 1.10.155
void* FUN_1423dd440(ClassTraits* self, int flags)
{
    InstanceTraits* itraits = self->ITraits;

    if (itraits != nullptr)
    {
        if (((unsigned __int64)itraits & 1) != 0)
        {
            self->ITraits = (InstanceTraits*)((char*)itraits - 1);
        }
        else
        {
            unsigned int refCount = itraits->RefCount;

            if ((refCount & 0x3FFFFF) != 0)
            {
                itraits->RefCount = refCount - 1;
                FUN_1420c6790(itraits);
            }
        }
    }
    FUN_14206e3c0(self);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(self);
    return self;
}
}   // namespace f4m_1423dd440

// @f4 0x1423dda70
namespace f4m_1423dda70 {
struct ArrayTraits
{
    std::aligned_storage<0x70, 8>::type traitState;
    uint64_t attributes;
    uint32_t type;
};

struct ScriptArray
{
    std::aligned_storage<0x28, 8>::type objectState;
    const ArrayTraits* traits;
};

struct ScriptValue
{
    uint32_t flags;
    void* reference;
    ScriptArray* object;
    uint64_t extra;
};

struct ColorMatrixFilter;

void FUN_1423e0700(ColorMatrixFilter* filter, ScriptValue* result, ScriptArray* entries);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

void FUN_1423dda70(ColorMatrixFilter* filter, uint32_t argumentCount, const ScriptValue* arguments)
{
    if (!argumentCount)
        return;
    const uint32_t type = arguments->flags & 0x1f;
    if (type < 12 || type > 15)
        return;

    ScriptArray* entries = arguments->object;
    if (!entries || entries->traits->type != 7)
        return;

    const uint8_t attributes = static_cast<uint8_t>(entries->traits->attributes);
    if ((static_cast<uint8_t>(~(attributes >> 5)) & 1) == 0)
        return;

    ScriptValue result;
    result.flags = 0;
    result.reference = 0;
    FUN_1423e0700(filter, &result, entries);

    const uint32_t flags = result.flags;
    if (static_cast<int32_t>(flags & 0x1f) > 9)
    {
        if ((flags & 0x200) ? true : false)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_1423dda70

// @f4 0x1423dde90
#pragma push_macro("SF_DEGTORAD")
#pragma push_macro("SF_MATH_PI")
namespace f4m_1423dde90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Filters/AS3_Obj_Filters_DropShadowFilter.cpp (AS3Constructor and the
//      inline setters it calls), Src/GFx/AS3/AS3_Value.h, Src/Render/Render_Filters.h, Render_FilterParams.h,
//      Render_Color.h (reduced to what this one function needs)
// src: Kernel/SF_Alg.h (Min, Max, Clamp), Kernel/SF_Math.h (SF_MATH_PI, SF_DEGTORAD), Render/Render_Twips.h
//      (PixelsToTwips), Render/Render_Types2D.h (Point)
// src: PC_PDB_2019 0x1423dde90 (unit AS3_Obj_Filters_All.obj). The game's build is older than 4.3.28: the line map
//      shows ten argument conversions and no argc >= 12 check, hide is never read from argv, and the listing shows
//      the mode setters only OR their flag in (no clearing), so hideObjectSet(result, false) emits no code (line 311).
extern "C" float __cdecl cosf(float);
extern "C" float __cdecl sinf(float);

namespace Scaleform {
typedef unsigned char       UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef double              Double;
}

namespace Scaleform { namespace Alg {

template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }

template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }

template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }

}}

namespace Scaleform { namespace Render {

template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }

struct Rgb32
{
    UByte Blue;
    UByte Green;
    UByte Red;
    UByte Alpha;
};

class Color
{
public:
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };

    inline UByte GetAlpha() const               { return Channels.Alpha; }
    inline void  SetAlpha(UByte a)              { Channels.Alpha = a; }
    inline void  SetColor(UInt32 raw, UByte a8) { Raw = raw; SetAlpha(a8); }
};

template <class T>
class Point
{
public:
    T   x;
    T   y;

    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }

    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }

    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};

typedef Point<float> PointF;

struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_Knockout       = 0x10,
        Mode_Inner          = 0x20,
        Mode_HideObject     = 0x40
    };

    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};

class Filter
{
public:
    virtual ~Filter();
protected:
    int         RefCount;
    int         Type;
    bool        Frozen;
};

class BlurFilterImpl : public Filter
{
public:
    BlurFilterParams& GetParams()   { return Params; }
    float   GetDistance() const     { return Distance; }
    float   GetAngle() const        { return Angle; }

    void  SetAngleDistance(float angle, float distance)
    {
        Angle = angle;
        Distance = distance;
        Params.Offset = BlurFilterParams::CalcOffsetByAngleDistance(angle, distance);
    }

protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};

class ShadowFilter : public BlurFilterImpl
{
};

}}

#define SF_MATH_PI                     (double(3.14159265358979323846))
#define SF_DEGTORAD(d)                 (double(d)*(SF_MATH_PI)/(double(180.0)))

namespace Scaleform { namespace GFx { namespace AS3
{
class WeakProxy;

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    bool operator !() const
    {
        return !Result;
    }
private:
    bool Result;
};

class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    CheckResult Convert2Number(Number& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    CheckResult Convert2Int32(SInt32& result) const;
    bool Convert2Boolean() const;

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };

    UInt32  Flags;
    Extra   Bonus;
    void*   value_1;
    void*   value_2;
};

namespace Instances { namespace fl_filters
{
    class BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        char            Instance_pad[0x38];
        Render::Filter* FilterData;     // Ptr<Render::Filter>
    };

    class DropShadowFilter : public BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Render::ShadowFilter* GetShadowFilterData() const
        {
            return static_cast<Render::ShadowFilter*>(FilterData);
        }
    public:
        void alphaSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Colors[0].SetAlpha((UByte)(value * 255));
        }
        void angleSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance((float)SF_DEGTORAD((float)value), GetShadowFilterData()->GetDistance());
        }
        void blurXSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurX = Render::PixelsToTwips((float)value);
        }
        void blurYSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurY = Render::PixelsToTwips((float)value);
        }
        void colorSet(const Value& result, UInt32 value)
        {
            Render::Color& c = GetShadowFilterData()->GetParams().Colors[0];
            c.SetColor(value, c.GetAlpha());
        }
        void distanceSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance(GetShadowFilterData()->GetAngle(), Render::PixelsToTwips((float)value));
        }
        void hideObjectSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_HideObject : 0);
        }
        void innerSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Inner : 0);
        }
        void knockoutSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Knockout : 0);
        }
        void qualitySet(const Value& result, SInt32 value)
        {
            GetShadowFilterData()->GetParams().Passes = Alg::Clamp<unsigned>(value, 0, 15);
        }
        void strengthSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Strength = (float)value;
        }
    };

    void DropShadowFilter::AS3Constructor(unsigned argc, const Value* argv)
    {
        Value::Number dist(4), angl(45);
        UInt32 color(0);
        Value::Number alpha(1), blurX(4), blurY(4), stren(1);
        SInt32 qual(1);
        bool inner(false), knock(false), hide(false);

        if ( argc >= 1 && !argv[0].Convert2Number(dist)) return;
        if ( argc >= 2 && !argv[1].Convert2Number(angl)) return;
        if ( argc >= 3 && !argv[2].Convert2UInt32(color)) return;
        if ( argc >= 4 && !argv[3].Convert2Number(alpha)) return;
        if ( argc >= 5 && !argv[4].Convert2Number(blurX)) return;
        if ( argc >= 6 && !argv[5].Convert2Number(blurY)) return;
        if ( argc >= 7 && !argv[6].Convert2Number(stren)) return;
        if ( argc >= 8 && !argv[7].Convert2Int32(qual)) return;
        if ( argc >= 9 ) inner = argv[8].Convert2Boolean();
        if ( argc >= 10 ) knock = argv[9].Convert2Boolean();

        Value result;
        distanceSet(result, dist);
        angleSet(result, angl);
        colorSet(result, color);
        alphaSet(result, alpha);
        blurXSet(result, blurX);
        blurYSet(result, blurY);
        strengthSet(result, stren);
        qualitySet(result, qual);
        innerSet(result, inner);
        knockoutSet(result, knock);
        hideObjectSet(result, hide);
    }
}}
}}}
}   // namespace f4m_1423dde90
#pragma pop_macro("SF_DEGTORAD")
#pragma pop_macro("SF_MATH_PI")
