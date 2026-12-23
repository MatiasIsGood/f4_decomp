// src/f4staging/f4blk_141040000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x14104e000
namespace f4m_14104e000 {
struct Self14104e000 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float FUN_14104e000(Self14104e000* self)
{
    return self->value;
}
}   // namespace f4m_14104e000

// @f4 0x14104e010
namespace f4m_14104e010 {
// The optimal range of the item: the value at +0x38 scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143722af0;   // a scale factor

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    float FUN_14104e010();

    unsigned char unknown018[0x20];
    float unknown038;   // 038
};

float CombatInventoryItemMelee::FUN_14104e010()
{
    return DAT_143722af0 * unknown038;
}
}   // namespace f4m_14104e010

// @f4 0x14104e030
namespace f4m_14104e030 {
extern "C" float DAT_1437229d0;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float FUN_14104e030(Obj* self) { return DAT_1437229d0 + self->m_f; }
}   // namespace f4m_14104e030

// @f4 0x14104e050
namespace f4m_14104e050 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_143722c28;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x2c0];
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pdata = spInstanceData;
    if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
      delete pdata;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arCopy) throw() : BGSObjectInstance(arCopy) {}
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemHeader[8];
  BGSObjectInstance Item;
  char itemState[0x28 - 0x20];
  const BGSEquipSlot *pEquipSlot;
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  virtual float CalculateScore(CombatController *apCombatController) const throw();
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e050
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController) const throw() {
  float fScore = CalculateScore(apCombatController, BGSObjectInstanceT<TESObjectWEAP>(Item));
  const BGSEquipSlot *pSlot = pEquipSlot;
  fScore -= (pSlot->ParentSlotA.size == 0 &&
             pSlot != ActorRef(apCombatController->Attacker()).actor->GetEquipSlot(DAT_1458e2998))
                ? DAT_143722c28
                : 0.0f;
  return fScore;
}
}   // namespace f4m_14104e050

// @f4 0x14104e1a0
namespace f4m_14104e1a0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
struct OBJ_REFR {
  char Angle[0x10];
  NiPoint3 Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class TESAmmo;
class TESCombatStyle;
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;
class CombatFormulas {
public:
  static float CalcCombatWeaponDPS(TESForm *apActorForm, TESForm *apTargetForm,
                                   const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                   const TESAmmo *apAmmo, TESCombatStyle *apCombatStyle) throw();
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char pad70[0x80 - 0x70];
  TESCombatStyle *pCurrentCombatStyle;
  char behaviorState[0x178 - 0x88];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() const throw() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemState[0x40 - 8];
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e1a0
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(apCombatController->Target());
  return CombatFormulas::CalcCombatWeaponDPS(spattacker.actor, sptarget.actor, arWeapon, 0,
                                             apCombatController->pCurrentCombatStyle);
}
}   // namespace f4m_14104e1a0

// @f4 0x14104e380
namespace f4m_14104e380 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy_14104e380(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104e380
bool CombatInventoryItemRanged::CheckBusy_14104e380(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace f4m_14104e380

// @f4 0x14104e450
namespace f4m_14104e450 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void FUN_14104dc90(Object* object, Array* array);
void FUN_140d0a110(Array* array, uint32_t size);

void FUN_14104e450(Object* object, Array* array)
{
    FUN_14104dc90(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        FUN_140d0a110(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14104e450

// @f4 0x14104e4b0
namespace f4m_14104e4b0 {
struct Stream_14104e4b0
{
    void FUN_140d06e20(void* data, uint32_t size, uint32_t alignment);
};

struct Part10_14104e4b0
{
    void FUN_1402f8100(Stream_14104e4b0* stream);
    char data[0x10];
};

struct Part28_14104e4b0
{
    void FUN_14104d980(Stream_14104e4b0* stream);
    char data[8];
};

struct Part24_14104e4b0
{
    void FUN_1408ab020(Stream_14104e4b0* stream);
    char data[4];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    void FUN_14108b4b0(Stream_14104e4b0* stream);

    char pad08[8];
    Part10_14104e4b0 part10;    // 0x10
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    virtual void Slot4(Stream_14104e4b0* stream);
    void FUN_14104e4b0(Stream_14104e4b0* stream);

    uint32_t v20;               // 0x20
    Part24_14104e4b0 part24;    // 0x24
    Part28_14104e4b0 part28;    // 0x28
    char pad30[8];
    uint32_t v38;               // 0x38
};

void CombatInventoryItemMelee::FUN_14104e4b0(Stream_14104e4b0* stream)
{
    FUN_14108b4b0(stream);
    part10.FUN_1402f8100(stream);
    stream->FUN_140d06e20(&v20, 4, 4);
    part28.FUN_14104d980(stream);
    part24.FUN_1408ab020(stream);
    stream->FUN_140d06e20(&v38, 4, 4);
}
}   // namespace f4m_14104e4b0

// @f4 0x14104e530
namespace f4m_14104e530 {
extern uint32_t DAT_145ad7804, DAT_145ad7800;
extern const char DAT_142d5c250[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t FUN_14104e530() {
    if (!(DAT_145ad7804 & 1)) {
        DAT_145ad7804 |= 1;
        return DAT_145ad7800 = FUN_14108a550(DAT_142d5c250);
    }
    return DAT_145ad7800;
}
}   // namespace f4m_14104e530

// @f4 0x14104e570
namespace f4m_14104e570 {
class CombatInventoryItemMelee;

unsigned int FUN_14104e570(const CombatInventoryItemMelee*)
{
    return 0x1u;
}
}   // namespace f4m_14104e570

// @f4 0x14104e580
namespace f4m_14104e580 {
extern void* DAT_1459dc1b0;
void FUN_1402f7bf0(void*, void*);

struct Object
{
    uint8_t pad0[0x10];
    uint8_t m10;
};

struct Object2
{
    virtual void vf0(int);
    long m8;
};

struct Object3
{
    uint8_t pad0[0x158];
    uint8_t m158;
    uint8_t pad159[0x176];
    uint8_t m2cf;
};

struct Object4
{
    virtual void vf0();
    virtual unsigned char vf1(void*, void*);
};

struct StackObj20
{
    Object3* m0;
    Object2* m8;
};

int FUN_14104e580(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    FUN_1402f7bf0(&tmp, &apArg1->m10);
    Object2* p = tmp.m8;
    if (p != 0)
    {
        if (_InterlockedDecrement(&p->m8) == 0)
        {
            p->vf0(1);
        }
    }
    if (apArg2 == 0)
    {
        return apArg2 + 1;
    }
    if (apArg2 == 1)
    {
        if (tmp.m0->m2cf == 0)
        {
            Object4* sub = (Object4*)&tmp.m0->m158;
            if (sub->vf1(DAT_1459dc1b0, tmp.m8) == 0)
            {
                return 0;
            }
        }
        return 3;
    }
    return 0;
}
}   // namespace f4m_14104e580

// @f4 0x14104e610
namespace f4m_14104e610 {
// src: RTTI (CombatInventoryItemMelee, virtual slot 20; BGSObjectInstance copy). Returns 5 when the item's object
// instance passes FUN_1410b8260, otherwise 0. Real name unknown.

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct BGSObjectInstance;
BGSObjectInstance* FUN_1402f7bf0(BGSObjectInstance* instance, const BGSObjectInstance& source) throw();   // copy
bool FUN_1410b8260(const BGSObjectInstance& instance) throw();

// src: RTTI/modding community (BGSObjectInstance: object + instance data)
struct BGSObjectInstance
{
    BGSObjectInstance(const BGSObjectInstance& rhs) { FUN_1402f7bf0(this, rhs); }

    void* object;                                  // 00
    BSTSmartPointer<TBO_InstanceData> instanceData; // 08
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee
{
public:
    virtual ~CombatInventoryItemMelee();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual uint32_t FUN_14104e610();

    void* unk08;                 // 08
    BGSObjectInstance item;      // 10
};

uint32_t CombatInventoryItemMelee::FUN_14104e610()
{
    BGSObjectInstance instance(item);
    return FUN_1410b8260(instance) ? 5 : 0;
}
}   // namespace f4m_14104e610

// @f4 0x14104e7a0
namespace f4m_14104e7a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_14104e7a0(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14104e7a0

// @f4 0x14104e7b0
namespace f4m_14104e7b0 {
struct Self14104e7b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
float FUN_14104e7b0(Self14104e7b0* self)
{
    return self->value;
}
}   // namespace f4m_14104e7b0

// @f4 0x14104e7c0
namespace f4m_14104e7c0 {
struct Self14104e7c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - float accessor at offset 0x44
float FUN_14104e7c0(Self14104e7c0* self)
{
    return self->value;
}
}   // namespace f4m_14104e7c0

// @f4 0x14104e7d0
namespace f4m_14104e7d0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    float unk48;
};

float FUN_14104e7d0(C* self)
{
    return self->unk48;
}
}   // namespace f4m_14104e7d0

// @f4 0x14104e7e0
namespace f4m_14104e7e0 {
// The object whose float at 0x44 is read.
struct FloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    float value;
};

float FUN_14104e7e0(FloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_14104e7e0

// @f4 0x14104e7f0
namespace f4m_14104e7f0 {
struct ItemForm;
struct Ammunition;
struct CombatContext;

struct ItemInstanceData
{
    virtual void Destroy(uint32_t deletionFlags);
    volatile long references;
};

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;

    void Release()
    {
        ItemInstanceData* instance = data;
        if (instance && !_InterlockedDecrement(&instance->references))
            instance->Destroy(1);
    }
};

struct RangedInventoryItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    uint8_t selectionState[0x18];
    Ammunition* ammo;
    uint32_t ammoCount;
    float range;
};

void FUN_1402f7bf0(ObjectInstance* destination, const ObjectInstance* source);
void FUN_1402f7b50(ObjectInstance* destination, ItemForm* form, ItemInstanceData* data);
float FUN_14104e970(CombatContext* context, ObjectInstance* instance, Ammunition* ammo, float range);

float FUN_14104e7f0(const RangedInventoryItem* item, CombatContext* context)
{
    Ammunition* ammo = item->ammo;
    const float range = item->range;
    ObjectInstance current;
    FUN_1402f7bf0(&current, &item->instance);
    ObjectInstance argument;
    FUN_1402f7b50(&argument, current.form, current.data);
    const float result = FUN_14104e970(context, &argument, ammo, range);
    argument.Release();
    current.Release();
    return result;
}
}   // namespace f4m_14104e7f0

// @f4 0x14104eaf0
namespace f4m_14104eaf0 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
void FUN_141b0f450(void*, void*);
void FUN_14104da80(Result1*, Object*);

Result1* FUN_14104eaf0(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	FUN_14104da80(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104eaf0

// @f4 0x14104eb90
namespace f4m_14104eb90 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104eb90
bool CombatInventoryItemRanged::CheckBusy(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace f4m_14104eb90

// @f4 0x14104ec60
namespace f4m_14104ec60 {
// Prepares the owner before the transfer.  src: reasoned name
extern "C" void FUN_14104dc90(void* self);

// Sets the first element of the buffer.  src: reasoned name
extern "C" void FUN_140d09aa0(void* buffer, void* value, int mode);

// Copies the buffer into the target.  src: reasoned name
extern "C" void FUN_1408aaa50(void* target, void* buffer);

// Grows the buffer to the given byte size.  src: reasoned name
extern "C" void FUN_140d0a110(void* buffer, uint32_t size);

// Byte-addressed growable buffer.  src: reasoned name
struct GrowBuffer {
    char pad000[8];
    char* data;         // +8
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// Object whose value is appended to the buffer.  src: reasoned name
struct Obj {
    char pad000[0x38];
    void* value38;      // +0x38
    char field40[8];    // +0x40
    float value48;      // +0x48
};

// Appends the object's float value to the buffer.  src: reasoned name
void FUN_14104ec60(Obj* self, GrowBuffer* buffer)
{
    FUN_14104dc90(self);
    FUN_140d09aa0(buffer, self->value38, 0);
    FUN_1408aaa50(&self->field40, buffer);

    float value = self->value48;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity)
        FUN_140d0a110(buffer, newSize);
    *(float*)(buffer->data + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_14104ec60

// @f4 0x14104ece0
namespace f4m_14104ece0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member48_Object k48;
};

void FUN_14104de40();
void FUN_1408aaae0(void*, unsigned __int64);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14104ece0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14104de40();
	FUN_1408aaae0(&apThis->k40, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k48, 4, 4);
}
}   // namespace f4m_14104ece0

// @f4 0x14104ed30
namespace f4m_14104ed30 {
extern uint32_t DAT_145ad780c, DAT_145ad7808;
extern const char DAT_142d5c320[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t FUN_14104ed30() {
    if (!(DAT_145ad780c & 1)) {
        DAT_145ad780c |= 1;
        return DAT_145ad7808 = FUN_14108a550(DAT_142d5c320);
    }
    return DAT_145ad7808;
}
}   // namespace f4m_14104ed30

// @f4 0x14104ed70
namespace f4m_14104ed70 {
class CombatInventoryItemRanged;

unsigned int FUN_14104ed70(const CombatInventoryItemRanged*)
{
    return 0x2u;
}
}   // namespace f4m_14104ed70

// @f4 0x14104ed80
namespace f4m_14104ed80 {
extern "C" int32_t FUN_14104ed80(void* arg1, int32_t arg2)
{
    if (arg2 == 0)
    {
        return 2;
    }
    if (arg2 == 1)
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14104ed80

// @f4 0x14104eda0
namespace f4m_14104eda0 {
struct TESForm;

struct TBO_InstanceData
{
    void* __vftable;
    volatile long uiRefCount;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct CombatInventoryItemRanged
{
    void* __vftable;
    unsigned int m_uiRefCount;
    BGSObjectInstance Item;
};

bool FUN_1410b8260(const BGSObjectInstance* a_obj);
void FUN_1402f7bf0(BGSObjectInstance* a_dst, const BGSObjectInstance* a_src);

unsigned int FUN_14104eda0(CombatInventoryItemRanged* a_this) // src: PDB 1.10.155
{
    BGSObjectInstance arItem;
    FUN_1402f7bf0(&arItem, &a_this->Item);
    bool isSecondary = FUN_1410b8260(&arItem);
    TBO_InstanceData* pPtr = arItem.spInstanceData;
    unsigned int category = isSecondary ? 5 : 0;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        ((void(__fastcall *)(TBO_InstanceData*, __int64))(void*)((void**)pPtr->__vftable)[0])(pPtr, 1);
    }
    return category;
}
}   // namespace f4m_14104eda0

// @f4 0x14104edf0
namespace f4m_14104edf0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142d5c348[];
void FUN_14104e660(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* FUN_14104edf0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_14104e660(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = DAT_142d5c348;
	return apThis;
}
}   // namespace f4m_14104edf0

// @f4 0x14104ee30
namespace f4m_14104ee30 {
extern "C" float DAT_143722a00;
struct Obj {
    char m_pad_0[0x44];
    float m_f;
};

float FUN_14104ee30(Obj* self) { return DAT_143722a00 + self->m_f; }
}   // namespace f4m_14104ee30

// @f4 0x14104ee50
namespace f4m_14104ee50 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c348[];
void FUN_141b0f450(void*, void*);
void FUN_14104da80(Result1*, Object*);

Result1* FUN_14104ee50(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	FUN_14104da80(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = DAT_142d5c348;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104ee50

// @f4 0x14104efc0
namespace f4m_14104efc0 {
extern uint32_t DAT_145ad7814, DAT_145ad7810;
extern const char DAT_142d5c3f0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t FUN_14104efc0() {
    if (!(DAT_145ad7814 & 1)) {
        DAT_145ad7814 |= 1;
        return DAT_145ad7810 = FUN_14108a550(DAT_142d5c3f0);
    }
    return DAT_145ad7810;
}
}   // namespace f4m_14104efc0
