// src/f4staging/f4blk_141c70000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141c73070
namespace f4m_141c73070 {
extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    void operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
    }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float lengthSquared() const { return x * x + y * y + z * z; }
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct NiMatrix3 {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    NiMatrix3 transpose() const {
        const __m128 fourth = _mm_load_ps(DAT_142c48f50);
        PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
        PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
        PackedVector cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
        NiMatrix3 result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 xy =
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1])), x);
        return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2])));
    }
};

struct AffineMatrix {
    NiMatrix3 rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    AffineMatrix operator*(const AffineMatrix &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                     static_cast<__m128>(rotation.row[0]));
        xy += y;
        __m128 rotated = _mm_add_ps(xy, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DAT_142c49380);
        __m128 w = _mm_and_ps(rhs.vector(), DAT_142c49390);
        __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

struct NiTransform {
    NiMatrix3 rotation;
    union {
        float packed[4];
        struct {
            NiPoint3 translation;
            float scale;
        };
    };

    __m128 vector() const { return _mm_load_ps(packed); }
    void setVector(__m128 v) { _mm_store_ps(packed, v); }

    NiTransform() : scale(1.0f) {}

    NiTransform &operator=(const NiTransform &src) {
        rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
        rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
        rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
        setVector(src.vector());
        return *this;
    }
    NiTransform(const NiTransform &src) { *this = src; }
    AffineMatrix load() const {
        AffineMatrix value;
        value.rotation = rotation;
        value.setVector(vector());
        return value;
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    NiTransform inverse() const {
        NiTransform result;
        result.store(load().inverse());
        return result;
    }
    NiTransform operator*(const NiTransform &rhs) const {
        NiTransform result;
        result.store(load() * rhs.load());
        return result;
    }
};

struct SceneObject {
    unsigned char objectState[0x30];
    NiTransform local;
    NiTransform world;
};

struct NiPSysFieldModifier {
    unsigned char modifierState[0x20];
    SceneObject *target;
    unsigned char modifierFlags[8];
    SceneObject *field;
    float magnitude;
    float attenuation;
    unsigned int fieldFlags;
    float maximumDistance;
    float maximumDistanceSquared;
};
struct NiPSysGravityFieldModifier : NiPSysFieldModifier {
    NiPoint3 direction;
};

struct Particle {
    NiPoint3 velocity;
    float age;
    float lifespan;
    float lastUpdate;
    unsigned char particleState[8];
};

struct NiPSysData {
    unsigned char geometryState[0x14];
    unsigned short activeCount;
    unsigned char particleState[0x7a];
    Particle *particles;
};

// src: reasoned from the NiPSysGravityFieldModifier update caller
void ApplyUniformParticleGravity(const NiPSysGravityFieldModifier &modifier, float time,
                                 NiPSysData &data) {
    NiTransform field = modifier.field->world;
    const NiTransform &target = modifier.target->world;
    NiTransform inverse;
    inverse = target.inverse();
    NiTransform relative;
    relative = inverse * field;
    const NiMatrix3 &rotation = relative.rotation;
    const NiPoint3 &axis = modifier.direction;
    NiPoint3 force(rotation.row[0].cells[0] * axis.x + rotation.row[1].cells[0] * axis.y +
                       rotation.row[2].cells[0] * axis.z,
                   rotation.row[0].cells[1] * axis.x + rotation.row[1].cells[1] * axis.y +
                       rotation.row[2].cells[1] * axis.z,
                   rotation.row[0].cells[2] * axis.x + rotation.row[1].cells[2] * axis.y +
                       rotation.row[2].cells[2] * axis.z);
    const float length = sqrtf(force.lengthSquared());
    if (length > 1e-6f) {
        force *= 1.0f / length;
    } else {
        force = NiPoint3(0.0f, 0.0f, 0.0f);
    }
    force *= modifier.magnitude;
    for (unsigned short i = 0; i < data.activeCount; ++i) {
        Particle &particle = data.particles[i];
        float delta = time - particle.lastUpdate;
        if (delta < 0.0f)
            delta = 0.0f;
        if (delta != 0.0f) {
            const NiPoint3 impulse = force * delta;
            particle.velocity =
                NiPoint3(particle.velocity.x + impulse.x, particle.velocity.y + impulse.y,
                         particle.velocity.z + impulse.z);
        }
    }
}
}   // namespace f4m_141c73070

// @f4 0x141c73470
namespace f4m_141c73470 {
class NiPoint3 {
public:
    void Unitize();

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern const NiPoint3 DAT_1438487b0;   // NiPoint3::UNIT_Z

class NiPSysGravityFieldModifier {
public:
    void SetDirection(const NiPoint3& kDirection);

    void* __vftable;
    char pad08[0x48];
    NiPoint3 m_kDirection;       // 0x50
    NiPoint3 m_kUnitDirection;   // 0x5c
};

// src: PC_PDB_2019 0x141c73470
void NiPSysGravityFieldModifier::SetDirection(const NiPoint3& kDirection)
{
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
    if (DAT_145c08da0 == m_kUnitDirection)
        m_kUnitDirection = -DAT_1438487b0;
}
}   // namespace f4m_141c73470

// @f4 0x141c73bd0
namespace f4m_141c73bd0 {
// NiPSysGrowFadeModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and the grow/fade times and generations are the same.

struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float growTime;           // +0x30
	uint16_t growGeneration;  // +0x34
	char pad36[2];
	float fadeTime;           // +0x38
	uint16_t fadeGeneration;  // +0x3C
	char pad3E[2];
	float baseScale;          // +0x40
};

bool FUN_141c64ff0(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* other);

bool FUN_141c73bd0(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* other)
{
	return FUN_141c64ff0(self, other) && self->growTime == other->growTime && self->growGeneration == other->growGeneration && self->fadeTime == other->fadeTime && self->baseScale == other->baseScale && self->fadeGeneration == other->fadeGeneration;
}
}   // namespace f4m_141c73bd0

// @f4 0x141c73d90
namespace f4m_141c73d90 {
// Reference: FNV nipsysgrowfademodifier.cpp; target data layout and result adapted.
extern const float DAT_142e278e4;
struct Particle {float field0,field4,field8,age,lifeSpan,field14;unsigned short generation,field1a;unsigned int field1c;};
struct Data {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned short activeCount,field16;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
float* scales;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
Particle* particles;};
struct Modifier {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
float m_fGrowthTime;unsigned short m_usGrowGenerationLimit,field36;float m_fFadeDuration;unsigned short m_usFadeGenerationLimit,field3e;float m_fInitialScale;bool FUN_141c73d90(unsigned int,Data*);};
bool Modifier::FUN_141c73d90(unsigned int, Data* data)

{

    float scaleRange = 1.0f - m_fInitialScale;

    for (unsigned short i = 0; i < data->activeCount; ++i)

    {

        const Particle& particle = data->particles[i];

        float fade = 1.0f;

        if (particle.generation == m_usGrowGenerationLimit && particle.age < m_fGrowthTime && m_fGrowthTime != 0.0f)

        {

            fade = particle.age / m_fGrowthTime;

        }



        float grow = 1.0f;

        float remaining = particle.lifeSpan - particle.age;

        if (particle.generation == m_usFadeGenerationLimit && remaining < m_fFadeDuration && m_fFadeDuration != 0.0f)

        {

            grow = remaining / m_fFadeDuration;

        }

        float ratio = grow > fade ? fade : grow;

        float scale = ratio * scaleRange + m_fInitialScale;

        if (scale < DAT_142e278e4)

        {

            scale = DAT_142e278e4;

        }

        data->scales[i] = scale;

    }

    return true;
}
}   // namespace f4m_141c73d90
