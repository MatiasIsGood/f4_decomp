// src/f4staging/f4blk_140060000_2_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "havok_base.h"

// @f4 0x140062bb0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140062bb0 {
#define NIPOINT3A_SPECIAL_MEMBERS

class bhkWorld;
struct hknpBSMaterialProperties;
class TESObjectLAND {
public:
  struct LoadedData {
    char quadrants[0x6568];
    float minHeight;
  };
  char landRecord[64];
  LoadedData *loadedData;
  bool GetLandHeight(const NiPoint3 &, float &);
};
class TESObjectCELL {
public:
  // The world query calls the non-const overload on the cell.
  bhkWorld *GetHavokWorld();
  TESObjectLAND *GetLand();
  void GetWorldXandY(float &, float &) const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
struct DisabledEntry;
struct DisabledTable {
  unsigned traits, capacity, freeCount, lastFree;
  DisabledEntry *sentinel;
  void *allocator;
  DisabledEntry *entries;
};
struct NoOpPreviousValueFunctor {};
static inline unsigned Hash(TESObjectREFR *ref) {
  unsigned crc;
  FUN_141b10830(crc, reinterpret_cast<unsigned __int64>(ref), 0);
  return crc;
}
extern bool FUN_140063ce0(DisabledTable *self, DisabledEntry *apTable,
                          unsigned auiHashValue, TESObjectREFR *const &aKey,
                          const NiPointer<TESObjectREFR> &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the same kernel on insertion failure.
extern void FUN_140066fa0(DisabledTable *);
// The caster transfers one reference. The table takes its own reference on
// insertion.
struct PickedReference {
  TESObjectREFR *ref;
  ~PickedReference() {
    if (ref)
      ref->BSHandleRefObject::DecRefCount();
  }
};
extern void FUN_140065150(void *);
class HeightFieldCaster {
  char pickedReferences[32];
  TESObjectCELL *cell, *skyCell;
  hknpBSMaterialProperties *materialProperties;
  hkReferencedObject *shape;

public:
  float castHeight, radius, scaledDistance;
  HeightFieldCaster(TESObjectCELL *, hknpBSMaterialProperties *, float, float,
                    float);
  bool operator()(NiPoint3A &, NiPointer<TESObjectREFR> &, unsigned short &,
                  bool &);
  ~HeightFieldCaster() {
    if (shape)
      shape->removeReference();
    shape = 0;
    FUN_140065150(pickedReferences);
  }
};

template <class K, class V, template <class, class> class Policy>
class BSTHashMap {
  void *allocator;
  DisabledTable kernel;

public:
  void SetAt(K key, const V &value) {
    DisabledTable &table = kernel;
    const unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!FUN_140063ce0(&table, table.entries, hash, key, value, previous))
      FUN_140066fa0(&table);
  }
};
extern float DAT_145c08da8, DAT_1458cf194, DAT_1436ceb30;
typedef BSTHashMap<TESObjectREFR *, NiPointer<TESObjectREFR>,
                   BSTDefaultScatterTable>
    DisabledRefs;
// src: PC_PDB_2019 0x140062bb0
bool MakeNewHF(TESObjectCELL &arCell, float *apBuffer,
               unsigned short *apShapeTagBuffer,
               hknpBSMaterialProperties *apMaterialProperties,
               DisabledRefs &arDisableM) {
  bhkWorld *world = arCell.GetHavokWorld();
  TESObjectLAND *land = arCell.GetLand();
  bool allStrayed = true;
  if (!world || !land)
    return false;
  float baseHeight = land->loadedData ? land->loadedData->minHeight : 0.0f;
  __declspec(align(16)) NiPoint3A origin;
  arCell.GetWorldXandY(origin.x, origin.y);
  origin.z = 0.0f;
  __declspec(align(16)) NiPoint3A offset;
  offset.z = DAT_145c08da8;
  HeightFieldCaster caster(&arCell, apMaterialProperties, DAT_1458cf194,
                           2048.0f, 128.0f);
  unsigned index = 0;
  for (unsigned quadrant = 0; quadrant < 4; ++quadrant) {
    const float gridSpacing = _mm_cvtss_f32(_mm_load_ss(&DAT_1436ceb30));
    offset.y = (((quadrant >> 1) & 1) * 32) * gridSpacing;
    const float startX = ((quadrant & 1) * 32) * gridSpacing;
    for (size_t row = 0; row < 33; ++row) {
      offset.x = startX;
      for (size_t col = 0; col < 33; ++col) {
        __declspec(align(16)) NiPoint3A point =
            _mm_add_ps(_mm_load_ps(&offset.x), _mm_load_ps(&origin.x));
        NiPointer<TESObjectREFR> picked;
        unsigned short tag = 0xffff;
        float height;
        land->GetLandHeight(point, height);
        point.z = height + caster.castHeight;
        bool strayed = true;
        const bool hit = caster(point, picked, tag, strayed);
        const PickedReference pickedRef = {picked.m_pObject};
        if (hit) {
          if (pickedRef.ref)
            arDisableM.SetAt(pickedRef.ref, picked);
          if (height - point.z >= 0.01f)
            point.z = height;
        } else {
          point.z = height;
        }
        allStrayed = allStrayed && strayed;
        apShapeTagBuffer[index] = tag;
        offset.x += DAT_1436ceb30;
        apBuffer[index] = point.z - baseHeight;
        ++index;
      }
      offset.y += DAT_1436ceb30;
    }
  }
  return allStrayed;
}
}   // namespace f4m_140062bb0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
