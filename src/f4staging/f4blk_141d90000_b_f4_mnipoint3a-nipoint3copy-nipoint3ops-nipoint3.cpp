// src/f4staging/f4blk_141d90000_b_f4_mnipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "NiPoint3A.h"

// @f4 0x141d9bc60
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141d9bc60 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkNPCollisionObject;
class hknpBSWorld;
class bhkCharacterController;

struct hknpBodyId {
  unsigned int value;
};

class hkContactPoint {
public:
  hkVector4f m_position;
  hkVector4f m_separatingNormal;
};

class CFilter {
public:
  CFilter() {}
  CFilter(const CFilter &o) : filter(o.filter) {}
  unsigned int GetCollisionLayer() const { return filter & 0x7f; }
  unsigned int filter;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *);
};

// Both contact vectors are stored aligned, and the record occupies 64 bytes.
struct __declspec(align(16)) DamageImpactData {
  DamageImpactData();
  static void *operator new(size_t size);
  NiPoint3A kLocation;
  NiPoint3A kNormal;
  NiPoint3A kVelocity;
  NiPointer<bhkNPCollisionObject> spColObj;
};

struct SetEntry {
  unsigned int key;
  float expiration;
  SetEntry *next;
};

struct MapEntry {
  bhkNPCollisionObject *key;
  DamageImpactData *value;
  MapEntry *next;
};

template <class Entry> struct ScatterTable {
  unsigned int reserved;
  unsigned int capacity;
  unsigned int free;
  unsigned int freeCount;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

struct NoOpPreviousValueFunctor {};

namespace BSCRC32 {
void GenerateCRC(unsigned int &crc, unsigned int data, unsigned int initial);
void GenerateCRC(unsigned int &crc, unsigned __int64 data,
                 unsigned int initial);
} // namespace BSCRC32
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *Getbhk(const hknpBSWorld *, const hknpBodyId &);
  CFilter GetCollisionFilterInfo() const;
  bool GetLinearVelocity(hkVector4f &) const;
};
enum COL_LAYER { L_CHARCONTROLLER = 0x1e };
// The anonymous layer lookup writes the controller layer through its reference.
extern bool FUN_141d9fa60(COL_LAYER &layer);
// SetAt takes the table kernel following the map policy. Both table calls use
// that same receiver.
extern bool FUN_141da0a40(ScatterTable<MapEntry> *self, MapEntry *table,
                          unsigned int hash, bhkNPCollisionObject *const &key,
                          DamageImpactData *const &value,
                          NoOpPreviousValueFunctor &handler);
extern void FUN_141da4e30(ScatterTable<MapEntry> *self);

extern float DAT_1438532c8;
extern const hkVector4f DAT_142e425e0, DAT_142e425f0, DAT_142e42610;
extern __m128 DAT_146543e40;

class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

class bhkCharacterController {
public:
  struct Methods {
    void *methods[64];
    bhkWorld *(*GetWorldImpl)(const bhkCharacterController *);
  };
  Methods *methods;
  void GetLinearVelocity(NiPoint3 &) const;
  void ProcessHurtfulBody(const hknpBodyId &arBodyId,
                          const hkContactPoint &arContactPointC);
  char controllerState[0x390 - sizeof(Methods *)];
  NiPointer<bhkNPCollisionObject> spSupportBody;
  float fBumpedForce;
  NiPointer<bhkNPCollisionObject> spBumpedBody;
  NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
  struct BodyTimers {
    void *policy;
    ScatterTable<SetEntry> table;
  } BumpedBodyIdExpirationM;
  void *pUserData;
  struct ImpactMap {
    void *policy;
    ScatterTable<MapEntry> table;
  } DamageImpacts;
};

static __forceinline unsigned objectHash(bhkNPCollisionObject *object) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(object), 0);
  return crc;
}

static __forceinline float component(const __m128 &v, __m128 mask) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b));
}

static __forceinline NiPoint3 worldVelocity(__m128 linVel) {
  NiPoint3 velocity;
  velocity.x = component(linVel, DAT_142e425e0.m_quad) * DAT_1438532c8;
  velocity.y = component(linVel, DAT_142e425f0.m_quad) * DAT_1438532c8;
  velocity.z = component(linVel, DAT_142e42610.m_quad) * DAT_1438532c8;
  return velocity;
}

static __forceinline MapEntry *
findImpact(const ScatterTable<MapEntry> &impacts,
           bhkNPCollisionObject *const &pcolObj) {
  MapEntry *result = 0;
  const unsigned crc = objectHash(pcolObj);
  MapEntry *entries = impacts.entries;
  if (entries) {
    MapEntry *e = entries + (crc & (impacts.capacity - 1));
    if (e && e->next) {
      do {
        if (e->key == pcolObj) {
          result = e;
          break;
        }
        e = e->next;
      } while (e && e != impacts.sentinel);
    }
  }
  return result;
}

// src: PC_PDB_2019 0x141d9bc60
void bhkCharacterController::ProcessHurtfulBody(
    const hknpBodyId &arBodyId, const hkContactPoint &arContactPointC) {
  bhkNPCollisionObject *key = bhkNPCollisionObject::Getbhk(
      methods->GetWorldImpl(this)->spWorldNP.val(), arBodyId);
  bhkNPCollisionObject *const pcolObj = key;
  if (!pcolObj || pcolObj == spSupportBody.m_pObject)
    return;
  {
    unsigned int id = arBodyId.value;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    if (BumpedBodyIdExpirationM.table.entries) {
      SetEntry *e = BumpedBodyIdExpirationM.table.entries +
                    (crc & (BumpedBodyIdExpirationM.table.capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == id)
            return;
          e = e->next;
        } while (e && e != BumpedBodyIdExpirationM.table.sentinel);
      }
    }
  }
  unsigned int layer = pcolObj->GetCollisionFilterInfo().GetCollisionLayer();
  {
    COL_LAYER echaracterBumperLayer = L_CHARCONTROLLER;
    FUN_141d9fa60(echaracterBumperLayer);
    if (layer == L_CHARCONTROLLER || layer == echaracterBumperLayer)
      return;
  }
  hkVector4f linVel;
  pcolObj->GetLinearVelocity(linVel);
  NiPoint3 velocity = worldVelocity(linVel.m_quad);
  float lenSq = velocity.Dot(velocity);
  if (lenSq > 0.0f) {
    {
      NiPoint3 currentVelocity(NiPoint3::ZERO);
      GetLinearVelocity(currentVelocity);
      float dot = currentVelocity.Dot(velocity);
      float scale = 1.0f / lenSq;
      NiPoint3 projection = velocity;
      projection *= dot;
      projection *= scale;
      if (projection.Dot(velocity) > 0.0f) {
        velocity -= projection;
        lenSq = velocity.Dot(velocity);
      }
    }
    if (lenSq > 0.0f) {
      ScatterTable<MapEntry> &impacts = DamageImpacts.table;
      MapEntry *match = findImpact(impacts, pcolObj);
      DamageImpactData *phit;
      if (!match || !(phit = match->value)) {
        DamageImpactData *value = new DamageImpactData();
        phit = value;
        NoOpPreviousValueFunctor handler;
        const unsigned hash = objectHash(pcolObj);
        while (!FUN_141da0a40(&impacts, impacts.entries, hash, key, value,
                              handler))
          FUN_141da4e30(&impacts);
      }
      phit->spColObj = pcolObj;
      _mm_store_ps(
          &phit->kLocation.x,
          _mm_mul_ps(arContactPointC.m_position.m_quad, DAT_146543e40));
      _mm_store_ps(
          &phit->kNormal.x,
          _mm_mul_ps(arContactPointC.m_separatingNormal.m_quad, DAT_146543e40));
      phit->kVelocity = velocity;
    }
  }
}
}   // namespace f4m_141d9bc60
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
