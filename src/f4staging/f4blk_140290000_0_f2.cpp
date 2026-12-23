// src/f4staging/f4blk_140290000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x140290b10
namespace f4m_140290b10 {
struct WeatherEntry;
class TESWeatherList : public BSSimpleList<WeatherEntry *> {
public:
  void CopyComponent(const TESWeatherList *apCopyWL, bool abAppend);
};
class TESRegionData;
extern bool FUN_14028c520(TESRegionData *, unsigned char);
class TESRegionData {
public:
  virtual ~TESRegionData();
  virtual bool LoadRegionData(void *);
  virtual void Initialize(void *);
  virtual unsigned GetID() const;
  virtual TESRegionData *Copy() const;
  virtual TESRegionData *Blend(const TESRegionData *) const;
  virtual void BlendInto(const TESRegionData *, unsigned);
  bool bOverride, bIgnore;
  unsigned char cPriority;
};
class TESRegionDataWeather : public TESRegionData {
public:
  TESWeatherList weatherList;
  void BlendInto(TESRegionData const *, unsigned);
};

// src: PC_PDB_2019 0x140290b10
void TESRegionDataWeather::BlendInto(TESRegionData const *apRegionData,
                                     unsigned aiTotalBlending) {
  if (!apRegionData || apRegionData->GetID() != 3 || !aiTotalBlending)
    return;
  const TESRegionDataWeather *pOther =
      static_cast<const TESRegionDataWeather *>(apRegionData);
  if (bIgnore) {
    bOverride = pOther->bOverride;
    FUN_14028c520(this, pOther->cPriority);
    weatherList.CopyComponent(&pOther->weatherList, false);
  } else if (!pOther->bIgnore) {
    if (bOverride) {
      if (pOther->bOverride && pOther->cPriority > cPriority) {
        bOverride = pOther->bOverride;
        FUN_14028c520(this, pOther->cPriority);
        weatherList.CopyComponent(&pOther->weatherList, false);
      }
    } else if (pOther->bOverride) {
      bOverride = pOther->bOverride;
      FUN_14028c520(this, pOther->cPriority);
      weatherList.CopyComponent(&pOther->weatherList, false);
    } else {
      weatherList.CopyComponent(&pOther->weatherList, true);
      int own = cPriority, other = pOther->cPriority;
      float ownWeight = float(own * own) + float((100 - own) * other);
      float otherWeight = float((100 - other) * own + other * other);
      FUN_14028c520(this, static_cast<unsigned char>(
                              floorf((ownWeight + otherWeight) * 0.005f)));
    }
  }
}
}   // namespace f4m_140290b10

// @f4 0x140290fa0
namespace f4m_140290fa0 {
class TESWorldSpace;
class TESDataHandler;
class TESObjectLAND;
class TESLandTexture : public TESForm {};
class TESObjectCELL : public TESForm {
public:
    char cellLocks[0x20];
    unsigned short sCellFlags;
};
class TESRegionPoint {
public:
    struct { float x, y; } Point;
    TESRegionPoint();
};
class TESGrass {
public:
    struct Virtuals {
        void* formMethods[103];
        unsigned char (*GetDensity)(const TESGrass*);
        void* grassProperties[5];
        float (*GetMinSlope)(const TESGrass*);
        float (*GetMaxSlope)(const TESGrass*);
        unsigned short (*GetDistanceFromWaterLevel)(const TESGrass*);
        void* setWaterDistance;
        int (*GetUnderwaterState)(const TESGrass*);
    }* vtable;
};
class TESRegionGrassObject {
public:
    virtual ~TESRegionGrassObject();
    virtual int GetID() const;
    virtual void SetParentTexture(TESLandTexture*);
    virtual TESLandTexture* GetParentTexture() const;
    virtual void unresolved_vfunc_4();
    virtual TESRegionGrassObject* Copy(TESRegionGrassObject*) const;
    virtual float GetGenerateChance(const NiPoint3&, TESWorldSpace*, bool);
    TESGrass* pObject;
    TESLandTexture* pParent;
};
extern TESDataHandler* DAT_1458cf080;
extern TESObjectCELL* FUN_140113420(TESDataHandler*,float,float,TESWorldSpace*,bool);
extern TESObjectLAND* FUN_1403b1530(TESObjectCELL*);
extern TESLandTexture* FUN_14039d760(TESObjectLAND*,const NiPoint3&);
extern float FUN_1403b4d40(TESObjectCELL*);
extern bool FUN_1403a3930(TESObjectLAND*,const NiPoint3&,float&);
extern bool FUN_1403a5350(TESObjectLAND*,const NiPoint3&,NiPoint3&,NiPoint3&);
extern float FUN_140295620(const NiPoint3& normal);
extern float FUN_1403bc9d0(TESObjectCELL*,TESRegionPoint*,int,TESRegionGrassObject*);

// src: PC_PDB_2019 0x140290fa0
float TESRegionGrassObject::GetGenerateChance(const NiPoint3& arWorldLoc, TESWorldSpace* apWorldSpace, bool abRegionTest)
{
    TESRegionPoint locAsPt;
    TESGrass* grass = pObject;
    if (!grass)
        return 0.0f;
    TESObjectCELL* cell = FUN_140113420(DAT_1458cf080, arWorldLoc.x, arWorldLoc.y, apWorldSpace, false);
    if (!cell || (cell->sCellFlags & 1))
        return 0.0f;
    float chance = grass->vtable->GetDensity(grass) * 0.01f;
    locAsPt.Point.x = arWorldLoc.x;
    locAsPt.Point.y = arWorldLoc.y;
    if (GetParentTexture()) {
        TESLandTexture* texture = FUN_14039d760(FUN_1403b1530(cell), arWorldLoc);
        if (!texture)
            return 0.0f;
        unsigned textureID = texture->iFormID;
        if (textureID != GetParentTexture()->iFormID)
            return 0.0f;
    }
    float distance = static_cast<float>(pObject->vtable->GetDistanceFromWaterLevel(pObject));
    float water = FUN_1403b4d40(cell);
    float flandheight;
    FUN_1403a3930(FUN_1403b1530(cell), arWorldLoc, flandheight);
    switch (pObject->vtable->GetUnderwaterState(pObject)) {
    case 0:
        if (flandheight < water + distance) return 0.0f;
        break;
    case 1:
        if (flandheight < water || flandheight > water + distance) return 0.0f;
        break;
    case 2:
        if (flandheight > water - distance) return 0.0f;
        break;
    case 3:
        if (flandheight > water || flandheight < water - distance) return 0.0f;
        break;
    case 4:
        if (fabsf(water - flandheight) < distance) return 0.0f;
        break;
    case 5:
        if (fabsf(water - flandheight) > distance) return 0.0f;
        break;
    case 6:
        if (flandheight > water + distance) return 0.0f;
        break;
    case 7:
        if (flandheight < water - distance) return 0.0f;
        break;
    default: return 0.0f;
    }
    NiPoint3 normal, facenormal;
    if (FUN_1403a5350(FUN_1403b1530(cell), arWorldLoc, normal, facenormal)) {
        NiPoint3 slope;
        slope.x = normal.x;
        slope.y = normal.y;
        slope.z = normal.z;
        float angle = FUN_140295620(slope);
        if (angle > pObject->vtable->GetMaxSlope(pObject) || angle < pObject->vtable->GetMinSlope(pObject))
            return 0.0f;
    }
    if (abRegionTest)
        chance *= FUN_1403bc9d0(cell, &locAsPt, 6, this);
    return chance;
}
}   // namespace f4m_140290fa0
