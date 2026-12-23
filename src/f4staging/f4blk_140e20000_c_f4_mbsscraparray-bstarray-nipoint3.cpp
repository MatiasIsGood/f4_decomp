// src/f4staging/f4blk_140e20000_c_f4_mbsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include "Actor.h"
#include "AIProcess.h"
#include <new>

// @f4 0x140e2ce60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e2ce60 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BGSKeyword;
// GetLinkedRef takes the reference first and the keyword second.
extern TESObjectREFR *FUN_140481000(const TESObjectREFR *self, BGSKeyword *apKeyword);
enum PACK_LOC_TYPE { kReference = 0, kObject = 4, kObjectType = 5, kLinkedReference = 6 };
enum PACKAGE_OBJECT_TYPE { kAnyObject = 0 };

class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
  TESObjectREFR *GetLocReference() const;
  bool IsLocationGeneric();
  PACKAGE_OBJECT_TYPE GetLocObjectType() const;
};
extern TESForm *FUN_1407267b0(const PackageLocation *);
class TESPackage : public TESForm {
public:
  struct PACKAGE_DATA {
    unsigned iPackFlags;
    char packageOptions[8];
  } PackData;
  void *pPackData;
  PackageLocation *pPackLoc;
  PackageLocation *GetPackageSecondLocation();
  bool HasPackageFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
  bool GetAcquireRadius(Actor *, float &);
};

class TESDataHandler {
public:
  void EnumReferencesCloseToPoint(TESObjectCELL *, const NiPoint3 &, float, const NiPoint3 &, float,
                                  bool (*)(TESObjectREFR *, __int64), __int64);
};
extern TESDataHandler *DAT_1458cf080;
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;
extern bool FUN_140e31a80(TESObjectREFR *, __int64);
typedef BSSimpleList<TESObjectREFR *> LocationList;
struct LocationNode : LocationList {
  explicit LocationNode(TESObjectREFR *item) {
    m_item = item;
    m_pkNext = 0;
  }
};
extern void FUN_1400aa8e0(LocationList *);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct GenericLocationResults {
  Actor *pActor;
  PACKAGE_OBJECT_TYPE type;
  BSScrapArray<TESObjectREFR *> locations;
  TESForm *pObject;
  TESObjectREFR *pReference;
  GenericLocationResults() : pActor(0), type(kAnyObject), pObject(0), pReference(0) {}
};

namespace PackageLocationList {
static inline bool Empty(const LocationList &list) {
  return !list.m_pkNext && !list.m_item;
}
static __forceinline void Push(LocationList &list, TESObjectREFR *const &item) {
  TESObjectREFR *newItem = item;
  if (list.m_item) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(LocationList), 0, false);
    LocationList *node = new (memory) LocationNode(list.m_item);
    node->m_pkNext = list.m_pkNext;
    list.m_pkNext = node;
    newItem = item;
  }
  list.m_item = newItem;
}
static __forceinline TESObjectREFR *Pop(LocationList &list) {
  TESObjectREFR *locationRef = list.m_item;
  LocationList *next = list.m_pkNext;
  if (next) {
    list.m_pkNext = next->m_pkNext;
    list.m_item = next->m_item;
    next->m_pkNext = 0;
    FUN_1400aa8e0(next);
    MemoryManager::Instance().Deallocate(next, false);
  } else {
    list.m_item = 0;
  }
  return locationRef;
}
} // namespace PackageLocationList

// AIProcess::GetLocationForPackage reads both process fields through the first
// argument. Pass it explicitly because the shared class declares only data.
// src: PC_PDB_2019 0x140e2ce60
TESObjectREFR *GetLocationForPackage(AIProcess *process, Actor *apActor, TESPackage *apPackage,
                                     bool abSecondLoc) {
  TESObjectREFR *locationRef = 0;
  PackageLocation *location =
      abSecondLoc ? apPackage->GetPackageSecondLocation() : apPackage->pPackLoc;
  if (location) {
    if (location->GetLocType() == kReference)
      locationRef = location->GetLocReference();
    if (location->GetLocType() == kLinkedReference) {
      locationRef = FUN_140481000(apActor, 0);
    } else if (location->IsLocationGeneric()) {
      if (process->pMiddleHigh || apPackage->HasPackageFlag(2)) {
        if (PackageLocationList::Empty(process->GenericLocationsList)) {
          TESObjectCELL *cell = apActor->pParentCell;
          const NiPoint3 &pointA = apActor->data.Location;
          NiPoint3 pointB;
          pointB.x = pointA.x;
          pointB.y = pointA.y;
          pointB.z = pointA.z;
          GenericLocationResults results;
          results.pActor = apActor;
          PACK_LOC_TYPE type = location->GetLocType();
          if (type == kObject) {
            results.pObject = FUN_1407267b0(location);
            results.type = kAnyObject;
          } else if (type == kObjectType) {
            results.type = location->GetLocObjectType();
          }
          float facquireDist = 0;
          if (!apPackage || !apPackage->GetAcquireRadius(apActor, facquireDist))
            facquireDist = fAIAcquireObjectDistance.uValue.f;
          DAT_1458cf080->EnumReferencesCloseToPoint(cell, pointB, facquireDist, pointA,
                                                    facquireDist, FUN_140e31a80,
                                                    reinterpret_cast<__int64>(&results));
          for (unsigned i = 0; i < results.locations.size; ++i) {
            TESObjectREFR *&item = results.locations[i];
            if (item) {
              PackageLocationList::Push(process->GenericLocationsList, item);
            }
          }
        }
        if (!PackageLocationList::Empty(process->GenericLocationsList))
          locationRef = PackageLocationList::Pop(process->GenericLocationsList);
      }
    }
  }
  return locationRef;
}
}   // namespace f4m_140e2ce60
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
