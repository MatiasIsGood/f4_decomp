// src/f4staging/f4blk_140eb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140eba170
namespace f4m_140eba170 {
class BGSEquipSlot;

class TESForm {
protected:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESBoundObject : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

enum COMMAND_TYPE { kNoCommand = 0 };

class AIProcess {
public:
    void SetCommandType(COMMAND_TYPE command);
};

extern "C" void FUN_140e2a1e0(AIProcess* process, float duration);
extern SettingT<GameSettingCollection> fEssentialStimpakTime;

class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    unsigned char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}
    T* get() const { return pointer; }

private:
    T* pointer;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

namespace ActorUtils {
bool HasHealObject(const TESObjectREFR& target);
TESBoundObject* GetHealObjectForTarget(const TESObjectREFR& target, bool requireAvailableItem);
}

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int stackID, unsigned int count,
                     const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow,
                     bool lockEquip);
};

extern ActorEquipManager* DAT_1459d75c8;

class PlayerCharacter : public Actor {
public:
    bool FinishCommandHealTarget();
    void SetActorDoingPlayerCommand(Actor* actor);

private:
    void ResolveActorDoingPlayerCommand(NiPointer<Actor>& actor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorDoingPlayerCommand, actor);
    }
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

// src: PC_PDB_2019 0x140eba170
bool PlayerCharacter::FinishCommandHealTarget()
{
    bool healed = false;
    NiPointer<Actor> target;
    ResolveActorDoingPlayerCommand(target);
    if (Actor* resolved = target.get())
        resolved->DecRefCount();
    Actor* actor = target.get();
    if (ActorUtils::HasHealObject(*actor)) {
        BGSObjectInstance healItem(ActorUtils::GetHealObjectForTarget(*actor, true), 0);
        DAT_1459d75c8->EquipObject(actor, healItem, 0, 1, 0, false, true, true, false, false);
        if (TBO_InstanceData* data = healItem.GetInstanceData()) {
            if (data->DecRef() == 0)
                delete data;
            actor = target.get();
        }
        if (AIProcess* process = actor->GetCurrentProcess())
            FUN_140e2a1e0(process, fEssentialStimpakTime.uValue.f);
        healed = true;
    }
    GetCurrentProcess()->SetCommandType(kNoCommand);
    SetActorDoingPlayerCommand(0);
    return healed;
}
}   // namespace f4m_140eba170

// @f4 0x140eba2c0
namespace f4m_140eba2c0 {
// Whether the player is ready to attach: the actor's version says so and FUN_140f91e50 agrees for the Pip-Boy
// animation subgraphs.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class IO_TASK_PRIORITY;

// src: CommonLibF4 BSTSmallArray.h (two subgraph handles kept inline)
struct PipboyAnimSubGraphs
{
    unsigned char unknown000[0x20];
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    bool FUN_140db2770(const IO_TASK_PRIORITY& priority) const;   // Actor::IsReadyForAttach (src: CommonLibF4 TESObjectREFRs.h, slot 8A)
    bool FUN_140f91e50(const PipboyAnimSubGraphs& subGraphs, const IO_TASK_PRIORITY& priority) const;
};

// src: RTTI (PlayerCharacter; Actor first), pipboyAnimSubGraph after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    bool IsReadyForAttach(const IO_TASK_PRIORITY& priority) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 8A; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x8C0];
    PipboyAnimSubGraphs pipboyAnimSubGraph;   // 8C8 (BSTSmallArray<SubgraphHandle, 2>)
};

bool PlayerCharacter::IsReadyForAttach(const IO_TASK_PRIORITY& priority) const
{
    if (FUN_140db2770(priority) && FUN_140f91e50(pipboyAnimSubGraph, priority))
        return true;
    return false;
}
}   // namespace f4m_140eba2c0

// @f4 0x140eba340
namespace f4m_140eba340 {
struct Obj {
    char m_pad[0xd4c];
    int m_value;
};

void FUN_140eba340(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140eba340

// @f4 0x140eba350
namespace f4m_140eba350 {
extern uint8_t DAT_145ac7ba8;

bool FUN_140024370(void* object);

struct FlagObject_140eba350 {
    char unk000[0xd54];
    uint32_t unkd54;
    char unkd58[0xe01 - 0xd58];
    uint8_t flags;
};

void FUN_140eba350(FlagObject_140eba350* object, uint8_t enable)
{
    if (!FUN_140024370(object))
    {
        if ((object->flags & 0x20) == 0 && enable == 0)
        {
            uint8_t newFlags = object->flags | 0x20;
            object->flags = newFlags;
            DAT_145ac7ba8 = 1;
        }
        else
        {
            uint8_t mixed = (uint8_t)(enable << 5);
            mixed ^= object->flags;
            mixed &= 0x20;
            mixed ^= object->flags;
            object->flags = mixed;
        }
    }
    object->unkd54 = 0;
}
}   // namespace f4m_140eba350

// @f4 0x140eba4e0
namespace f4m_140eba4e0 {
class TESObjectREFR;
extern "C" const uint32_t DAT_1438cce04;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    void Remove(uint32_t index)
    {
        if (this->size == 1) {
            if (this->data)
                this->size = 0;
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class Calendar {
public:
    float GetHoursPassedExact() const;
};

extern "C" Calendar* DAT_1458d0ac0;

class PlayerCharacter {
public:
    bool IsLockedOutOfTerminal(ObjectRefHandle terminal);

private:
    struct TerminalLockout {
        ObjectRefHandle terminal;
        float expiryHour;
    };

    uint8_t playerData[0xdb0];
    BSTArray<TerminalLockout> terminalLockouts;
};

// src: offline symbol metadata
bool PlayerCharacter::IsLockedOutOfTerminal(ObjectRefHandle terminal)
{
    bool lockedOut = true;
    const float now = DAT_1458d0ac0->GetHoursPassedExact();
    while (terminalLockouts.size && now > terminalLockouts[0].expiryHour) {
        if (terminalLockouts[0].terminal == terminal)
            lockedOut = false;
        terminalLockouts.Remove(0);
    }

    const uint32_t notFound = static_cast<uint32_t>(-1);
    uint32_t found = notFound;
    for (uint32_t index = 0; index < terminalLockouts.size && found == notFound; ++index) {
        if (terminalLockouts[index].terminal == terminal)
            found = index;
    }
    return static_cast<bool>((found != notFound) & lockedOut);
}
}   // namespace f4m_140eba4e0

// @f4 0x140eba890
namespace f4m_140eba890 {
extern void *DAT_1458cee98;
void FUN_140f0a200(void *object);

void FUN_140eba890(void *object, unsigned char enabled) {
  uint8_t *flags = static_cast<uint8_t *>(object) + 0xe02;
  *flags &= 0xfb;
  *flags |= (enabled & 1) << 2;
  FUN_140f0a200(DAT_1458cee98);
}
}   // namespace f4m_140eba890

// @f4 0x140eba8c0
namespace f4m_140eba8c0 {
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

class TESForm {
public:
  void *methods;
  char data[0x1a - 8];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  static bool GetReloadsWithAmmoRef(const TESAmmo *apAmmo) throw();
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
  void *stack;
  unsigned SumStackCounts() const throw();
  static BGSInventoryItem &GetScratchItem() throw();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
  struct Iterator {
    BGSInventoryItem *p;
    Iterator(BGSInventoryItem *item) : p(item) {}
    BGSInventoryItem &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const {
    return !itemsBase.size ? 0 : static_cast<BGSInventoryItem *>(items.data);
  }
  Iterator end() const {
    return !itemsBase.size
               ? 0
               : static_cast<BGSInventoryItem *>(items.data) + itemsBase.size;
  }
};

class TESContainer;
struct ContainerItemVisitor {
  BGSInventoryItem *pScratch;
  void *pFunctor;
};
extern void FUN_140ecf550(TESContainer *self,
                          ContainerItemVisitor &arVisitor) throw();

class TESObjectREFR {
public:
  void *methods;
  char referenceData[0xf8 - 8];
  BGSInventoryList *pInventoryList;
  TESContainer *FUN_1404011f0() const throw();
  template <class F> __forceinline void ForEachInventoryItem(F &aFunctor) const {
    if (BGSInventoryList *list = pInventoryList) {
      BSAutoReadLock guard(&list->lock);
      for (BGSInventoryItem &item : *list)
        aFunctor(item);
    } else if (TESContainer *container = FUN_1404011f0()) {
      ContainerItemVisitor visitor = {&BGSInventoryItem::GetScratchItem(),
                                      &aFunctor};
      FUN_140ecf550(container, visitor);
    }
  }
};

class TESObjectWEAP : public TESBoundObject {
public:
  char weaponData[0x200 - 0x20];
  TESAmmo *pAmmo;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP_InstanceData : public TBO_InstanceData {
public:
  char instanceData[0x68 - 0x10];
  TESAmmo *pAmmo;
};

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TBO_InstanceData *pInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  TESAmmo *GetAmmo() const {
    return pInstanceData
               ? static_cast<TESObjectWEAP_InstanceData *>(pInstanceData)->pAmmo
               : pObject->pAmmo;
  }
};

class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;
extern TESAmmo *DAT_1458e3258;

class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP>
  GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
  void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex,
                           unsigned auiCount) throw();
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xd80 - 0x100];
  TESObjectREFR *pAmmoContainer;
  void UpdateLoadedAmmoRefCount();
};

struct LoadedAmmoCounter {
  const unsigned &evalidFormType;
  unsigned &uiammoCount;
  void operator()(const BGSInventoryItem &arItem) const {
    if (arItem.object && arItem.object->formType == evalidFormType)
      uiammoCount += arItem.SumStackCounts();
  }
};

// src: PC_PDB_2019 0x140eba8c0
void PlayerCharacter::UpdateLoadedAmmoRefCount() {
  BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(DAT_1458e2998);
  if (weapon.pObject) {
    TESAmmo *pAmmo = weapon.GetAmmo();
    if (TESAmmo::GetReloadsWithAmmoRef(pAmmo) && pAmmoContainer) {
      unsigned evalidFormType = pAmmo == DAT_1458e3258 ? 0x23 : 0x30;
      unsigned uiammoCount = 0;
      LoadedAmmoCounter counter = {evalidFormType, uiammoCount};
      pAmmoContainer->ForEachInventoryItem(counter);
      SetCurrentAmmoCount(DAT_1458e2998, uiammoCount);
    }
  }
}
}   // namespace f4m_140eba8c0

// @f4 0x140ebaca0
namespace f4m_140ebaca0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiLight : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    ~NiPointer() { if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0) m_pObject->DeleteThis(); }
    bool operator==(const NiPointer& o) const { return m_pObject == o.m_pObject; }
    T* m_pObject;
};

template <class A, class B>
struct BSTTuple {
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    bool operator==(const BSTTuple& o) const { return first == o.first && second == o.second; }
    A first;
    B second;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void FUN_140ef28c0(uint32_t index, uint32_t count);
    uint32_t Find(const T& item) const {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size && idx == 0xffffffff; ++i) {
            if (((T*)data)[i] == item)
                idx = i;
        }
        return idx;
    }
};

class PlayerCharacter {
public:
    void RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson);
    char pad000[0x7b0];
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
};

// src: PC_PDB_2019 0x140ebaca0
void PlayerCharacter::RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson)
{
    NiLight* light = aspLight.m_pObject;
    if (light)
        _InterlockedIncrement(&light->m_uiRefCount);
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>* arr = &PlayerLights;
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < arr->size && idx == 0xffffffff; ++i) {
        BSTTuple<NiPointer<NiLight>, bool>* e = (BSTTuple<NiPointer<NiLight>, bool>*)arr->data + i;
        if (e->first.m_pObject == light && e->second == abFirstPerson)
            idx = i;
    }
    if (idx != 0xffffffff)
        arr->FUN_140ef28c0(idx, 1);
    if (light && _InterlockedDecrement(&light->m_uiRefCount) == 0)
        light->DeleteThis();
}
}   // namespace f4m_140ebaca0

// @f4 0x140ebad30
namespace f4m_140ebad30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x7b0];
    unsigned char m7b0; // +0x7b0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b111f0(Object2*);

void FUN_140ebad30(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m7b0;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_140ebad30

// @f4 0x140ebae90
namespace f4m_140ebae90 {
void FUN_140ec8640();

void FUN_140ebae90(void)
{
    FUN_140ec8640();
    return;
}
}   // namespace f4m_140ebae90

// @f4 0x140ebaea0
namespace f4m_140ebaea0 {
extern uint8_t DAT_145ac7c58[];   // handled first and last
extern uint8_t DAT_143796298[];   // the list taken from

void FUN_141b109b0(void* value);                              // the first step
void FUN_140eca730(void* list, void** removed, void* extra);  // takes from the list
void FUN_141b10c00(void* value);                              // the last step

// src: the function's name is not known. Runs FUN_141b109b0 on DAT_145ac7c58, takes from the DAT_143796298 list into a local, then
// runs FUN_141b10c00 on DAT_145ac7c58.
void FUN_140ebaea0()
{
    FUN_141b109b0(DAT_145ac7c58);
    {
        void* removed;
        FUN_140eca730(DAT_143796298, &removed, 0);
    }
    FUN_141b10c00(DAT_145ac7c58);
}
}   // namespace f4m_140ebaea0

// @f4 0x140ebaee0
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace f4m_140ebaee0 {
extern unsigned int DAT_1438cce04;
extern unsigned char DAT_145ac7bb5;
extern int DAT_143795c60;
extern unsigned char DAT_143795de0;

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned int value;
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};

struct BGSActorEvent {
    BSPointerHandle<class Actor> hActor;
};
struct BGSActorDeathEvent : public BGSActorEvent {
    BSPointerHandle<class Actor> hAttacker;
    float fDamage;
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event &arEvent);
};

#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)

class Actor {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
    V10(10) V10(11) V10(12) V10(13) V10(14) V10(15) V10(16) V10(17) V10(18)
    V1(190) V1(191)
    virtual bool v192(bool abValue);
    char pad008[0x20];
    unsigned int uiRefCount;
    char pad02c[0x410];
    unsigned int uiFlags;
    char pad440[0x80];
    void SetKillQueued(bool abValue);
    bool IsDeferredKill();
    bool QKillFlag() const { return ((uiFlags >> 18) & 1) != 0; }
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

class VATS {
public:
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow);
};
extern VATS *DAT_1458e2a30;
extern class PlayerCharacter *DAT_145aa4388;

namespace Workshop {
bool QEnabled();
}
class WorkshopMenu {
public:
    static void CloseWorkshop(bool aAllowReentry);
};

class PlayerCharacter : public Actor {
public:
    char pad4c0[0x520 - 0x4c0];
    BSTEventSource<BGSActorDeathEvent> DeathEventSource;
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

static __forceinline BSPointerHandle<Actor> GetHandle(Actor *apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<Actor>();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apRef);
}

static __forceinline int GetLevel()
{
    int iLevel = DAT_143795c60;
    if (iLevel > 6)
        iLevel = 6;
    if (iLevel < 0)
        iLevel = 0;
    if (iLevel >= 5)
        iLevel = 5 + (DAT_143795de0 != 0);
    return iLevel;
}

// src: PC_PDB_2019 0x140ebaee0
void PlayerCharacter::KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant)
{
    SetKillQueued(false);
    if (!v192(false)) {
        if (!DAT_145ac7bb5 || (DAT_145aa4388 && GetLevel() == 6)) {
            if (!QKillFlag() && !IsDeferredKill()) {
                unsigned int uiAttacker = GetHandle(apAttacker).value;
                unsigned int uiActor = GetHandle(this).value;
                BGSActorDeathEvent event;
                event.hActor.value = uiActor;
                event.hAttacker.value = uiAttacker;
                event.fDamage = afDamage;
                DeathEventSource.Notify(event);
            }
            DAT_1458e2a30->QuitVATSPlayback(false, false, false);
            if (Workshop::QEnabled())
                WorkshopMenu::CloseWorkshop(false);
            Actor::KillImpl(apAttacker, afDamage, abSendEvent, abRagdollInstant);
        }
    }
}
}   // namespace f4m_140ebaee0
#pragma pop_macro("V1")
#pragma pop_macro("V10")
