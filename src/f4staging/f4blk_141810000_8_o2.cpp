// src/f4staging/f4blk_141810000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141818be0
namespace f4m_141818be0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    uint8_t pad8[0x1e6];
    unsigned char m1ee; // +0x1ee
};

void FUN_14181df70(void*, float, unsigned char);

void FUN_141818be0(Object* apArg1, float apArg2, unsigned char apArg3, Tag)
{
    if (apArg3 != 0)
    {
        apArg1->m10->m1ee = 0;
    }
    apArg1->m10->m4 = apArg2;
    FUN_14181df70(apArg1->m10, apArg2, apArg3);
}
}   // namespace f4m_141818be0

// @f4 0x141818c40
namespace f4m_141818c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14181ed40(void*, void*);

void* FUN_141818c40(Object* apArg1, void* apArg2)
{
    FUN_14181ed40(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141818c40

// @f4 0x141818c70
namespace f4m_141818c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* FUN_141818c70(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m10->m1ec;
    return apArg2;
}
}   // namespace f4m_141818c70

// @f4 0x141818c90
namespace f4m_141818c90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
    unsigned char m1ed; // +0x1ed
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* FUN_141818c90(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m10->m1ec != 0)
    {
        if (apArg1->m10->m1ed == 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141818c90

// @f4 0x141818d90
namespace f4m_141818d90 {
struct Holder_141818d90 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

bool FUN_14182bb30(void* inner, void* arg, bool flag, float value);

bool* FUN_141818d90(Holder_141818d90* holder, bool* result, void* arg, bool flag, float value)
{
    bool r = FUN_14182bb30(holder->inner, arg, flag != 0, value);
    *result = r;
    return result;
}
}   // namespace f4m_141818d90

// @f4 0x141818dd0
namespace f4m_141818dd0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkVector4f { public: __m128 m_quad; };

class hkgpConvexHullImpl
{
public:
    bool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
};

class hkReferencedObject { public: virtual ~hkReferencedObject(); int m_a; int m_b; };

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
    hkgpConvexHullImpl* m_data;
};

// src: PC_PDB_2019 0x141818dd0
hkBool hkgpConvexHull::clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const
{
    return m_data->clipLine(a, b, t0, t1, epsilon);
}
}   // namespace f4m_141818dd0

// @f4 0x141818f50
namespace f4m_141818f50 {
// FUN_141818f50: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141818f50(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141818f50

// @f4 0x141818f60
namespace f4m_141818f60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1e0];
    int m1e0; // +0x1e0
};


int FUN_141818f60(Object* apArg1)
{
    return apArg1->m10->m1e0;
}
}   // namespace f4m_141818f60
