#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>

class BSTSmartPointerIntrusiveRefCount;
class CombatCluster;
class CombatController;
class CombatObject;
class CombatBlackboard;
class HandleManager;

inline void *operator new(size_t, void *where) throw() { return where; }

class BGSLoadGameBuffer {
public:
  char pad0[0x28];
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &aiFormID);
};

class TESForm {
public:
  virtual ~TESForm();
  char pad[0x18];
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned DAT_1438cce04;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(DAT_1438cce04);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm::GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
class MemoryManager {
public:
  void *Allocate(size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};

class PathingStreamLoadGame {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *buf);
  virtual ~PathingStreamLoadGame();
  void *pad;
};

class BSPathingLOSGridMap {
public:
  BSPathingLOSGridMap();
  virtual ~BSPathingLOSGridMap();
  virtual void LoadGame(PathingStreamLoadGame &stream);
  char pad[0x80 - 8];
  volatile long refCount;
  static void *operator new(size_t size) {
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
  }
};

class AITimer {
public:
  char pad[8];
};
struct AITimeStamp {
  float t;
  AITimeStamp() throw() : t(-FLT_MAX) {}
};
struct CombatFlags {
  int flags;
  CombatFlags() throw() : flags(0) {}
};
struct BGSWorldLocation {
  float x, y, z;
  unsigned pad;
  void *pCell;
  BGSWorldLocation() throw() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8), pCell(0) {}
};
struct CombatSearchLocation {
  BGSWorldLocation Location;
  ActorHandle hActor;
  float f1c;
  AITimeStamp ts;
  float f24;
  CombatFlags flags;
  unsigned pad2c;
  CombatSearchLocation() throw() {}
};
struct CombatSearchDoor {
  RefHandle hDoor;
  RefHandle hLinked;
  bool b0;
  bool b1;
  bool b2;
  CombatSearchDoor() throw() : b0(false), b1(false), b2(false) {}
};
class CombatTarget {
public:
  char pad[0xd0];
};
class CombatMember {
public:
  char pad[0x18];
};
class CombatGroup;

extern unsigned FUN_140d06dc0(BGSLoadGameBuffer *self);
extern bool FUN_14103cf10(void *self, unsigned aiNewSize);
extern void FUN_1410247e0(CombatTarget *self, BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
extern bool FUN_14103cd80(void *self, unsigned aiNewSize);
extern void FUN_141024a60(CombatMember *self, BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
extern bool FUN_14103cc50(void *self, unsigned aiNewSize);
extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_140e8f110(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_140e8f200(AITimeStamp *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_140390fa0(BGSWorldLocation *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *self, unsigned aiMinNewSize, unsigned aiElemSize);
extern bool FUN_141b11070(BSTArrayHeapAllocator *self, unsigned aiMinNewSizeInItems, unsigned aiFrontCopyCount, unsigned aiShiftCount, unsigned aiBackCopyCount, unsigned aiElemSize);
extern void FUN_1408ab020(CombatFlags *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void FUN_1410017d0(CombatBlackboard *self, BGSLoadGameBuffer *apLoadGameBuffer);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> __forceinline void ConstructCells(T *p, unsigned n) {
  if (n) {
    unsigned __int64 k = n;
    do {
      new (p) T();
      ++p;
    } while (--k);
  }
}
template <class T> struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void SetSize(unsigned newSize) {
    if (!newSize) {
      if (data)
        size = 0;
    } else {
      if (newSize != size) {
      if (newSize > capacity) {
        bool ok = !capacity ? FUN_141b10ff0(this, newSize, sizeof(T))
                            : FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        if (!ok)
          return;
        ConstructCells(&static_cast<T *>(data)[size], newSize - size);
      } else if (newSize >= size) {
        ConstructCells(&static_cast<T *>(data)[size], newSize - size);
      }
      }
    }
    size = newSize;
  }
};

class CombatGroup {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  unsigned uiGroupID;
  unsigned uiGroupNum;
  Arr<CombatTarget> TargetArray;
  Arr<CombatMember> MemberArray;
  void *spDetectionListener;
  Arr<NiPointer<CombatCluster> > ClusterArray;
  AITimer CombatStrengthTimer;
  AITimer UpdateTimer;
  AITimer CombatMusicUpdateTimer;
  AITimer StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
  float fMemberTotalHealth;
  float fMemberWeightedDPS;
  float fMemberCombatStrength;
  float fTargetTotalHealth;
  float fTargetWeightedDPS;
  float fTargetCombatStrength;
  unsigned uiSearchCount;
  unsigned pad9c;
  BSPathingLOSGridMap *spPathingLOSGridMap;
  AITimer SearchUpdateTimer;
  AITimer SearchAreaUpdateTimer;
  AITimeStamp fSearchStartedTimeStamp;
  ActorHandle hSearchingMember;
  BGSWorldLocation SearchCenter;
  float fSearchRadius;
  unsigned pad_dc;
  Arr<CombatSearchLocation> SearchLocations;
  Arr<CombatSearchDoor> SearchTeleportDoors;
  unsigned uiInitializedMemberCount;
  unsigned uiFleeingMemberCount;
  unsigned uiNonFleeingMemberCount;
  char cCombatMusicState;
};

// src: PC_PDB_2019 0x14102f4a0
void CombatGroup::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned uiTargetCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_14103cf10(&TargetArray, uiTargetCount);
  for (unsigned i = 0; i < uiTargetCount; ++i)
    FUN_1410247e0(&TargetArray[i], apLoadGameBuffer, this);

  unsigned uiMemberCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_14103cd80(&MemberArray, uiMemberCount);
  for (unsigned i = 0; i < uiMemberCount; ++i)
    FUN_141024a60(&MemberArray[i], apLoadGameBuffer, this);

  unsigned uiClusterCount = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_14103cc50(&ClusterArray, uiClusterCount);
  for (unsigned i = 0; i < uiClusterCount; ++i)
    ClusterArray[i] = static_cast<CombatCluster *>(FUN_14108b190(apLoadGameBuffer));

  FUN_140e8f110(&UpdateTimer, apLoadGameBuffer);
  FUN_140e8f110(&StealthPointUpdateTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&uiSearchCount, 4, 4);
  if (uiSearchCount > 0) {
    LoadHandle<Actor>(apLoadGameBuffer, hSearchingMember);
    FUN_140e8f110(&SearchUpdateTimer, apLoadGameBuffer);
    FUN_140e8f110(&SearchAreaUpdateTimer, apLoadGameBuffer);
    FUN_140e8f200(&fSearchStartedTimeStamp, apLoadGameBuffer);
    FUN_140390fa0(&SearchCenter, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fSearchRadius, 4, 4);

    unsigned uiLocationCount = apLoadGameBuffer->LoadVariableSizedValue();
    SearchLocations.SetSize(uiLocationCount);
    for (unsigned i = 0; i < uiLocationCount; ++i) {
      CombatSearchLocation &loc = SearchLocations[i];
      LoadHandle<Actor>(apLoadGameBuffer, loc.hActor);
      FUN_140390fa0(&loc.Location, apLoadGameBuffer);
      FUN_140e8f200(&loc.ts, apLoadGameBuffer);
      apLoadGameBuffer->LoadDataEndian(&loc.f1c, 4, 4);
      apLoadGameBuffer->LoadDataEndian(&loc.f24, 4, 4);
      FUN_1408ab020(&loc.flags, apLoadGameBuffer);
    }

    unsigned uiDoorCount = apLoadGameBuffer->LoadVariableSizedValue();
    SearchTeleportDoors.SetSize(uiDoorCount);
    for (unsigned i = 0; i < uiDoorCount; ++i) {
      CombatSearchDoor &door = SearchTeleportDoors[i];
      LoadHandle<TESObjectREFR>(apLoadGameBuffer, door.hDoor);
      LoadHandle<TESObjectREFR>(apLoadGameBuffer, door.hLinked);
      apLoadGameBuffer->LoadDataEndian(&door.b0, 1, 1);
      apLoadGameBuffer->LoadDataEndian(&door.b1, 1, 1);
      apLoadGameBuffer->LoadDataEndian(&door.b2, 1, 1);
    }

    bool bhasPathingLOSGridMap = false;
    apLoadGameBuffer->LoadDataEndian(&bhasPathingLOSGridMap, 1, 1);
    if (bhasPathingLOSGridMap) {
      BSPathingLOSGridMap *map = new BSPathingLOSGridMap;
      BSPathingLOSGridMap *old = spPathingLOSGridMap;
      if (map != old) {
        if (map)
          _InterlockedIncrement(&map->refCount);
        spPathingLOSGridMap = map;
        if (old) {
          unsigned count = _InterlockedDecrement(&old->refCount);
          if (count == 0)
            delete old;
        }
      }
      PathingStreamLoadGame loadGameStream(apLoadGameBuffer);
      spPathingLOSGridMap->LoadGame(loadGameStream);
    }
  }

  FUN_140e8f110(&CombatStrengthTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&fMemberTotalHealth, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fMemberWeightedDPS, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fMemberCombatStrength, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetTotalHealth, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetWeightedDPS, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetCombatStrength, 4, 4);
  FUN_140e8f110(&CombatMusicUpdateTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&cCombatMusicState, 1, 1);
  FUN_1410017d0(pCombatBlackboard, apLoadGameBuffer);
}
