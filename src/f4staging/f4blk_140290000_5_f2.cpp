// src/f4staging/f4blk_140290000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>
#include <stddef.h>

// @f4 0x140295070
namespace f4m_140295070 {
// Last dimensions computed by TESRegionObject::GetDimension (all zero when nothing has been measured yet).
extern float DAT_1458e2904;   // flastXDim
extern float DAT_1458e2908;   // flastYDim
extern float DAT_1458e290c;   // fLastDiagonalDim

class TESBoundObject;

class TESBoundObject : public TESForm
{
public:
	virtual ~TESBoundObject();
};

class TESRegionObjectBase
{
public:
	float	fUnknown00;
};

class TESRegionObjectList;

class TESRegionObject : public TESRegionObjectBase
{
public:
	struct REGION_OBJECT_DATA
	{
		uint32_t	uiData[12];
	};

	float	GetDimension(bool abX, bool abY) const;

	TESForm				*pForm;
	REGION_OBJECT_DATA	Data;
	TESRegionObjectList	*pChildren;
	TESRegionObject		*pParent;
};

// src: PC_PDB_2019 0x140295070
float TESRegionObject::GetDimension(bool abX, bool abY) const
{
	if (!pForm)
		return 0.0f;

	TESBoundObject *pObject = dynamic_cast<TESBoundObject *>(pForm);
	if (!pObject)
		return 0.0f;

	float fXDim = 0.0f;
	float fYDim = 0.0f;
	float fDiagonalDim = 0.0f;
	if (DAT_1458e2904 != 0.0f || DAT_1458e2908 != 0.0f)
	{
		fDiagonalDim = sqrtf(fXDim * fXDim + fYDim * fYDim);
		DAT_1458e2904 = fXDim;
		DAT_1458e2908 = fYDim;
		DAT_1458e290c = fDiagonalDim;
	}

	if (abX)
	{
		if (abY)
			return DAT_1458e290c;
		return DAT_1458e2904;
	}
	if (abY)
		return DAT_1458e2908;
	return 0.0f;
}
}   // namespace f4m_140295070

// @f4 0x1402951e0
namespace f4m_1402951e0 {
struct MemoryManager;
struct TESForm;
struct TESRegionObject;
struct RegionLink {
  TESRegionObject *item;
  RegionLink *next;
};
struct RegionChildren {
  void *methods;
  RegionLink head;
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool);
extern TESRegionObject *FUN_140294790(void *, TESRegionObject *, TESForm *,
                                      unsigned short);
extern void FUN_140295140(TESRegionObject *);
extern void FUN_140295fc0(RegionChildren *, RegionChildren *);
struct TESRegionObject {
  void *methods;
  TESForm *form;
  float density;
  unsigned char clustering, minSlope, maxSlope, flags;
  unsigned short radius, parentRadius;
  float minHeight, maxHeight, sink, sinkVariance, sizeVariance;
  short angleX, angleY, angleZ;
  unsigned color;
  unsigned rgb() const { return color & 0xffffff; }
  unsigned char alpha() const {
    return static_cast<unsigned char>(color >> 24);
  }
  void setRGB(unsigned value) {
    color |= 0xffffff;
    color &= (value | 0xff000000);
  }
  void setAlpha(unsigned char value) {
    color |= 0xff000000;
    color &= ((unsigned(value) << 24) | 0xffffff);
  }

  RegionChildren *children;
  TESRegionObject *parent;
};
static int clampAngle(short v, short lo, short hi) {
  if (v < lo)
    v = lo;
  if (v > hi)
    return hi;
  return v;
}
static void setAngles(TESRegionObject *dest, short x, short y, short z) {
  dest->angleX = clampAngle(x, -180, 180);
  dest->angleY = clampAngle(y, -180, 180);
  dest->angleZ = clampAngle(z, -180, 180);
}
// src: TESRegionObject constructor and its child list
TESRegionObject *FUN_1402951e0(TESRegionObject *source,
                               unsigned char copyChildren,
                               TESRegionObject *dest) {
  if (!dest) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *storage =
        FUN_141b0efd0(&DAT_1438cc980, sizeof(TESRegionObject), 0, false);
    dest = storage ? FUN_140294790(storage, source->parent, source->form,
                                   source->parentRadius)
                   : 0;
  }
  float density = source->density;
  if (density >= 0 && density <= 100 && density != dest->density) {
    dest->density = density;
    FUN_140295140(dest);
  }
  unsigned char clustering = source->clustering;
  if (clustering <= 100 && clustering != dest->clustering) {
    dest->clustering = clustering;
    FUN_140295140(dest);
  }
  {
    unsigned char value = source->minSlope;
    if (dest->parent)
      value = dest->parent->minSlope > value ? dest->parent->minSlope : value;
    if (value <= 90 && value <= dest->maxSlope && value != dest->minSlope) {
      dest->minSlope = value;
      RegionLink *link = dest->children ? &dest->children->head : 0;
      if (dest->parent) {
        if (dest->minSlope < dest->parent->minSlope)
          dest->minSlope = dest->parent->minSlope;
        if (dest->maxSlope > dest->parent->maxSlope)
          dest->maxSlope = dest->parent->maxSlope;
      }
      while (link && link->item) {
        FUN_140295140(link->item);
        link = link->next;
      }
    }
  }
  {
    unsigned char value = source->maxSlope;
    if (dest->parent)
      value = dest->parent->maxSlope < value ? dest->parent->maxSlope : value;
    if (value <= 90 && value >= dest->minSlope && value != dest->maxSlope) {
      dest->maxSlope = value;
      RegionLink *link = dest->children ? &dest->children->head : 0;
      if (dest->parent) {
        if (dest->minSlope < dest->parent->minSlope)
          dest->minSlope = dest->parent->minSlope;
        if (dest->maxSlope > dest->parent->maxSlope)
          dest->maxSlope = dest->parent->maxSlope;
      }
      while (link && link->item) {
        FUN_140295140(link->item);
        link = link->next;
      }
    }
  }
  if (source->parentRadius != dest->parentRadius) {
    dest->parentRadius = source->parentRadius;
    FUN_140295140(dest);
  }
  if (source->radius >= dest->parentRadius && source->radius != dest->radius) {
    dest->radius = source->radius;
    FUN_140295140(dest);
  }
  if (source->minHeight != dest->minHeight &&
      source->minHeight <= dest->maxHeight) {
    dest->minHeight = source->minHeight;
    FUN_140295140(dest);
  }
  if (source->maxHeight != dest->maxHeight &&
      source->maxHeight >= dest->minHeight) {
    dest->maxHeight = source->maxHeight;
    FUN_140295140(dest);
  }
  dest->sink = source->sink;
  float variance = source->sizeVariance;
  if (variance > 100)
    variance = 100;
  else if (variance < -100)
    variance = -100;
  dest->sizeVariance = variance;
  dest->sinkVariance = fabsf(source->sinkVariance);
  dest->flags = source->flags;
  dest->setRGB(source->rgb());
  dest->setAlpha(source->alpha());
  setAngles(dest, source->angleX, source->angleY, source->angleZ);
  if (copyChildren == 1)
    FUN_140295fc0(source->children, dest->children);
  RegionLink *link = dest->children ? &dest->children->head : 0;
  for (; link && link->item; link = link->next)
    link->item->parent = dest;
  return dest;
}
}   // namespace f4m_1402951e0

// @f4 0x140295620
namespace f4m_140295620 {
// src: reasoned name. Angle between a vector and the +Z axis: unitizes a copy (Gamebryo NiPoint3::Unitize shape,
// epsilon 1e-6) and returns acos of its z over the original length.

// src: Gamebryo (NiPoint3)
struct NiPoint3
{
    float Length() const { return sqrtf(y * y + x * x + z * z); }
    float Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float recip = 1.0f / length;
            x *= recip;
            y *= recip;
            z *= recip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }

    float x, y, z;
};

float AngleFromUp(const NiPoint3& vector)
{
    NiPoint3 unit = vector;
    float length = unit.Unitize();
    return acosf(unit.z / length);
}
}   // namespace f4m_140295620
