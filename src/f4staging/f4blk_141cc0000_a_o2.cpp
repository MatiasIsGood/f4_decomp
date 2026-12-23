// src/f4staging/f4blk_141cc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141cca0f0
namespace f4m_141cca0f0 {
struct NiPoint3 {
    float x, y, z;
    float Dot(const NiPoint3& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct NiPlane {
    NiPoint3 normal;
    float constant;

    NiPlane& operator=(const NiPlane& other) {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }
};
NiPlane FUN_141baad10(const NiPoint3&, const NiPoint3&, const NiPoint3&);

struct NiFrustumPlanes {
    enum Plane { Near, Far, Left, Right, Top, Bottom };
    NiPlane planes[6];
    uint32_t activePlanes, basePlaneStates;
    uint8_t padding[8];
    void DisablePlane(Plane index) { activePlanes &= ~(1u << index); }
};
struct BSOcclusionPlane {
    uint8_t shapeState[0x60];
    float halfExtents[2];
    NiFrustumPlanes frustum;
    NiPoint3 cachedVertices[4];
    bool disabledPlanes[4];

    void UpdateFrustum(const NiPoint3& eye);
};
void FUN_141cc9d20(BSOcclusionPlane*);

// src: BSOcclusionPlane RTTI, CommonLibF4 frustum layout and the eye-facing plane construction.
void BSOcclusionPlane::UpdateFrustum(const NiPoint3& eye)
{
    FUN_141cc9d20(this);
    NiPoint3 corner[4];
    memcpy_s(corner, sizeof(corner), cachedVertices, sizeof(cachedVertices));
    frustum.activePlanes = 0x3f;
    NiPlane face = FUN_141baad10(corner[0], corner[1], corner[2]);
    if (face.normal.Dot(eye) - face.constant > 0.0f) {
        frustum.planes[NiFrustumPlanes::Near] = FUN_141baad10(corner[1], corner[0], corner[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = FUN_141baad10(corner[1], corner[0], eye);
        frustum.planes[NiFrustumPlanes::Right] = FUN_141baad10(corner[3], corner[2], eye);
        frustum.planes[NiFrustumPlanes::Top] = FUN_141baad10(corner[0], corner[3], eye);
        frustum.planes[NiFrustumPlanes::Bottom] = FUN_141baad10(corner[2], corner[1], eye);
    } else {
        frustum.planes[NiFrustumPlanes::Near] = FUN_141baad10(corner[0], corner[1], corner[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = FUN_141baad10(corner[0], corner[1], eye);
        frustum.planes[NiFrustumPlanes::Right] = FUN_141baad10(corner[2], corner[3], eye);
        frustum.planes[NiFrustumPlanes::Top] = FUN_141baad10(corner[3], corner[0], eye);
        frustum.planes[NiFrustumPlanes::Bottom] = FUN_141baad10(corner[1], corner[2], eye);
    }

    if (disabledPlanes[0] == true) frustum.DisablePlane(NiFrustumPlanes::Left);
    if (disabledPlanes[1] == true) frustum.DisablePlane(NiFrustumPlanes::Right);
    if (disabledPlanes[2] == true) frustum.DisablePlane(NiFrustumPlanes::Top);
    if (disabledPlanes[3] == true) frustum.DisablePlane(NiFrustumPlanes::Bottom);
}
}   // namespace f4m_141cca0f0

// @f4 0x141cca3b0
namespace f4m_141cca3b0 {
uint64_t FUN_141cca0f0();

uint32_t FUN_141cca3b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141cca0f0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(arg3) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x70);
    *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(arg3 + 0xc) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(arg3 + 0x10) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0x7c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg1 + 0x80);
    *reinterpret_cast<uint32_t*>(arg3 + 0x18) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1 + 0x84);
    *reinterpret_cast<uint32_t*>(arg3 + 0x1c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg1 + 0x88);
    *reinterpret_cast<uint32_t*>(arg3 + 0x20) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x24) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg1 + 0x90);
    *reinterpret_cast<uint32_t*>(arg3 + 0x28) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg1 + 0x94);
    *reinterpret_cast<uint32_t*>(arg3 + 0x2c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg1 + 0x98);
    *reinterpret_cast<uint32_t*>(arg3 + 0x30) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg1 + 0x9c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x34) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x38) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x3c) = value32;
    const uint32_t value34 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x40) = value34;
    const uint32_t value36 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    *reinterpret_cast<uint32_t*>(arg3 + 0x44) = value36;
    const uint32_t value38 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x48) = value38;
    const uint32_t value40 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4c) = value40;
    const uint32_t value42 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x50) = value42;
    const uint32_t value44 = *reinterpret_cast<const uint32_t*>(arg1 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg3 + 0x54) = value44;
    const uint32_t value46 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x58) = value46;
    const uint32_t value48 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x5c) = value48;
    const uint32_t value50 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x60) = value50;
    const uint32_t value52 = *reinterpret_cast<const uint32_t*>(arg1 + 0xcc);
    *reinterpret_cast<uint32_t*>(arg3 + 0x64) = value52;
    const uint32_t value54 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x68) = value54;
    const uint32_t value56 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x6c) = value56;
    return value56;
}
}   // namespace f4m_141cca3b0

// @f4 0x141cca4c0
namespace f4m_141cca4c0 {
struct Object;

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x68];
	Member68_Object k68;
};

void FUN_141cca0f0();

void* FUN_141cca4c0(Object* apThis)
{
	FUN_141cca0f0();
	return &apThis->k68;
}
}   // namespace f4m_141cca4c0

// @f4 0x141cca600
namespace f4m_141cca600 {
extern char DAT_146098c20[];
extern void FUN_141cc9fe0(void* object, char* key, void* source);
extern void FUN_141cbf290(void* table, char* key, void* entry);

// src: reasoned name (builds a key from the source, then registers the object's entry at +0x108 under it)
void FUN_141cca600(char* object, void* source)
{
    char key[0x30];
    FUN_141cc9fe0(object, key, source);
    FUN_141cbf290(DAT_146098c20, key, object + 0x108);
}
}   // namespace f4m_141cca600

// @f4 0x141cca640
namespace f4m_141cca640 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};
struct NiPlane {
    NiPoint3 normal;
    float constant;
    float distance(const NiPoint3 &point) const {
        return normal.x * point.x + normal.y * point.y + normal.z * point.z - constant;
    }
};
struct NiFrustumPlanes {
    NiPlane planes[6];
    unsigned active;
};
struct BSOcclusionPlane {
    void *vtable;
    unsigned referenceCount, flags;
    __m128 center;
    float rotation[3][4];
    unsigned identifier;
    bool cornersDirty;
    void *parent;
    float halfWidth, halfHeight;
    NiFrustumPlanes frustum;
    unsigned planeMask;
    void *portal;
    NiPoint3 corners[4];
    bool clippedEdges[4];
};
extern void FUN_141cc9d20(BSOcclusionPlane *plane);

// src: The BSOcclusionPlane corner cache supplies the four vertices.
bool FUN_141cca640(BSOcclusionPlane *plane, const NiFrustumPlanes &frustum) {
    FUN_141cc9d20(plane);
    NiPoint3 corners[4];
    memcpy_s(corners, sizeof(corners), plane->corners, sizeof(corners));
    const unsigned &active = frustum.active;
    unsigned outside[4];
    outside[0] = outside[1] = outside[2] = outside[3] = 0;
    bool visible = true;
    for (int i = 0; i < 6; ++i) {
        if (active & (1u << i)) {
            bool allOutside = true;
            for (int j = 0; j < 4; ++j) {
                float side = frustum.planes[i].distance(corners[j]);
                if (side >= 0.0f)
                    allOutside = false;
                else
                    outside[j] |= 1u << i;
            }
            if (allOutside)
                visible = false;
        }
    }
    plane->clippedEdges[0] = (outside[0] & outside[1]) != 0;
    plane->clippedEdges[1] = (outside[2] & outside[3]) != 0;
    plane->clippedEdges[2] = (outside[0] & outside[3]) != 0;
    plane->clippedEdges[3] = (outside[1] & outside[2]) != 0;
    return visible;
}
}   // namespace f4m_141cca640

// @f4 0x141cca8a0
namespace f4m_141cca8a0 {
// Point or direction in 3D (NiPoint3).
struct Point3
{
    float x;
    float y;
    float z;
};

// Plane: unit normal and distance from the origin (NiPlane).
struct Plane
{
    Point3 normal;
    float constant;  // 0x0c

    float DistanceTo(const Point3& point) const { return normal.x * point.x + normal.y * point.y + normal.z * point.z - constant; }
    bool IsOnInnerSide(const Point3& point) const { return DistanceTo(point) >= 0.0f; }
};

// Culling frustum: six planes and the mask of the ones in use.
struct CullingFrustum
{
    Plane planes[6];
    uint32_t activePlanes;  // 0x60
};

// Bounded object whose four corner points are kept up to date on demand.
struct CornerBounds
{
    uint8_t headerData[0xd8];
    Point3 corners[4];  // 0xd8

    bool FUN_141cca8a0(const CullingFrustum* frustum);
};

void FUN_141cc9d20(CornerBounds* bounds);

// True when all four corners lie on the inner side of every active plane.
bool CornerBounds::FUN_141cca8a0(const CullingFrustum* frustum)
{
    FUN_141cc9d20(this);
    Point3 points[4];
    memcpy_s(points, sizeof(points), corners, sizeof(points));
    for (int i = 0; i < 6; ++i)
    {
        if (frustum->activePlanes & (1 << i))
        {
            const Plane& plane = frustum->planes[i];
            for (int j = 0; j < 4; ++j)
            {
                if (!plane.IsOnInnerSide(points[j]))
                    return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141cca8a0

// @f4 0x141ccaf40
namespace f4m_141ccaf40 {
struct FUN_141ccaf40_Struct
{
    uint8_t unk000[0x110];
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
};

extern "C" uint32_t FUN_141ccaf40(FUN_141ccaf40_Struct* self)
{
    if (self->unk110 != 0 || self->unk120 != 0) {
        return 2;
    }
    if (self->unk118 != 0 || self->unk128 != 0) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141ccaf40

// @f4 0x141ccaf80
namespace f4m_141ccaf80 {
class BSPortal;

bool FUN_141ccaf80(const BSPortal*)
{
    return true;
}
}   // namespace f4m_141ccaf80

// @f4 0x141ccaf90
namespace f4m_141ccaf90 {
class BSPortal;

bool FUN_141ccaf90(const BSPortal*)
{
    return false;
}
}   // namespace f4m_141ccaf90

// @f4 0x141ccafa0
namespace f4m_141ccafa0 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* FUN_141ccafa0(void* self, uint8_t flags)
{
    *(void**)self = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141ccafa0
