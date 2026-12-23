// src/f4staging/f4blk_140800000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1408011d0
namespace f4m_1408011d0 {
extern "C" {
extern float DAT_142d055a4;
extern float DAT_142d055b8;
extern unsigned DAT_143848c00;
extern unsigned DAT_143848c04;
extern unsigned DAT_143848c08;
extern unsigned DAT_143848c0c;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NiQuaternion {  // src: PDB 1.10.155
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint4 {  // src: PDB 1.10.155
    float m_pt[4];
};

struct NiMatrix3 {  // src: PDB 1.10.155
    NiPoint4 m_pEntry[3];
};

struct AnimationData {  // src: PDB 1.10.155
    char pad0[0xC];
    float startTime;
};

struct BoundAnimationData {  // src: PDB 1.10.155
    char pad0[0x30];
    float duration;
};

struct UtilsClipData {  // src: PDB 1.10.155
    AnimationData* spAnimation;
    BoundAnimationData* pBound;
    float speed;
    char pad1[0x0C];
};

struct ClipDataArray {  // src: PDB 1.10.155
    char pad0[8];
    UtilsClipData* pBuffer;
    char pad1[8];
    uint32_t size;
};

extern "C" {
extern float FUN_140800140(const ClipDataArray* clip);
extern void FUN_141610650(BoundAnimationData* bound, float time, NiQuaternion* out);
extern NiQuaternion* FUN_141ba8e50(NiQuaternion* result, const NiQuaternion* quat);
extern NiQuaternion* FUN_140805f60(NiQuaternion* self, const NiQuaternion* other);
extern void FUN_1401a27b0(const NiQuaternion* quat, NiMatrix3* out);
extern void FUN_141b926f0(const NiMatrix3* matrix, float* fz, float* fx, float* fy);
}

namespace AnimationSystemUtils {  // src: PDB 1.10.155

// Returns the rotational speed derived from the clip data at the given time.
void GetRotSpeedFromClipData(const ClipDataArray* arClipDataC, float afTime, NiPoint3* arOut)
{
    arOut->x = DAT_145c08da0;
    arOut->y = DAT_145c08da4;
    arOut->z = DAT_145c08da8;

    const float endTime = FUN_140800140(arClipDataC);
    if (endTime >= DAT_142d055a4) {
        if (afTime > endTime)
            afTime = endTime;
        else if (!(afTime >= DAT_142d055a4))
            afTime = DAT_142d055a4;

        const float elapsed = afTime - DAT_142d055a4;

        for (uint32_t i = 0; i < arClipDataC->size; ++i) {
            uint64_t slot = 32ULL * i;
            BoundAnimationData* pBound = *(BoundAnimationData**)((uint8_t*)arClipDataC->pBuffer + slot + 8);
            if (pBound == nullptr || *(uint64_t*)((uint8_t*)arClipDataC->pBuffer + slot) == 0)
                continue;

            NiQuaternion quatBefore;
            memcpy(&quatBefore.m_fW, &DAT_143848c00, 4);
            NiQuaternion quatAfter;
            memcpy(&quatAfter, &DAT_143848c00, sizeof(quatAfter));
            memcpy(&quatBefore.m_fX, &DAT_143848c04, 4);
            memcpy(&quatBefore.m_fY, &DAT_143848c08, 4);
            memcpy(&quatBefore.m_fZ, &DAT_143848c0c, 4);

            const float speed = *(const float*)((uint8_t*)arClipDataC->pBuffer + slot + 0x10);
            AnimationData* spAnimation = *(AnimationData**)((uint8_t*)arClipDataC->pBuffer + slot);
            float beforeTime = speed;
            if (speed > 0.0f)
                beforeTime = beforeTime * elapsed + spAnimation->startTime;
            else
                beforeTime = (beforeTime * elapsed + pBound->duration) - spAnimation->startTime;
            FUN_141610650(pBound, beforeTime, &quatBefore);

            uint8_t* pBufferAfter = (uint8_t*)arClipDataC->pBuffer;
            const float speedAfter = *(const float*)&pBufferAfter[slot + 0x10];
            float afterTime = speedAfter;
            if (speedAfter > 0.0f)
                afterTime = afterTime * afTime + (*(AnimationData**)&pBufferAfter[slot])->startTime;
            else
                afterTime = (afterTime * afTime + (*(BoundAnimationData**)&pBufferAfter[slot + 8])->duration) - (*(AnimationData**)&pBufferAfter[slot])->startTime;
            FUN_141610650(*(BoundAnimationData**)&pBufferAfter[slot + 8], afterTime, &quatAfter);

            NiQuaternion result;
            NiQuaternion* inverse = FUN_141ba8e50(&result, &quatBefore);

            NiQuaternion combined = quatAfter;
            NiQuaternion* rotated = FUN_140805f60(&combined, inverse);

            NiQuaternion quatDiff;
            memcpy(&quatDiff.m_fW, &rotated->m_fW, 4);
            memcpy(&quatDiff.m_fX, &rotated->m_fX, 4);
            const unsigned quatY = *(const unsigned*)&rotated->m_fY;
            const unsigned quatZ = *(const unsigned*)&rotated->m_fZ;
            *(unsigned*)&quatDiff.m_fZ = quatZ;
            *(unsigned*)&quatDiff.m_fY = quatY;

            NiMatrix3 trans;
            FUN_1401a27b0(&quatDiff, &trans);

            float fx = 0.0f;
            float fy = 0.0f;
            float fz = 0.0f;
            FUN_141b926f0(&trans, &fz, &fx, &fy);

            NiPoint3 rotationSpeed;
            rotationSpeed.x = fx * 30.003f;
            rotationSpeed.y = fy * 30.003f;
            rotationSpeed.z = fz * 30.003f;
            *arOut = rotationSpeed;
        }
    }
}

}  // namespace AnimationSystemUtils
}   // namespace f4m_1408011d0

// @f4 0x140801950
namespace f4m_140801950 {
uint64_t FUN_14160ea00(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1408044f0(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

uint8_t FUN_140801950(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = DAT_1458d0770;
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_14160ea00(value1, arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value5 = localState1.value2;
        const uint64_t value6 = localState1.value1;
        FUN_1408044f0(arg4, value6, value5);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140801950

// @f4 0x1408019b0
namespace f4m_1408019b0 {
// A three component vector scaled in place.  src: reasoned name
struct Vec3 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

// The object the measurement is taken from.  src: reasoned name
struct MeasuredObject {
    unsigned char unknown00[0x18];
};

extern "C" float FUN_140800140(MeasuredObject* obj);
extern "C" bool FUN_1407ffe10(MeasuredObject* obj, float measured, Vec3* vector,
                              void* context);

// Measures the object, stores the result and scales the vector when the measurement
// succeeds.  src: reasoned name
bool ScaleByMeasurement(float scale, MeasuredObject* obj, Vec3* vector, void* context,
                        float* result)
{
    float measured = FUN_140800140(obj);
    *result = measured;
    if (FUN_1407ffe10(obj, measured, vector, context)) {
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
        return true;
    }
    return false;
}
}   // namespace f4m_1408019b0

// @f4 0x140801a40
namespace f4m_140801a40 {
static const float sampleInterval = 0.03333f;
struct NiPoint3 {
  float x, y, z;
  void operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
  }
  void operator-=(const NiPoint3 &other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.row[i];
      row[i] = source;
    }
    return *this;
  }
  NiMatrix3 FUN_141b91df0(const NiMatrix3 &) const;
  bool FUN_141b926f0(float &, float &, float &) const;
  void angles(NiPoint3 &result) const {
    FUN_141b926f0(result.z, result.x, result.y);
  }
};
struct NiQuaternion {
  float w, x, y, z;
  void FUN_1401a27b0(NiMatrix3 &) const;
};
struct Movement;
extern float FUN_140800140(Movement *);
extern bool FUN_1407ffe10(Movement *, float, NiPoint3 &, NiQuaternion &);
bool FUN_140801a40(float scale, Movement *movement, NiPoint3 &end,
                   NiPoint3 &endAngles, float &duration,
                   NiPoint3 &startVelocity, NiPoint3 &endVelocity,
                   NiPoint3 &startSpin, NiPoint3 &endSpin) {
  NiQuaternion rotation;
  duration = FUN_140800140(movement);
  bool sampled = FUN_1407ffe10(movement, duration, end, rotation);
  if (sampled) {
    end *= scale;
    NiMatrix3 last;
    rotation.FUN_1401a27b0(last);
    last.angles(endAngles);
    sampled = FUN_1407ffe10(movement, duration - sampleInterval, endVelocity,
                            rotation);
    if (sampled) {
      endVelocity *= scale;
      endVelocity -= end;
      endVelocity *= -1.0f / sampleInterval;
      NiMatrix3 previous;
      rotation.FUN_1401a27b0(previous);
      previous = previous.FUN_141b91df0(last);
      previous.angles(endSpin);
      endSpin *= 1.0f / sampleInterval;
      sampled =
          FUN_1407ffe10(movement, sampleInterval, startVelocity, rotation);
      if (sampled) {
        startVelocity *= scale;
        startVelocity *= 1.0f / sampleInterval;
        NiMatrix3 first;
        rotation.FUN_1401a27b0(first);
        first.angles(startSpin);
        startSpin *= 1.0f / sampleInterval;
      }
    }
  }
  return sampled;
}
}   // namespace f4m_140801a40
