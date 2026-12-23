// src/f4staging/f4blk_141960000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14196c370
namespace f4m_14196c370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_1417c39f0(void*, int, void*);

void* FUN_14196c370(Object* apArg1, void* apArg2)
{
    FUN_1417c39f0(apArg1->m8, apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_14196c370

// @f4 0x14196c3a0
namespace f4m_14196c3a0 {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

namespace hkAabbUtil { void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut); }

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };

namespace hkgpMesh {
struct IConvexOverlap {
    struct IConvexShape {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual hkAabb getBoundingBox() const = 0;
    };
};

struct TriangleShape : public IConvexOverlap::IConvexShape {
    virtual hkAabb getBoundingBox() const;
    Triangle* m_triangle;
};

// src: PC_PDB_2019 0x14196c3a0
hkAabb TriangleShape::getBoundingBox() const
{
    hkVector4f x[3];
    x[0] = m_triangle->v0->pos;
    x[1] = m_triangle->v1->pos;
    x[2] = m_triangle->v2->pos;
    hkAabb aabb;
    hkAabbUtil::calcAabb(x, 3, aabb);
    return aabb;
}
}
}   // namespace f4m_14196c3a0

// @f4 0x14196c540
namespace f4m_14196c540 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141806490(void*, void*, void*, void*);

void* FUN_14196c540(void* apArg1, Object* apArg2)
{
    FUN_141806490(apArg1, &apArg2->m10->m20, &apArg2->m18->m20, &apArg2->m20->m20);
    return apArg1;
}
}   // namespace f4m_14196c540
