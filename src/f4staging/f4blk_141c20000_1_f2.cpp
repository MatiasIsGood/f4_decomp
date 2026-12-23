// src/f4staging/f4blk_141c20000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c216e0
namespace f4m_141c216e0 {
// src: PC_PDB_2019 0x141c216e0
// NiPathInterpolator::IsEqual: after the key-based interpolator comparison, the
// path and percentage data objects, the cached partial-length table, the length
// and curve parameters and the state flags must all agree.


class NiObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;      // 0x08
    unsigned int m_uiUnk0C;         // 0x0c
};

class NiObject : public NiRefObject
{
public:
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual bool IsEqual(NiObject* pkObject);   // 0xf8
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                               // 0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NiPosData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    unsigned int m_uiUnk10;         // 0x10
};

class NiFloatData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

template <class T>
class NiTFlags
{
public:
    unsigned short m_usFlags;       // 0x00

    bool GetBit(unsigned int uiBit) const
    {
        return ((m_usFlags >> uiBit) & 1) != 0;
    }
};

struct NiQuaternion
{
    float x, y, z, w;
};

class NiKeyBasedInterpolator : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    unsigned int m_uiUnk10;         // 0x10
    unsigned int m_uiUnk14;         // 0x14
};

// NiKeyBasedInterpolator::IsEqual, the base-class comparison this one extends.
extern "C" bool FUN_141c2c9c0(NiKeyBasedInterpolator* pkInterpolator, NiObject* pkObject);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    enum BankDir
    {
        BANK_NONE = 0,
        BANK_FIXED = 1,
        BANK_FIXED_UP = 2,
        BANK_FIXED_LEFT = 3
    };

    NiTFlags<unsigned short> m_uFlags;      // 0x18
    unsigned short m_usUnk1A;               // 0x1a
    unsigned int m_uiLastPathIdx;           // 0x1c
    unsigned int m_uiLastPctIdx;            // 0x20
    unsigned int m_uiUnk24;                 // 0x24
    NiPointer<NiPosData> m_spPathData;      // 0x28
    NiPointer<NiFloatData> m_spPctData;     // 0x30
    float* m_pfPartialLength;               // 0x38
    float m_fTotalLength;                   // 0x40
    float m_fMaxBankAngle;                  // 0x44
    float m_fSmoothing;                     // 0x48
    short m_sFollowAxis;                    // 0x4c
    unsigned short m_usUnk4E;               // 0x4e
    float m_fMaxCurvature;                  // 0x50
    BankDir m_eBankDir;                     // 0x54
    NiQuaternion m_kRotation;               // 0x58
    NiPoint3 m_kPosition;                   // 0x68
    float m_fLastTime;                      // 0x74
};

bool NiPathInterpolator::IsEqual(NiObject* pkObject)
{
    NiPathInterpolator* pkPath = (NiPathInterpolator*) pkObject;

    if (FUN_141c2c9c0(this, pkObject) &&
        (!m_spPathData || pkPath->m_spPathData) &&
        (m_spPathData || !pkPath->m_spPathData) &&
        (!m_spPathData || m_spPathData->IsEqual(pkPath->m_spPathData)) &&
        (!m_spPctData || pkPath->m_spPctData) &&
        (m_spPctData || !pkPath->m_spPctData) &&
        (!m_spPctData || m_spPctData->IsEqual(pkPath->m_spPctData)) &&
        (!m_pfPartialLength || pkPath->m_pfPartialLength) &&
        (m_pfPartialLength || !pkPath->m_pfPartialLength) &&
        (!m_pfPartialLength ||
            memcmp(m_pfPartialLength, pkPath->m_pfPartialLength,
                (m_spPathData ? m_spPathData->m_uiUnk10 : 0) * 4) == 0) &&
        (m_fTotalLength == pkPath->m_fTotalLength) &&
        (m_uFlags.GetBit(0) == pkPath->m_uFlags.GetBit(0)) &&
        (m_uFlags.GetBit(1) == pkPath->m_uFlags.GetBit(1)) &&
        (m_eBankDir == pkPath->m_eBankDir) &&
        (m_uFlags.GetBit(2) == pkPath->m_uFlags.GetBit(2)) &&
        (m_uFlags.GetBit(3) == pkPath->m_uFlags.GetBit(3)) &&
        (m_uFlags.GetBit(4) == pkPath->m_uFlags.GetBit(4)) &&
        (m_uFlags.GetBit(5) == pkPath->m_uFlags.GetBit(5)) &&
        (m_fMaxBankAngle == pkPath->m_fMaxBankAngle) &&
        (m_fSmoothing == pkPath->m_fSmoothing) &&
        (m_sFollowAxis == pkPath->m_sFollowAxis) &&
        (m_uFlags.GetBit(6) == pkPath->m_uFlags.GetBit(6)))
    {
        return true;
    }

    return false;
}
}   // namespace f4m_141c216e0

// @f4 0x141c21ba0
namespace f4m_141c21ba0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  float entry[3][4];
};
struct NiQuaternion {
  float w, x, y, z;
  NiQuaternion &operator=(const NiQuaternion &q) {
    w = q.w;
    x = q.x;
    y = q.y;
    z = q.z;
    return *this;
  }
  void FUN_141ba94c0(const NiMatrix3 &m);
};
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  void invalidate() {
    translation.x = -FLT_MAX;
    rotation.x = -FLT_MAX;
    scale = -FLT_MAX;
  }
};
extern const NiPoint3 DAT_14384aa60;
struct KeyData {
  char object[0x10];
  unsigned count;
  const char *keys;
  int type;
  unsigned char stride;
};
typedef void (*PositionInterpolation)(float, const char *, const char *,
                                      NiPoint3 &);
extern PositionInterpolation DAT_145c0acd0[];
extern float FUN_141c2d1d0(float, const char *, int, unsigned, unsigned &,
                           unsigned char);
struct NiPathInterpolator {
  char objectState[0x10];
  float time;
  unsigned state;
  unsigned short flags;
  char pathSettings[6];
  unsigned lastIndex;
  KeyData *path, *percent;
  char curveSettings[0x20];
  NiQuaternion rotation;
  NiPoint3 position;
  float lastUpdate;
  unsigned char follow() const {
    return static_cast<unsigned char>(flags >> 5) & 1;
  }
  void FUN_141c23160(float, unsigned &, unsigned &, float &);
  void FUN_141c22410(unsigned, unsigned, float, NiMatrix3 &);
  bool Update(float time, void *target, NiQuatTransform &out);
};
// src: NiPathInterpolator RTTI, transform update virtual.
bool NiPathInterpolator::Update(float sampleTime, void *target,
                                NiQuatTransform &out) {
  if (sampleTime == time) {
    if (position == DAT_14384aa60) {
      out.invalidate();
      return false;
    }
    out.translation = position;
    if (follow())
      out.rotation = rotation;
    return true;
  }
  if (!percent)
    return false;
  const char *keys = percent->keys;
  unsigned count = percent->count;
  int type = percent->type;
  unsigned char stride = percent->stride;
  if (!keys || !path || !path->keys)
    return false;
  float value = FUN_141c2d1d0(sampleTime, keys, type, count, lastIndex, stride);
  unsigned first, second;
  struct Sample {
    float fraction;
    NiPoint3 point;
  };
  Sample sample;
  FUN_141c23160(value, first, second, sample.fraction);
  if (follow()) {
    NiMatrix3 frame;
    FUN_141c22410(first, second, sample.fraction, frame);
    rotation.FUN_141ba94c0(frame);
  }
  keys = 0;
  if (path) {
    type = path->type;
    stride = path->stride;
    keys = path->keys;
  } else {
    type = 0;
    stride = 0;
  }
  DAT_145c0acd0[type](sample.fraction, keys + first * stride,
                      keys + second * stride, sample.point);
  position = sample.point;
  out.translation = position;
  if (follow())
    out.rotation = rotation;
  lastUpdate = sampleTime;
  return true;
}
}   // namespace f4m_141c21ba0
