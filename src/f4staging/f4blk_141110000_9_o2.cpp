// src/f4staging/f4blk_141110000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1411191c0
namespace f4m_1411191c0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned __int64 u10;
};

void FUN_140e8f060(void*);
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_1411191c0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e8f060(&apThis->k8);
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u10);
}
}   // namespace f4m_1411191c0

// @f4 0x141119200
namespace f4m_141119200 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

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
    NiPointer() : m_pObject(0) {}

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

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextFlankingMovement)
class CombatBehaviorContextFlankingMovement;

// The action base of a behavior with a flanking-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Stalks the target.  src: PC_PDB_2019 CombatBehaviorStalk
class CombatBehaviorStalk : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    AITimer StalkTimer;
    NiPointer<CombatTrackTargetAimController> spAimController;
};

// Reads the stalk timer, the path and the aim controller from a save game.  src: PC_PDB_2019 0x141119200
void CombatBehaviorStalk::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    StalkTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_141119200

// @f4 0x141119690
namespace f4m_141119690 {
struct ScrapStack;

__declspec(thread) extern ScrapStack* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack* stack, bool flag);
void FUN_1410c7be0(ScrapStack* stack);

class UnknownObject_141119690
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t type;   // 14
    bool IsRanged() const { return type >= 1 && type <= 4; }
};

struct UnknownHolder_141119690
{
    UnknownObject_141119690* object;   // 00
};

bool FUN_1410bf000(UnknownHolder_141119690* holder);

void FUN_141119690(UnknownHolder_141119690* holder)
{
    holder->object->Unk05();
    if (holder->object->type == 6)
    {
        ScrapStack* stack = DAT_146a8c8f0;
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else if (!holder->object->IsRanged() || FUN_1410bf000(holder))
    {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_141119690

// @f4 0x141119730
namespace f4m_141119730 {
extern "C" void FUN_14108bbf0(void* self, void* value);

extern "C" void FUN_141119730(void* self, void* out)
{
    void* first = *reinterpret_cast<void**>(self);
    FUN_14108bbf0(out, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    FUN_14108bbf0(out, second);
}
}   // namespace f4m_141119730

// @f4 0x141119770
namespace f4m_141119770 {
// Points both slots of the holder at the object the callee resolves from the source, keeping each
// slot's reference count in step with the pointer it holds.

struct RefCountedObject {
    virtual void slot0();
    virtual void Destroy();
    unsigned int refCount;                 // 0x8
};

struct RefHolder {
    RefCountedObject* first;               // 0x0
    RefCountedObject* second;              // 0x8
};

RefCountedObject* FUN_14108b190(void* source);

void FUN_141119770(RefHolder* holder, void* source)
{
    RefCountedObject* object = FUN_14108b190(source);
    RefCountedObject* previous = holder->first;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->first = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
    object = FUN_14108b190(source);
    previous = holder->second;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->second = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
}
}   // namespace f4m_141119770

// @f4 0x141119d30
namespace f4m_141119d30 {
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The object CombatPath virtual slot 17 returns (the CombatPathT overrides return their pointer at +0x80).
class CombatPathRequestData {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    uint32_t uiUnknown30;
    uint32_t uiUnknown34;
    uint16_t usUnknown38;
    uint8_t ucUnknown3A;
    uint8_t ucFlags;            // +0x3b
    uint32_t uiUnknown3C;
    float fUnknown40;           // +0x40
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class NiPoint3;

class CombatPath : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void VirtualSlot08();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void VirtualSlot16();
    virtual CombatPathRequestData* VirtualSlot17();

    bool IsStateActive() const { return uiState >= 1 && uiState <= 4; }

    void Restart();

    uint32_t uiUnknown10;
    uint32_t uiState;           // +0x14
};

class CombatDisableAimController : public NiRefObject {
};

class CombatFlankingSearchData : public NiRefObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    uint32_t uiSide;            // +0x58, toggled between 0 and 1
};

class CombatBehaviorThread {
public:
    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimer {
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - fStartTime; }
    bool IsExpired() const { return GetElapsedTime() >= fDuration; }
    void Start(float afDuration) {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }

    float fStartTime;
    float fDuration;
};

namespace BSRandom {
    float Float0To1();
}

extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance;
extern SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance;

class CombatBehavior {
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorAction : public CombatBehavior {
};

class CombatBehaviorContextFlankingMovement {
public:
    bool CheckShouldDistract() const;
};

template <class Context, class Base>
class CombatBehaviorContextChild : public Base {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {
};

class CombatBehaviorDistract : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Update();

    NiPointer<CombatPath> spPath;                             // +0x00
    NiPointer<CombatDisableAimController> spAimController;    // +0x08
    NiPointer<CombatFlankingSearchData> spSearchData;         // +0x10
    AITimer UpdateTimer;                                      // +0x18
};

// src: PC_PDB_2019 0x141119d30
void CombatBehaviorDistract::Update()
{
    spPath->Update();
    if (!spPath->IsStateActive() || CheckTargetChanged()) {
        DAT_146a8c8f0->Ascend();
        return;
    }
    float fpathDistance = 0.0f;
    if (spPath->uiState == 2) {
        if (UpdateTimer.GetElapsedTime() >= fCombatFlankingDistractUpdateTimeMax.uValue.f
            || (UpdateTimer.IsExpired() && spPath->GetPathDistance(fpathDistance) && !(fpathDistance >= fCombatFlankingDistractUpdateDistance.uValue.f))) {
            if (!GetContext()->CheckShouldDistract()) {
                DAT_146a8c8f0->Ascend();
                return;
            }
            spPath->Restart();
            UpdateTimer.Start(fCombatFlankingDistractUpdateTime.uValue.f);
            const float fChance = fCombatFlankingDistractSwitchDirectionChance.uValue.f;
            if (!(BSRandom::Float0To1() > fChance)) {
                spSearchData->uiSide = !spSearchData->uiSide;
                CombatPathRequestData* pRequest = spPath->VirtualSlot17();
                pRequest->ucFlags &= ~3;
                pRequest->fUnknown40 = FLT_MAX;
            }
        }
    }
}
}   // namespace f4m_141119d30

// @f4 0x141119e70
namespace f4m_141119e70 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_141119e70(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u8);
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_140e8f060(&apThis->k18, auiArg1);
}
}   // namespace f4m_141119e70

// @f4 0x141119ec0
namespace f4m_141119ec0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_141119ec0 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_141119ec0* FUN_14108b190(void* src) throw();
extern void FUN_140e8f110(void* dst, void* src) throw();

struct Holder_141119ec0 {
    RefObj_141119ec0* a;
    RefObj_141119ec0* b;
    RefObj_141119ec0* c;
    char rest[1];
    void FUN_141119ec0(void* src, void* extra);
};

void Holder_141119ec0::FUN_141119ec0(void* src, void* extra)
{
    RefObj_141119ec0* n = FUN_14108b190(src);
    RefObj_141119ec0* old = a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(src);
    old = b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(src);
    old = c;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        c = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    FUN_140e8f110(rest, src);
}
}   // namespace f4m_141119ec0

// @f4 0x141119fd0
namespace f4m_141119fd0 {
struct Node_141119fd0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141119fd0* a_node, Node_141119fd0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141119fd0
{
    Node_141119fd0* node;
};

uint32_t FUN_141119fd0(NodeRef_141119fd0* a_this, Node_141119fd0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141119fd0
