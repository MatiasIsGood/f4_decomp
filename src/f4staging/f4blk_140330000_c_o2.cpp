// src/f4staging/f4blk_140330000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x14033c9b0
namespace f4m_14033c9b0 {
struct BSFixedString14033c9b0 {
    const char* text;                        
};

struct BSString14033c9b0 {
    uint64_t unk00;                          
};

struct Door14033c9b0 {
    uint8_t unk00[0x108];                    
    BSFixedString14033c9b0 name1;            
    BSFixedString14033c9b0 name2;            
    uint8_t unk118[0x18];                    
    uint8_t flags;                           
};

struct Refr14033c9b0 {
    uint8_t unk00[0x100];                    
    void* form;                              
};

struct DoorTeleport14033c9b0 {
    uint64_t unk00;                          
};

struct LockData14033c9b0 {
    uint8_t unk00[0x14];                     
    uint32_t flag;                           
    uint8_t unk18[0x58];                     
    BSFixedString14033c9b0 localized;        
};

struct Lock14033c9b0 {
    uint64_t unk00;                          
    LockData14033c9b0* data;                 
    uint8_t flags;                           
};

struct ExtraLock14033c9b0 {
    uint8_t unk00[0x18];                     
    Lock14033c9b0* lock;                     
};

struct Actor14033c9b0 {
    uint64_t unk00;                          
};

struct LocalizedName14033c9b0 {
    uint64_t unk00;                          
};

struct BGSLocalizedString14033c9b0 {
    uint64_t unk00;                          
};

struct LockLevelEntry14033c9b0 {
    uint64_t unk00;                          
    const char* label;                       
};

extern const char* DAT_14372fba8;
extern const char* DAT_14372fbc0;
extern const char* DAT_14372fb90;
extern Actor14033c9b0* DAT_145aa4388;
extern LockLevelEntry14033c9b0* DAT_1436d2880[];
extern const char DAT_142c77450;
extern const char DAT_142c77458;
extern const char DAT_142c72c24;

bool FUN_1403f4a80(const Refr14033c9b0* refr);
bool FUN_1401b2f10(const BSFixedString14033c9b0* str);
const char* FUN_1401b2e10(const BSFixedString14033c9b0* str);
DoorTeleport14033c9b0* FUN_14047fc20(const Refr14033c9b0* refr);
ExtraLock14033c9b0* FUN_140480060(Refr14033c9b0* refr);
Lock14033c9b0* FUN_14047fee0(const Refr14033c9b0* refr);
bool FUN_14033dee0(Refr14033c9b0* refr, Actor14033c9b0* actor, bool first, bool second);
int FUN_1400b7d40(const Lock14033c9b0* lock, const Refr14033c9b0* refr);
char const* const* FUN_14008b8c0(void* form);
void FUN_141b42770(LocalizedName14033c9b0* name, char const* const* strings);
uint32_t FUN_1401b2eb0(const LocalizedName14033c9b0* name);
const BGSLocalizedString14033c9b0& FUN_1400e0020(const DoorTeleport14033c9b0* teleport);
void FUN_141b42850(LocalizedName14033c9b0* name, const BGSLocalizedString14033c9b0& source);
bool FUN_1400b7e90(int level);
bool FUN_1403fb1a0(Actor14033c9b0* actor, uint32_t flag, bool check);
void FUN_141b427e0(LocalizedName14033c9b0* name);
uint32_t FUN_1401439b0(Refr14033c9b0* refr);
const char* FUN_14040b760(Refr14033c9b0* refr);
int FUN_14006e490(BSString14033c9b0* out, const char* format, ...);

bool FUN_14033c9b0(Door14033c9b0* door, Refr14033c9b0* refr, BSString14033c9b0* result)
{
    if (!FUN_1403f4a80(refr)) {
        const char* name1 = FUN_1401b2f10(&door->name1)
            ? DAT_14372fba8
            : FUN_1401b2e10(&door->name1);
        const char* name2 = FUN_1401b2f10(&door->name2)
            ? DAT_14372fbc0
            : FUN_1401b2e10(&door->name2);

        DoorTeleport14033c9b0* teleport = FUN_14047fc20(refr);
        ExtraLock14033c9b0* extraLock = FUN_140480060(refr);
        Lock14033c9b0* lock;
        if (extraLock) {
            extraLock = FUN_140480060(refr);
            lock = extraLock->lock;
        } else {
            lock = FUN_14047fee0(refr);
        }

        bool showLock = lock != 0 && (lock->flags & 1) != 0
            && !FUN_14033dee0(refr, DAT_145aa4388, true, true);
        int lockLevel = lock ? FUN_1400b7d40(lock, refr) : 9;

        if (teleport) {
            if ((door->flags & 0x40) == 0) {
                LocalizedName14033c9b0 localizedName;
                FUN_141b42770(&localizedName, FUN_14008b8c0(refr->form));
                if (FUN_1401b2eb0(&localizedName) == 0)
                    FUN_141b42850(&localizedName, FUN_1400e0020(teleport));

                if (showLock) {
                    if (FUN_1400b7e90(lockLevel)) {
                        const char* label = DAT_1436d2880[lockLevel]->label;
                        FUN_14006e490(result, &DAT_142c77450,
                            FUN_1401b2e10((const BSFixedString14033c9b0 *)(&localizedName)), label);
                    } else {
                        const char* lockText;
                        if (lock->data && FUN_1403fb1a0(DAT_145aa4388, lock->data->flag, true))
                            lockText = FUN_1401b2e10(&lock->data->localized);
                        else
                            lockText = DAT_1436d2880[lockLevel]->label;
                        FUN_14006e490(result, &DAT_142c77458,
                            FUN_1401b2e10((const BSFixedString14033c9b0 *)(&localizedName)), DAT_14372fb90, lockText);
                    }
                } else {
                    FUN_14006e490(result, &DAT_142c72c24,
                        FUN_1401b2e10((const BSFixedString14033c9b0 *)(&localizedName)), name1);
                }
                FUN_141b427e0(&localizedName);
            }
        } else {
            uint32_t kind = FUN_1401439b0(refr);
            if (showLock) {
                if (FUN_1400b7e90(lockLevel)) {
                    const char* label = DAT_1436d2880[lockLevel]->label;
                    FUN_14006e490(result, &DAT_142c77450, FUN_14040b760(refr), label);
                } else {
                    const char* lockText;
                    if (lock->data && FUN_1403fb1a0(DAT_145aa4388, lock->data->flag, true))
                        lockText = FUN_1401b2e10(&lock->data->localized);
                    else
                        lockText = DAT_1436d2880[lockLevel]->label;
                    FUN_14006e490(result, &DAT_142c77458, FUN_14040b760(refr), DAT_14372fb90, lockText);
                }
            } else {
                uint32_t adjustedKind = kind - 1;
                if (adjustedKind > 1) {
                    FUN_14006e490(result, &DAT_142c72c24, FUN_14040b760(refr), name1);
                } else {
                    FUN_14006e490(result, &DAT_142c72c24, FUN_14040b760(refr), name2);
                }
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14033c9b0

// @f4 0x14033cd30
#pragma push_macro("ConstructEventSource")
#pragma push_macro("NotifyQuickContainer")
namespace f4m_14033cd30 {
class TESObjectREFR;
extern const unsigned DAT_1438cce04;
class TESObjectDOOR;
class TESWorldSpace {
public:
  bool CantTravelFrom() const;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned short sCellFlags;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
};
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  unsigned hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
  TESObjectCELL *GetTeleportCell();
  TESWorldSpace *GetTeleportWorldSpace();
  const NiPoint3 &GetTeleportPosition();
  const NiPoint3 &GetTeleportRotation();
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    long refs = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x88];
  TESObjectCELL *parentCell;
  char transform[0x20];
  TESForm *objectReference;
  bool GetInterior() const;
  TESWorldSpace *GetWorldspace();
  DoorTeleportData *GetTeleport() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

extern const NiPoint3 DAT_145c08da0;
extern const unsigned DAT_1438cce04;
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  TESObjectREFR *pWalkThroughDoor;
  void (*pfnArrivalFunc)(__int64);
  __int64 iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition,
      bIsValid;
  PLAYER_TARGET_LOC() { Reset(); }
  void Reset() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    Location = DAT_145c08da0;
    Angle = DAT_145c08da0;
    hFurnitureRef.iBits = DAT_1438cce04;
    hFastTravelMarker.iBits = DAT_1438cce04;
    fFastTravelDist = 0;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};
class AIProcess {
public:
  void SetDoorActivated(ObjectRefHandle, bool);
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x218];
  AIProcess *currentProcess;
  char playerData[0xaf4];
  unsigned char bInsideMemoryHUDMode : 1, bXPSyncedWithHUDNotification : 1,
      bTravelUseDoor : 1, bTransporting : 1;
  void HaveFollowersRecheckPackages();
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
};
struct ClearQuickContainerEvent {
  bool clear;
};
struct GlobalEvent {
  char singletonBase[16];
  char source;
};
extern GlobalEvent *DAT_1458e3c50, DAT_1458e3c60;
extern GlobalEvent *DAT_1458cec18;
#define ConstructEventSource FUN_140341d20
extern GlobalEvent *ConstructEventSource(GlobalEvent *, void *);
#define NotifyQuickContainer FUN_140343220
extern void NotifyQuickContainer(void *, const ClearQuickContainerEvent &);
struct WorldState {
  char cellState[0x217];
  bool enteringInterior;
};
extern WorldState *DAT_1458cee98;
extern bool DAT_1458e3ac0;
extern PlayerCharacter *DAT_145aa4388;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned next) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = next;
  }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};
class TESObjectDOOR : public TESForm {
public:
  void HandlePlayerTeleport(ObjectRefHandle) throw();
  static void DoorTeleportPlayerArrivalCallback(__int64);
};

// src: PC_PDB_2019 0x14033cd30
void TESObjectDOOR::HandlePlayerTeleport(
    ObjectRefHandle ahActivatedDoor) throw() {
  AutoMemContext context(102);
  NiPointer<TESObjectREFR> resolved;
  RefrHandles::GetSmartPointer(ahActivatedDoor, resolved);
  TESObjectREFR *spdoorref = resolved.m_pObject;
  if (spdoorref) {
    if (spdoorref->objectReference == this) {
      if (!DAT_145aa4388->GetInterior() &&
          !DAT_145aa4388->GetWorldspace()->CantTravelFrom())
        DAT_145aa4388->currentProcess->SetDoorActivated(ahActivatedDoor, false);
      DAT_145aa4388->bTransporting = true;
      DAT_145aa4388->HaveFollowersRecheckPackages();
      ClearQuickContainerEvent event = {};
      if (!DAT_1458e3c50)
        DAT_1458e3c50 =
            ConstructEventSource(&DAT_1458e3c60, &DAT_1458cec18->source);
      NotifyQuickContainer(&DAT_1458e3c50->source, event);
      DoorTeleportData *teleport = spdoorref->GetTeleport();
      if (teleport) {
        TESObjectCELL *interior = teleport->GetTeleportCell();
        TESWorldSpace *world = teleport->GetTeleportWorldSpace();
        PLAYER_TARGET_LOC loc;
        loc.bIsValid = true;
        loc.Location = teleport->GetTeleportPosition();
        loc.Angle = teleport->GetTeleportRotation();
        loc.bResetWeather = false;
        loc.pfnArrivalFunc = DoorTeleportPlayerArrivalCallback;
        loc.iArrivalFuncData = reinterpret_cast<__int64>(spdoorref);
        if (interior && interior->IsInterior()) {
          loc.pInterior = interior;
          DAT_1458cee98->enteringInterior = true;
        } else
          loc.pWorld = world;
        unsigned char flags = teleport->cFlags;
        bool prevent = (flags & 2) != 0, sky = (flags & 4) != 0;
        loc.bSkyTransition = sky;
        loc.bPreventLoadMenu = prevent;
        loc.bAllowAutoSave = prevent ^ true;
        DAT_145aa4388->RequestPositionPlayer(loc);
        DAT_1458e3ac0 = DAT_145aa4388->parentCell &&
                        DAT_145aa4388->parentCell->IsInterior();
      }
      DAT_145aa4388->bTransporting = false;
    }
  }
}
}   // namespace f4m_14033cd30
#pragma pop_macro("ConstructEventSource")
#pragma pop_macro("NotifyQuickContainer")
