// src/f4staging/f4blk_140e20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <float.h>
#include <stdint.h>

// @f4 0x140e2b400
namespace f4m_140e2b400 {
struct MemoryManager {
  void FUN_141b0f450(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, DAT_1438cce04;
void FUN_14000a8a0(unsigned *, TESObjectREFR *);
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void FUN_140e33e70(ObjectstoAcquire *, unsigned);
void FUN_140e34810(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
void FUN_1400aa8e0(BSSimpleList<TESObjectREFR *> *);
inline void ClearNode(BSSimpleList<ObjectstoAcquire *> *node) {
  FUN_140e34810(node, 0, 0);
}
inline void ClearNode(BSSimpleList<TESObjectREFR *> *node) {
  FUN_1400aa8e0(node);
}
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  ClearNode(node);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  BSSimpleList<TESObjectREFR *> GenericLocationsList;
  ObjectstoAcquire *pAcquireObject, *pSavedAcquireObject;
  void ClearObjectFromAcquireList(TESObjectREFR *apRef);
};
// src: PC_PDB_2019 0x140e2b400
void AIProcess::ClearObjectFromAcquireList(TESObjectREFR *apRef) {
  unsigned ahRef;
  if (apRef && !(apRef->m_uiRefCount & 0x3ff))
    ahRef = DAT_1438cce04;
  else
    FUN_14000a8a0(&ahRef, apRef);
  if (pAcquireObject && pAcquireObject->handle == ahRef) {
    FUN_140e33e70(pAcquireObject, 1);
    pAcquireObject = 0;
  }
  if (pSavedAcquireObject && pSavedAcquireObject->handle == ahRef) {
    FUN_140e33e70(pSavedAcquireObject, 1);
    pSavedAcquireObject = 0;
  }
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  typedef BSSimpleList<TESObjectREFR *> LocationList;
  AcquireList *it = &ObjectList;
  while (it && it->m_item) {
    ObjectstoAcquire *item = it->m_item;
    it = it->m_pkNext;
    if (item->handle == ahRef) {
      AcquireList *head = &ObjectList;

      AcquireList *node = 0, *predecessor = 0;
      if (head->m_pkNext || head->m_item) {
        node = &ObjectList;
        predecessor = head;
      }
      for (; node; node = node->m_pkNext) {
        if (node->m_item == item)
          break;
        predecessor = node;
      }
      if (node) {
        if (node == head) {
          RemoveHead(head);
        } else {
          predecessor->m_pkNext = node->m_pkNext;
          ReleaseNode(node);
        }
      }
      delete item;
    }
  }
  LocationList *node = &GenericLocationsList, *previous = 0;
  while (node && node->m_item) {
    if (node->m_item == apRef) {
      if (previous) {
        LocationList *head = previous;
        TESObjectREFR *value = node->m_item;
        if (head->m_pkNext || head->m_item) {
          LocationList *node = head;
          LocationList *predecessor = node;
          for (; node; node = node->m_pkNext) {
            if (node->m_item == value) {
              if (node == head) {
                RemoveHead(head);
              } else {
                predecessor->m_pkNext = node->m_pkNext;
                ReleaseNode(node);
              }
              break;
            }
            predecessor = node;
          }
        }
        node = previous->m_pkNext;
      } else
        RemoveHead(node);
    } else {
      previous = node;
      node = node->m_pkNext;
    }
  }
}
}   // namespace f4m_140e2b400

// @f4 0x140e2b7b0
namespace f4m_140e2b7b0 {
struct TargetStruct_140e2b7b0
{
    uint8_t unk00[0xd0];
    uint32_t unk0d0;
};

struct SourceStruct_140e2b7b0
{
    uint8_t unk00[0x14];
    uint32_t unk014;
};

extern "C" void FUN_140e2b7b0(TargetStruct_140e2b7b0* self, SourceStruct_140e2b7b0* src)
{
    if (src == nullptr)
    {
        self->unk0d0 = 0;
    }
    else
    {
        self->unk0d0 = src->unk014;
    }
}
}   // namespace f4m_140e2b7b0

// @f4 0x140e2b7d0
namespace f4m_140e2b7d0 {
void* FUN_140152c90(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xd0, or NULL.
struct FUN_140e2b7d0_Owner
{
    void* FUN_140e2b7d0() const;

    uint8_t  unk00[0xd0];
    uint32_t id; // 0xd0
};

void* FUN_140e2b7d0_Owner::FUN_140e2b7d0() const
{
    return id ? FUN_140152c90(id) : NULL;
}
}   // namespace f4m_140e2b7d0

// @f4 0x140e2b7f0
namespace f4m_140e2b7f0 {
// Applies the update to the object.  src: reasoned name
extern "C" void FUN_140e330d0(void* aObject, void** aSlot);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// The target's flags.  src: reasoned name
struct TargetFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;  // bit 1
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The target object.  src: reasoned name
struct Target
{
    char pad000[0x43c];
    TargetFlags m_flags;  // 0x43c
};

// Applies the update when the owner is free and the target is eligible.
// src: reasoned name
void FUN_140e2b7f0(Self* self, Target* a2)
{
    if (self->m_p8 != NULL)
        return;

    if (a2 == NULL)
        return;

    bool flag = a2->m_flags.b1;
    if (!flag)
        return;

    FUN_140e330d0(a2, (void**)&a2);
}
}   // namespace f4m_140e2b7f0

// @f4 0x140e2b830
namespace f4m_140e2b830 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAtDEBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[222]) & 0x1;
}
}   // namespace f4m_140e2b830

// @f4 0x140e2b850
namespace f4m_140e2b850 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x1;
    } else {
        fields[222] &= ~0x1;
    }
}
}   // namespace f4m_140e2b850

// @f4 0x140e2b870
namespace f4m_140e2b870 {
// FUN_140e2b870: returns the 32-bit handle at +0xC0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b870 {
    Handle_140e2b870(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t handle;  // C0

    Handle_140e2b870 FUN_140e2b870();
};

Handle_140e2b870 Object_140e2b870::FUN_140e2b870()
{
    return Handle_140e2b870(handle);
}
}   // namespace f4m_140e2b870

// @f4 0x140e2b890
namespace f4m_140e2b890 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_14000a8a0(Handle* handle, Target* target);

// An object holding a handle at +0xc0.  src: reasoned name
struct HandleHolder {
    char unknown000[0xc0];
    Handle handle;

    void FUN_140e2b890(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FUN_140e2b890(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_14000a8a0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140e2b890

// @f4 0x140e2b8e0
namespace f4m_140e2b8e0 {
// FUN_140e2b8e0: returns the 32-bit handle at +0xC4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b8e0 {
    Handle_140e2b8e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b8e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t handle;  // C4

    Handle_140e2b8e0 FUN_140e2b8e0();
};

Handle_140e2b8e0 Object_140e2b8e0::FUN_140e2b8e0()
{
    return Handle_140e2b8e0(handle);
}
}   // namespace f4m_140e2b8e0

// @f4 0x140e2b900
namespace f4m_140e2b900 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_14000a8a0(Handle* handle, Target* target);

// An object holding a handle at +0xc4.  src: reasoned name
struct HandleHolder {
    char unknown000[0xc4];
    Handle handle;

    void FUN_140e2b900(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FUN_140e2b900(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_14000a8a0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140e2b900

// @f4 0x140e2b950
namespace f4m_140e2b950 {
// src: PC_PDB_2019 0x140e2b950

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ActorPackageData;
struct ActorValueInfo;
struct CachedValues;
struct ObjectstoAcquire;
struct TESBoundObject;
struct BGSListForm;
struct TESObjectREFR;
struct TESForm;
struct CombatController;
class TESPackage;
struct Actor;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned __int8 ucMaxSpeed;
    unsigned __int16 iFOBehaviorFlags;
    unsigned __int16 iPackageSpecificFlags;
};

// src: PDB 1.10.155
struct ActorPackage
{
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned __int8 ucActorPackageFlags;
    unsigned __int8 ucPreferredSpeed;
};

// src: PDB 1.10.155 (only the members this function touches)
struct ActorValue
{
    ActorValueInfo* pValues[79];
    ActorValueInfo* pWAITING_FOR_PLAYER;
};

// src: PDB 1.10.155 (only the members this function touches)
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char pad_48[0x99];
    bool bIgnoringCombat;

    void CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack);
};

// The value owner reached through the actor at offset 0x58.
struct ActorValueOwner
{
    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* apActorValue);
};

// src: PDB 1.10.155 (only the members this function touches)
struct Actor
{
    unsigned char pad_00[0x58];
    ActorValueOwner ValueOwner;
    unsigned char pad_60[0x328 - 0x60];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct TESForm
{
    unsigned char pad_00[0x20];
};

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
};

extern ActorValue* FUN_14006b1f0();
extern void FUN_14089ff80(CombatController* apController);
extern void FUN_14089ffb0(CombatController* apController);
extern bool FUN_140e04f60(Actor* apActor, unsigned int uiAction, TESObjectREFR* apTarget);
extern TESPackage* FUN_140e3b050(AIProcess* apProcess);

void AIProcess::CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack)
{
    if (apActor == nullptr)
        return;

    bool bIgnoringCombat = this->bIgnoringCombat;
    bool bIgnoreCombat;
    ActorPackage* pCurrentPackage;
    if (this->CurrentPackage.pPackage != nullptr && (pCurrentPackage = &this->CurrentPackage) != nullptr)
    {
        bIgnoreCombat = (pCurrentPackage->iModifiedPackageFlag >> 20) & 1;
    }
    else if (apPack != nullptr)
    {
        bIgnoreCombat = (apPack->PackData.iPackFlags >> 20) & 1;
    }
    else
    {
        bIgnoreCombat = false;
    }

    if (!bIgnoreCombat && FUN_140e3b050(this) != nullptr)
    {
        TESPackage* pPackage = this->CurrentPackage.pPackage;
        if (FUN_140e3b050(this) == pPackage)
            bIgnoreCombat = (FUN_140e3b050(this)->PackData.iPackFlags >> 20) & 1;
    }

    ActorValue* pActorValue = FUN_14006b1f0();
    if (apActor->ValueOwner.GetActorValue(pActorValue->pWAITING_FOR_PLAYER) > 0.0f || bIgnoreCombat)
    {
        if (!bIgnoringCombat)
        {
            this->bIgnoringCombat = true;
            if (apActor->pCombatController != nullptr)
            {
                FUN_14089ff80(apActor->pCombatController);
                FUN_140e04f60(apActor, 0x95, nullptr);
            }
        }
    }
    else if (bIgnoringCombat)
    {
        this->bIgnoringCombat = false;
        if (apActor->pCombatController != nullptr)
        {
            FUN_14089ffb0(apActor->pCombatController);
            FUN_140e04f60(apActor, 0x96, nullptr);
        }
    }
}
}   // namespace f4m_140e2b950

// @f4 0x140e2ba80
namespace f4m_140e2ba80 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2ba80() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_140e2ba80() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_140e2ba80

// @f4 0x140e2baa0
namespace f4m_140e2baa0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x20;
    } else {
        fields[222] &= ~0x20;
    }
}
}   // namespace f4m_140e2baa0

// @f4 0x140e2bac0
namespace f4m_140e2bac0 {
float FUN_140e2bac0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140e2bac0

// @f4 0x140e2bad0
namespace f4m_140e2bad0 {
struct Self140e2bad0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; int f098;
    float value;
};

// src: reasoned - field accessor at offset 0x9c
void FUN_140e2bad0(Self140e2bad0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140e2bad0

// @f4 0x140e2bae0
namespace f4m_140e2bae0 {
class Calendar {
public:
    float GetHoursPassedExact() const;
    float GetTimeScale() const;
};
extern Calendar* DAT_1458d0ac0;
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    explicit AITimeStamp(float time = -FLT_MAX) : fTimeStamp(time) {}
private:
    float fTimeStamp;
};

class AIProcess {
public:
    AITimeStamp GetDeathTimeStamp() const;
private:
    char pad00[156];
    float fDeathTime;

    AITimeStamp DeathTimeToStamp() const {
        Calendar* calendar = DAT_1458d0ac0;
        float now = DAT_145ac7a08;
        float seconds = (calendar->GetHoursPassedExact() - fDeathTime) * 3600.0f;
        return AITimeStamp(now - seconds / calendar->GetTimeScale());
    }
};

// src: PC_PDB_2019 0x140e2bae0
AITimeStamp AIProcess::GetDeathTimeStamp() const {
    // Q14: Construct the computed timestamp in the first arm.
    return !(fDeathTime <= 0.0f) ? DeathTimeToStamp() : AITimeStamp();
}
}   // namespace f4m_140e2bae0

// @f4 0x140e2bf20
namespace f4m_140e2bf20 {
extern uint64_t DAT_1459d6fd0;

void FUN_140e2bf20(uint64_t arg1, uint64_t arg2, float arg3)
{
    if (arg2 == 0) {
        return;
    }
    const uint64_t value1 = DAT_1459d6fd0;
    if (arg2 != value1) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0xa0);
    *reinterpret_cast<float*>(arg1 + 0xa0) = (arg3 + value2);
    return;
}
}   // namespace f4m_140e2bf20

// @f4 0x140e2bf50
namespace f4m_140e2bf50 {
struct Part;
void FUN_140e924e0(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void FUN_140e2bf50();
};

// Hands the part on when there is one.
void Owner::FUN_140e2bf50()
{
    if (part)
        FUN_140e924e0(part);
}
}   // namespace f4m_140e2bf50
