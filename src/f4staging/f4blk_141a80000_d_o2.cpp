// src/f4staging/f4blk_141a80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8d150
namespace f4m_141a8d150 {
struct hkSurfaceConstraintInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction // src: reasoned; offsets from this function, other field names guessed
{
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
};

struct hkSimplexSolverOutput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

struct hkSupportPlane // src: reasoned; offsets from this function, other field names guessed
{
    int m_index;
    const hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;
};

struct hkSimplexSolverInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
    hkVector4f m_currentVelocity;
    hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};

void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info); // src: PC_PDB_2019 0x141a8c880
// hkSimplexSolverSolve2d (src: PC_PDB_2019 0x141a8cd10); not bound in the shared map
void FUN_141a8cd10(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut);

void hkSimplexSolverSolve3d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkSurfaceConstraintInfo& sci2, hkBool32 allowResort, const hkVector4f& velocityIn, hkVector4f& velocityOut) // src: PC_PDB_2019 0x141a8d150
{
    {
        hkVector4f r[3];
        r[0].setCross(sci1.m_plane, sci2.m_plane);
        r[1].setCross(sci2.m_plane, sci0.m_plane);
        r[2].setCross(sci0.m_plane, sci1.m_plane);

        const hkSimdFloat32 det = sci0.m_plane.dot<3>(r[0]);
        hkSimdFloat32 absDet; absDet.setAbs(det);
        if (!absDet.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            hkVector4f points;
            points.set(sci0.m_velocity.dot<3>(sci0.m_plane), sci1.m_velocity.dot<3>(sci1.m_plane), sci2.m_velocity.dot<3>(sci2.m_plane), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

            hkVector4f newVelocity;
            newVelocity.setMul(r[0], points.getComponent<0>());
            newVelocity.addMul(r[1], points.getComponent<1>());
            newVelocity.addMul(r[2], points.getComponent<2>());

            hkVector4f detVector; detVector.setAll(det);
            newVelocity.div(detVector);

            hkVector4f absVelocity; absVelocity.setAbs(newVelocity);
            if (!info.m_input->m_maxSurfaceVelocity.less(absVelocity).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
            {
                velocityOut = newVelocity;
                return;
            }
        }
    }

    const hkSurfaceConstraintInfo* p0 = &sci0;
    const hkSurfaceConstraintInfo* p1 = &sci1;
    const hkSurfaceConstraintInfo* p2 = &sci2;
    if (allowResort)
    {
        hkSimplexSolverSortInfo(info);
        p0 = info.m_supportPlanes[0].m_constraint;
        p1 = info.m_supportPlanes[1].m_constraint;
        p2 = info.m_supportPlanes[2].m_constraint;
    }

    info.m_output->m_planeInteractions[p0 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p1 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p2 - info.m_input->m_constraints].m_status = 1;

    const int numSupportPlanes = info.m_numSupportPlanes;
    FUN_141a8cd10(info, *p0, *p1, velocityIn, velocityOut);
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        FUN_141a8cd10(info, *p0, *p2, velocityOut, velocityOut);
    }
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        FUN_141a8cd10(info, *p1, *p2, velocityOut, velocityOut);
    }
}
}   // namespace f4m_141a8d150

// @f4 0x141a8d950
namespace f4m_141a8d950 {
uint64_t FUN_141a8d950(void)
{
    return __rdtsc();
}
}   // namespace f4m_141a8d950

// @f4 0x141a8d960
namespace f4m_141a8d960 {
// Cached clock rate, in counter units per second.
extern unsigned __int64 DAT_145b0bbf0;

extern "C" __declspec(dllimport) int QueryPerformanceCounter(__int64* count);
extern "C" __declspec(dllimport) int QueryPerformanceFrequency(__int64* frequency);

namespace hkSystemClock
{
unsigned __int64 getTickCounter();

// The delay loop's accumulator has to be re-read from memory every pass.
struct DelayLoop
{
    volatile int x; // src: reasoned
};

unsigned __int64 getTicksPerSecond()
{
    unsigned __int64 result = DAT_145b0bbf0;
    if ( result == 0 )
    {
        double sum = 0.0;
        for ( __int64 i = 100; i != 0; --i )
        {
            unsigned __int64 before = getTickCounter();
            __int64 qticks;
            QueryPerformanceCounter(&qticks);

            DelayLoop delay;
            delay.x = 1;
            for ( __int64 j = 50000; j != 0; --j )
                delay.x = delay.x * delay.x + delay.x;

            unsigned __int64 after = getTickCounter();
            __int64 qticks2;
            QueryPerformanceCounter(&qticks2);
            QueryPerformanceFrequency((__int64*)&DAT_145b0bbf0);

            sum = sum + (double)(after - before) / (double)(unsigned __int64)(qticks2 - qticks);
        }

        result = (unsigned __int64)(sum * 0.01 * (double)DAT_145b0bbf0);
        DAT_145b0bbf0 = result;
    }
    return result;
}
}
}   // namespace f4m_141a8d960

// @f4 0x141a8dab0
namespace f4m_141a8dab0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_141a8e430(uint64_t, uint64_t);

int64_t FUN_141a8dab0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 != 0) {
    value1 = FUN_141a8e430((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8dab0

// @f4 0x141a8db10
namespace f4m_141a8db10 {
extern int DAT_145b0bbf8;
extern void* DAT_145b0a1a0;
int FUN_1419d0ef0(void*, const char*, void (*)());
void FUN_141a8dab0();

void FUN_141a8db10()
{
    DAT_145b0bbf8 = FUN_1419d0ef0(DAT_145b0a1a0, "ObjectInspection", FUN_141a8dab0);
}
}   // namespace f4m_141a8db10

// @f4 0x141a8db40
namespace f4m_141a8db40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_14383f9c8[];

void* FUN_141a8db40(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = DAT_14383f9c8;
    apArg3->m0 = 5;
    return DAT_14383f9c8;
}
}   // namespace f4m_141a8db40

// @f4 0x141a8dfb0
namespace f4m_141a8dfb0 {
struct Builder_141a8dfb0 {
    void* unk00;             
    uint32_t unk08;          
    uint32_t unk0c;          
};

struct Object_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
};

struct Source_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    Object_141a8dfb0* entries;
    uint32_t count;          
    uint32_t unk3c;          
};

struct Owner_141a8dfb0 {
    uint64_t unk00;          
    uint64_t unk08;          
    Source_141a8dfb0 source; 
};

extern uint8_t DAT_14382a4d0;

void FUN_1416dc6e0(Builder_141a8dfb0* builder);
void FUN_1416dc710(Builder_141a8dfb0* builder, const char* text);
void FUN_1416dc570(Builder_141a8dfb0* builder);
void FUN_141a8e1c0(Owner_141a8dfb0* owner, uint64_t first, uint64_t second, uint32_t flags, Builder_141a8dfb0* builder);

void FUN_141a8dfb0(Source_141a8dfb0* source)
{
    Builder_141a8dfb0 builder = { 0, 0, 0xffffffff };

    for (int32_t i = 0; i < (int32_t)source->count; ++i) {
        FUN_1416dc6e0(&builder);
        const Object_141a8dfb0& entry = source->entries[i];
        FUN_141a8e1c0((Owner_141a8dfb0*)((char*)source - 0x10), entry.unk00, entry.unk08, 0, &builder);
    }

    FUN_1416dc710(&builder, reinterpret_cast<char*>(&DAT_14382a4d0));
    FUN_1416dc570(&builder);
}
}   // namespace f4m_141a8dfb0
