// src/f4staging/f4blk_142100000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdarg>

// @f4 0x142103140
namespace f4m_142103140 {
uint64_t FUN_142103170(float, float, float, float, float);

uint64_t FUN_142103140(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0xc);
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg2);
    const uint64_t callResult1 = FUN_142103170(value1, value4, value3, value2, value1);
    return callResult1;
}
}   // namespace f4m_142103140

// @f4 0x142103170
namespace f4m_142103170 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Rect
{
public:
    // Sets the rectangle from its top-left corner and size.
    void SetRect(T x, T y, T width, T height)
    {
        x1 = x;
        y1 = y;
        x2 = x + width;
        y2 = y + height;
    }

    void Clear() { SetRect(0, 0, 0, 0); }

    // Clips this rectangle to (l, t, r, b); becomes empty when they do not overlap.
    // src: PC_PDB_2019 0x142103170
    Rect& Intersect(T l, T t, T r, T b)
    {
        if (y2 >= t && b >= y1 && r >= x1 && x2 >= l)
        {
            x1 = (x1 > l) ? x1 : l;
            x2 = (x2 > r) ? r : x2;
            y1 = (y1 > t) ? y1 : t;
            y2 = (y2 > b) ? b : y2;
        }
        else
        {
            Clear();
        }
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

template Rect<float>& Rect<float>::Intersect(float l, float t, float r, float b);

}
}
}   // namespace f4m_142103170

// @f4 0x142103240
namespace f4m_142103240 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Rows_142103240 {
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
    NiPoint3 row3;
};

Rows_142103240* FUN_142100c70(Rows_142103240* self, Rows_142103240* out);

void FUN_142103240(Rows_142103240* self)
{
    Rows_142103240 tmp;
    *self = *FUN_142100c70(self, &tmp);
}
}   // namespace f4m_142103240

// @f4 0x1421032b0
namespace f4m_1421032b0 {
// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    Object* m_pObject;  // 0x18
};

// src: reasoned name
typedef void (*VFunc)(void* self, void* a, void* b, void* c, va_list ap);

// src: reasoned name — forwards the fixed arguments and the variadic list.
void FUN_1421032b0(Self* self, void* a, void* b, void* c, ...)
{
    va_list ap;
    va_start(ap, c);
    ((VFunc*)*(void***)self->m_pObject)[58](self->m_pObject, a, b, c, ap);
    va_end(ap);
}
}   // namespace f4m_1421032b0

// @f4 0x142103310
namespace f4m_142103310 {
struct State;                   // src: PDB 1.10.155
struct StateBag;                // src: PDB 1.10.155

struct StateVTable              // src: PDB 1.10.155
{
    char reserved[0x18];
    bool (*isMuted)(State* state);
};

struct State                    // src: PDB 1.10.155
{
    StateVTable* vtable;
};

struct StateBagVTable           // src: PDB 1.10.155
{
    char reserved[0x18];
    State* (*getStateAddRef)(StateBag* self, int stateId);
};

struct StateBag                 // src: PDB 1.10.155
{
    StateBagVTable* vtable;
};

struct MovieImpl                // src: PDB 1.10.155
{
    char reserved[0x10];
    StateBag stateBag;
};

void FUN_14210ec90(State* state);   // src: PDB 1.10.155 (Scaleform::RefCountImpl::Release)

struct StateHolder              // local wrapper for the acquired state
{
    State* p;
};

// Scaleform::GFx::MovieImpl::IsAccelerometerMuted  // src: PDB 1.10.155
bool FUN_142103310(MovieImpl* self)
{
    StateHolder holder;
    holder.p = self->stateBag.vtable->getStateAddRef(&self->stateBag, 10);
    if (holder.p != nullptr)
    {
        bool muted = holder.p->vtable->isMuted(holder.p);
        FUN_14210ec90(holder.p);
        return muted;
    }
    return false;
}
}   // namespace f4m_142103310

// @f4 0x142103410
namespace f4m_142103410 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_142103410(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_142103410

// @f4 0x142103420
namespace f4m_142103420 {
// An object with a 16-bit value at +0x8.
struct ShortValue_142103420
{
	void* unk00;              // 00
	unsigned short m_value;   // 08

	bool FUN_142103420() const;
};

// True when the 16-bit value is not zero.
bool ShortValue_142103420::FUN_142103420() const
{
	return m_value != 0;
}
}   // namespace f4m_142103420

// @f4 0x142103430
namespace f4m_142103430 {
struct Object_142103430
{
    uint32_t FUN_142103430() const;

    uint8_t unkBits : 3; // 0x00
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_142103430::FUN_142103430() const
{
    return flag;
}
}   // namespace f4m_142103430

// @f4 0x142103440
namespace f4m_142103440 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightByteAtCCBy7(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[204]) >> 0x7;
}
}   // namespace f4m_142103440

// @f4 0x142103450
namespace f4m_142103450 {
extern "C" bool FUN_142103450(void* param_rcx);

extern "C" bool FUN_142103450(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x2f80];
        uint32_t field_2f80;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_2f80;
    
    uint32_t edx = (val >> 0x16) & 3;
    if (edx == 3) {
        edx = 0xFFFFFFFF;
    }

    bool result = (edx == 1);

    return result;
}
}   // namespace f4m_142103450

// @f4 0x142103470
namespace f4m_142103470 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt2F82By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[6081]) & 0x1;
}
}   // namespace f4m_142103470

// @f4 0x142103480
namespace f4m_142103480 {
// Reasoned: whether the 2-bit state in the top of the word at 0x2f80 is 1 (3 counts as none).
struct FUN_142103480_Object
{
    bool FUN_142103480() const;

    uint8_t  unk0000[0x2f80];
    uint32_t flags; // 0x2f80
};

bool FUN_142103480_Object::FUN_142103480() const
{
    int32_t state = flags >> 30;
    if (state == 3)
        state = -1;
    return state == 1;
}
}   // namespace f4m_142103480

// @f4 0x1421034a0
namespace f4m_1421034a0 {
struct FUN_1421034a0_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: whether entry i (48-byte entries at 0x28c8) holds an object.
struct FUN_1421034a0_Table
{
    bool FUN_1421034a0(uint32_t index) const;

    uint8_t             unk0000[0x28c8];
    FUN_1421034a0_Entry entries[1]; // 0x28c8
};

bool FUN_1421034a0_Table::FUN_1421034a0(uint32_t index) const
{
    return entries[index].object != NULL;
}
}   // namespace f4m_1421034a0

// @f4 0x1421034c0
namespace f4m_1421034c0 {
struct FUN_1421034c0_Entry
{
    uint32_t index;
    uint8_t  unk04[0x2c];
};

// Reasoned: whether entry i (48-byte entries at 0x28f4) is in use (records its own index).
struct FUN_1421034c0_Table
{
    bool FUN_1421034c0(uint32_t index) const;

    uint8_t             unk0000[0x28f4];
    FUN_1421034c0_Entry entries[1]; // 0x28f4
};

bool FUN_1421034c0_Table::FUN_1421034c0(uint32_t index) const
{
    return entries[index].index == index;
}
}   // namespace f4m_1421034c0

// @f4 0x1421034e0
namespace f4m_1421034e0 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt0EqualsWithFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return fields[0] == 0xfffffffffffffffe;
}
}   // namespace f4m_1421034e0

// @f4 0x1421034f0
namespace f4m_1421034f0 {
bool FUN_1421034f0(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}
}   // namespace f4m_1421034f0

// @f4 0x142103500
namespace f4m_142103500 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_142103500(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_142103500

// @f4 0x142103520
namespace f4m_142103520 {
bool FUN_142103520(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}
}   // namespace f4m_142103520

// @f4 0x142103530
namespace f4m_142103530 {
// An object with packed flags at +0x88.  src: reasoned name
struct Flags {
    char unknown000[0x88];
    uint16_t bits;

    uint32_t FUN_142103530() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_142103530() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_142103530

// @f4 0x142103540
namespace f4m_142103540 {
struct Obj {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned FUN_142103540(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace f4m_142103540

// @f4 0x142103550
namespace f4m_142103550 {
struct Object_142103550
{
    uint32_t FUN_142103550() const;

    uint8_t unkBits : 6; // 0x00
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_142103550::FUN_142103550() const
{
    return flag;
}
}   // namespace f4m_142103550

// @f4 0x142103560
namespace f4m_142103560 {
struct FUN_142103560_Context
{
    uint8_t unk00[0x2f54];
    uint8_t unk2f54;
};

extern "C" uint8_t FUN_142103560(FUN_142103560_Context* self, uint32_t edx)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self);
    uint8_t b = *(uint8_t*)(base + edx + 0x2f54);
    
    uint64_t rdx = static_cast<uint64_t>(b) + 0x6f;
    uint64_t rax = (rdx + rdx * 2) << 5;
    
    return *(uint8_t*)(base + rax);
}
}   // namespace f4m_142103560

// @f4 0x142103580
namespace f4m_142103580 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void Free(void* ptr) = 0; // +0x60
};

class RefCountNTSImpl {
public:
    void* vftable;
    volatile int RefCount; // +0x08

    void AddRef() { ++RefCount; }
    bool AddRef_NotZero() {
        int rc = RefCount;
        if (rc == 0)
            return false;
        RefCount = rc + 1;
        return true;
    }
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct WeakPtrProxy {
    unsigned int RefCount; // +0x00
    unsigned int pad04;
    RefCountNTSImpl* pObject; // +0x08

    void Release() {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
};

class WeakPtr_142103580 {
public:
    WeakPtrProxy* pProxy;

    __forceinline Ptr<RefCountNTSImpl> Lock() {
        if (pProxy) {
            if (pProxy->pObject) {
                RefCountNTSImpl* p = pProxy->pObject;
                if (p->AddRef_NotZero()) {
                    Ptr<RefCountNTSImpl> res(p);
                    p->Release();
                    return res;
                }
                return Ptr<RefCountNTSImpl>();
            }
            pProxy->Release();
            pProxy = 0;
        }
        return Ptr<RefCountNTSImpl>();
    }
};

class Obj_142103580 {
public:
    char pad00[0x28];
    WeakPtr_142103580 Weak; // +0x28

    bool IsEqual_142103580(const RefCountNTSImpl* other);
};

bool Obj_142103580::IsEqual_142103580(const RefCountNTSImpl* other) {
    RefCountNTSImpl* p = 0;
    if (Weak.pProxy) {
        if (Weak.pProxy->pObject) {
            p = Weak.pProxy->pObject;
            int rc = p->RefCount;
            if (rc == 0) {
                p = 0;
            } else {
                p->RefCount = rc + 1;
                p->AddRef();
                p->Release();
            }
        } else {
            Weak.pProxy->Release();
            Weak.pProxy = 0;
        }
    }
    bool eq = (p == other);
    if (p)
        p->Release();
    return eq;
}

}
}   // namespace f4m_142103580

// @f4 0x142103610
namespace f4m_142103610 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    bool AddRef_NotZero() {
        int rc = RefCount;
        if (rc != 0) {
            RefCount = rc + 1;
            return true;
        }
        return false;
    }
    void Release() const;
};

struct WeakPtrProxy {
    unsigned int RefCount;     // +0x00
    unsigned int pad04;
    RefCountNTSImpl* pObject;  // +0x08

    void Release() {
        if (--RefCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
    RefCountNTSImpl* GetObjectAddRef() {
        RefCountNTSImpl* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr_142103610 {
    WeakPtrProxy* pProxy;

    __forceinline RefCountNTSImpl* GetPtr() {
        RefCountNTSImpl* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup_142103610 {
    WeakPtr_142103610 LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl_142103610 {
    char pad00[0x2978];
    FocusGroup_142103610 FocusGroups[15]; // +0x2978
    char pad2F18[0x38];
    unsigned int FocusGroupCount;         // +0x2F50

    bool IsFocused_142103610(RefCountNTSImpl* pchar);
};

bool MovieImpl_142103610::IsFocused_142103610(RefCountNTSImpl* pchar) {
    for (unsigned int i = 0; i < FocusGroupCount; ++i) {
        RefCountNTSImpl* p = FocusGroups[i].LastFocused.GetPtr();
        bool eq = (p == pchar);
        if (p) {
            p->Release();
        }
        if (eq) {
            return true;
        }
    }
    return false;
}

}
}   // namespace f4m_142103610

// @f4 0x142103750
namespace f4m_142103750 {
struct GeolocationState_142103750
{
    virtual void unk00() const;
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual bool IsSupported() const;
};

struct StateHolder_142103750
{
    GeolocationState_142103750* value;
};

struct StateBag_142103750
{
    virtual void unk00() const;
    virtual void unk01() const;
    virtual void unk02() const;
    virtual GeolocationState_142103750* GetStateAddRef(int kind) const;
};

namespace Scaleform {
namespace GFx {

class MovieImpl
{
public:
    char reserved[0x10];
    StateBag_142103750 stateBag;

    bool IsGeolocationSupported() const;
};

} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_14210ec90(GeolocationState_142103750* object);

// src: PC_PDB_2019 0x142103750
bool Scaleform::GFx::MovieImpl::IsGeolocationSupported() const
{
    StateHolder_142103750 holder;
    holder.value = stateBag.GetStateAddRef(11);
    if (holder.value)
    {
        bool supported = holder.value->IsSupported();
        FUN_14210ec90(holder.value);
        return supported;
    }
    return false;
}
}   // namespace f4m_142103750

// @f4 0x142103840
namespace f4m_142103840 {
struct Obj {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned FUN_142103840(Obj* self) { return (self->m_value >> 18) & 1; }
}   // namespace f4m_142103840

// @f4 0x142103850
namespace f4m_142103850 {
struct TargetStruct
{
    float field_00;
    float field_04;
    float field_08;
    float field_0c;
};

extern "C" bool FUN_142103850(const TargetStruct* self)
{
    if (self->field_08 >= self->field_00)
    {
        if (self->field_0c >= self->field_04)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_142103850

// @f4 0x142103870
namespace f4m_142103870 {
struct BaseA142103870 {
    uint8_t pad00[0x10];
};
struct BaseB142103870 {
    uint64_t value;
};
struct Derived142103870 : BaseA142103870, BaseB142103870 {
};

bool FUN_142103870(BaseB142103870* base, Derived142103870* object)
{
    return object == static_cast<Derived142103870*>(base);
}
}   // namespace f4m_142103870

// @f4 0x142103890
namespace f4m_142103890 {
extern "C" bool FUN_142103890(const float* self)
{
    if (self[2] == self[0] && self[3] == self[1])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_142103890

// @f4 0x1421038b0
namespace f4m_1421038b0 {
struct Object_1421038b0
{
    uint32_t FUN_1421038b0() const;

    uint8_t unkBits : 4; // 0x00
    uint8_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_1421038b0::FUN_1421038b0() const
{
    return flag;
}
}   // namespace f4m_1421038b0

// @f4 0x1421038c0
namespace f4m_1421038c0 {
struct Obj {
    char m_pad_0x0[0x2f80];
    unsigned m_value;
};

unsigned FUN_1421038c0(Obj* self) { return (self->m_value >> 20) & 1; }
}   // namespace f4m_1421038c0

// @f4 0x1421038d0
namespace f4m_1421038d0 {
struct TargetStruct
{
    uint8_t unk00[0x1f48];
    uint64_t unk1f48;
    uint32_t unk1f50;
    uint32_t unk1f54;
    uint32_t unk1f58;
};

extern "C" bool FUN_1421038d0(TargetStruct* self)
{
    if (self->unk1f48 != 0 || self->unk1f58 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1421038d0

// @f4 0x1421038f0
namespace f4m_1421038f0 {
struct Obj {
    char m_pad_0x0[0xb8];
    unsigned m_value;
};

unsigned FUN_1421038f0(Obj* self) { return (self->m_value >> 20) & 1; }
}   // namespace f4m_1421038f0

// @f4 0x142103900
namespace f4m_142103900 {
struct Object_142103900
{
    uint32_t FUN_142103900() const;

    uint8_t unkBits : 5; // 0x00
    uint8_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_142103900::FUN_142103900() const
{
    return flag;
}
}   // namespace f4m_142103900

// @f4 0x142103910
namespace f4m_142103910 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned char FUN_14213fcf0(unsigned __int64);

unsigned char FUN_142103910(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	unsigned char r0 = FUN_14213fcf0(v0);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_142103910

// @f4 0x142103940
namespace f4m_142103940 {
// FUN_14213fcf0 tests a lock-like object for a particular state.
bool FUN_14213fcf0(void* object);

// Stand-in for the sub-object reached through the owning object's 0x30f8 field.
struct SubNode {
    char unk00[0x30];
    void* field_30;
};

// Stand-in for the owning object.  src: offsets observed in the function
struct OwnerObject {
    char unk00[0x2fe0];
    char field_2fe0;
    char unk2fe1[0x117];
    SubNode* field_30f8;

    bool FUN_142103940();
};

bool OwnerObject::FUN_142103940() {
    return FUN_14213fcf0(&field_2fe0)
        && (field_30f8 == nullptr
            || field_30f8->field_30 == nullptr
            || FUN_14213fcf0(field_30f8->field_30));
}
}   // namespace f4m_142103940

// @f4 0x1421039a0
namespace f4m_1421039a0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0A();
    virtual void vfn0B();
    virtual void Free(void* ptr);
};

class RefCountNTSImpl {
public:
    void Release() const;

    void* vtable;
    mutable volatile int RefCount;
};

class WeakPtrProxy {
public:
    uint32_t RefCount;
    RefCountNTSImpl* pObject;
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T>
class WeakPtr {
public:
    T* Pin() const {
        T* result = 0;
        WeakPtrProxy* proxy = pProxy;
        if (proxy) {
            T* obj = static_cast<T*>(proxy->pObject);
            if (obj) {
                result = obj;
                int count = obj->RefCount;
                if (count == 0) {
                    result = 0;
                } else {
                    obj->RefCount = count + 1;
                    ++obj->RefCount;
                    obj->Release();
                }
            } else {
                if (--proxy->RefCount == 0) {
                    DAT_146577eb0->Free(proxy);
                }
                pProxy = 0;
            }
        }
        return result;
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

class MouseState {
public:
    bool IsTopmostEntityChanged() const;

    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    uint64_t MouseButtonDownEntities0;
    uint64_t MouseButtonDownEntities1;
    uint64_t MouseButtonDownEntities2;
    uint32_t CurButtonsState;
    uint32_t PrevButtonsState;
    float LastPositionX;
    float LastPositionY;
    uint32_t mPresetCursorType;
    uint32_t CursorType;
    int WheelDelta;
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

// src: PC_PDB_2019 0x1421039a0
bool MouseState::IsTopmostEntityChanged() const {
    InteractiveObject* topmost = 0;
    WeakPtrProxy* proxy = TopmostEntity.pProxy;
    if (proxy) {
        if (proxy->pObject) {
            topmost = static_cast<InteractiveObject*>(proxy->pObject);
            int count = topmost->RefCount;
            if (count == 0) {
                topmost = 0;
            } else {
                topmost->RefCount = count + 1;
                ++topmost->RefCount;
                topmost->Release();
            }
        } else {
            if (--proxy->RefCount == 0) {
                DAT_146577eb0->Free(proxy);
            }
            TopmostEntity.pProxy = 0;
        }
    }

    InteractiveObject* prevTopmost = 0;
    WeakPtrProxy* prevProxy = PrevTopmostEntity.pProxy;
    if (prevProxy) {
        if (prevProxy->pObject) {
            prevTopmost = static_cast<InteractiveObject*>(prevProxy->pObject);
            int count = prevTopmost->RefCount;
            if (count == 0) {
                prevTopmost = 0;
            } else {
                prevTopmost->RefCount = count + 1;
                ++prevTopmost->RefCount;
                prevTopmost->Release();
            }
        } else {
            if (--prevProxy->RefCount == 0) {
                DAT_146577eb0->Free(prevProxy);
            }
            PrevTopmostEntity.pProxy = 0;
        }
    }

    bool changed = (topmost != prevTopmost) ||
                   (!topmost && !TopmostEntityIsNull) ||
                   (!prevTopmost && !PrevTopmostEntityWasNull);
    if (prevTopmost) {
        prevTopmost->Release();
    }
    if (topmost) {
        topmost->Release();
    }
    return changed;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421039a0

// @f4 0x142103aa0
namespace f4m_142103aa0 {
// Always true (a trivial override).
bool FUN_142103aa0()
{
    return true;
}
}   // namespace f4m_142103aa0

// @f4 0x142103ab0
namespace f4m_142103ab0 {
// Always true (a trivial override).
bool FUN_142103ab0()
{
    return true;
}
}   // namespace f4m_142103ab0

// @f4 0x142103ac0
namespace f4m_142103ac0 {
unsigned int FUN_142103ac0(unsigned short value)
{
    return value;
}
}   // namespace f4m_142103ac0

// @f4 0x142103ad0
namespace f4m_142103ad0 {
void FUN_1420f59b0(uint64_t, uint64_t, uint64_t);

void FUN_142103ad0(int64_t argument1,uint64_t argument2)



{

  int64_t value1;

  int64_t value2;

  uint64_t uStackX_8;

  

  value2 = *(int64_t *)(argument1 + 0x2fa0);

  if (value2 != 0) {

    value1 = 0;

    do {

      uStackX_8 = *(uint64_t *)(*(int64_t *)(value1 + 8 + *(int64_t *)(argument1 + 0x2f98)) + 0x18)

      ;

      FUN_1420f59b0((uint64_t)(argument2),(uint64_t)(argument2),(uint64_t)(&uStackX_8));

      value1 = value1 + 0x10;

      value2 = value2 + -1;

    } while (value2 != 0);

  }

  return;

}
}   // namespace f4m_142103ad0
