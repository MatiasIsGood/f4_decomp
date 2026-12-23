// src/f4staging/f4blk_1422c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c40c0
namespace f4m_1422c40c0 {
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
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*DAT_1465818e0)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c40c0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_String, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    (self->*DAT_1465818e0)(result, argc, argv);
}
}   // namespace f4m_1422c40c0

// @f4 0x1422c40e0
namespace f4m_1422c40e0 {
extern "C" int32_t DAT_146581968;
extern "C" void (*DAT_146581960)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c40e0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581960(DAT_146581968 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c40e0

// @f4 0x1422c4100
namespace f4m_1422c4100 {
extern "C" int32_t DAT_146581988;
extern "C" void (*DAT_146581980)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c4100(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581980(DAT_146581988 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c4100

// @f4 0x1422c46b0
namespace f4m_1422c46b0 {
extern "C" int32_t DAT_146581908;
extern "C" void (*DAT_146581900)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c46b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581900(DAT_146581908 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c46b0

// @f4 0x1422c46d0
namespace f4m_1422c46d0 {
extern "C" int32_t DAT_146581918;
extern "C" void (*DAT_146581910)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c46d0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581910(DAT_146581918 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c46d0
