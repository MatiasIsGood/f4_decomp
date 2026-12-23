// src/f4staging/f4blk_140ff0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140ff01f0
namespace f4m_140ff01f0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct AITimeStamp {
  float time;
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_COMBAT = 3 };
class DetectionState {
public:
  char stateData[0x1c];
  NiPoint3 location;
  char timeData[0x18];
  AITimeStamp fLastSeenTime;
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
  char refData[0xa0];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                         DETECTION_PRIORITY aePriority);
};
extern bool FUN_140023870(const unsigned &, Actor *&) throw();
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  
};
struct CombatState {
  char stateData[0x3c];
  NiPoint3 lastVisibleLocation;
  AITimeStamp fLastVisibleTimeStamp;
};
struct CombatController {
  char controllerData[0x48];
  CombatState *pCombatState;
  char steeringData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool GetTargetLastVisibleLocation(NiPoint3 &arLocation) const;
};
extern const float DAT_143722388;
extern float DAT_145ac7a08;
static inline bool IsStale(AITimeStamp stamp) {
  return DAT_145ac7a08 - stamp.time >= DAT_143722388;
}
// src: PC_PDB_2019 0x140ff01f0
bool CombatAimController::GetTargetLastVisibleLocation(
    NiPoint3 &arLocation) const {
  bool found = false;
  if (!hTarget || (pCombatController && pCombatController->hTarget == hTarget)) {
    CombatState *state = pCombatController->pCombatState;
    if (!IsStale(state->fLastVisibleTimeStamp)) {
      arLocation = state->lastVisibleLocation;
      found = true;
    }
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    {
      CombatTargetPtr sptarget(GetTarget());
      if (attacker && sptarget.ref) {
        DetectionState *state = attacker->RequestDetectionState(
            sptarget.pActor, DETECTION_PRIORITY_COMBAT);
        if (!sptarget.pActor || (state && !IsStale(state->fLastSeenTime))) {
          arLocation = state ? state->location : sptarget.ref->location;
          found = true;
        }
      }
      if (sptarget.held) {
        sptarget.held->handle.release();
        held = spattacker.held;
      }
    }
    if (held)
      held->handle.release();
  }
  return found;
}
}   // namespace f4m_140ff01f0

// @f4 0x140ff0a80
namespace f4m_140ff0a80 {
class Owner {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void OnFlagsCleared() = 0;

    uint8_t pad8[0x1c];
    int32_t activeCount;
    uint8_t pad28[0xc];
    uint32_t flags;
};

void FUN_140ff0a80(Owner* self)
{
    if (self->activeCount != 0)
        return;

    uint32_t value = self->flags;
    if ((static_cast<uint8_t>(~(value >> 1)) & 1) == 0)
        return;

    uint32_t& flagsRef = self->flags;
    flagsRef = value & 0xffffffdf;
    self->OnFlagsCleared();
}
}   // namespace f4m_140ff0a80

// @f4 0x140ff0ab0
namespace f4m_140ff0ab0 {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct ForwardOwner {
    uint8_t unk00[0x10];
    ForwardTarget* target;   // 10
};

void FUN_1408a00c0(ForwardTarget* target, ForwardOwner* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (FUN_1408a00c0) when it has one.
void FUN_140ff0ab0(ForwardOwner* owner)
{
    if (owner->target) {
        FUN_1408a00c0(owner->target, owner);
    }
}
}   // namespace f4m_140ff0ab0

// @f4 0x140ff0ad0
namespace f4m_140ff0ad0 {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct ForwardOwner {
    uint8_t unk00[0x10];
    ForwardTarget* target;   // 10
};

void FUN_1408a0170(ForwardTarget* target, ForwardOwner* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (FUN_1408a0170) when it has one.
void FUN_140ff0ad0(ForwardOwner* owner)
{
    if (owner->target) {
        FUN_1408a0170(owner->target, owner);
    }
}
}   // namespace f4m_140ff0ad0

// @f4 0x140ff0af0
namespace f4m_140ff0af0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// How many counted objects exist.
extern long DAT_145c08e70;

// The base of the engine's counted objects.  src: RTTI; member names from Gamebryo
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    uint32_t m_uiRefCount;
};

class CombatController;
class CombatAimController;
void FUN_1408a00c0(CombatController* controller, CombatAimController* aimController) throw();

// Decides where an actor in combat aims.  src: RTTI
class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other) throw()
        : combatController(other.combatController),
          aimLocation(other.aimLocation),
          target(other.target),
          priority(other.priority),
          currentPriority(other.currentPriority),
          ownerID(other.ownerID),
          flags(other.flags),
          updateTimer(other.updateTimer)
    {
    }

    CombatAimController* FUN_140ff0af0();

    CombatController* combatController;
    NiPoint3 aimLocation;
    uint32_t target;
    uint32_t priority;
    uint32_t currentPriority;
    uint32_t ownerID;
    uint32_t flags;
    uint64_t updateTimer;
};

// Makes a copy of this controller and registers it with the same combat controller.
CombatAimController* CombatAimController::FUN_140ff0af0()
{
    CombatAimController* clone = new CombatAimController(*this);
    if (clone->combatController) {
        FUN_1408a00c0(clone->combatController, clone);
    }
    return clone;
}
}   // namespace f4m_140ff0af0

// @f4 0x140ff0bd0
namespace f4m_140ff0bd0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
class CombatController;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimer;
};

// src: PC_PDB_2019
class CombatAimControllerBase : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PC_PDB_2019
class CombatAimController : public CombatAimControllerBase
{
public:
    // src: PC_PDB_2019
    enum PRIORITY
    {
        PRIORITY_NONE = 0,
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    CombatController* pCombatController;    // 10
    NiPoint3 AimLocation;                   // 18
    ObjectRefHandle hTarget;                // 24
    PRIORITY ePriority;                     // 28
    PRIORITY eCurrentPriority;              // 2c
    uint32_t uiOwnerID;                     // 30
    CombatFlagsT<int> Flags;                // 34
    AITimer UpdateTimer;                    // 38
};

// src: PC_PDB_2019 0x140ff0bd0
void CombatAimController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AimLocation);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eCurrentPriority, 4, 4, 0);
    apSaveGameBuffer->Write(uiOwnerID);
    Flags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140ff0bd0

// @f4 0x140ff0d40
namespace f4m_140ff0d40 {
struct SaveStream;
struct Component;

void FUN_14108b4c0(Component* component, SaveStream* stream);
void FUN_140d06e20(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);
void FUN_140009f10(SaveStream* stream, void* destination);
void FUN_1408ab020(void* member, SaveStream* stream);
void FUN_140e8f110(void* member, SaveStream* stream);

struct Component
{
    void* vtable;
    void* unknown08;
    void* cleared10;
    uint8_t position[12];
    uint32_t unknown24;
    uint32_t value28;
    uint32_t value2c;
    uint32_t value30;
    uint32_t member34;
    uint32_t member38;

    void FUN_140ff0d40(SaveStream* stream);
};

// Reads the component's saved fields from the stream.
void Component::FUN_140ff0d40(SaveStream* stream)
{
    FUN_14108b4c0(this, stream);
    cleared10 = 0;
    FUN_140d06e20(stream, position, 12, 4);
    FUN_140009f10(stream, &unknown24);
    FUN_140d06e20(stream, &value28, 4, 4);
    FUN_140d06e20(stream, &value2c, 4, 4);
    FUN_140d06e20(stream, &value30, 4, 4);
    FUN_1408ab020(&member34, stream);
    FUN_140e8f110(&member38, stream);
}
}   // namespace f4m_140ff0d40

// @f4 0x140ff0df0
namespace f4m_140ff0df0 {
class CombatAimController;

// src: RTTI (slot 16 of CombatAimController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ff0df0(CombatAimController* object)
{
}
}   // namespace f4m_140ff0df0

// @f4 0x140ff0e00
namespace f4m_140ff0e00 {
extern uint32_t DAT_145ad7274;
extern const char DAT_142d59230[];
extern uint32_t DAT_145ad7270;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff0e00()
{
    if ((DAT_145ad7274 & 1) == 0) {
        DAT_145ad7274 |= 1;
        DAT_145ad7270 = FUN_14108a550(DAT_142d59230);
    }
    return DAT_145ad7270;
}
}   // namespace f4m_140ff0e00

// @f4 0x140ff0e40
namespace f4m_140ff0e40 {
// The derived class's vtable.  src: RTTI (??_7CombatTrackTargetAimController@@6B@)
extern "C" uint8_t DAT_142d59258[];

// Initialises the aim controller base.  src: reasoned name
extern "C" void FUN_140fef110(void* self, void* owner, int32_t mode);

// A combat aim controller that tracks a target: the value at 0x40 and the flag at 0x44.
// src: RTTI
struct CombatTrackTargetAimController {
    void* vtable;           // 0x00
    uint8_t pad008[0x38];   // 0x08
    float value;            // 0x40
    uint8_t enabled;        // 0x44
};

// Builds the tracking aim controller.  src: reasoned name
CombatTrackTargetAimController* FUN_140ff0e40(CombatTrackTargetAimController* self, void* owner,
                                              int32_t mode, float value, uint8_t enabled)
{
    FUN_140fef110(self, owner, mode);
    self->vtable = DAT_142d59258;
    self->value = value;
    self->enabled = enabled;
    return self;
}
}   // namespace f4m_140ff0e40
