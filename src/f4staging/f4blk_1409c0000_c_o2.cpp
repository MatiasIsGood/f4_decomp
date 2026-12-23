// src/f4staging/f4blk_1409c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1409cc610
namespace f4m_1409cc610 {
class ActorValueInfo;  // src: RTTI

class ActorValueOwner  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void SetBaseActorValue(const ActorValueInfo* a_info, float a_value);  // 48
};

class IKeywordCheck
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct EffectSource
{
	uint8_t       unk000[0x210];
	IKeywordCheck keywords;  // 210
};

void* FUN_1401e2a10();

class Actor  // src: RTTI
{
public:
	void DeleteModifiers(const ActorValueInfo& a_info);
	const ActorValueInfo* FUN_1409d3590(EffectSource* a_source);
	void FUN_1409cc610(EffectSource* a_source);

	uint8_t         unk00[0x58];
	ActorValueOwner valueOwner;  // 58
};

void Actor::FUN_1409cc610(EffectSource* a_source)
{
	if (a_source->keywords.HasKeyword(FUN_1401e2a10(), 0)) {
		const ActorValueInfo* info = FUN_1409d3590(a_source);
		if (info) {
			DeleteModifiers(*info);
			valueOwner.SetBaseActorValue(info, 0.0f);
		}
	}
}
}   // namespace f4m_1409cc610

// @f4 0x1409cc7d0
namespace f4m_1409cc7d0 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};

class Actor;
class TESRace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor *apActor, bool abVal, bool abAllowOverwriting) throw();
};

class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  void *entries[3];
  bool RemoveExtra(unsigned char acType) throw();
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  char GetPowerArmorState() const throw();
  bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR> &arPowerArmorFurnitureHandle) const throw();
  void RemoveExtra(unsigned char acType) throw() {
    BSAutoWriteLock write(ExtraRWLock);
    ExtraData.RemoveExtra(acType);
  }
};

class Actor : public TESObjectREFR {
public:
  char refState[0x100 - 0x30];
  ExtraDataList *pExtraList;   // 100
};

class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *apRef, TESForm *apOwner, bool abAllowActors) throw();
};
extern BGSDynamicPersistenceManager *DAT_1458d0888;

enum PROCESS_TYPE {};
class TESRace : public TESForm {};

namespace PowerArmor {
TESRace *GetPowerArmorRace() throw();
void SwitchFromPowerArmorFurnitureLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void SwitchFromPowerArmorActorLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture, PROCESS_TYPE aProcessTypeOverride) throw();
void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType);
}

// src: PC_PDB_2019 0x1409cc7d0
void PowerArmor::HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType) {
  char cState = arWearer.pExtraList->GetPowerArmorState();
  if (cState == 3 || cState == 4) {
    arWearer.pExtraList->RemoveExtra(0xcd);
    arWearer.pExtraList->RemoveExtra(0xce);
    BSPointerHandle<TESObjectREFR> harmorFurniture;
    arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
    if (sparmorFurniture) {
      sparmorFurniture->SetMarkerReserved(0, &arWearer, false, true);
      if (cState == 3) {
        BGSDynamicPersistenceManager *pmanager = DAT_1458d0888;
        pmanager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
      }
    }
    if (cState == 3) {
      SwitchFromPowerArmorFurnitureLoaded(arWearer, aNewProcessType);
    } else if (cState == 4) {
      if (sparmorFurniture) {
        DoActorToFurnitureSwap(arWearer, *sparmorFurniture, aNewProcessType);
        SwitchFromPowerArmorActorLoaded(arWearer, aNewProcessType);
      }
    }
  }
  if (cState != 2)
    arWearer.pExtraList->RemoveExtra(0xbb);
}
}   // namespace f4m_1409cc7d0

// @f4 0x1409ccb90
namespace f4m_1409ccb90 {
class TESWorldSpace
{
public:
    bool GetHasBorderRegion() const;
};

class ExtraDataList
{
public:
    bool GetCanExitPowerArmor() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
};

class TESObjectCELL
{
public:
    char pad00[0x10];
    uint32_t uiFormFlags;

    bool QFormFlag4() const { return (uiFormFlags >> 4) & 1; }
};

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual float Slot103();
    virtual float Slot104();

    TESWorldSpace* GetWorldspace();

    char pad08[0xb8 - 8];
    TESObjectCELL* parentCell;
    NiPoint3 angle;
    char padcc[4];
    NiPoint3 location;
    char paddc[0x100 - 0xdc];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyKeyframed() const;
};

class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
};

class Actor : public TESObjectREFR
{
public:
    int FUN_140db8920() const;
    bhkCharacterController* GetCharController() const;
};

class PlayerRegionState
{
public:
    bool CurrentBorderRegionPointTest(const NiPoint3& arPoint);

    char pad00[0x60];
    bool bInBorderRegion;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct ExitBlockedFunctor
{
    const NiPoint3A* pPosition;
    bool* pBlocked;
};

class LoadedReferenceTable
{
public:
    void FUN_1409da600(ExitBlockedFunctor& arFunctor);
};

class LoadedReferenceMap
{
public:
    uint32_t GetCount();

    BSReadWriteLock Lock;
    char pad08[8];
    LoadedReferenceTable Table;
};

class LoadedReferenceOwner
{
public:
    char pad00[0x150];
    LoadedReferenceMap LoadedRefs;
};

class PlayerCharacter : public Actor
{
};

namespace PowerArmor
{
    NiPoint3A GetExitLocation(const Actor& arActor);
    bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut);
}

namespace InteractionUtils
{
    bool FUN_14019a200(const NiPoint3& arStart, const NiPoint3& arEnd, bool abFlag, const TESObjectREFR& arIgnore, float afHeight, float afRadius, bool abFlag2, TESObjectREFR** appHitRefrOut, bool abFlag3);
}

extern bool DAT_143795e18;
extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern PlayerRegionState* DAT_1458d3300;
extern LoadedReferenceOwner* DAT_1459d64c8;

// src: PC_PDB_2019 0x1409ccb90
bool PowerArmor::IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut)
{
    bool bblocked = !arActor.spExtraList->GetCanExitPowerArmor();
    if (arActor.FUN_140db8920() == 0)
    {
        if (bblocked == false)
        {
            if (!arActor.parentCell || arActor.parentCell->QFormFlag4())
                bblocked = true;
            else
            {
                NiPoint3A exitPosition = GetExitLocation(arActor);
                if (DAT_143795e18 && (&arActor == DAT_1459d6fd0 || arActor.parentCell == DAT_145aa4388->parentCell) && !DAT_1458d3300->bInBorderRegion && DAT_145aa4388->GetWorldspace() && DAT_145aa4388->GetWorldspace()->GetHasBorderRegion())
                    bblocked = !DAT_1458d3300->CurrentBorderRegionPointTest(exitPosition);
                if (!bblocked)
                {
                    LoadedReferenceMap* pmap = &DAT_1459d64c8->LoadedRefs;
                    if (pmap && pmap->GetCount())
                    {
                        ExitBlockedFunctor functor = { &exitPosition, &bblocked };
                        pmap->Lock.LockForRead();
                        pmap->Table.FUN_1409da600(functor);
                        pmap->Lock.UnlockRead();
                    }
                    if (!bblocked)
                    {
                        TESObjectREFR& arRef = const_cast<Actor&>(arActor);
                        bblocked = InteractionUtils::FUN_14019a200(arActor.location, exitPosition, false, arActor, arRef.Slot103(), arRef.Slot104(), false, appHitRefrOut, true);
                    }
                }
            }
        }
        bhkCharacterController* pcontroller = arActor.GetCharController();
        if (!bblocked && (!pcontroller || !pcontroller->GetSupportBody() || pcontroller->GetSupportBody()->IsBodyKeyframed()))
            bblocked = true;
    }
    else
        bblocked = false;
    return !bblocked;
}
}   // namespace f4m_1409ccb90

// @f4 0x1409ccdd0
namespace f4m_1409ccdd0 {
class Actor;
class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
	LIMB_NONE = -1
};
}

class BGSBodyPart {
public:
	char unk000[0x100];
	ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
	BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace {
public:
	BGSBodyPartData* GetBodyPartData() const;
};

class Actor {
public:
	char unk000[0x418];
	TESRace* pRace;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
bool FUN_1409ccdd0(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb);
}

struct LimbCoveredFunctor {
	ActorValueInfo** ppLimbCondition;
	const BGSBodyPartDefs::LIMB_ENUM* pLimb;
	bool* pLimbCovered;
};

void FUN_1409d9ec0(const Actor* apActor, LimbCoveredFunctor* apFunctor);

inline ActorValueInfo* GetLimbCondition(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	if (arActor.pRace && arActor.pRace->GetBodyPartData()) {
		BGSBodyPart* pPart = arActor.pRace->GetBodyPartData()->GetBodyPart(arLimb);
		if (pPart)
			return pPart->pActorValue;
	}
	return 0;
}

// src: PC_PDB_2019 0x1409ccdd0
bool PowerArmor::FUN_1409ccdd0(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	bool blimbCovered = false;
	if (QActorInPowerArmor(arActor)) {
		ActorValueInfo* plimbCondition = GetLimbCondition(arActor, arLimb);
		if (plimbCondition) {
			LimbCoveredFunctor kFunctor = { &plimbCondition, &arLimb, &blimbCovered };
			FUN_1409d9ec0(&arActor, &kFunctor);
		} else {
			return true;
		}
	}
	return blimbCovered;
}
}   // namespace f4m_1409ccdd0

// @f4 0x1409cce80
namespace f4m_1409cce80 {
class Actor;
class TESObjectREFR;
class TESObjectARMO;
class ExtraDataList;
class PlayerCamera;

struct BSHandleRefObjectView
{
    void** m_vtable;
    volatile long m_refCount;
};

struct BSPointerHandleView
{
    uint32_t m_value;
};

struct NiPointerActorView
{
    Actor* m_object;
    NiPointerActorView() : m_object(0) {}
    ~NiPointerActorView() throw() {}
};

extern "C" {
    extern int DAT_1438cce04;
    extern uint8_t DAT_143758918;
    extern PlayerCamera* DAT_1458ceb28;

    bool FUN_140099b90(ExtraDataList* apList, BSPointerHandleView* apHandle);
    void FUN_140099a60(ExtraDataList* apList);
    char FUN_140099c90(ExtraDataList* apList);
    void FUN_140099cc0(ExtraDataList* apList, char acState);
    void FUN_1409ceb40(Actor* apActor, int aeProcessType);
    int FUN_140db8920(Actor* apActor);
    bool FUN_1403f4d70(Actor* apActor);
    TESObjectARMO* FUN_1409cb3f0(Actor* apActor, bool abInactive);
    void FUN_1409d40d0(Actor* apActor, TESObjectARMO* apArmor, TESObjectREFR* apFurniture);
    bool FUN_14124d2e0(PlayerCamera* apCamera, NiPointerActorView* apTarget);
    uint32_t FUN_14124e5e0(TESObjectREFR* apFurniture);
    void FUN_140099bd0(ExtraDataList* apList, uint32_t auGroup);
    void FUN_1409d2e30(TESObjectREFR* apFurniture);
}

static inline void releaseRefr(Actor* apRefr) throw()
{
    BSHandleRefObjectView* rc = (BSHandleRefObjectView*)((uint8_t*)apRefr + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (__fastcall*)(BSHandleRefObjectView*))rc->m_vtable[1])(rc);
}

namespace PowerArmor {

// src: PC_PDB_2019 0x1409cce80
void InitiatePowerArmorEnter(Actor& arWearer, TESObjectREFR& arArmorFurniture, bool abInstant)
{
    Actor* wearer = &arWearer;
    TESObjectREFR* furniture = &arArmorFurniture;
    bool instant = abInstant;

    BSPointerHandleView hinactiveArmorHandle;
    hinactiveArmorHandle.m_value = 0;
    FUN_140099b90(*(ExtraDataList**)((uint8_t*)wearer + 0x100), &hinactiveArmorHandle);
    if (hinactiveArmorHandle.m_value == (uint32_t)DAT_1438cce04)
        FUN_140099a60(*(ExtraDataList**)((uint8_t*)wearer + 0x100));

    int state = FUN_140099c90(*(ExtraDataList**)((uint8_t*)wearer + 0x100));
    if (state < 2)
    {
        FUN_140099cc0(*(ExtraDataList**)((uint8_t*)wearer + 0x100), 1);
    }
    else if (state == 5)
    {
        FUN_1409ceb40(wearer, state - 1);
    }

    if (!instant)
    {
        int processLevel = FUN_140db8920(wearer);
        if (DAT_143758918 != (uint8_t)instant && processLevel == 0 && FUN_1403f4d70(wearer))
        {
            TESObjectARMO* armor = FUN_1409cb3f0(wearer, false);
            if (armor != 0)
                FUN_1409d40d0(wearer, armor, furniture);
        }

        NiPointerActorView spcameraTarget;
        FUN_14124d2e0(DAT_1458ceb28, &spcameraTarget);
        Actor* cameraTarget = spcameraTarget.m_object;
        if (cameraTarget == wearer)
        {
            uint32_t group = FUN_14124e5e0(furniture);
            FUN_140099bd0(*(ExtraDataList**)((uint8_t*)wearer + 0x100), group);
            cameraTarget = spcameraTarget.m_object;
        }

        if (cameraTarget != 0)
        {
            releaseRefr(cameraTarget);
        }
    }

    FUN_1409d2e30(furniture);
}

} // namespace PowerArmor
}   // namespace f4m_1409cce80
