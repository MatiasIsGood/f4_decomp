// src/f4staging/f4blk_141cd0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x141cd9200
namespace f4m_141cd9200 {
extern __declspec(thread) int DAT_146a8c9c0;

extern unsigned char DAT_142c49db8[];

struct GenerationParams
{
    NiPoint3 StartPos;   // +0x0
    NiPoint3 EndPos;     // +0xc
};

extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10d50(void*, void*, int, int);
extern "C" int FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b111f0(void*);
extern "C" void FUN_141b11250(void*);
extern "C" void FUN_141b114b0(void*);
extern "C" void FUN_141cda910(const GenerationParams&, NiPoint3&);
extern "C" void FUN_141cf7a60(void*);
extern "C" void FUN_141cf7ae0(void*, void*, uint32_t);
extern "C" void FUN_141cd94a0(void*, const GenerationParams&, const void*, void*, bool, bool);

struct Functor
{
    void* vtable;      // +0x0
    void* allocator;   // +0x8
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> PointArray;
typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> HeapPointArray;

struct BSBezierCurve
{
    HeapPointArray PointsA;    // +0x0
    HeapPointArray SamplesA;   // +0x18
};

struct TlsGuard
{
    int old;
    TlsGuard(int value) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~TlsGuard() { DAT_146a8c9c0 = old; }
};

void FUN_141cd9200(void* apParent, const GenerationParams& arParams, void* apTextureSet,
                   bool aGeneratePositionData, bool aForceAnimatedSpline)
{
    TlsGuard guard(0x2d);

    if (arParams.StartPos.x == arParams.EndPos.x &&
        arParams.StartPos.y == arParams.EndPos.y &&
        arParams.StartPos.z == arParams.EndPos.z)
    {
        return;
    }

    NiPoint3 midpoint;
    FUN_141cda910(arParams, midpoint);

    BSBezierCurve curve;
    FUN_141cf7a60(&curve);

    PointArray controlPoints;
    controlPoints.heap = 0;
    controlPoints.data = 0;
    controlPoints.capacity = 0;
    FUN_141b10d00(&controlPoints.size);

    Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &controlPoints;
    FUN_141b10d50(&controlPoints.size, &functor, 3, 0xc);

    functor.vtable = DAT_142c49db8;
    functor.allocator = &controlPoints;
    uint32_t index = (uint32_t)FUN_141b10d80(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            *point = arParams.StartPos;
        }
    }

    functor.vtable = DAT_142c49db8;
    functor.allocator = &controlPoints;
    index = (uint32_t)FUN_141b10d80(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            float* __restrict values = &point->x;
            values[0] = midpoint.x;
            values[1] = midpoint.y;
            values[2] = midpoint.z;
        }
    }

    functor.vtable = DAT_142c49db8;
    functor.allocator = &controlPoints;
    index = (uint32_t)FUN_141b10d80(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            *point = arParams.EndPos;
        }
    }

    FUN_141cf7ae0(&curve, &controlPoints, 0x30);
    FUN_141cd94a0(apParent, arParams, &curve, apTextureSet, aGeneratePositionData, aForceAnimatedSpline);

    if (controlPoints.data != 0)
    {
        FUN_141b114b0(&controlPoints);
        controlPoints.size = 0;
    }
    FUN_141b10fc0(&controlPoints.size);

    if (curve.SamplesA.data != 0)
    {
        FUN_141b111f0(&curve.SamplesA);
        curve.SamplesA.size = 0;
    }
    FUN_141b10fc0(&curve.SamplesA.size);
    FUN_141b11250(&curve.SamplesA);

    if (curve.PointsA.data != 0)
    {
        FUN_141b111f0(&curve.PointsA);
        curve.PointsA.size = 0;
    }
    FUN_141b10fc0(&curve.PointsA.size);
    FUN_141b11250(&curve.PointsA);
}
}   // namespace f4m_141cd9200
