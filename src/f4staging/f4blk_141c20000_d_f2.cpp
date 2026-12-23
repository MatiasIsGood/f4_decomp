// src/f4staging/f4blk_141c20000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c2d170
namespace f4m_141c2d170 {
struct Obj_141c2d170
{
    char pad00[4];
    float value;    // 4
    bool FUN_141c2d170(const Obj_141c2d170* other) const;
};

bool FUN_141c2c040(const Obj_141c2d170* a, const Obj_141c2d170* b);

bool Obj_141c2d170::FUN_141c2d170(const Obj_141c2d170* other) const
{
    if (!FUN_141c2c040(this, other))
        return false;
    return value == other->value;
}
}   // namespace f4m_141c2d170

// @f4 0x141c2d1d0
namespace f4m_141c2d1d0 {
// src: PC_PDB_2019 0x141c2d1d0

class NiAnimationKey {
public:
	enum KeyType {
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
	static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucSize)
	{
		return (NiFloatKey*)((char*)this + uiIndex * ucSize);
	}

	float m_fValue;
};

typedef void (*NiFloatKeyInterpFunction)(float fTime, NiFloatKey* pkKey0, NiFloatKey* pkKey1, float* pfResult);
extern NiFloatKeyInterpFunction DAT_145c0aca0[];

float NiFloatKey::GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
	if (uiNumKeys == 1 || fTime == -FLT_MAX)
		return pkKeys->m_fValue;

	unsigned int uiLastKey = uiNumKeys - 1;
	unsigned int uiLast = uiLastIdx;
	float fTime0 = pkKeys->GetKeyAt(uiLast, ucSize)->m_fTime;
	if (fTime < fTime0) {
		uiLast = 0;
		fTime0 = pkKeys->m_fTime;
	}

	unsigned int uiNext = uiLast + 1;
	float fTime1 = 0.0f;
	while (uiNext <= uiLastKey) {
		fTime1 = pkKeys->GetKeyAt(uiNext, ucSize)->m_fTime;
		if (fTime <= fTime1)
			break;
		fTime0 = fTime1;
		++uiNext;
		++uiLast;
	}

	float fResult;
	if (uiNext < uiNumKeys) {
		float fNormTime = (fTime - fTime0) / (fTime1 - fTime0);
		DAT_145c0aca0[eType](fNormTime, pkKeys->GetKeyAt(uiLast, ucSize), pkKeys->GetKeyAt(uiNext, ucSize), &fResult);
	} else {
		fResult = pkKeys->GetKeyAt(uiLast, ucSize)->m_fValue;
	}
	uiLastIdx = uiLast;
	return fResult;
}
}   // namespace f4m_141c2d1d0

// @f4 0x141c2d3a0
namespace f4m_141c2d3a0 {
struct KeyF { float time; float value; };
float FUN_141c2d1d0(unsigned lo, const char* table, int a, unsigned count, unsigned* tmp, uint8_t stride);
extern float DAT_145c0b828;

float FUN_141c2d3a0(float t, const char* table, int a, unsigned count, uint8_t stride)
{
    if (count != 0) {
        const KeyF* first = (const KeyF*)table;
        if (t < first->time)
            return first->value;
        unsigned last = (count - 1) * stride;
        const KeyF* end = (const KeyF*)(table + last);
        if (t > end->time)
            return end->value;
        unsigned tmp = 0;
        return FUN_141c2d1d0(last, table, a, count, &tmp, stride);
    }
    return DAT_145c0b828;
}
}   // namespace f4m_141c2d3a0

// @f4 0x141c2d7e0
namespace f4m_141c2d7e0 {
class NiAnimationKey
{
public:
    float m_fTime;

protected:
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    bool operator==(const NiColorA& q) const
    {
        return r == q.r &&
               g == q.g &&
               b == q.b &&
               a == q.a;
    }
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_color;

protected:
    // src: PC_PDB_2019 0x141c2d7e0
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiColorKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiColorKey& colKey0 = (const NiColorKey&)key0;
    const NiColorKey& colKey1 = (const NiColorKey&)key1;

    return colKey0.m_color == colKey1.m_color;
}
}   // namespace f4m_141c2d7e0

// @f4 0x141c2d860
namespace f4m_141c2d860 {
struct KeyColor {
  float r, g, b, a;
  KeyColor() : r(0), g(0), b(0), a(0) {}
  KeyColor &operator=(const KeyColor &color) {
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    return *this;
  }
};
struct ColorKey {
  float time;
  KeyColor value;
  const ColorKey *at(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const ColorKey *>(
        reinterpret_cast<const unsigned char *>(this) + index * stride);
  }
};
typedef void (*ColorInterpolation)(float, const ColorKey *, const ColorKey *,
                                   KeyColor &);
extern ColorInterpolation DAT_145c0ad30[];

KeyColor FUN_141c2d860(float time, const ColorKey *keys, int type,
                       unsigned count, unsigned &lastIndex,
                       unsigned char stride) {
  if (count == 1 || time == -FLT_MAX)
    return keys->value;
  unsigned first = lastIndex;
  float firstTime = keys->at(first, stride)->time;
  if (time < firstTime) {
    first = 0;
    firstTime = keys->time;
  }
  float nextTime = 0.0f;
  unsigned next = first + 1;
  for (; next < count; ++next) {
    nextTime = keys->at(next, stride)->time;
    if (time <= nextTime)
      break;
    firstTime = nextTime;
    ++first;
  }
  if (next >= count)
    next = count - 1;
  ColorInterpolation interpolate = DAT_145c0ad30[type];
  float fraction = 1.0f;
  if (nextTime != firstTime)
    fraction = (time - firstTime) / (nextTime - firstTime);

  KeyColor result;
  interpolate(fraction, keys->at(first, stride), keys->at(next, stride),
              result);
  lastIndex = first;
  return result;
}
}   // namespace f4m_141c2d860

// @f4 0x141c2da80
namespace f4m_141c2da80 {
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float m_fTime;
};

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA DAT_145c0b840;

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;

    NiColorKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiColorKey*)((uint8_t*)this + uiIndex * ucKeySize);
    }

    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

protected:
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
};

// src: PC_PDB_2019 0x141c2da80
NiColorA NiColorKey::GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(0, ucSize)->m_Color;

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_Color;

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return DAT_145c0b840;
}
}   // namespace f4m_141c2da80

// @f4 0x141c2de10
namespace f4m_141c2de10 {
class NiAnimationKey
{
public:
    float m_fTime;

protected:
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW &&
               m_fX == q.m_fX &&
               m_fY == q.m_fY &&
               m_fZ == q.m_fZ;
    }
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;

protected:
    // src: PC_PDB_2019 0x141c2de10
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiRotKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiRotKey& rotKey0 = (const NiRotKey&)key0;
    const NiRotKey& rotKey1 = (const NiRotKey&)key1;

    return rotKey0.m_quat == rotKey1.m_quat;
}
}   // namespace f4m_141c2de10

// @f4 0x141c2de90
namespace f4m_141c2de90 {
struct KeyQuaternion {
  float w, x, y, z;

  KeyQuaternion FUN_141ba8bc0() const;
  KeyQuaternion &operator=(const KeyQuaternion &rhs) {
    w = rhs.w;
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  float dot(const KeyQuaternion &rhs) const {
    return w * rhs.w + x * rhs.x + y * rhs.y + z * rhs.z;
  }
};

struct RotationKey {
  float time;
  KeyQuaternion rotation;
  RotationKey *at(unsigned i, unsigned char stride) {
    return reinterpret_cast<RotationKey *>(reinterpret_cast<char *>(this) +
                                           i * stride);
  }
};

void FUN_141c2de90(RotationKey *keys, unsigned count, unsigned char stride) {
  for (unsigned i = 0; i < count - 1; ++i) {
    RotationKey *current = keys->at(i, stride);
    RotationKey *next = keys->at(i + 1, stride);
    if (current->rotation.dot(next->rotation) < 0.0f) {
      KeyQuaternion &rotation = next->rotation;
      rotation = rotation.FUN_141ba8bc0();
    }
  }
  for (unsigned i = 0; i < count; ++i) {
    RotationKey *key = keys->at(i, stride);

    if (key->rotation.w < -1.0f)
      key->rotation.w = -1.0f;
    else if (key->rotation.w > 1.0f)
      key->rotation.w = 1.0f;
  }
}
}   // namespace f4m_141c2de90
