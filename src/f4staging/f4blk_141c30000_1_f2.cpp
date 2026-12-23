// src/f4staging/f4blk_141c30000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141c315a0
namespace f4m_141c315a0 {
class NiObjectNET;
class NiInterpolator;

struct NiInterpolatorDispatch {
    void (*objectAndOtherValueOperations[45])();
    bool (*updateBool)(NiInterpolator*, float, NiObjectNET*, bool&);
};

class NiInterpolator {
public:
    bool Update(float time, NiObjectNET* target, bool& value) {
        return m_dispatch->updateBool(this, time, target, value);
    }

private:
    const NiInterpolatorDispatch* m_dispatch;
};

class NiObject : public NiRefObject {};

class NiBlendInterpolator : public NiObject {
public:
    void ComputeNormalizedWeights();

protected:
    enum { MANAGER_CONTROLLED = 1 };

    float m_fLastTime;
    unsigned char m_interpolatorTail[4];
    unsigned char m_ucFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    unsigned char m_ucHighPriority;
    unsigned char m_ucNextHighPriority;
    struct InterpArrayItem;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_spSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighWeightSum;
    float m_fNextHighWeightSum;
    float m_fHighEaseSpinner;
};

class NiBlendBoolInterpolator : public NiBlendInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    bool UpdateSingleValue(float time, NiObjectNET* target, bool& value);
    unsigned char m_bBoolValue;
};

extern const float DAT_142e1ee7c;
extern const unsigned char DAT_142e1f308;

inline bool NiBlendBoolInterpolator::UpdateSingleValue(float time, NiObjectNET* target, bool& value) {
    if (m_ucFlags & MANAGER_CONTROLLED)
        time = m_fSingleTime;
    if (time == DAT_142e1ee7c)
        return false;
    if (m_spSingleInterpolator->Update(time, target, value)) {
        m_bBoolValue = value;
        return true;
    }

    value = false;
    m_bBoolValue = DAT_142e1f308;
    return false;
}

// src: PC_PDB_2019 0x141c315a0
bool NiBlendBoolInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) {
    bool updated = false;
    if (m_ucInterpCount == 1) {
        updated = UpdateSingleValue(fTime, pkInterpTarget, bValue);
    } else if (m_ucInterpCount != 0) {
        ComputeNormalizedWeights();
        updated = BlendValues(fTime, pkInterpTarget, bValue);
    }

    m_fLastTime = fTime;
    return updated;
}
}   // namespace f4m_141c315a0

// @f4 0x141c316c0
namespace f4m_141c316c0 {
// The state object that is asked whether the operation may proceed.
struct Self
{
    unsigned char pad18[0x18];
    uint8_t flags;            // 0x18
    unsigned char pad19[0x0f];// 0x19
    void* object;             // 0x28
    unsigned char pad30[4];   // 0x30
    float field34;            // 0x34
    unsigned char pad38[0x10];// 0x38
    uint8_t result;           // 0x48
};

extern "C" float DAT_142e1ee7c;
extern "C" uint8_t DAT_142e1f308;

// Checks the state's flag and object, then records the result.
extern "C" bool FUN_141c316c0(Self* self, float value, void* unused, uint8_t* out)
{
    if ((self->flags & 1) != 0)
        value = self->field34;

    if (value == DAT_142e1ee7c)
        return false;

    void** vtable = *(void***)self->object;
    typedef bool (*Check)(void* object);
    if (reinterpret_cast<Check>(vtable[0x168 / 8])(self->object))
    {
        self->result = *out;
        return true;
    }

    *out = 0;
    self->result = DAT_142e1f308;
    return false;
}
}   // namespace f4m_141c316c0

// @f4 0x141c31730
namespace f4m_141c31730 {
class NiObjectNET;
class NiInterpolator;
struct InterpolatorMethods {
    void* objectMethods[45];
    bool (*UpdateBool)(NiInterpolator*, float, NiObjectNET*, bool&);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
    unsigned refCount;
    unsigned refObjectState;
    float m_fLastTime;
};
class NiBlendInterpolator : public NiInterpolator {
public:
    struct InterpArrayItem {
        NiInterpolator* m_spInterpolator;
        float m_fWeight, m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner, m_fUpdateTime;
    };
    unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
    char m_cHighPriority, m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold, m_fSingleTime, m_fHighSumOfWeights,
          m_fNextHighSumOfWeights, m_fHighEaseSpinner;
    bool GetUpdateTimeForItem(unsigned char index, float& time) const;
};
extern const float DAT_142e1ee7c;
extern const unsigned char DAT_142e1f308;
inline bool NiBlendInterpolator::GetUpdateTimeForItem(unsigned char index, float& time) const {
    const InterpArrayItem& item = m_pkInterpArray[index];
    if (!item.m_spInterpolator || 0.0f == item.m_fNormalizedWeight)
        return false;
    if (m_uFlags & 1)
        time = item.m_fUpdateTime;
    return time != DAT_142e1ee7c;
}
class NiBlendBoolInterpolator : public NiBlendInterpolator {
    unsigned char m_bBoolValue;
protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
};

// src: PC_PDB_2019 0x141c31730
bool NiBlendBoolInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) {
    float totalValue = 0.0f;
    float totalWeight = 1.0f;
    bool modified = false;
    for (unsigned char i = 0; i < m_ucArraySize; ++i) {
        NiInterpolator* child = m_pkInterpArray[i].m_spInterpolator;
        if (child && m_pkInterpArray[i].m_fNormalizedWeight > 0.0f) {
            float updateTime = fTime;
            if (!GetUpdateTimeForItem(i, updateTime)) {
                totalWeight -= m_pkInterpArray[i].m_fNormalizedWeight;
                continue;
            }
            bool bvalue2;
            if (child->methods->UpdateBool(child, updateTime, pkInterpTarget, bvalue2)) {
                totalValue += (bvalue2 ? 1.0f : 0.0f) * m_pkInterpArray[i].m_fNormalizedWeight;
                modified = true;
            } else {
                totalWeight -= m_pkInterpArray[i].m_fNormalizedWeight;
            }
        }
    }
    bool result;
    if (modified) {
        result = true;
        float value = totalValue / totalWeight;
        if (value < 0.5f) {
            m_bBoolValue = false;
            bValue = false;
        } else {
            m_bBoolValue = true;
            bValue = true;
        }
    } else {
        bValue = false;
        m_bBoolValue = DAT_142e1f308;
        result = false;
    }
    return result;
}
}   // namespace f4m_141c31730

// @f4 0x141c31b00
namespace f4m_141c31b00 {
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

// src: modding community (NiColorA with its inline equality)
struct BlendColorValue {
    float r;
    float g;
    float b;
    float a;

    bool operator==(const BlendColorValue& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
};

extern BlendColorValue DAT_14384aa70;  // NiColorA INVALID_COLORA (modding-community name)

// src: RTTI (.?AVNiBlendColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendColorInterpolatorView {
    uint8_t unk00[0x48];
    BlendColorValue colorValue;  // 48
    bool validValue;             // 58
};

void FUN_141ba9bc0(BlendColorValue* color, NiStream& stream);  // NiColorA::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendColorInterpolator) and RTTI. Loads the
// base part (through the NiBlendInterpolator declaration this unit already has) and the stored color, which counts as
// valid unless it is the invalid color.
void LoadBinary(BlendColorInterpolatorView* interpolator, NiStream& stream)
{
    FUN_141c29a90(reinterpret_cast<BlendPoint3InterpolatorView*>(interpolator), stream);
    FUN_141ba9bc0(&interpolator->colorValue, stream);
    if (!(interpolator->colorValue == DAT_14384aa70)) {
        interpolator->validValue = true;
    }
}
}   // namespace f4m_141c31b00

// @f4 0x141c31be0
namespace f4m_141c31be0 {
// src: RTTI (.?AVNiBlendColorInterpolator@@); compared fields from this function
class NiBlendColorInterpolator {
public:
    virtual ~NiBlendColorInterpolator();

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

bool FUN_141c29f70(NiBlendColorInterpolator* object, NiBlendColorInterpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendColorInterpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendColorInterpolator* object, NiBlendColorInterpolator* other)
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
}   // namespace f4m_141c31be0

// @f4 0x141c31e80
namespace f4m_141c31e80 {
// src: PC_PDB_2019 0x141c31e80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiObjectNET;

// src: PDB 1.10.155 (members)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// NiInterpolator::INVALID_COLORA and NiBlendInterpolator::INVALID_TIME (src: PDB 1.10.155), static members the
// shared map does not name
extern const NiColorA DAT_14384aa70;
extern const float DAT_142e1ee7c;

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (the destructor and slot 41, the colour Update, members); the slots this function does not call
// are named by their vtable offsets (the one at 0x008 as unknownVirtual008, beside the field of that name)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
};

// src: PDB 1.10.155 (members, GetManagerControlled, GetSingleUpdateTime)
class NiBlendInterpolator : public NiInterpolator
{
public:
    // 0x01: the flag for an interpolator whose time the controller manager sets
    bool GetManagerControlled() const { return m_uFlags.GetBit(0x01); }

    // the time to update the single interpolator at, or false when it has not been set
    bool GetSingleUpdateTime(float& fTime)
    {
        if (GetManagerControlled())
        {
            fTime = m_fSingleTime;
        }

        if (fTime == DAT_142e1ee7c)
        {
            return false;
        }
        return true;
    }

protected:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    uint8_t unknown019[0xF];
    NiInterpolator* m_pkSingleInterpolator;
    uint8_t unknown030[0x4];
    float m_fSingleTime;
    uint8_t unknown038[0x10];
};

// src: PDB 1.10.155 (base, members, StoreSingleValue and its parameters)
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

private:
    NiColorA m_kColorValue;
    bool m_bValidValue;
};

// The colour of the one interpolator this blends, at its own update time: kept and returned when it gives one,
// otherwise the invalid colour is kept and returned. False when the time is not set or the update fails.
bool NiBlendColorInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;

    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kColorValue))
    {
        kValue = m_kColorValue;
        return true;
    }
    else
    {
        m_kColorValue = kValue = DAT_14384aa70;
        return false;
    }
}
}   // namespace f4m_141c31e80

// @f4 0x141c31f30
namespace f4m_141c31f30 {
struct NiColorA {
  float r, g, b, a;
  NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f,
           float alpha = 0.0f)
      : r(red), g(green), b(blue), a(alpha) {}
  NiColorA &operator*=(float s) {
    r *= s;
    g *= s;
    b *= s;
    a *= s;
    return *this;
  }
  NiColorA operator*(float s) const {
    NiColorA result(*this);
    result *= s;
    return result;
  }
  NiColorA &operator+=(const NiColorA &p) {
    r += p.r;
    g += p.g;
    b += p.b;
    a += p.a;
    return *this;
  }
};
struct NiObjectNET;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[41];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiColorA &);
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
extern const NiColorA DAT_14384aa70;
struct NiBlendColorInterpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiColorA value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != DAT_142e1ee7c;
  }
  bool BlendValues(float time, NiObjectNET *target, NiColorA &result);
};
// src: RTTI identifies the color interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendColorInterpolator::BlendValues(float time, NiObjectNET *target,
                                           NiColorA &result) {
  value = NiColorA();
  valid = false;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiColorA sample;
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
    value = DAT_14384aa70;
    result = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  result = value;
  return true;
}
}   // namespace f4m_141c31f30
