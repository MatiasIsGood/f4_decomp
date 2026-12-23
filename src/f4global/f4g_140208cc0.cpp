#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <float.h>

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};

class hknpCollisionFilter : public hkReferencedObject {
public:
  explicit hknpCollisionFilter(hkUint8 type) : m_type(type) {}
  hkUint8 m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hknpBSCustomCollisionFilter()
      : hknpCollisionFilter(4), CollideAgainstLayers(0x37c16777eULL), CustomFilter(0) {}
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
};

class hknpWorld {};

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
  char state[0x60];
  hknpBSWorld *spWorldNP;
};

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
namespace hkTrait {
template <> struct IsPodType<hknpBodyId> {
  typedef TypeIsPod type;
};
} // namespace hkTrait
static __forceinline void SetXYZ(hkVector4f &arOut, float afX, float afY, float afZ) {
  arOut(0) = afX;
  arOut(1) = afY;
  arOut(2) = afZ;
  arOut(3) = 0.0f;
}
struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
};
template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      hkArray<T>::clear();
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class BGSMaterialType {
public:
  char materialData[0x68];
  unsigned uiMaterialID;
};

class TESWaterForm {
public:
  char waterData[0xa0];
  BGSMaterialType *pMaterialType;
};

struct LOADED_REF_DATA {
  char sceneData[16];
  TESWaterForm *pCurrentWaterType;
};

class TESObjectCELL;
class TESObjectLAND;
class NiAVObject;
class TESLandTexture;
class TESDataHandler;
class TESWorldSpace;
class TES {
public:
  char worldData[0x58];
  TESObjectCELL *interiorCell;
};

class hknpShape;
class hknpBody {
public:
  char state[0x48];
  const hknpShape *m_shape;
};

class CFilter {
public:
  unsigned value;
  CFilter(unsigned mask) : value(mask) {}
};

class __declspec(align(16)) bhkPickData {
public:
  char castState[0xa8];
  unsigned hitShapeKey;
  char hitState[0x1c];
  hkUlong CustomCollideLayers;
  char collectorState[16];
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  ~bhkPickData();
};

struct COORD_DATA {
  char coordData[0x18];
  unsigned char block;
  char samples[0x23];
  unsigned short vertexIndex;
  char textureData[0x12];
};

class BGSDefaultObject;
extern BGSDefaultObject DAT_1458e0118;
extern TES *DAT_145aa4288;
extern TESDataHandler *DAT_1458cf080;
extern Actor *DAT_145aa4388;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
    }
  } else {
    spSmartPointerOut = static_cast<TESObjectREFR *>(nullptr);
  }
  return spSmartPointerOut != nullptr;
}

extern ObjectRefHandle DAT_1458dfdbc, DAT_1458df96c;
extern unsigned DAT_142e3ec9c;
extern unsigned char DAT_1458df5ee;
extern bool DAT_1458e0948, DAT_1458df5e8, DAT_1458df5e9, DAT_1436dba82;
extern float DAT_1458df638, DAT_1458dfee0;
extern NiPoint3 DAT_1438487d0;
extern __declspec(thread) bool DAT_146a8d539;
extern bool FUN_1401f4960(class TESObjectREFR const &arWorkshop, class TESObjectREFR const &arRef);
extern class TESObjectCELL *FUN_1400f8c40(TES *self, class NiPoint3 aLocation);
extern int FUN_140217150(class TESObjectREFR const &arRef);
extern float FUN_140410b80(TESObjectREFR const *self);
extern bool FUN_1403b4d90(TESObjectCELL *self, class NiPoint3 const &arPos, float &arHeight,
                          ObjectRefHandle *aphOutWaterRef);
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern void FUN_141d6d8d0(hknpBSWorld const *self);
extern void FUN_14151f470(hknpWorld const *self, struct hknpAabbQuery const &query,
                          hkArray<hknpBodyId> &hitsOut);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);
extern class NiAVObject *FUN_141d8c5f0(class hknpBSWorld const &arWorld, struct hknpBodyId aBodyId);
extern class TESObjectREFR *FUN_140408580(class NiAVObject *apAVObjectIn);
extern class TESWorldSpace *FUN_1400f7a80(TES const *self);
extern class TESObjectCELL *FUN_140113420(TESDataHandler *self, float afX, float afY,
                                          class TESWorldSpace *apWorldSpace, bool abCreateCell);
extern float FUN_140d86f30(Actor const *self, class NiPoint3 const &arPoint, class TESObjectCELL *apCell,
                           ObjectRefHandle *aphOutWaterHandle);
extern unsigned int FUN_140216e90();
extern class NiAVObject *FUN_1400fbe70(TES *self, class bhkPickData &arResult);
extern bool FUN_141d72fd0(bhkPickData const *self);
extern class hknpBody const *FUN_141d72c70(bhkPickData const *self);
extern unsigned int FUN_141d8c310(class hknpShape const *apShape, unsigned int aKey);
extern class TESObjectLAND *FUN_1403b1530(TESObjectCELL *self);
extern bool FUN_1403a2390(TESObjectLAND const *self, struct COORD_DATA *cdata, class NiPoint3 const &coord,
                          unsigned int auiFlags);
extern class TESLandTexture *FUN_14039d7b0(TESObjectLAND *self, unsigned char acBlock,
                                           unsigned short asVertIndex);
extern unsigned int FUN_1403ab690(TESLandTexture const *self);
extern bool FUN_140214030(unsigned int aeMaterial, class BGSDefaultObject const &arMaterialObject);
extern bool FUN_1403f4070(TESObjectREFR const *self);

struct WorldReadLock {
  int mode;
  hknpBSWorld *world;
  WorldReadLock(bhkWorld *owner) : mode(0), world(0) {
    if (!DAT_146a8d539) {
      if (owner) {
        world = owner->spWorldNP;
        if (world)
          FUN_141d6d8d0(world);
      }
    } else
      mode = 2;
  }
  __forceinline ~WorldReadLock() {
    if (world) {
      if (mode == 0)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

static __forceinline unsigned GetPlacementMaterial(const NiPoint3 &pos) {
  TESObjectCELL *ground = DAT_145aa4288->interiorCell;
  bool interior = ground != 0;
  if (!interior) {
    TESDataHandler *handler = DAT_1458cf080;
    ground = FUN_140113420(handler, pos.x, pos.y, FUN_1400f7a80(DAT_145aa4288), false);
  }

  unsigned material = 0;
  if (!ground)
    return 0;
  if (FUN_140d86f30(DAT_145aa4388, pos, ground, 0) > 0.0f) {
    LOADED_REF_DATA *loaded = DAT_145aa4388->pLoadedData;
    material = loaded && loaded->pCurrentWaterType && loaded->pCurrentWaterType->pMaterialType
                   ? loaded->pCurrentWaterType->pMaterialType->uiMaterialID
                   : FUN_140216e90();
  }
  bool hitWithoutMaterial = false;
  if (!material) {
    {
      NiPoint3 kfrom(pos.x, pos.y, pos.z + 128.f), kto(pos.x, pos.y, pos.z - 256.f);
      CFilter filter(0x60000);
      bhkPickData pd(filter, kfrom, kto);
      pd.CustomCollideLayers = 0x2220e;
      if (FUN_1400fbe70(DAT_145aa4288, pd) && FUN_141d72fd0(&pd)) {
        material = FUN_141d8c310(FUN_141d72c70(&pd)->m_shape, pd.hitShapeKey);
        hitWithoutMaterial = !material;
      }
    }
    if (hitWithoutMaterial)
      return 0;
  }
  if (!material && !interior && FUN_1403b1530(ground)) {
    COORD_DATA cdata;
    FUN_1403a2390(FUN_1403b1530(ground), &cdata, pos, 1);
    TESLandTexture *texture = FUN_14039d7b0(FUN_1403b1530(ground), cdata.block, cdata.vertexIndex);
    if (texture)
      material = FUN_1403ab690(texture);
  }

  return material;
}

namespace Workshop {
bool IsLocationValid(const TESObjectREFR *);
}

// src: PC_PDB_2019 0x140208cc0
bool Workshop::IsLocationValid(const TESObjectREFR *apRefr) {
  bool valid = false;
  if (apRefr) {
    const NiPoint3 &pos = apRefr->data.Location;
    NiPointer<TESObjectREFR> spworkshopRef;
    FUN_14000ab60(DAT_1458dfdbc, spworkshopRef);
    if (spworkshopRef) {
      valid = FUN_1401f4960(*spworkshopRef, *apRefr);
      DAT_1458df5ee = valid ? DAT_1458df5ee : 7;
      TESObjectCELL *cell = FUN_1400f8c40(DAT_145aa4288, pos);
      if (valid && cell) {
        int restriction = FUN_140217150(*apRefr);
        if (restriction != 3) {
          if (restriction != 2) {
            float fheight = FUN_140410b80(apRefr);
            valid = fheight > -FLT_MAX;
            if (!valid)
              valid = FUN_1403b4d90(cell, pos, fheight, 0);
            if (valid) {
              if (fheight > -FLT_MAX) {
                if (restriction == 1)
                  valid = pos.z <= fheight;
                else
                  valid = pos.z > fheight;
              }
            }
            if (!valid) {
              if (pos.z > fheight) {
                bhkWorld *world = FUN_1403b49a0(cell);
                hkAabb aabb;
                NiPoint3 low(pos);
                low -= DAT_1438487d0;
                NiPoint3 high = pos + DAT_1438487d0;
                float scale = DAT_1458df638;
                low = low * scale;
                SetXYZ(aabb.m_min, low.x, low.y, low.z);
                high = high * scale;
                SetXYZ(aabb.m_max, high.x, high.y, high.z);
                hknpAabbQuery query;
                query.m_aabb = aabb;
                hkLocalArray<hknpBodyId> hitsA(5);
                hknpBSCustomCollisionFilter customFilter;
                customFilter.CollideAgainstLayers = 0x800;
                query.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
                query.m_filter = &customFilter;
                customFilter.IgnoreNoCollisionFlag = false;
                customFilter.CustomFilter = 0x60000;
                {
                  WorldReadLock lock(world);
                  FUN_14151f470(world->spWorldNP, query, hitsA);
                }
                valid = restriction != 1;
                for (const hknpBodyId *hit = hitsA.begin(), *end = hitsA.end(); hit != end; ++hit) {
                  NiPointer<TESObjectREFR> ref(FUN_140408580(FUN_141d8c5f0(*world->spWorldNP, *hit)));
                  if (restriction == 1) {
                    valid = ref && ref->IsWater() && pos.z <= ref->data.Location.z;
                    if (valid)
                      break;
                  } else {
                    valid = ref && ref->IsWater() && !(pos.z <= ref->data.Location.z);
                    if (!valid)
                      break;
                  }
                }
              }
              if (!valid && restriction != 1)
                valid = DAT_1458dfee0 != 0.0f && DAT_1458e0948;
              if (!valid)
                DAT_1458df5ee = 5;
            }
          }
        } else {
          valid = false;
          unsigned material = GetPlacementMaterial(pos);
          if (material) {
            valid = FUN_140214030(material, DAT_1458e0118);
            DAT_1458df5ee = valid ? DAT_1458df5ee : 4;
          }
        }
      }
    }
    NiPointer<TESObjectREFR> spworkshop;
    FUN_14000ab60(DAT_1458df96c, spworkshop);
    valid = valid && (FUN_1403f4070(apRefr) || apRefr != spworkshop ||
                      (!DAT_1458df5e8 && !DAT_1458df5e9 && DAT_1436dba82));
  }
  return valid;
}
