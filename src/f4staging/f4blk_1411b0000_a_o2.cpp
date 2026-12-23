// src/f4staging/f4blk_1411b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1411ba900
namespace f4m_1411ba900 {
extern void FUN_14100be50(void* object);
extern float DAT_142c4b1f4;

class Object_1411ba900
{
public:
    virtual void unk00();
    virtual void unk08();

    int32_t refCount;
};

struct Holder_1411ba900
{
    Object_1411ba900* object;
    uint64_t field08;
    uint64_t unk10;
    uint32_t value;
};

void FUN_1411ba900(Holder_1411ba900* holder)
{
    Object_1411ba900* object = holder->object;
    if (object)
    {
        FUN_14100be50(object);
        object = holder->object;
        if (object)
        {
            holder->object = 0;
            if (_InterlockedDecrement((long*)&object->refCount) == 0)
                object->unk08();
        }
    }
    float defaultValue = DAT_142c4b1f4;
    uint32_t bits = *(uint32_t*)&defaultValue;
    holder->value = bits;
}
}   // namespace f4m_1411ba900

// @f4 0x1411ba960
namespace f4m_1411ba960 {
struct RefObject
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
    uint8_t unknown008[0x10];
    uint32_t unknown018;
    uint32_t unknown01c;
    uint8_t unknown020;
};

extern float DAT_142c4b1f4;
extern float DAT_145ac7a08;

void FUN_1411ba960(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (previous != source)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
    float value = DAT_142c4b1f4;
    self->unknown01c = *(uint32_t*)&value;
    value = DAT_145ac7a08;
    self->unknown018 = *(uint32_t*)&value;
    self->unknown020 = 0;
}
}   // namespace f4m_1411ba960

// @f4 0x1411ba9d0
namespace f4m_1411ba9d0 {
class HandleManager;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the handle value is moved through eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (ACTOR_STANCE)
// src: reasoned name (the enumerators: only the values 2, 3 and 5 are used here)
enum ACTOR_STANCE
{
    ACTOR_STANCE_2 = 2,
    ACTOR_STANCE_3 = 3,
    ACTOR_STANCE_5 = 5
};

// src: PC_PDB_2019 (ActorStance)
class ActorStance
{
public:
    uint8_t ucStance;                   // 0
    uint8_t ucStanceModifier;           // 1
    bool bMirrored;                     // 2
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140db8e40
    ActorStance GetFullStance() const;
    // src: PC_PDB_2019 0x140db8e20
    void SetStance(ACTOR_STANCE aeStance);
    // src: PC_PDB_2019 0x140e04190
    bool EnterCover(ACTOR_STANCE aeStance, bool abMirrored, const NiPoint3& arOffset, float afTime);
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by hand at the end of the function.
// With a releasing destructor the proxy owns the release and the function comes out 8 bytes shorter.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t unk154;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: reasoned name (the zero point)
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 (AITimer; 8 bytes)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    // A new time stamp lies before every time (-FLT_MAX), as in the CombatBehaviorContextCover constructor.
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatCoverLocation)
// src: reasoned layout (the cover point at 80 and its height at b0, with the point and height used in the current
// stance at 8c and b4, as CombatCoverLocation::Initialize sets them)
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();

    // src: reasoned name (sets the point used in the current stance; a height above -FLT_MAX replaces the cover's
    // own height, as in CombatCoverLocation::Initialize)
    void SetStanceLocation(const NiPoint3& arLocation, float afHeight)
    {
        // Q14: the point is copied member by member; as one assignment the height store is placed between the
        // point stores.
        kStanceLocation.x = arLocation.x;
        kStanceLocation.y = arLocation.y;
        kStanceLocation.z = arLocation.z;
        fStanceHeight = afHeight > -FLT_MAX ? afHeight : fHeight;
    }

    uint32_t uiRefCount;                // 08
    uint32_t unkc;                      // 0c
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    NiPoint3 kLocation;                 // 80
    NiPoint3 kStanceLocation;           // 8c
    uint32_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    float fHeight;                      // b0
    float fStanceHeight;                // b4
};

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bbdc0
    void StopAttackFromCover();
    void ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection);

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411ba9d0
void CombatBehaviorContextCover::ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection)
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    // Q14: the reference the lookup added is kept in a plain pointer and dropped by hand at the end; held by an
    // owning holder with a destructor, the saved registers of the actor, the holder and the new stance rotate.
    Actor* pLookedUp = spattacker.spObject.m_pObject;
    // Q14: the calls go through a local copy of the attacker; through the proxy the pointer is read again from the
    // proxy after every call.
    Actor* pAttacker = spattacker.GetPointer();
    ActorStance stance = pAttacker->GetFullStance();
    // Only the stance changes when neither stance is stance 5 and the side stays the same; otherwise the actor
    // enters the cover again in the new stance.
    if (stance.ucStance != ACTOR_STANCE_5 && aeNewStance != ACTOR_STANCE_5 && abDirection == stance.bMirrored)
        pAttacker->SetStance(aeNewStance);
    else
        pAttacker->EnterCover(aeNewStance, abDirection, DAT_145c08da0, -FLT_MAX);
    StopAttackFromCover();
    if (stance.ucStance != aeNewStance) {
        // A new stance starts the attack from cover over.
        bAttackLocationThreatened = false;
        fAttackedFromCoverTimeStamp = AITimeStamp();
        // Stances 2 and 3 use the cover point itself and the cover's own height.
        if (aeNewStance == ACTOR_STANCE_2 || aeNewStance == ACTOR_STANCE_3) {
            CombatCoverLocation* pCoverLocation = spCoverLocation;
            // Q14: the height goes through the select of SetStanceLocation; copied straight from fHeight it is
            // moved through an integer register and the function is 4 bytes shorter.
            pCoverLocation->SetStanceLocation(pCoverLocation->kLocation, -FLT_MAX);
        }
    }
    // Drop the reference the lookup added.
    if (pLookedUp)
        pLookedUp->DecRefCount();
}
}   // namespace f4m_1411ba9d0

// @f4 0x1411bab60
namespace f4m_1411bab60 {
struct CombatCoverLocation;            // src: PDB 1.10.155
struct CombatSuppressiveFireBehavior;  // src: PDB 1.10.155

template <typename T>
struct NiPointer  // src: PDB 1.10.155
{
  T* m_pObject;
};

struct AITimer  // src: PDB 1.10.155
{
  float fStartTime;
  float fTargetTime;
};

struct AITimeStamp  // src: PDB 1.10.155
{
  float fTimeStamp;
};

// src: PDB 1.10.155
struct CombatBehaviorContextCover
{
  NiPointer<CombatCoverLocation> spCoverLocation;                     // 0x00
  NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x08
  AITimer UpdateTimer;                                                // 0x10
  AITimeStamp fEnteredCoverTimeStamp;                                 // 0x18
  AITimeStamp fAttackedFromCoverTimeStamp;                            // 0x1c
  unsigned char ucAttackFromCoverFailedCount;                         // 0x20
  bool bAttackLocationThreatened;                                     // 0x21
  bool bAttackLocationInvalid;                                        // 0x22

  float CalcChangeStanceChance();  // src: PDB 1.10.155
};

extern "C" float FUN_14123cf30();  // CombatAIFormulas::CalcCoverChangeStanceChance  // src: PDB 1.10.155
extern "C" float FUN_14123bb50(float afValue, float afDesiredValue, float afPercent);  // CombatAIFormulas::Approach  // src: PDB 1.10.155

extern "C" const float DAT_142c48d60;
extern "C" float DAT_143720de0;

// CombatBehaviorContextCover::CalcChangeStanceChance  // src: PDB 1.10.155
float CombatBehaviorContextCover::CalcChangeStanceChance()
{
  float chance = 0.0f;
  if (spCoverLocation.m_pObject != nullptr && ucAttackFromCoverFailedCount <= 0)
  {
    chance = FUN_14123cf30();
    if (chance > 0.0f && (bAttackLocationThreatened || bAttackLocationInvalid))
      chance = FUN_14123bb50(chance, DAT_142c48d60, DAT_143720de0);
  }
  return chance;
}
}   // namespace f4m_1411bab60
