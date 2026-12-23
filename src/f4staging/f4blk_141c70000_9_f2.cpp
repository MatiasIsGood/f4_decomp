// src/f4staging/f4blk_141c70000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c790b0
namespace f4m_141c790b0 {
// NiPSysSpawnModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the spawn counts, ratios, speed and direction chaos values are the same.

struct NiPSysSpawnModifier
{
	char pad00[0x30];
	uint16_t field30;  // +0x30
	char pad32[0x2];
	float field34;  // +0x34
	uint16_t field38;  // +0x38
	uint16_t field3A;  // +0x3A
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
};

bool FUN_141c64ff0(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other);

bool FUN_141c790b0(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other)
{
	return FUN_141c64ff0(self, other) && other->field30 == self->field30
		&& other->field34 == self->field34
		&& other->field38 == self->field38
		&& other->field3A == self->field3A
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48;
}
}   // namespace f4m_141c790b0

// @f4 0x141c792d0
namespace f4m_141c792d0 {
extern "C" float DAT_143848f0c; // NiParticles::fGlobalEmissionScaleS  // src: PDB 1.10.155
extern "C" float FUN_141b12ec0(); // BSRandom::Float0To1  // src: PDB 1.10.155

struct ModelData
{
    char pad[0x90];
    void* m_pObject;
};

struct OldPSystem
{
    char pad[0x160];
    ModelData* m_spModelData;
};

struct SpawnEntry
{
    char pad[0x18];
    unsigned short m_usGeneration;
    char pad2[0x6];
};

struct NiPSysSpawnModifier
{
    char pad[0x30];
    unsigned short m_usNumSpawnGenerations; // src: PDB 1.10.155
    float m_fPercentageSpawned;            // src: PDB 1.10.155

    void SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem);
};

// NiPSysSpawnModifier::SpawnParticles  // src: PDB 1.10.155
void NiPSysSpawnModifier::SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem)
{
    OldPSystem* system = pkOldPSystem;
    unsigned short index = usOldIndex;
    void* modelDataPtr = system->m_spModelData;
    unsigned short numGenerations = m_usNumSpawnGenerations;
    SpawnEntry* entries = (SpawnEntry*)((ModelData*)modelDataPtr)->m_pObject;

    if (entries[index].m_usGeneration < numGenerations)
    {
        float randomValue = FUN_141b12ec0();
        if (randomValue <= DAT_143848f0c * m_fPercentageSpawned)
            FUN_141b12ec0();
    }
}
}   // namespace f4m_141c792d0

// @f4 0x141c795e0
namespace f4m_141c795e0 {
extern "C" bool FUN_141c7f6d0(void* a, void* b);

struct Obj_141c795e0 {
    uint8_t unk00[0x78];
    float value78;
};

extern "C" bool FUN_141c795e0(Obj_141c795e0* self, Obj_141c795e0* other)
{
    if (!FUN_141c7f6d0(self, other)) {
        return false;
    }
    if (self->value78 != other->value78) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c795e0

// @f4 0x141c79810
namespace f4m_141c79810 {
struct Point3 {
    float x, y, z;

    Point3() {}
    Point3(const Point3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}

    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedPoint {
    __m128 packed;

    PackedPoint() {}
    PackedPoint(const Point3 &p) {
        packed.m128_f32[0] = p.x;
        packed.m128_f32[1] = p.y;
        packed.m128_f32[2] = p.z;
    }
    operator Point3() const {
        return Point3(packed.m128_f32[0], packed.m128_f32[1], packed.m128_f32[2]);
    }

    PackedPoint operator*(float scale) const {
        PackedPoint result;
        result.packed = _mm_mul_ps(packed, _mm_set1_ps(scale));
        return result;
    }

    PackedPoint &operator+=(PackedPoint rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedPoint operator+(PackedPoint rhs) const {
        PackedPoint sum = *this;
        sum += rhs;
        return sum;
    }
};

struct Matrix3 {
    float entry[3][4];
    Point3 rotate(const Point3 &point) const {
        const float y = point.y;
        const float x = point.x;
        const float z = point.z;
        const float axisYToY = entry[1][1] * y;
        const float axisYToZ = entry[1][2] * y;
        return Point3(entry[0][0] * x + entry[1][0] * y + entry[2][0] * z,
                      entry[0][1] * x + axisYToY + entry[2][1] * z,
                      entry[0][2] * x + axisYToZ + entry[2][2] * z);
    }
};

struct Transform {
    Matrix3 rotation;
    Point3 translation;
    float scale;

    Point3 apply(Point3 point) const {
        PackedPoint offset(translation);
        PackedPoint transformed;
        transformed.packed.m128_f32[0] = rotation.entry[0][0] * point.x +
                                         rotation.entry[1][0] * point.y +
                                         rotation.entry[2][0] * point.z;
        transformed.packed.m128_f32[1] = rotation.entry[0][1] * point.x +
                                         rotation.entry[1][1] * point.y +
                                         rotation.entry[2][1] * point.z;
        transformed.packed.m128_f32[2] = rotation.entry[0][2] * point.x +
                                         rotation.entry[1][2] * point.y +
                                         rotation.entry[2][2] * point.z;
        return offset + transformed * scale;
    }
};

struct NiPSysSphereEmitter {
    unsigned char volumeEmitterState[0x78];
    float radius;
};

extern float FUN_141b12ec0();
extern float DAT_14384c890;
extern const float DAT_142c4b1dc;
extern float DAT_145c09030[512], DAT_145c09830[512];

inline void sinCos(float angle, float &sine, float &cosine) {
    const int index = int((DAT_142c4b1dc / DAT_14384c890) * angle) & 511;
    sine = DAT_145c09030[index];
    cosine = DAT_145c09830[index];
}

void FUN_141c79810(const NiPSysSphereEmitter &emitter, const Transform &transform, Point3 &position,
                   Point3 &velocity) {
    const float radius = FUN_141b12ec0() * emitter.radius;
    const float azimuthSample = FUN_141b12ec0();
    const float azimuth = DAT_14384c890 * azimuthSample;
    const float polarSample = FUN_141b12ec0();
    const float polar = DAT_14384c890 * polarSample;
    float azimuthSin, azimuthCos;
    sinCos(azimuth, azimuthSin, azimuthCos);
    float polarSin, polarCos;
    sinCos(polar, polarSin, polarCos);
    position.x = radius * polarSin * azimuthCos;
    position.y = radius * polarSin * azimuthSin;
    position.z = polarCos * radius;
    position = transform.apply(position);
    velocity = transform.rotation.rotate(velocity);
}
}   // namespace f4m_141c79810

// @f4 0x141c79d00
namespace f4m_141c79d00 {
// NiPSysSphericalCollider::IsEqual (vtable slot 31): equal when the base
// collider data matches, both collider objects are equal (or both missing)
// and the radius is the same.
struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysSphericalCollider
{
	char pad00[0x40];
	NiObject* colliderObj;  // +0x40
	float radius;           // +0x48
};

bool FUN_141c80f20(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other);

bool FUN_141c79d00(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other)
{
	if (!FUN_141c80f20(self, other))
		return false;
	if (self->colliderObj && !other->colliderObj || !self->colliderObj && other->colliderObj)
		return false;
	if (self->colliderObj && other->colliderObj && !self->colliderObj->IsEqual(other->colliderObj))
		return false;
	if (self->radius != other->radius)
		return false;
	return true;
}
}   // namespace f4m_141c79d00
