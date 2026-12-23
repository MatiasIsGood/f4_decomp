// src/f4staging/f4blk_141c20000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x141c2b090
namespace f4m_141c2b090 {
// src: PC_PDB_2019 0x141c2b090 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor and slot 31, IsEqual, with its parameter); the slots this function does not call
// are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void unknown008();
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
    virtual bool IsEqual(NiObject* pObject);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiBlendInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
};

// True when kDest blends an equal interpolator with the same weights, priority and ease spinner.
bool NiBlendInterpolator::InterpArrayItem::IsEqual(InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_fWeight != kDest.m_fWeight || m_fNormalizedWeight != kDest.m_fNormalizedWeight ||
        m_cPriority != kDest.m_cPriority || m_fEaseSpinner != kDest.m_fEaseSpinner)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c2b090

// @f4 0x141c2b120
namespace f4m_141c2b120 {
struct Interp_141c2b120;
void FUN_141c2be10(Interp_141c2b120* interp, float* a, float* b, int flag);

struct Item_141c2b120
{
    Interp_141c2b120* interp;         // 0x00
    char pad[0x18];
};

struct Blend_141c2b120
{
    char pad00[0x19];
    uint8_t count;                    // 0x19
    uint8_t mode;                     // 0x1a
    uint8_t special;                  // 0x1b
    char pad1c[4];
    Item_141c2b120* items;            // 0x20
    Interp_141c2b120* single;         // 0x28

    Interp_141c2b120* Get(uint8_t i) const
    {
        if (mode == 1 && i == special)
            return single;
        return items[i].interp;
    }

    void FUN_141c2b120(float& start, float& end);
};

void Blend_141c2b120::FUN_141c2b120(float& start, float& end)
{
    start = 3.402823466e+38f;
    end = -3.402823466e+38f;
    int n = count;
    for (uint8_t i = 0; i < n; ++i)
    {
        Interp_141c2b120* interp = Get(i);
        if (interp)
        {
            float lo = 0.0f;
            float hi = 0.0f;
            FUN_141c2be10(interp, &lo, &hi, 0);
            start = start < lo ? start : lo;
            end = end > hi ? end : hi;
        }
    }
}
}   // namespace f4m_141c2b120

// @f4 0x141c2b8c0
namespace f4m_141c2b8c0 {
class NiObjectNET;
extern const float DAT_142e1ee7c;
extern const float DAT_142c4b1f4;
class NiQuaternion { public: float w, x, y, z; };
class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
    void MakeInvalid() { m_kTranslate.x = -FLT_MAX; m_kRotate.x = -FLT_MAX; m_fScale = -FLT_MAX; }
};
class TreadInterpolator {
public:
    typedef bool (*UpdateFn)(TreadInterpolator*, float, NiObjectNET*, NiQuatTransform&);
    UpdateFn* vtable;
    float GetLerpDelta() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x28); }
};
class BSBlendTreadTransfInterpolator {
    TreadInterpolator* SingleInterpolator() const {
        return *reinterpret_cast<TreadInterpolator* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c2b8c0
bool BSBlendTreadTransfInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue) {
    const char* base = reinterpret_cast<const char*>(this);
    if (base[0x18] & 1) fTime = *reinterpret_cast<const float*>(base + 0x34);
    if (fTime == DAT_142e1ee7c) {
        kValue.MakeInvalid();
        return false;
    }
    TreadInterpolator* single = SingleInterpolator();
    if (single->vtable[40](single, fTime, pkInterpTarget, kValue)) {
        float& fCurrLerp = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x48);
        fCurrLerp += SingleInterpolator()->GetLerpDelta();
        if (fCurrLerp > 1.0f) fCurrLerp -= 1.0f;
        else if (fCurrLerp < 0.0f) fCurrLerp += 1.0f;
        if (DAT_142c4b1f4 != kValue.m_kRotate.x) {
            NiQuaternion q = kValue.m_kRotate;
            float inv = 1.0f / sqrtf(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z);
            q.w *= inv; q.x *= inv; q.y *= inv; q.z *= inv;
            kValue.m_kRotate = q;
        }
        return true;
    }
    kValue.MakeInvalid();
    return false;
}
}   // namespace f4m_141c2b8c0

// @f4 0x141c2ba20
#pragma push_macro("VF")
namespace f4m_141c2ba20 {
class NiObjectNET;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(const NiQuaternion &q) : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
};

extern const NiPoint3 DAT_14384a538;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion DAT_145c0a848; // NiQuatTransform::INVALID_ROTATE
extern const float DAT_142e1ee7c;        // NiInterpolator::INVALID_TIME
extern const float DAT_142e1ce4c;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(DAT_14384a538), m_kRotate(DAT_145c0a848), m_fScale(DAT_142e1ce4c) {}
  void MakeTranslateInvalid() { m_kTranslate.x = -FLT_MAX; }
  void MakeRotateInvalid() { m_kRotate.m_fX = -FLT_MAX; }
  void MakeScaleInvalid() { m_fScale = -FLT_MAX; }
  void MakeInvalid() {
    MakeTranslateInvalid();
    MakeRotateInvalid();
    MakeScaleInvalid();
  }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

#define VF(n) virtual void Method##n();

class NiInterpolator {
public:
  virtual ~NiInterpolator();
  VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16)
  VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23) VF(24) VF(25) VF(26) VF(27) VF(28) VF(29) VF(30) VF(31)
  VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39)
  virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
  unsigned int m_uiRefCount;
  unsigned int pad0c;
  float m_fLastTime;
  unsigned int pad14;
};

class BSTreadTransfInterpolator : public NiInterpolator {
public:
  char pad18[0x28 - 0x18];
  float fCurrLerp;
};

class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiInterpolator *m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner;
    float m_fUpdateTime;
  };
  bool GetManagerControlled() const { return (m_uFlags & 1) != 0; }

  unsigned char m_uFlags;
  unsigned char m_ucArraySize;
  unsigned char m_ucInterpCount;
  unsigned char m_ucSingleIdx;
  char m_cHighPriority;
  char m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold;
  float m_fSingleTime;
  float m_fHighSumOfWeights;
  float m_fNextHighSumOfWeights;
  float m_fHighEaseSpinner;
  float pad44;
};

class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
protected:
  bool BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
  float fCurrLerp;
};

// src: PC_PDB_2019 0x141c2ba20
bool BSBlendTreadTransfInterpolator::BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
  float fLerp = 0.0f;
  for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
    InterpArrayItem &kItem = m_pkInterpArray[uc];
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 0.0f) {
      float fUpdateTime = fTime;
      if (GetManagerControlled())
        fUpdateTime = kItem.m_fUpdateTime;
      if (fUpdateTime != DAT_142e1ee7c) {
        NiQuatTransform kTransform;
        if (kItem.m_spInterpolator->Update(fUpdateTime, pkInterpTarget, kTransform))
          fLerp += static_cast<BSTreadTransfInterpolator *>(kItem.m_spInterpolator)->fCurrLerp * kItem.m_fNormalizedWeight;
      }
    }
  }
  fCurrLerp += fLerp;
  if (fCurrLerp > 1.0f)
    fCurrLerp -= 1.0f;
  else if (fCurrLerp < 0.0f)
    fCurrLerp += 1.0f;
  kValue.MakeInvalid();
  return true;
}
}   // namespace f4m_141c2ba20
#pragma pop_macro("VF")

// @f4 0x141c2be10
namespace f4m_141c2be10 {
struct RangeOwner_141c2be10 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual bool unk1d8();
};

void FUN_141c2be10(RangeOwner_141c2be10* owner, float* minValue, float* maxValue, bool clamp)
{
    owner->unk1d8();
    if (clamp)
    {
        if (*minValue < 0.0f || *minValue > *maxValue)
        {
            *minValue = 0.0f;
            *maxValue = 0.0f;
        }
    }
}
}   // namespace f4m_141c2be10
