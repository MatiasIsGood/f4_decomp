// src/f4staging/f4blk_141050000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x141059010
namespace f4m_141059010 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float DAT_145ac7a08;
extern char DAT_145ad7b30[];
void FUN_1409bb070(unsigned __int64, void*, void*);

void FUN_141059010(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = DAT_145ac7a08;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	FUN_1409bb070(v0, DAT_145ad7b30, &kLocal10);
}
}   // namespace f4m_141059010

// @f4 0x141059050
namespace f4m_141059050 {
// src: reasoned layout. The combat target the caster reanimates (reference counted, DeleteThis is vtable slot 1).
class CombatReanimateTarget {
public:
    virtual ~CombatReanimateTarget();
    virtual void DeleteThis();

    volatile long refCount;  // 08
    void* source;            // 10
    void* unk18;
    uint32_t unk20;
    uint32_t value;          // 24
    void* unk28;
    uint32_t unk30;
    uint32_t flags;          // 34
};

// src: modding community (BSTSmartPointer assignment from a live object: take the new reference, then drop the old)
inline void AssignTarget(CombatReanimateTarget*& slot, CombatReanimateTarget& target)
{
    CombatReanimateTarget* old = slot;
    if (old != &target) {
        _InterlockedIncrement(&target.refCount);
        slot = &target;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// src: RTTI (.?AVCombatMagicCasterReanimate@@); fields from this function
class CombatMagicCasterReanimate {
public:
    virtual ~CombatMagicCasterReanimate();

    void* unk08;
    void* source;                    // 10
    void* unk18;
    CombatReanimateTarget* target;   // 20
    uint32_t value;                  // 28
};

uint32_t* FUN_141059240(uint32_t* result, void* targetSource, void* casterSource);  // works out the value

// src: RTTI (slot 13 of CombatMagicCasterReanimate's vtable) and a reasoned name. Takes the new target, works out the
// value from both sources and hands it to the target, marking it.
void SetTarget(CombatMagicCasterReanimate* caster, CombatReanimateTarget& target)
{
    uint32_t value;
    caster->value = *FUN_141059240(&value, target.source, caster->source);
    AssignTarget(caster->target, target);
    caster->target->value = caster->value;
    caster->target->flags |= 0x200;
}
}   // namespace f4m_141059050

// @f4 0x1410590c0
namespace f4m_1410590c0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class ReanimateHandleRefObject {
public:
    virtual ~ReanimateHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct ReanimateedReference {
    uint8_t unk00[0x20];
    ReanimateHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct ReanimateedReferencePointer {
    ReanimateedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct ReanimateRefHandle {
    uint32_t value;

    ReanimateRefHandle(const ReanimateRefHandle& other) : value(other.value) {}
};

class ReanimateSaveBuffer;
bool FUN_140023740(const ReanimateRefHandle& handle, ReanimateedReferencePointer& reference) throw();  // looks the handle up
void FUN_140d09aa0(ReanimateSaveBuffer* buffer, ReanimateedReference* reference, int unk) throw();      // writes a reference
void FUN_14108bad0(ReanimateSaveBuffer* buffer, void* object);  // writes a combat object reference
void FUN_14108bbf0(ReanimateSaveBuffer* buffer, void* object);  // writes a second combat object reference
// src: RTTI (.?AVCombatMagicCasterReanimate@@, a CombatMagicCaster); fields from this function
struct ReanimateSaveView {
    void* vtable;
    void* unk08;
    void* unk10;                // 10
    void* unk18;
    void* unk20;                // 20
    ReanimateRefHandle corpse;  // 28
};

void FUN_14108be40(ReanimateSaveView* caster, ReanimateSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterReanimate's vtable); the function's name is not known. Saves the base object,
// the objects at +0x10 and +0x20, then the reference held by the handle at +0x28.
void FUN_1410590c0(ReanimateSaveView* object, ReanimateSaveBuffer* buffer)
{
    FUN_14108be40(object, buffer);
    FUN_14108bad0(buffer, object->unk10);
    FUN_14108bbf0(buffer, object->unk20);
    ReanimateedReferencePointer target;
    target.object = 0;
    FUN_140023740(ReanimateRefHandle(object->corpse), target);
    ReanimateedReference* reference = target.object;
    FUN_140d09aa0(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        ReanimateHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1410590c0

// @f4 0x141059150
namespace f4m_141059150 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void FUN_14108b4b0(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        FUN_14108b4b0(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// A combat object saved by id.  src: PC_PDB_2019 CombatObject
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController {
};

// Casts a spell that brings a dead actor back.  src: PC_PDB_2019 CombatMagicCasterReanimate
class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Reads the magic item, the aim controller and the target from a save game.  src: PC_PDB_2019 0x141059150
void CombatMagicCasterReanimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hTarget);
}
}   // namespace f4m_141059150

// @f4 0x141059200
namespace f4m_141059200 {
extern uint32_t DAT_145ad811c, DAT_145ad8118;
extern const char DAT_142d5d868[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t FUN_141059200() {
    if (!(DAT_145ad811c & 1)) {
        DAT_145ad811c |= 1;
        return DAT_145ad8118 = FUN_14108a550(DAT_142d5d868);
    }
    return DAT_145ad8118;
}
}   // namespace f4m_141059200

// @f4 0x1410595a0
namespace f4m_1410595a0 {
class Actor
{
public:
	bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
	bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

	uint8_t  unk000[0x10];
	uint32_t formFlags;   // 010
	uint8_t  unk014[0x11C];
	uint32_t stateFlags;  // 130
};

class ActorHandler
{
public:
	bool FUN_141054800(Actor* a_actor, void* a_context);
	bool FUN_1410595a0(void* a_context, Actor* a_actor);
};

bool ActorHandler::FUN_1410595a0(void* a_context, Actor* a_actor)
{
	bool result = false;
	if (a_actor && (a_actor->stateFlags & 0x1E0000) == 0x40000 && !a_actor->IsDisabled() && !a_actor->IsDeleted()) {
		if (FUN_141054800(a_actor, a_context))
			result = true;
	}
	return result;
}
}   // namespace f4m_1410595a0

// @f4 0x141059630
namespace f4m_141059630 {
extern float DAT_143722298;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141059630(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143722298 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141059630

// @f4 0x1410598d0
namespace f4m_1410598d0 {
extern "C" bool FUN_141054cc0(void* self, void* other);
extern "C" bool FUN_141054e80(void* self, void* other);

// Accepts the pair when the first check passes and the second one rejects.
// src: reasoned name
bool Pair_Compare(void* self, void* other)
{
    bool result = false;
    if (FUN_141054cc0(self, other)) {
        if (!FUN_141054e80(self, other))
            result = true;
    }
    return result;
}
}   // namespace f4m_1410598d0

// @f4 0x141059940
namespace f4m_141059940 {
struct Ctx_141059940 { char pad[0x58]; void* target; };
struct Pair_141059940 { float a; float b; };
extern float DAT_145ac7a08;
extern float DAT_143722280;
extern char DAT_145ad7b40;
void FUN_1409bb070(void* target, void* key, Pair_141059940* p);

void FUN_141059940(void* self, Ctx_141059940* ctx)
{
    Pair_141059940 p;
    p.a = DAT_145ac7a08;
    p.b = DAT_143722280;
    FUN_1409bb070(ctx->target, &DAT_145ad7b40, &p);
}
}   // namespace f4m_141059940

// @f4 0x141059980
namespace f4m_141059980 {
extern uint32_t DAT_145ad8124, DAT_145ad8120;
extern const char DAT_142d5d908[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t FUN_141059980() {
    if (!(DAT_145ad8124 & 1)) {
        DAT_145ad8124 |= 1;
        return DAT_145ad8120 = FUN_14108a550(DAT_142d5d908);
    }
    return DAT_145ad8120;
}
}   // namespace f4m_141059980

// @f4 0x141059a10
namespace f4m_141059a10 {
class TESObjectCELL;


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
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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

extern float DAT_145ac7a08;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> DAT_145ad7b50;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
  static bool CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterScript : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141059a10
bool CombatMagicCasterScript::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(DAT_145ad7b50).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(sptarget.actor, apMagicItem->GetMagicItem()) &&
        CheckTargetValid(apCombatController, sptarget.actor, apMagicItem))
      result = true;
  }
  return result;
}
}   // namespace f4m_141059a10

// @f4 0x141059bc0
namespace f4m_141059bc0 {
// The two cast stages of the script.  src: reasoned name
extern "C" bool FUN_141054cc0(void* pThis, void* pArg);
extern "C" bool FUN_141054e80(void* pThis, void* pArg);

bool FUN_141059bc0(void* pThis, void* pArg)
{
    bool bResult = false;
    if (FUN_141054cc0(pThis, pArg))
    {
        if (!FUN_141054e80(pThis, pArg))
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141059bc0

// @f4 0x141059c30
namespace f4m_141059c30 {
// The AI clock (seconds).
extern float DAT_145ac7a08;

// A timer started at the current AI time that runs for a duration.
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration) : fStartTime(DAT_145ac7a08), fDuration(afDuration) {}

    float fStartTime;   // 0x00
    float fDuration;    // 0x04
};

template <class T>
class CombatBlackboardKey
{
public:
    unsigned int uiHash;
};

// The combat blackboard key this timer is stored under (its name is not known).
extern CombatBlackboardKey<AITimer> DAT_145ad7b50;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatController
{
public:
    char cPad00[0x58];
    CombatBlackboard* pBlackboard;   // 0x58
};

// The chain to the timer's duration (offsets read from this function; type names are placeholders).
struct SpellData
{
    char cPad000[0x168];
    float fCooldown;                 // 0x168
};

struct MagicItem
{
    char cPad00[0x10];
    SpellData* pData;                // 0x10
};

struct CombatInventoryItemMagic
{
    char cPad00[0x38];
    MagicItem* pMagicItem;           // 0x38
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void NotifyStopCast(const CombatController* apCombatController);

    void* pUnknown08;
    CombatInventoryItemMagic* pInventoryItem;   // 0x10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141059c30
// Starts the spell's cooldown timer on the combat blackboard once the script spell stops being cast.
void CombatMagicCasterScript::NotifyStopCast(const CombatController* apCombatController)
{
    const float fCooldown = pInventoryItem->pMagicItem->pData->fCooldown;
    apCombatController->pBlackboard->Set(DAT_145ad7b50, AITimer(fCooldown));
}
}   // namespace f4m_141059c30

// @f4 0x141059c80
namespace f4m_141059c80 {
extern uint32_t DAT_145ad812c, DAT_145ad8128;
extern const char DAT_142d5d9a8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t FUN_141059c80() {
    if (!(DAT_145ad812c & 1)) {
        DAT_145ad812c |= 1;
        return DAT_145ad8128 = FUN_14108a550(DAT_142d5d9a8);
    }
    return DAT_145ad8128;
}
}   // namespace f4m_141059c80

// @f4 0x141059d00
namespace f4m_141059d00 {
void FUN_140011500(void* target);

int32_t FUN_141059d00(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_141059d00

// @f4 0x141059d30
namespace f4m_141059d30 {
void FUN_1400115b0(void* target);

int32_t FUN_141059d30(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_141059d30

// @f4 0x141059d50
namespace f4m_141059d50 {
// Same code as 0x1401d0fe0 (matched). Original name unknown.

extern void FUN_14006d1d0(void* value);

void FUN_141059d50(void*, void* value)
{
    FUN_14006d1d0(value);
}
}   // namespace f4m_141059d50

// @f4 0x141059d60
namespace f4m_141059d60 {
struct Record_141059d60
{
    unsigned char unknown[0x18];
    float value;
};

float FUN_141059d60(void*, const Record_141059d60* self)
{
    return self->value;
}
}   // namespace f4m_141059d60

// @f4 0x141059d70
namespace f4m_141059d70 {
uint64_t FUN_14006d2f0(uint64_t);
uint64_t FUN_14006fad0(uint64_t);
class DispatchInterface141059d70_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual float Invoke(uint64_t, uint64_t, uint32_t) = 0;
};

float FUN_141059d70(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4)
{
    const uint64_t callResult271 = FUN_14006d2f0(arg2);
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        if (!(value361 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            const uint64_t callResult471 = FUN_14006fad0(value431);
            if (!(callResult471 == 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>((value571 + 0x110));
                const float callResult811 = reinterpret_cast<DispatchInterface141059d70_51*>((value571 + 0x110))->Invoke(value611, arg2, 0);
                return (callResult811 * arg4);
            } else {
                return arg4;
            }
        } else {
            return arg4;
        }
    } else {
        return arg4;
    }
}
}   // namespace f4m_141059d70

// @f4 0x141059e00
namespace f4m_141059e00 {
struct Identified_141059e00
{
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t id;    
};

struct Target_141059e00;

struct Context_141059e00
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    Target_141059e00* unk28; 
};

struct Request_141059e00
{
    uint32_t unk00; 
    uint32_t id;    
};

struct Player_141059e00
{
    uint64_t unk00;                  
    Identified_141059e00* unk08;     
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    uint64_t unk58;                  
    uint64_t unk60;                  
    uint64_t unk68;                  
    uint64_t unk70;                  
    uint64_t unk78;                  
    uint64_t unk80;                  
    uint64_t unk88;                  
    uint64_t unk90;                  
    uint64_t unk98;                  
    uint64_t unka0;                  
    uint64_t unka8;                  
    uint64_t unkb0;                  
    uint64_t unkb8;                  
    uint64_t unkc0;                  
    uint64_t unkc8;                  
    uint64_t unkd0;                  
    uint64_t unkd8;                  
    uint64_t unke0;                  
    uint64_t unke8;                  
    uint64_t unkf0;                  
    uint64_t unkf8;                  
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    uint64_t unk140;                 
    uint64_t unk148;                 
    uint64_t unk150;                 
    uint64_t unk158;                 
    uint64_t unk160;                 
    uint64_t unk168;                 
    uint64_t unk170;                 
    uint64_t unk178;                 
    uint64_t unk180;                 
    uint64_t unk188;                 
    uint64_t unk190;                 
    uint64_t unk198;                 
    uint64_t unk1a0;                 
    uint64_t unk1a8;                 
    uint64_t unk1b0;                 
    uint64_t unk1b8;                 
    uint64_t unk1c0;                 
    uint64_t unk1c8;                 
    uint64_t unk1d0;                 
    uint64_t unk1d8;                 
    uint64_t unk1e0;                 
    uint64_t unk1e8;                 
    uint64_t unk1f0;                 
    uint64_t unk1f8;                 
    uint64_t unk200;                 
    uint64_t unk208;                 
    uint64_t unk210;                 
    uint64_t unk218;                 
    uint64_t unk220;                 
    uint64_t unk228;                 
    uint64_t unk230;                 
    uint64_t unk238;                 
    Identified_141059e00* unk240;    
};

extern "C" float FUN_141059d70(Context_141059e00* context, void* arg2, Request_141059e00* request);
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" float FUN_140d7a100(Target_141059e00* target, void* form);
extern "C" Player_141059e00* FUN_14006b1f0();
extern "C" bool FUN_1410b1e70(Target_141059e00* target);

extern "C" float DAT_142c66a44;

float FUN_141059e00(Context_141059e00* context, void* arg2, Request_141059e00* request)
{
    float value = FUN_141059d70(context, arg2, request);
    if (value > 0.0f)
    {
        uint32_t id = request->id;
        void* form = id ? FUN_140152c90(id) : 0;

        Target_141059e00* target = context->unk28;
        if (target)
        {
            if (!form || FUN_140d7a100(target, form) > DAT_142c66a44)
            {
                if (FUN_14006b1f0()->unk08->id != request->id &&
                    FUN_14006b1f0()->unk240->id != request->id)
                    return value;

                if (FUN_1410b1e70(context->unk28))
                    return value;
            }
        }
        return 0.0f;
    }
    return value;
}
}   // namespace f4m_141059e00

// @f4 0x141059eb0
namespace f4m_141059eb0 {
struct Data_141059eb0 { unsigned char unknown[0x164]; float value; };
struct Record_141059eb0 { unsigned char unknown[0x10]; Data_141059eb0* data; };

float FUN_141059eb0(void*, const Record_141059eb0* self)
{
    return self->data->value;
}
}   // namespace f4m_141059eb0

// @f4 0x141059fb0
namespace f4m_141059fb0 {
struct Target_141059fb0
{
    char pad08[0xb0 - 0x8];
    int32_t count;          // 0xb0

    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot1A();
    virtual void slot1B();
    virtual void slot1C();
    virtual void slot1D();
    virtual void slot1E();
    virtual void slot1F();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot2A();
    virtual void slot2B();
    virtual void slot2C();
    virtual void slot2D();
    virtual void slot2E();
    virtual void slot2F();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot3A();
    virtual void slot3B();
    virtual void slot3C();
    virtual void slot3D();
    virtual void slot3E();
    virtual void slot3F();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot4A();
    virtual void slot4B();
    virtual void slot4C();
    virtual void slot4D();
    virtual void slot4E();
    virtual void slot4F();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot5A();
    virtual void slot5B();
    virtual void slot5C();
    virtual void slot5D();
    virtual void slot5E();
    virtual void slot5F();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot6A();
    virtual int slot6B();
};

struct Inner_141059fb0
{
    char pad00[0xe0];
    void* data;             // 0xe0
};

struct Source_141059fb0
{
    char pad00[0x28];
    Target_141059fb0* target;   // 0x28
    uint32_t type;              // 0x30
};

Inner_141059fb0* FUN_140078040(Target_141059fb0* target);
float FUN_1410afde0(void* data, float arg);

struct Query_141059fb0
{
    float threshold;        // 0x00
    bool allowType2;        // 0x04
    bool found;             // 0x05

    bool FUN_141059fb0(Source_141059fb0* source);
};

bool Query_141059fb0::FUN_141059fb0(Source_141059fb0* source)
{
    if (source)
    {
        uint32_t type = source->type;
        if (type - 3 <= 1 || (allowType2 && type == 2))
        {
            Target_141059fb0* target = source->target;
            if (target && target->count > 0 && target->slot6B() == 2)
            {
                Inner_141059fb0* inner = FUN_140078040(target);
                if (inner && inner->data)
                {
                    float value = FUN_1410afde0(inner->data, 0.0f);
                    if (value * value > threshold)
                        found = true;
                }
            }
        }
    }
    return !found;
}
}   // namespace f4m_141059fb0
