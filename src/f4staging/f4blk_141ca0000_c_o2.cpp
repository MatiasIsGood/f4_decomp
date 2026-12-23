// src/f4staging/f4blk_141ca0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141cac0d0
namespace f4m_141cac0d0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
};


class NiObject : public NiRefObject
{
};

class BSMultiBoundShape : public NiObject
{
public:
    uint32_t kCullResult;    // BSMultiBoundShape::BSMBCullResult
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PC_PDB_2019 0x141cac0d0
bool BSMultiBoundAABB::WithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    const float hiX = Center.x + HalfExtents.x;
    const float loX = Center.x - HalfExtents.x;
    const float hiY = Center.y + HalfExtents.y;
    const float loY = Center.y - HalfExtents.y;
    const float hiZ = Center.z + HalfExtents.z;
    const float loZ = Center.z - HalfExtents.z;
    NiPoint3 kboxpoints[8];
    kboxpoints[0].x = hiX;
    kboxpoints[0].y = hiY;
    kboxpoints[0].z = hiZ;
    kboxpoints[1].x = hiX;
    kboxpoints[1].y = hiY;
    kboxpoints[1].z = loZ;
    kboxpoints[2].x = hiX;
    kboxpoints[2].y = loY;
    kboxpoints[2].z = hiZ;
    kboxpoints[3].x = hiX;
    kboxpoints[3].y = loY;
    kboxpoints[3].z = loZ;
    kboxpoints[4].x = loX;
    kboxpoints[4].y = hiY;
    kboxpoints[4].z = hiZ;
    kboxpoints[5].x = loX;
    kboxpoints[5].y = hiY;
    kboxpoints[5].z = loZ;
    kboxpoints[6].x = loX;
    kboxpoints[6].y = loY;
    kboxpoints[6].z = hiZ;
    kboxpoints[7].x = loX;
    kboxpoints[7].y = loY;
    kboxpoints[7].z = loZ;

    bool inside = true;
    int step = 1;
    unsigned int mask = 1;
    int first = 0;
    unsigned int heightBits;
    memcpy(&heightBits, &HalfExtents.z, sizeof(heightBits));
    if (heightBits == 0) {
        step = 2;
        first = 1;
    }

    for (int i = 0; i < 6 && inside; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool allBehind = true;
            for (int j = first; j < 8 && allBehind; j += step) {
                const NiPoint3& point = kboxpoints[j];
                const NiPlane& plane = aPlanes.m_akCullingPlanes[i];
                const NiPoint3& normal = plane.m_kNormal;
                const float distance = point.x * normal.x + point.y * normal.y + point.z * normal.z - plane.m_fConstant;
                const int side = !(distance >= 0.0f) ? 2 : (distance > 0.0f ? 1 : 0);
                allBehind = side == 2;
            }
            inside = !allBehind;
        }
    }
    return inside;
}
}   // namespace f4m_141cac0d0

// @f4 0x141cac2a0
namespace f4m_141cac2a0 {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
}

class NiObject : public NiRefObject {};

class BSMultiBoundShape : public NiObject {
public:
  enum BSMBCullResult {};
  BSMBCullResult kCullResult;
};

extern const __m128 DAT_142e2eb30;
extern const __m128 DAT_142e2eb40;
extern const __m128 DAT_142e2eb50;
extern const __m128 DAT_142c66b00;

class __declspec(align(16)) BSMultiBoundAABB : public BSMultiBoundShape {
public:
  __declspec(align(16)) NiPoint3A Center;
  NiPoint3A HalfExtents;
  bool WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const;
};

static inline __m128 Load3(const NiPoint3 &p) {
  __m128 x = _mm_load_ss(&p.x);
  __m128 y = _mm_load_ss(&p.y);
  __m128 z = _mm_load_ss(&p.z);
  return _mm_movelh_ps(_mm_unpacklo_ps(x, y), z);
}

struct PlaneIterator {
  const DirectX::XMFLOAT4A* planes;
  unsigned index;
  __m128 Get() const { return _mm_load_ps(&planes[index].x); }
  void Advance() { ++index; }
};

// src: PC_PDB_2019 0x141cac2a0
bool BSMultiBoundAABB::WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const {
  __m128 xCorners[2];
  __m128 selection[2];
  __m128 extentLane[3];
  __m128 centerLane[3];
  __m128 zero = _mm_setzero_ps();
  __m128 extents = Load3(HalfExtents);
  __m128 center = Load3(Center);
  __m128 flat = _mm_cmpeq_ps(extents, zero);

  extentLane[2] = _mm_shuffle_ps(extents, extents, 0xaa);
  extentLane[1] = _mm_shuffle_ps(extents, extents, 0x55);
  extentLane[0] = _mm_shuffle_ps(extents, extents, 0);
  __m128 yDelta = _mm_mul_ps(extentLane[1], DAT_142e2eb50);
  __m128 zDelta = _mm_mul_ps(extentLane[2], DAT_142e2eb40);

  centerLane[2] = _mm_shuffle_ps(center, center, 0xaa);
  centerLane[1] = _mm_shuffle_ps(center, center, 0x55);
  centerLane[0] = _mm_shuffle_ps(center, center, 0);
  __m128 yCorners = _mm_add_ps(yDelta, centerLane[1]);
  __m128 zCorners = _mm_add_ps(zDelta, centerLane[2]);
  xCorners[0] = _mm_add_ps(centerLane[0], extentLane[0]);
  xCorners[1] = _mm_sub_ps(centerLane[0], extentLane[0]);

  // Apply the corner mask only when the Z half-extent is zero.
  selection[0] = _mm_and_ps(_mm_shuffle_ps(flat, flat, 0xaa), DAT_142e2eb30);
  selection[1] = _mm_and_ps(selection[0], DAT_142c66b00);

  PlaneIterator it = {apPlanes, 0};
  for (; it.index < 6; it.Advance()) {
    __m128 plane = it.Get();
    __m128 pz = _mm_shuffle_ps(plane, plane, 0xaa);
    __m128 pw = _mm_shuffle_ps(plane, plane, 0xff);
    __m128 px = _mm_shuffle_ps(plane, plane, 0);
    __m128 py = _mm_shuffle_ps(plane, plane, 0x55);

    __m128 yz = _mm_add_ps(zero, _mm_mul_ps(zCorners, pz));
    yz = _mm_add_ps(yz, _mm_mul_ps(yCorners, py));
    __m128 hi = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[0]), yz), pw);
    hi = _mm_or_ps(_mm_andnot_ps(selection[0], hi), selection[1]);
    __m128 lo = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[1]), yz), pw);
    lo = _mm_or_ps(_mm_andnot_ps(selection[0], lo), selection[1]);
    if (_mm_movemask_ps(_mm_cmplt_ps(hi, zero)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(lo, zero)) == 0xf)
      return false;
  }
  return true;
}
}   // namespace f4m_141cac2a0

// @f4 0x141cac500
namespace f4m_141cac500 {
struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint8_t unknown02c[4];
    __m128 vector030;
};

struct Result
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    float unknown00c;
};

extern __m128 DAT_142c4a520;

void FUN_141cac500(Object* object, Result* result)
{
    __m128 sum = object->vector030;
    sum = _mm_mul_ps(sum, sum);
    __m128 scratch = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, scratch);
    scratch = _mm_shuffle_ps(scratch, scratch, 0x55);
    sum = _mm_add_ss(sum, scratch);
    sum = _mm_shuffle_ps(sum, sum, 0);
    scratch = _mm_sqrt_ps(sum);
    __m128 mask = _mm_load_ps((const float*)&DAT_142c4a520);
    result->unknown000 = object->unknown020;
    result->unknown004 = object->unknown024;
    result->unknown008 = object->unknown028;
    _mm_store_ss(&result->unknown00c, _mm_and_ps(_mm_cmpneq_ps(mask, scratch), scratch));
}
}   // namespace f4m_141cac500

// @f4 0x141cac900
namespace f4m_141cac900 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141cabc10(unsigned __int64);

void FUN_141cac900()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x40, 0x10, true);
	if (r1)
	{
	FUN_141cabc10(r1);
	return;
	}
}
}   // namespace f4m_141cac900

// @f4 0x141cac980
namespace f4m_141cac980 {
__m128 FUN_141cac980(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    __m128 vectorValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = value61;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = value151;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg4)) * 4));
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg5)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = value251;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = value321;
    const __m128 value431 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value431;
}
}   // namespace f4m_141cac980

// @f4 0x141cac9c0
namespace f4m_141cac9c0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c5b1d8[];
void FUN_141b0f450(void*, void*);
void FUN_141cabc10(Result1*);
void FUN_141caca50(unsigned __int64, Result1*, unsigned __int64);

Result1* FUN_141cac9c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x70, 0x10, true));
	Result1* v0;
	if (r1)
	{
	FUN_141cabc10(r1);
	r1->pVtable = DAT_142c5b1d8;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	FUN_141caca50(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141cac9c0

// @f4 0x141caca50
namespace f4m_141caca50 {
struct WeightedVector {
    uint32_t mode;
    float x;
    float y;
    float z;
};

struct ShapeBase {
    uint8_t unk00[0x40];
};

struct WeightedShape : ShapeBase {
    WeightedVector first;
    WeightedVector second;
    WeightedVector third;
};

inline void CopyVector(WeightedVector* destination, const WeightedVector* source) {
    uint32_t mode = source->mode;
    float x = source->x;
    float y = source->y;
    float z = source->z;
    destination->mode = mode;
    destination->x = x;
    destination->y = y;
    destination->z = z;
}

void FUN_141caba20(const WeightedShape* source, WeightedShape* destination);

// Copies the shape into destination: the base part first, then the three weighted vectors.
void FUN_141caca50(const WeightedShape* source, WeightedShape* destination) {
    FUN_141caba20(source, destination);
    uint32_t mode = source->first.mode;
    float z = source->first.z;
    float y = source->first.y;
    float x = source->first.x;
    destination->first.mode = mode;
    destination->first.x = x;
    destination->first.y = y;
    destination->first.z = z;
    CopyVector(&destination->second, &source->second);
    CopyVector(&destination->third, &source->third);
}
}   // namespace f4m_141caca50

// @f4 0x141cacaf0
namespace f4m_141cacaf0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void FUN_141cacaf0(Arg* arg);
};

void FUN_141caba70(Owner* owner, Arg* arg);
void FUN_141b92b00(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141cacaf0(Arg* arg)
{
    FUN_141caba70(this, arg);
    FUN_141b92b00(&member, arg);
}
}   // namespace f4m_141cacaf0

// @f4 0x141cacb30
namespace f4m_141cacb30 {
void FUN_141cabab0();

void FUN_141cacb30(void)
{
    FUN_141cabab0();
    return;
}
}   // namespace f4m_141cacb30

// @f4 0x141cacb40
namespace f4m_141cacb40 {
unsigned char FUN_141cabac0();

bool FUN_141cacb40()
{
    unsigned char result = FUN_141cabac0();
    return result != 0;
}
}   // namespace f4m_141cacb40

// @f4 0x141cacb60
namespace f4m_141cacb60 {
// Writes an oriented multi-bound: its axis-aligned data, then its rotation.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiMatrix3.h (three rows of four floats).
class NiMatrix3
{
public:
    void FUN_141b92bf0(NiStream& stream);   // writes the matrix

    float entry[3][4];
};

// src: RTTI (BSMultiBoundAABB)
class BSMultiBoundAABB
{
public:
    void FUN_141cabae0(NiStream& stream);   // BSMultiBoundAABB::SaveBinary, the base class's own

    unsigned char unknown000[0x40];
};

// src: RTTI (BSMultiBoundOBB); the field as the NIF format names it (NifTools nif.xml).
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    void FUN_141cacb60(NiStream& stream);

    NiMatrix3 rotation;
};

void BSMultiBoundOBB::FUN_141cacb60(NiStream& stream)
{
    BSMultiBoundAABB::FUN_141cabae0(stream);
    rotation.FUN_141b92bf0(stream);
}
}   // namespace f4m_141cacb60

// @f4 0x141cacba0
namespace f4m_141cacba0 {
// Compares this oriented multi-bound box with another object: equal as boxes (the base class's test) and with equal
// rotations (FUN_1401e48b0).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiMatrix3.h (three rows of four floats)
class NiMatrix3
{
public:
    bool FUN_1401e48b0(const NiMatrix3& other) const;   // whether the two matrices are equal

    float entry[3][4];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
};

// src: RTTI (BSMultiBoundAABB; NiObject's line first)
class BSMultiBoundAABB : public NiObject
{
public:
    bool FUN_141cabb20(NiObject* object);   // BSMultiBoundAABB::IsEqual (src: CommonLibF4 NiObject.h, slot 1F)

    unsigned char unknown008[0x38];
};

// src: RTTI (BSMultiBoundOBB; BSMultiBoundAABB first); the field as the NIF format names it (NifTools nif.xml)
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    bool IsEqual(NiObject* object);   // src: CommonLibF4 NiObject.h (NiObject slot 1F; vtable from the f4decomp symbol map)

    NiMatrix3 rotation;   // 40
};

bool BSMultiBoundOBB::IsEqual(NiObject* object)
{
    bool equal = FUN_141cabb20(object);
    if (equal)
        equal = rotation.FUN_1401e48b0(static_cast<BSMultiBoundOBB*>(object)->rotation);
    return equal;
}
}   // namespace f4m_141cacba0

// @f4 0x141cacbe0
namespace f4m_141cacbe0 {
struct MemoryManager;
struct OrientedMultiBound {
    const void* const* dispatch;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c5b1d8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141cabc10(OrientedMultiBound* bound);

OrientedMultiBound* FUN_141cacbe0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    auto* bound = static_cast<OrientedMultiBound*>(FUN_141b0efd0(&DAT_1438cc980, 0x70, 16, true));
    if (bound) {
        FUN_141cabc10(bound);
        bound->dispatch = DAT_142c5b1d8;
        return bound;
    }
    return nullptr;
}
}   // namespace f4m_141cacbe0

// @f4 0x141cacc50
namespace f4m_141cacc50 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141cabc10(ConstructedObject* object);

extern const char DAT_142c5b1d8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141cacc50(ConstructedObject* object)
{
    FUN_141cabc10(object);
    object->vtable = &DAT_142c5b1d8;
    return object;
}
}   // namespace f4m_141cacc50

// @f4 0x141cacc80
namespace f4m_141cacc80 {
class BSMultiBoundOBB;

unsigned int FUN_141cacc80(const BSMultiBoundOBB*)
{
    return 0x2u;
}
}   // namespace f4m_141cacc80

// @f4 0x141cacc90
namespace f4m_141cacc90 {
struct BoxCorner {
  float x, y, z;
  BoxCorner &operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
    return *this;
  }
  BoxCorner(const BoxCorner &p) : x(p.x), y(p.y), z(p.z) {}
  void operator+=(const BoxCorner &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
  void operator-=(const BoxCorner &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
  }
  BoxCorner(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  BoxCorner &operator=(const BoxCorner &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct BoxVector {
  BoxCorner value;
  float w;
};
struct BSMultiBoundOBB {
  unsigned char baseObject[0x20];
  BoxVector center;
  BoxVector halfExtents;
  BoxVector axes[3];
};

// src: reasoned from the eight corners and RTTI-identified BSMultiBoundOBB
// callers
void GetOrientedBoxCorners(const BSMultiBoundOBB &box, BoxCorner *corners) {
  BoxCorner xAxis =
      BoxCorner(box.axes[0].value.x, box.axes[0].value.y, box.axes[0].value.z);
  xAxis *= box.halfExtents.value.x;
  BoxCorner yAxis =
      BoxCorner(box.axes[1].value.x, box.axes[1].value.y, box.axes[1].value.z);
  yAxis *= box.halfExtents.value.y;
  BoxCorner zAxis =
      BoxCorner(box.axes[2].value.x, box.axes[2].value.y, box.axes[2].value.z);
  zAxis *= box.halfExtents.value.z;
  BoxCorner positive = box.center.value;
  positive += xAxis;
  BoxCorner negative = box.center.value;
  negative -= xAxis;
  BoxCorner sum = zAxis;
  sum += yAxis;
  BoxCorner difference = yAxis;
  difference -= zAxis;
  corners[0] = positive;
  corners[0] += sum;
  corners[1] = positive;
  corners[1] += difference;
  corners[2] = positive;
  corners[2] -= difference;
  corners[3] = positive;
  corners[3] -= sum;
  corners[4] = negative;
  corners[4] += sum;
  corners[5] = negative;
  corners[5] += difference;
  corners[6] = negative;
  corners[6] -= difference;
  corners[7] = negative;
  corners[7] -= sum;
}
}   // namespace f4m_141cacc90
