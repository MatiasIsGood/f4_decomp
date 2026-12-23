// src/f4staging/f4blk_141500000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14150e5d0
namespace f4m_14150e5d0 {
// src: RTTI hkcdGsk_Vector4ShapeInterface
extern void* DAT_142dbd410[];

// src: RTTI hkcdGsk_Vector4ShapeInterface
struct ShapeInterface {
    void** vtable;
    ShapeInterface() { vtable = DAT_142dbd410; }
};

// A vertex list.  src: reasoned name
struct Shape {
    const void* vertices;
    int32_t count;
};

// src: reasoned name
struct Result {
    char unknown000[0xb8];
};

// src: reasoned name
struct Output {
    char unknown000[0x10];
    char normal[0x10];
};

void FUN_141513ce0(Result* result, ShapeInterface* shape, Shape* a, Shape* b, void* transform,
                   void* cache, Output* output, void* normal);

// Runs GSK between two vertex lists.  src: reasoned name
void FUN_14150e5d0(const void* verticesA, int32_t countA, const void* verticesB, int32_t countB,
                   void* transform, void* cache, Output* output)
{
    ShapeInterface shape;
    Shape a = { verticesA, countA };
    Shape b = { verticesB, countB };
    Result result;
    FUN_141513ce0(&result, &shape, &a, &b, transform, cache, output, output->normal);
}
}   // namespace f4m_14150e5d0

// @f4 0x14150e650
namespace f4m_14150e650 {
struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14150eb00(void*, void*, void*, Object*);

void FUN_14150e650(void* apArg1, int apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = apArg2;
    FUN_14150eb00(&tmp, apArg3, &apArg4->m10, apArg4);
}
}   // namespace f4m_14150e650

// @f4 0x14150eb00
namespace f4m_14150eb00 {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct hkcdVertex { unsigned char m_pad[16]; };
struct hkTransformf { unsigned char m_pad[64]; };
struct hkPadSpuInt { int m_value; unsigned char m_pad[12]; };

namespace hkcdGsk {
struct LinearCastInput { unsigned char m_pad[112]; };
struct RayCastInput : LinearCastInput { };
}

struct hkcdGsk_Vector4Shape {
    const hkcdVertex* m_vertices;
    int m_numVertices;
};

class hkcdGskBase {
public:
    hkVector4f m_checkTriangleDots;
    hkPadSpuInt m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;

    template <typename SHAPE>
    struct RayCastShapeInterface {
        virtual void getSupportingVertices(const void*, const hkVector4f&, const hkVector4f&, const hkTransformf&, unsigned int*, hkcdVertex*, void*, void*) const;
        int m_x;
        unsigned char m_y;
    };

    template <typename SHAPE>
    static bool castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);
};

template <typename IFACE>
class hkcdGskImpl : public hkcdGskBase {
public:
    template <typename I>
    bool linearCast(const I* iface, const void* shapeA, const void* shapeB,
                    const hkcdGsk::LinearCastInput& input,
                    I* __restrict outIface,
                    hkSimdFloat32& fraction, hkVector4f& normal);
};

// src: PC_PDB_2019 0x14150eb00
template <typename SHAPE>
bool hkcdGskBase::castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input,
                          hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
    typedef RayCastShapeInterface<SHAPE> Interface;
    hkcdGskImpl<Interface> gsk;
    Interface iface;
    iface.m_x = 0;
    iface.m_y = 0x41;

    bool hit = gsk.linearCast<Interface>(&iface, shape, 0, input, &iface, fractionInOut, normalOut);
    return hit && (_mm_ucomineq_ss(fractionInOut.m_real, _mm_setzero_ps()) != 0);
}

template bool hkcdGskBase::castRay<hkcdGsk_Vector4Shape>(const hkcdGsk_Vector4Shape*, const hkcdGsk::RayCastInput&, hkSimdFloat32&, hkVector4f&);
}   // namespace f4m_14150eb00
