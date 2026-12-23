// src/f4staging/f4blk_1422c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1422c7490
namespace f4m_1422c7490 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    uint64_t m_flags;
    uint64_t m_bonus;
    void* m_obj;
};

namespace Instances {
namespace fl_vec {

struct VectorBaseA {
    void* m_a;
};

struct VectorBaseB {
    void* m_b;
};

class Vector_object : public VectorBaseA, public VectorBaseB {
};

} // namespace fl_vec
} // namespace Instances

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    typedef void (T::*TMethod)(R&, A1, A2);
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::ThunkFunc2<
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,
    13,
    Scaleform::GFx::AS3::Value,
    unsigned int,
    const Scaleform::GFx::AS3::Value*> VectorObjectThunk13;

extern VectorObjectThunk13::TMethod DAT_146581340;

// src: PC_PDB_2019 0x1422c7490
template <>
void VectorObjectThunk13::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM&,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self =
        static_cast<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*>(obj.m_obj);
    (self->*DAT_146581340)(result, argc, argv);
}
}   // namespace f4m_1422c7490

// @f4 0x1422c74b0
namespace f4m_1422c74b0 {
extern "C" int32_t DAT_146581358;
extern "C" void (*DAT_146581350)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c74b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581350(DAT_146581358 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c74b0

// @f4 0x1422c79d0
namespace f4m_1422c79d0 {
// src: PC_PDB_2019 0x1422c79d0
// Scaleform::GFx::AS3::ThunkFunc2<...>::Func

struct Value {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    union {
        __m128 Vec;                 // +16
        unsigned long long Parts[2];
    };
};

#pragma pack(push, 1)
struct TempValue {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    float V[4];                // +16
};
#pragma pack(pop)

extern "C" {
    const Value& FUN_1420a95a0();  // GetNull
    const Value& FUN_1420ae1d0();  // GetUndefined
    void FUN_14207dae0(Value*);    // AddRefInternal
    void FUN_14207db50(Value*);    // AddRefWeakRef
    void FUN_1420c6b30(Value*);    // ReleaseWeakRef
    void FUN_1420c6890(Value*);    // ReleaseInternal
    extern int DAT_1465815e8;
    typedef void (*ThunkCall)(void*, void*, const Value*, const Value*);
    extern ThunkCall DAT_1465815e0;
}

static inline void AddRefValue(const void* vp)
{
    const Value* v = (const Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) FUN_14207db50((Value*)v);
        else FUN_14207dae0((Value*)v);
    }
}

static inline void ReleaseValue(void* vp)
{
    Value* v = (Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) FUN_1420c6b30(v);
        else FUN_1420c6890(v);
    }
}

static inline void CopyScalar(TempValue* dst, const Value* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    ((unsigned long long*)dst->V)[0] = src->Parts[0];
    ((unsigned long long*)dst->V)[1] = src->Parts[1];
}

static inline void CopyVector(Value* dst, const TempValue* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    const TempValue* raw = (const TempValue*)src;
    __m128 pair = _mm_loadu_ps(&raw->V[0]);
    dst->Vec = pair;
}

struct VM {
    char Pad[0xa8];
    bool HandleException;  // +0xa8
};

void FUN_1422c79d0(const int& __formal, VM& vm, const Value& obj, Value& result,
                   unsigned int argc, const Value* argv)
{
    (void)__formal;
    void* base = (void*)obj.Parts[0];
    TempValue t1;
    const Value& u1 = FUN_1420a95a0();
    CopyScalar(&t1, &u1);
    AddRefValue(&u1);

    TempValue t0;
    const Value& u0 = FUN_1420ae1d0();
    CopyScalar(&t0, &u0);
    AddRefValue(&u0);

    Value def_ags[2];
    CopyVector(&def_ags[0], &t0);
    AddRefValue(&t0);

    CopyVector(&def_ags[1], &t1);
    AddRefValue(&t1);

    ReleaseValue(&t0);
    ReleaseValue(&t1);

    const Value* def0p = &def_ags[0];
    const Value* def1p = &def_ags[1];
    const Value* a0 = argc ? argv : def0p;
    const Value* a1 = argc > 1 ? argv + 1 : def1p;

    if (!vm.HandleException) {
        void* target = (void*)((char*)base + (long long)DAT_1465815e8);
        DAT_1465815e0(target, &result, a0, a1);
    }

    ReleaseValue(&def_ags[1]);
    ReleaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c79d0

// @f4 0x1422c7e90
namespace f4m_1422c7e90 {
extern "C" int32_t DAT_146581608;
extern "C" void (*DAT_146581600)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c7e90(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581600(DAT_146581608 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c7e90

// @f4 0x1422c7eb0
namespace f4m_1422c7eb0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_uint : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_uint::*DAT_146581680)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c7eb0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_uint, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_uint* self = static_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    (self->*DAT_146581680)(result, argc, argv);
}
}   // namespace f4m_1422c7eb0

// @f4 0x1422c7ed0
namespace f4m_1422c7ed0 {
extern "C" int32_t DAT_1465816a8;
extern "C" void (*DAT_1465816a0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c7ed0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465816a0(DAT_1465816a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c7ed0
