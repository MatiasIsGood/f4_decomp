// src/f4staging/f4blk_141c70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c7b090
namespace f4m_141c7b090 {
uint64_t FUN_141c805c0(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char DAT_142e2ca58[];

uint64_t FUN_141c7b090(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, float arg7, float arg8)
{
    FUN_141c805c0(arg5, arg2, arg3, arg4, arg5, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg6))), arg7);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0xff7fffffu;
    const float value731 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2ca58);
    if (!(arg8 >= value731)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value1061 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value1061 / arg8);
    }
    return arg1;
}
}   // namespace f4m_141c7b090

// @f4 0x141c7b490
namespace f4m_141c7b490 {
// NiPSysTurbulenceFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysTurbulenceFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c7b490(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysTurbulenceFieldModifier* dest = (NiPSysTurbulenceFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7b490

// @f4 0x141c7b5a0
namespace f4m_141c7b5a0 {
struct NiPSysTurbulenceFieldModifier;

void FUN_141c80760(NiPSysTurbulenceFieldModifier* modifier); // base class constructor

// src: RTTI
struct NiPSysTurbulenceFieldModifier
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysTurbulenceFieldModifier() {}
    virtual void unk00();

    NiPSysTurbulenceFieldModifier* FUN_141c7b5a0();

    uint8_t unk08[0x48];
    float   frequency;      // 0x50
    float   updateInterval; // 0x54
    float   lastUpdate;     // 0x58
};

// Constructor, written out by hand: base class, vtable, then the members.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier::FUN_141c7b5a0()
{
    FUN_141c80760(this);
    this->NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier();
    frequency = 0.0f;
    lastUpdate = -FLT_MAX;
    updateInterval = 10000.0f;
    return this;
}
}   // namespace f4m_141c7b5a0

// @f4 0x141c7b6e0
namespace f4m_141c7b6e0 {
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
  NiPoint3 displacementTo(NiPoint3 point) const {
    return NiPoint3(point.x - x, point.y - y, point.z - z);
  }
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }

  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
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
    NiMatrix3 weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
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
    __m128 reciprocal =
        _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(vector(), vector(), 0xff));
    __m128 offset = result.rotation.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    return result;
  }

  AffineMatrix operator*(const AffineMatrix &rhs) const {
    AffineMatrix result;
    result.rotation.row[0] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
    result.rotation.row[1] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
    result.rotation.row[2] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
    PackedVector x(_mm_mul_ps(static_cast<__m128>(rotation.row[0]),
                              _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0)));
    PackedVector z(
        _mm_mul_ps(static_cast<__m128>(rotation.row[2]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa)));
    PackedVector y(
        _mm_mul_ps(static_cast<__m128>(rotation.row[1]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55)));
    x += y;
    z += x;
    __m128 rotated = z;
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

struct NiPSysTurbulenceFieldModifier {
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

extern float FUN_141b12e50(float minimum, float maximum);
// src: RTTI identifies the turbulence field modifier that calls this routine.
void ApplyTurbulenceWithinRadius(const NiPSysTurbulenceFieldModifier &modifier,
                                 float time, NiPSysData &data,
                                 const NiPoint3 *positions) {
  NiTransform field = modifier.field->world;
  const NiTransform &target = modifier.target->world;
  NiTransform inverse;
  inverse = target.inverse();
  NiTransform relative;
  relative = inverse * field;
  for (unsigned short i = 0; i < data.activeCount; ++i) {
    Particle &particle = data.particles[i];
    if (relative.translation.displacementTo(positions[i]).lengthSquared() >
        modifier.maximumDistanceSquared)
      continue;
    NiPoint3 direction;
    direction.x = FUN_141b12e50(-1.0f, 1.0f);
    direction.y = FUN_141b12e50(-1.0f, 1.0f);
    direction.z = FUN_141b12e50(-1.0f, 1.0f);
    particle.velocity = particle.velocity + direction * modifier.magnitude;
  }
}
}   // namespace f4m_141c7b6e0

// @f4 0x141c7ba30
namespace f4m_141c7ba30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c7afd0();

void FUN_141c7ba30(void)
{
    FUN_141c7afd0();
    return;
}
}   // namespace f4m_141c7ba30

// @f4 0x141c7ba50
namespace f4m_141c7ba50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c7ba50(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c7ba50

// @f4 0x141c7bab0
namespace f4m_141c7bab0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c320;

class NiPSysTurbulenceFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysTurbulenceFieldModifier::GetRTTI() const
{
    return &DAT_145c0c320;
}
}   // namespace f4m_141c7bab0

// @f4 0x141c7bac0
namespace f4m_141c7bac0 {
void FUN_141c7bac0(uint64_t arg1, float arg2)
{
    const float value1 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg2;
    if (!(arg2 >= value1)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value221 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value221 / arg2);
    }
}
}   // namespace f4m_141c7bac0

// @f4 0x141c7baf0
namespace f4m_141c7baf0 {
// NiPSysVortexFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the direction.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80760(void* self);
void FUN_141c802f0(void* self, void* clone, void* cloning);

struct Point3_FUN_141c7baf0
{
	float x;
	float y;
	float z;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const Point3_FUN_141c7baf0 DAT_145c08da0;  // default direction
extern void* DAT_142e2cbe8;  // NiPSysVortexFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c7baf0
{
	explicit ContextSave_FUN_141c7baf0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysVortexFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	Point3_FUN_141c7baf0 direction;   // +0x50
	uint32_t pad5C;
};

NiObject* FUN_141c7baf0(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c7baf0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysVortexFieldModifier), 0, false);
	NiPSysVortexFieldModifier* clone;
	if (memory) {
		FUN_141c80760(memory);
		clone = (NiPSysVortexFieldModifier*)memory;
		clone->vtbl = &DAT_142e2cbe8;
		clone->direction.x = DAT_145c08da0.x;
		clone->direction.y = DAT_145c08da0.y;
		clone->direction.z = DAT_145c08da0.z;
	} else
		clone = 0;
	FUN_141c802f0(self, clone, cloning);
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c7baf0

// @f4 0x141c7bc00
namespace f4m_141c7bc00 {
extern "C" void FUN_141c802f0(void* self, void* other);

extern "C" void FUN_141c7bc00(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(other);
    uint8_t* src = reinterpret_cast<uint8_t*>(self);
    FUN_141c802f0(self, other);
    *reinterpret_cast<uint32_t*>(dst + 0x50) = *reinterpret_cast<uint32_t*>(src + 0x50);
    *reinterpret_cast<uint32_t*>(dst + 0x54) = *reinterpret_cast<uint32_t*>(src + 0x54);
    *reinterpret_cast<uint32_t*>(dst + 0x58) = *reinterpret_cast<uint32_t*>(src + 0x58);
}
}   // namespace f4m_141c7bc00

// @f4 0x141c7bc40
namespace f4m_141c7bc40 {
// NiPSysVortexFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the vortex direction.

struct NiStream;

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	NiPoint3 direction;  // +0x50
};

void FUN_141c80340(NiPSysVortexFieldModifier* self, NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);

void FUN_141c7bc40(NiPSysVortexFieldModifier* self, NiStream* stream)
{
	FUN_141c80340(self, stream);
	FUN_141b8f960(&self->direction, stream);
}
}   // namespace f4m_141c7bc40

// @f4 0x141c7bc80
namespace f4m_141c7bc80 {
void FUN_141c80410();

void FUN_141c7bc80(void)
{
    FUN_141c80410();
    return;
}
}   // namespace f4m_141c7bc80

// @f4 0x141c7bc90
namespace f4m_141c7bc90 {
void FUN_141c80450();

void FUN_141c7bc90(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c7bc90

// @f4 0x141c7bca0
namespace f4m_141c7bca0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Member member;

    void FUN_141c7bca0(Arg* arg);
};

void FUN_141c80460(Owner* owner, Arg* arg);
void FUN_141b8f9f0(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141c7bca0(Arg* arg)
{
    FUN_141c80460(this, arg);
    FUN_141b8f9f0(&member, arg);
}
}   // namespace f4m_141c7bca0

// @f4 0x141c7be10
namespace f4m_141c7be10 {
struct Vec3 { float x, y, z; };
void* FUN_141c805c0(void* self, void* a, void* b, void* c, float d, bool e, float f);
struct NiPSysVortexFieldModifier {
    virtual ~NiPSysVortexFieldModifier() {}
    char pad[0x48];
    Vec3 direction;
    NiPSysVortexFieldModifier* FUN_141c7be10(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir);
};
NiPSysVortexFieldModifier* NiPSysVortexFieldModifier::FUN_141c7be10(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir) {
    FUN_141c805c0(this, a, b, c, d, e, f);
    this->NiPSysVortexFieldModifier::~NiPSysVortexFieldModifier();
    direction = dir;
    return this;
}
}   // namespace f4m_141c7be10
