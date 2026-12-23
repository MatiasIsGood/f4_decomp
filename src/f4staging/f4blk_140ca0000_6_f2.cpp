// src/f4staging/f4blk_140ca0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140ca67a0
namespace f4m_140ca67a0 {
// src: PC_PDB_2019 0x140ca67a0

class NiMatrix3 {
public:
    float m[3][4];
};

class Actor {
public:
    static NiMatrix3& GetActorOrientation(NiPoint3 const& arRotation, NiMatrix3& arMatrix);
};

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int uiAxis);
};

namespace ActorUtils {

void ApplyActorRotation(NiPoint3 const& arActorRotation, NiPoint3& arVector)
{
    if (arActorRotation.x == 0.0f && arActorRotation.y == 0.0f)
    {
        return BSUtilities::RotateVector(arVector, -arActorRotation.z, 2u);
    }
    else
    {
        NiMatrix3 actorOrientation;
        NiMatrix3& mat = Actor::GetActorOrientation(arActorRotation, actorOrientation);
        // Declaration order y,x,z reproduces the original's xmm register assignment.
        float y = arVector.y, x = arVector.x, z = arVector.z;
        float xr = x * mat.m[0][0] + y * mat.m[1][0] + z * mat.m[2][0];
        float yr = x * mat.m[0][1] + y * mat.m[1][1] + z * mat.m[2][1];
        float zr = x * mat.m[0][2] + y * mat.m[1][2] + z * mat.m[2][2];
        arVector.z = zr; arVector.x = xr; arVector.y = yr;
    }
}

} // namespace ActorUtils
}   // namespace f4m_140ca67a0

// @f4 0x140ca6870
namespace f4m_140ca6870 {
// src: FNV inverse matrix vector-transform reference; target zero-X/Y shortcut, matrix conversion/inversion helpers, padded rows and failure-zero behavior recovered from FO4.
struct Point;struct Row{float x,y,z,w;};struct Matrix{union{Row rows[3];__m128 simd[3];};bool FUN_140244840(Matrix*);};struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point operator*(const Matrix& m)const{return Point(x*m.rows[0].x+y*m.rows[1].x+z*m.rows[2].x,x*m.rows[0].y+y*m.rows[1].y+z*m.rows[2].y,x*m.rows[0].z+y*m.rows[1].z+z*m.rows[2].z);}Matrix* FUN_140d70800(Matrix*);void FUN_141c94530(float,unsigned);};
void FUN_140ca6870(Point* axis,Point* vector){if(axis->x==0.f&&axis->y==0.f){vector->FUN_141c94530(axis->z,2);return;}else{Matrix matrix,inverse;if(!axis->FUN_140d70800(&matrix)->FUN_140244840(&inverse)){inverse.simd[0]=_mm_setzero_ps();inverse.simd[1]=_mm_setzero_ps();inverse.simd[2]=_mm_setzero_ps();}*vector=*vector*inverse;}}
}   // namespace f4m_140ca6870

// @f4 0x140ca6970
namespace f4m_140ca6970 {
extern "C" void FUN_1410b78e0(float a, float b, void* out, void* self);
extern "C" float FUN_141b8f780(void* self);
extern "C" float DAT_145c08fd8;
extern "C" float DAT_145c08fdc;

struct Cls_140ca6970 {
    float x;
    float y;
    float z;
};

extern "C" float FUN_140ca6970(Cls_140ca6970* self, Cls_140ca6970* other)
{
    if (self->x == 0.0f && self->y == 0.0f) {
        return self->z + other->x;
    }
    if (other->x == DAT_145c08fd8 && DAT_145c08fdc == other->y) {
        return self->z;
    }
    float tmp[4];
    FUN_1410b78e0(other->x, other->y, self, tmp);
    return FUN_141b8f780(tmp);
}
}   // namespace f4m_140ca6970

// @f4 0x140ca69e0
namespace f4m_140ca69e0 {
struct Vec2 {
    float x;
    float y;
};

struct AngleScratch {
    float a;
    float b;
    float c;
};

extern float DAT_145c08fd8;
extern float DAT_145c08fdc;
extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float DAT_143788b74;
extern void FUN_1410b78e0(float x, float y, Vec2* v, AngleScratch* out);

float FUN_140ca69e0(Vec2* a, Vec2* b)
{
    if (a->x == 0.0f && a->y == 0.0f)
        return a->x + b->y;

    if (b->x == DAT_145c08fd8 && DAT_145c08fdc == b->y)
        return a->x;

    AngleScratch scratch;
    FUN_1410b78e0(b->x, b->y, a, &scratch);
    float t = scratch.c;

    float result;
    if (t > DAT_142c4b1f0) {
        if (t < DAT_142c48d60)
            result = asinf(t);
        else
            result = DAT_143788b74;
    } else {
        result = -DAT_143788b74;
    }
    return -result;
}
}   // namespace f4m_140ca69e0

// @f4 0x140ca6f90
namespace f4m_140ca6f90 {
struct Handler_140ca6f90
{
    virtual void vf0();
    virtual float vf1(void* p);
};

struct Aggressor_140ca6f90
{
    char pad[0x58];
    Handler_140ca6f90 handler;
};

struct Target_140ca6f90
{
    uint8_t pad0[0x2d0];
    uint32_t flags;
};

struct Holder_140ca6f90
{
    uint8_t pad0[0x418];
    void* value;
};

extern Target_140ca6f90* DAT_1459d6fd0;
int FUN_140da37c0();
void* FUN_14006b1f0();

bool FUN_140ca6f90(Aggressor_140ca6f90& arAggressor, Target_140ca6f90 const& arTarget, bool& arAttack)
{
    bool result = FUN_140da37c0() == 3;
    arAttack = result;
    if (result)
    {
        if (&arTarget == DAT_1459d6fd0 || ((uint8_t)(arTarget.flags >> 0x1a) & 1))
        {
            void* holder = FUN_14006b1f0();
            void* vtable = *(void**)((char*)&arAggressor + 0x58);
            void* self = (char*)&arAggressor + 0x58;
            void* value = ((Holder_140ca6f90*)holder)->value;
            float f = ((float(__fastcall*)(void*, void*))(*(void**)((char*)vtable + 8)))(self, value);
            if (f != 0.0f)
                arAttack = false;
        }
    }
    return result;
}
}   // namespace f4m_140ca6f90
