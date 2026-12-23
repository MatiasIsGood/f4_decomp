// src/f4staging/f4blk_1410b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1410b6680
namespace f4m_1410b6680 {
extern const float DAT_143724308;

// Vertical gap between two spans.
float FUN_1410b6680(const NiPoint3& a, const NiPoint3& b, float heightA, float heightB) {
    float aZ = a.z;
    float bZ = b.z;
    float gap;
    if (!(aZ + heightA >= bZ)) {
        gap = bZ - aZ - heightA;
    } else if (!(bZ + heightB >= aZ)) {
        gap = aZ - bZ - heightB;
    } else {
        gap = 0.0f;
    }
    return DAT_143724308 * gap;
}
}   // namespace f4m_1410b6680

// @f4 0x1410b66f0
namespace f4m_1410b66f0 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

float FUN_140d866a0();
void FUN_1410b6740(void*, unsigned __int64, float, float);

void FUN_1410b66f0(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	float r0 = FUN_140d866a0();
	FUN_1410b6740(&apThis->kd0, auiArg1, r0, afArg2);
}
}   // namespace f4m_1410b66f0

// @f4 0x1410b6740
namespace f4m_1410b6740 {
// A three-float point.  src: reasoned name
struct Vec3
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// Scales the vertical separation before it is squared.  src: reasoned name
extern "C" float DAT_143724308;

// Squared distance between two vertical spans.  src: reasoned name
float FUN_1410b6740(const Vec3* a, const Vec3* b, float heightA, float heightB)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    float dz;
    if (!(a->z + heightA >= b->z))
        dz = b->z - a->z - heightA;
    else if (!(b->z + heightB >= a->z))
        dz = a->z - b->z - heightB;
    else
        dz = 0.0f;

    float scaled = DAT_143724308 * dz;
    return dx * dx + dy * dy + scaled * scaled;
}
}   // namespace f4m_1410b6740

// @f4 0x1410b6950
namespace f4m_1410b6950 {
// src: PC_PDB_2019 0x1410b6950 (declaration types; members are read and written at byte offsets)

extern float DAT_14371cec8;
float FUN_1410b6b90(uint8_t*, uint8_t*, uint8_t*, uint8_t*);
uint64_t FUN_1410b9200(uint64_t, float, uint8_t*);
void FUN_1410b2450(uint8_t*, float, uint8_t*);

float FUN_1410b6950(uint8_t* a0, uint8_t* a1, float a2)
{
    uint64_t l38[2];
    uint64_t l28[2];
    uint64_t v0;
    float t0;
    float t1;
    uint8_t t2;
    uint64_t r3;
    float t4;
    float t5;
    uint8_t t6;
    uint64_t r7;
    float r8;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (!(a2 >= DAT_14371cec8)) {
                t0 = *(float*)(a0 + 0xd4);
                *(float*)((uint8_t*)l28) = *(float*)(a0 + 0xd0);
                t1 = *(float*)(a0 + 0xd8);
                *(float*)((uint8_t*)l28 + 0x4) = t0;
                *(float*)((uint8_t*)l28 + 0x8) = t1;
            } else {
                t2 = *(uint8_t*)(a0 + 0x1a);
                r3 = FUN_1410b9200(((t2 == (uint8_t)0x41) ? (uint64_t)a0 : (uint64_t)0), a2, ((uint8_t*)l28));
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    FUN_1410b2450(a0, a2, ((uint8_t*)l28));
                }
            }
            if (!(a2 >= DAT_14371cec8)) {
                t4 = *(float*)(a1 + 0xd4);
                *(float*)((uint8_t*)l38) = *(float*)(a1 + 0xd0);
                t5 = *(float*)(a1 + 0xd8);
                *(float*)((uint8_t*)l38 + 0x4) = t4;
                *(float*)((uint8_t*)l38 + 0x8) = t5;
                v0 = 0;
            } else {
                t6 = *(uint8_t*)(a1 + 0x1a);
                r7 = FUN_1410b9200(((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0), a2, ((uint8_t*)l38));
                if (((uint8_t)r7 == (uint8_t)0x0)) {
                    FUN_1410b2450(a1, a2, ((uint8_t*)l38));
                }
                v0 = ((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0);
            }
            r8 = FUN_1410b6b90(a0, ((uint8_t*)l28), a1, ((uint8_t*)l38));
            return r8;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}
}   // namespace f4m_1410b6950

// @f4 0x1410b6a90
namespace f4m_1410b6a90 {
extern "C" void FUN_14040bcb0(void* self, void* out);
extern "C" void FUN_140390da0(void* a, void* b);

extern "C" void FUN_1410b6a90(void* self, void* arg)
{
    uint8_t buf38[0x18];
    uint8_t buf20[0x18];
    FUN_14040bcb0(self, buf38);
    FUN_14040bcb0(arg, buf20);
    FUN_140390da0(buf38, buf20);
}
}   // namespace f4m_1410b6a90

// @f4 0x1410b6ad0
namespace f4m_1410b6ad0 {
struct Localm28;

struct Localm28
{
	char pad00[0x20];
};

void FUN_14040bcb0(unsigned __int64, void*);
void FUN_140390da0(void*, unsigned __int64);

void FUN_1410b6ad0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	FUN_14040bcb0(auiArg0, &kLocalm28);
	FUN_140390da0(&kLocalm28, auiArg1);
}
}   // namespace f4m_1410b6ad0

// @f4 0x1410b6b00
namespace f4m_1410b6b00 {
void FUN_140390da0();

void FUN_1410b6b00(void)
{
    FUN_140390da0();
    return;
}
}   // namespace f4m_1410b6b00

// @f4 0x1410b6b10
namespace f4m_1410b6b10 {
struct FUN_1410b6b10_Owner {
    char pad[0xd0];
    float position[4];
};

float FUN_1410b6b10(FUN_1410b6b10_Owner* self, const float* other)
{
    __m128 a = _mm_load_ps(self->position);
    __m128 delta;
    delta.m128_f32[0] = other[0];
    delta.m128_f32[1] = other[1];
    delta.m128_f32[2] = other[2];
    __m128 d = _mm_sub_ps(a, delta);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace f4m_1410b6b10

// @f4 0x1410b6b70
namespace f4m_1410b6b70 {
struct Arg1;
struct Object;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xd0];
	Memberd0_Arg1 kd0;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void FUN_1410b6b90(Object*, void*, Arg1*, void*);

void FUN_1410b6b70(Object* apThis, Arg1* apArg1)
{
	FUN_1410b6b90(apThis, &apThis->kd0, apArg1, &apArg1->kd0);
}
}   // namespace f4m_1410b6b70

// @f4 0x1410b6e20
namespace f4m_1410b6e20 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
};
struct NiMatrix3 {
  __m128 axis[3];
};
struct ReferenceMethods;
struct Reference {
  const ReferenceMethods *methods;
  char formAndReferenceData[0xc8];
  NiPoint3 position;
  NiMatrix3 FUN_140408790() const;
};

typedef NiPoint3 (Reference::*BoundGetter)() const;
struct ReferenceMethods {
  void *formAndReferenceMethods[147];
  BoundGetter minimum;
  BoundGetter maximum;
};
extern unsigned char DAT_145a5cfcc;
struct OrientedBox {
  unsigned short flags;
  unsigned char group, options;
  NiMatrix3 rotation;
  NiPoint3 center, extent;
  OrientedBox(const NiMatrix3 &basis, const NiPoint3 &low, const NiPoint3 &high)
      : flags(0), group(DAT_145a5cfcc), options(0), rotation(basis) {
    center = (low + high) * 0.5f;
    extent = (high - low) * 0.5f;
  }
};
typedef float (*BoxDistance)(const OrientedBox &, const OrientedBox &);
extern BoxDistance **DAT_145a5cf58;

float FUN_1410b6e20(const Reference &first, const Reference &second) {
  OrientedBox left(first.FUN_140408790(),
                   first.position + (first.*first.methods->minimum)(),
                   first.position + (first.*first.methods->maximum)());
  OrientedBox right(second.FUN_140408790(),
                    second.position + (second.*second.methods->minimum)(),
                    second.position + (second.*second.methods->maximum)());
  const float distance = DAT_145a5cf58[left.group][right.group](left, right);
  return distance * distance;
}
}   // namespace f4m_1410b6e20
