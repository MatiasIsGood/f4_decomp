// src/f4staging/f4blk_141c30000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c32440
namespace f4m_141c32440 {
// src: modding community (NiPoint3 with its inline equality)
struct BlendPoint3Value {
    float x;
    float y;
    float z;

    bool operator==(const BlendPoint3Value& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern BlendPoint3Value DAT_14384aa60;  // NiPoint3 INVALID_POINT3 (modding-community name)

// src: RTTI (.?AVNiBlendPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendPoint3InterpolatorView {
    uint8_t unk00[0x48];
    BlendPoint3Value point3Value;  // 48
    bool validValue;               // 54
};

class NiStream;
void FUN_141c29a90(BlendPoint3InterpolatorView* interpolator, NiStream& stream);  // NiBlendInterpolator::LoadBinary
void FUN_141b8f960(BlendPoint3Value* point, NiStream& stream);                     // NiPoint3::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendPoint3Interpolator) and RTTI. Loads the
// base part and the stored value, which counts as valid unless it is the invalid point.
void LoadBinary(BlendPoint3InterpolatorView* interpolator, NiStream& stream)
{
    FUN_141c29a90(interpolator, stream);
    FUN_141b8f960(&interpolator->point3Value, stream);
    if (!(interpolator->point3Value == DAT_14384aa60)) {
        interpolator->validValue = true;
    }
}
}   // namespace f4m_141c32440

// @f4 0x141c32510
namespace f4m_141c32510 {
// src: RTTI (.?AVNiBlendPoint3Interpolator@@); compared fields from this function
class NiBlendPoint3Interpolator {
public:
    virtual ~NiBlendPoint3Interpolator();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    float value48;  // 48
    float value4C;  // 4C
    float value50;  // 50
};

bool FUN_141c29f70(NiBlendPoint3Interpolator* object, NiBlendPoint3Interpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendPoint3Interpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendPoint3Interpolator* object, NiBlendPoint3Interpolator* other)
{
    if (!FUN_141c29f70(object, other)) {
        return false;
    }
    if (object->value48 != other->value48 ||
        object->value4C != other->value4C ||
        object->value50 != other->value50) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c32510

// @f4 0x141c327b0
namespace f4m_141c327b0 {
// src: PC_PDB_2019 0x141c327b0
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
};

class NiObjectNET;

class NiInterpolator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

extern float DAT_142e1ee7c;
extern NiPoint3 DAT_14384aa60;

class NiBlendInterpolator
{
public:
    char pad00[0x18];
    unsigned char m_uFlags;
    char pad19[0x0f];
    NiInterpolator* m_pkSingleInterpolator;
    char pad30[0x04];
    float m_fSingleTime;
    char pad38[0x10];
};

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);

    NiPoint3 m_kPoint3Value;
    bool m_bValidValue;
};

bool NiBlendPoint3Interpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (m_uFlags & 1)
        fTime = m_fSingleTime;
    if (fTime != DAT_142e1ee7c)
    {
        if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kPoint3Value))
        {
            kValue = m_kPoint3Value;
            return true;
        }
        m_kPoint3Value = DAT_14384aa60;
        kValue = m_kPoint3Value;
    }
    return false;
}
}   // namespace f4m_141c327b0

// @f4 0x141c32860
namespace f4m_141c32860 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p;
    p.x = x * scale;
    p.y = y * scale;
    p.z = z * scale;
    return p;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
struct NiObjectNET;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[42];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiPoint3 &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  unsigned refCount;
  unsigned refObjectState;

  float lastTime;
};
struct InterpArrayItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
extern const float DAT_142e1ee7c;
extern const NiPoint3 DAT_14384aa60;
struct NiBlendPoint3Interpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiPoint3 value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != DAT_142e1ee7c;
  }
  bool BlendValues(float time, NiObjectNET *target, NiPoint3 &result);
};
// src: RTTI identifies the point interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendPoint3Interpolator::BlendValues(float time, NiObjectNET *target,
                                            NiPoint3 &result) {
  valid = false;
  value = DAT_145c08da0;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiPoint3 sample;
      float sampleTime = time;
      if (!updateTime(i, sampleTime)) {
        totalWeight -= items[i].normalizedWeight;
        continue;
      }
      if (child->methods->update(child, sampleTime, target, sample)) {
        value += sample * items[i].normalizedWeight;
        valid = true;
      } else {
        totalWeight -= items[i].normalizedWeight;
      }
    }
  }
  if (!valid) {
    value = DAT_14384aa60;
    result = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  result = value;
  return true;
}
}   // namespace f4m_141c32860

// @f4 0x141c32d50
namespace f4m_141c32d50 {
// src: RTTI (.?AVNiBlendQuaternionInterpolator@@); compared fields from this function
class NiBlendQuaternionInterpolator {
public:
    virtual ~NiBlendQuaternionInterpolator();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    float value48;  // 48
    float value4C;  // 4C
    float value50;  // 50
    float value54;  // 54
};

bool FUN_141c29f70(NiBlendQuaternionInterpolator* object, NiBlendQuaternionInterpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendQuaternionInterpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendQuaternionInterpolator* object, NiBlendQuaternionInterpolator* other)
{
    if (!FUN_141c29f70(object, other)) {
        return false;
    }
    if (object->value48 != other->value48 ||
        object->value4C != other->value4C ||
        object->value50 != other->value50 ||
        object->value54 != other->value54) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c32d50

// @f4 0x141c32fe0
namespace f4m_141c32fe0 {
// src: modding community (NiQuaternion)
struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
};

extern NiQuaternion DAT_145c0aa48; // NiQuaternion::IDENTITY
extern float        DAT_142e1ee7c; // INVALID_TIME (-FLT_MAX)

// src: modding community (NiInterpolator; Update(float, NiObjectNET*, NiQuaternion&) in slot 43)
class NiInterpolator_141c32fe0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual bool Update(float time, void* target, NiQuaternion* value); // slot 43
};

// src: reasoned (a quaternion evaluator that caches its last value)
struct QuaternionEvaluator_141c32fe0
{
    bool FUN_141c32fe0(float time, void* target, NiQuaternion* value);

    uint8_t                   unk00[0x18];
    uint8_t                   flags;        // 0x18, bit 0: use the fixed time
    uint8_t                   unk19[0xF];
    NiInterpolator_141c32fe0* interpolator; // 0x28
    uint8_t                   unk30[4];
    float                     fixedTime;    // 0x34
    uint8_t                   unk38[0x10];
    NiQuaternion              cached;       // 0x48
};

// Evaluates the rotation at the time; falls back to identity (and returns false) when the time is invalid or the
// interpolator has no value.
bool QuaternionEvaluator_141c32fe0::FUN_141c32fe0(float time, void* target, NiQuaternion* value)
{
    if (flags & 1)
        time = fixedTime;
    if (time == DAT_142e1ee7c)
    {
        *value = DAT_145c0aa48;
        cached = *value;
        return false;
    }
    if (!interpolator->Update(time, target, &cached))
    {
        *value = DAT_145c0aa48;
        cached = *value;
        return false;
    }
    *value = cached;
    return true;
}
}   // namespace f4m_141c32fe0
