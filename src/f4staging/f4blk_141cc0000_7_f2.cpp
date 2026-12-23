// src/f4staging/f4blk_141cc0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141cc7430
namespace f4m_141cc7430 {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: modding community (Gamebryo NiFrustumPlanes: six culling planes and a bit mask of the active ones)
struct NiFrustumPlanes {
    NiPlane planes[6];      // 00
    uint32_t activePlanes;  // 60
};

// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool FUN_141cc2c00(BSMultiBoundSphere* sphere, BSMultiBoundSphere* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundSphere) and RTTI. Equal when the base
// part is equal and the centre and radius match.
bool IsEqual(BSMultiBoundSphere* sphere, BSMultiBoundSphere* other)
{
    bool equal = FUN_141cc2c00(sphere, other);
    if (equal) {
        equal = SamePoint(sphere->center, other->center);
        equal &= sphere->radius == other->radius;
    }
    return equal;
}
}   // namespace f4m_141cc7430

// @f4 0x141cc7580
namespace f4m_141cc7580 {
struct Sphere_141cc7580
{
    float x;      // 0x00
    float y;      // 0x04
    float z;      // 0x08
    float radius; // 0x0C
};

struct Bound_141cc7580
{
    uint32_t FUN_141cc7580(const Sphere_141cc7580& sphere) const;

    uint8_t          unk00[0x18];
    Sphere_141cc7580 sphere; // 0x18
};

// Classifies the sphere against this bound: 0 outside, 1 intersecting, 2 inside.
uint32_t Bound_141cc7580::FUN_141cc7580(const Sphere_141cc7580& other) const
{
    float dx = sphere.x - other.x;
    float dy = sphere.y - other.y;
    float dz = sphere.z - other.z;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    if (distance - (sphere.radius - other.radius) <= 0.0f)
    {
        return 2;
    }
    return distance - (other.radius + sphere.radius) <= 0.0f ? 1 : 0;
}
}   // namespace f4m_141cc7580

// @f4 0x141cc7600
namespace f4m_141cc7600 {
// Reference: saved FO3 multi-bound sphere containment source (read-only).
struct BoundPoint {float x,y,z;BoundPoint(){}BoundPoint(float a,float b,float c):x(a),y(b),z(c){}BoundPoint Subtract(const BoundPoint& b)const{return BoundPoint(x-b.x,y-b.y,z-b.z);}float SquaredLength()const{return x*x+y*y+z*z;}float Length()const{return(float)sqrt(SquaredLength());}};
struct Shape {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual int GetShapeType();unsigned int field8,fieldc,field10,field14;};
struct OBB:Shape {void FUN_141cacc90(BoundPoint*);};
struct AABB:Shape {void FUN_141cabcc0(BoundPoint*);};
struct Bound {virtual void slot0();unsigned int field8,fieldc,field10,field14;Shape* shape;Shape* GetShape()const{return shape;}};
struct Sphere:Shape {BoundPoint center;float radius;int FUN_141cc7600(Bound*);};
int Sphere::FUN_141cc7600(Bound* other){
 int type=other->GetShape()->GetShapeType();
 if(type==2){OBB* box=static_cast<OBB*>(other->GetShape());BoundPoint vertices[8];box->FUN_141cacc90(vertices);float squared=radius*radius;for(int i=0;i<8;++i){BoundPoint diff=center.Subtract(vertices[i]);if(diff.SquaredLength()>squared)return 0;}return 2;}
 else if(type==1){AABB* box=static_cast<AABB*>(other->GetShape());BoundPoint vertices[8];box->FUN_141cabcc0(vertices);float squared=radius*radius;for(int i=0;i<8;++i){BoundPoint diff=center.Subtract(vertices[i]);if(diff.SquaredLength()>squared)return 0;}return 2;}
 else if(type==3){Sphere* sphere=static_cast<Sphere*>(other->GetShape());BoundPoint diff=center.Subtract(sphere->center);float distance=diff.Length();if(distance+sphere->radius-radius<=0.0f)return 2;}
 return 0;
}
}   // namespace f4m_141cc7600

// @f4 0x141cc77a0
namespace f4m_141cc77a0 {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: modding community (Gamebryo NiFrustumPlanes: six culling planes and a bit mask of the active ones)
struct NiFrustumPlanes {
    NiPlane planes[6];      // 00
    uint32_t activePlanes;  // 60
};

// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: RTTI (slot 44 of BSMultiBoundSphere's vtable) and a reasoned name. True unless the sphere lies entirely behind
// one of the active frustum planes.
bool WithinFrustum(BSMultiBoundSphere* sphere, const NiFrustumPlanes& frustum)
{
    NiPoint3 center = sphere->center;
    float radius = sphere->radius;
    for (uint32_t i = 0; i < 6; ++i) {
        if (frustum.activePlanes & (1 << i)) {
            const NiPlane& plane = frustum.planes[i];
            float distance = center.x * plane.normal.x + center.y * plane.normal.y +
                             center.z * plane.normal.z - plane.constant;
            if (distance <= -radius) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141cc77a0

// @f4 0x141cc7840
namespace f4m_141cc7840 {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: modding community (Gamebryo NiFrustumPlanes: six culling planes and a bit mask of the active ones)
struct NiFrustumPlanes {
    NiPlane planes[6];      // 00
    uint32_t activePlanes;  // 60
};

// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: RTTI (slot 45 of BSMultiBoundSphere's vtable) and a reasoned name. True when the whole sphere lies in front of
// every active frustum plane.
bool CompletelyWithinFrustum(BSMultiBoundSphere* sphere, const NiFrustumPlanes& frustum)
{
    NiPoint3 center = sphere->center;
    float radius = sphere->radius;
    for (uint32_t i = 0; i < 6; ++i) {
        if (frustum.activePlanes & (1 << i)) {
            const NiPlane& plane = frustum.planes[i];
            float distance = center.x * plane.normal.x + center.y * plane.normal.y +
                             center.z * plane.normal.z - plane.constant;
            if (distance <= -radius || distance < radius) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141cc7840

// @f4 0x141cc7910
namespace f4m_141cc7910 {
struct Point {
    float x;
    float y;
    float z;
};

struct Sphere {
    uint8_t pad0[0x18];
    float center_x;
    float center_y;
    float center_z;
    float radius;
};

bool FUN_141cc7910(Sphere* sphere, Point* point)
{
    float dx = point->x - sphere->center_x;
    float dy = point->y - sphere->center_y;
    float dz = point->z - sphere->center_z;

    float distance_squared = dx * dx + dy * dy + dz * dz;
    float distance = sqrtf(distance_squared);

    return distance < sphere->radius;
}
}   // namespace f4m_141cc7910
