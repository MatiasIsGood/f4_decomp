// src/f4staging/f4blk_140d80000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "IMovementState.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <emmintrin.h>

// @f4 0x140d86930
namespace f4m_140d86930 {
struct ResponseKey
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
};

struct Process
{
    Process* QChild() const { return *(Process* const*)((const char*)this + 0x58); }
};

extern "C" float FUN_140d866a0(void*);
float FUN_140db0da0(__int64);
float FUN_140e72980(__int64, __int64);

float FUN_140d86930(__int64 self, bool abEyeLevel)
{
    if (abEyeLevel)
    {
        ResponseKey key;
        key.a = 1;
        key.b = 0;
        key.c = 0;
        float eye;
        Process* proc = *(Process**)((uint8_t*)self + 0x300);
        Process* child = proc ? proc->QChild() : NULL;
        if (child != 0)
        {
            uint32_t flags = *(uint32_t*)((uint8_t*)child + 0x2c);
            uint32_t shifted = flags >> 9;
            uint8_t inv = (uint8_t)(~(uint8_t)shifted);
            if ((uint8_t)(inv & 1) == 0)
            {
                eye = *(float*)((uint8_t*)child + 0x14);
                goto haveEye;
            }
        }
        eye = FUN_140db0da0(self);
    haveEye:
        float height = FUN_140d866a0((void*)self);
        __int64 combat = *(__int64*)((uint8_t*)self + 0x300);
        float diff = height - eye;
        float value = 0.0f;
        if (combat != 0)
            value = FUN_140e72980(combat, (__int64)&key);
        if (value == 0.0f)
            value = FUN_140d866a0((void*)self);
        return value - diff;
    }
    ResponseKey key2;
    key2.a = 1;
    key2.b = 0;
    key2.c = 0;
    float value = 0.0f;
    __int64 sneak = *(__int64*)((uint8_t*)self + 0x300);
    if (sneak != 0)
        value = FUN_140e72980(sneak, (__int64)&key2);
    if (value == 0.0f)
        value = FUN_140d866a0((void*)self);
    return value;
}
}   // namespace f4m_140d86930

// @f4 0x140d86a10
namespace f4m_140d86a10 {
// addr: 0x140d86a10
// src: PC_PDB_2019 0x140d86a10
// src: public symbol name, PC_PDB_2019 0x140d86a10

// The key the response table is searched with.
struct ResponseKey_140d86a10
{
    unsigned char m_stance;  // 0x00
    unsigned char m_field1;  // 0x01
    unsigned char m_field2;  // 0x02
};

struct ResponseTableHolder;

// A scene node of the actor's skeleton; only the world height at 0xa8 is read here.
class NiNode_140d86a10
{
public:
    unsigned char Reserved[0xa8]; // 0x00
    float m_unkA8;                // 0xa8
};

NiNode_140d86a10* FUN_140e78520(void* pProcess);
float ReadOptionalFloatAt8Offset3A0(const float* const* pProcess);
float FUN_140e72980(ResponseTableHolder* pHolder, const ResponseKey_140d86a10* pKey);

// The animation state object embedded at 0x48 in the actor. It answers identifier queries and
// hands the answer back through a flag.
class ActorAnimationState_140d86a10
{
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void QueryFlag(int id, bool& result) const; // 0x88
};

// Asks the animation state one identifier query and returns its flag.
inline bool QueryAnimationFlag(const ActorAnimationState_140d86a10& animation, int id)
{
    bool result = false;
    animation.QueryFlag(id, result);
    return result;
}

// The reference part of the actor, up to the state sub-object.
class ActorBase_140d86a10
{
public:
    virtual ~ActorBase_140d86a10();
    unsigned char Reserved08[0x40];   // 0x08
    ActorAnimationState_140d86a10 m_animation;  // 0x48
    unsigned char Reserved50[0x88];   // 0x50
    float m_unkD8;                    // 0xd8
    unsigned char ReservedDC[0x4c];   // 0xdc
};

// The actor's state sub-object (at 0x128 in the actor) with its packed state word.
class ActorState_140d86a10
{
public:
    virtual ~ActorState_140d86a10();
    unsigned int m_moveFlags;   // 0x08
    unsigned int m_stateFlags;  // 0x0c

    int GetSitSleepState() const { return (int)((m_stateFlags >> 14) & 0xf); }
    int GetKnockState() const { return (int)((m_stateFlags >> 11) & 7); }
    bool IsSitSleep() const { return GetSitSleepState() == 6 || GetSitSleepState() == 8; }
};

class Actor : public ActorBase_140d86a10, public ActorState_140d86a10
{
public:
    unsigned char Reserved138[0x1c8];   // 0x138
    ResponseTableHolder* pCurrentProcess; // 0x300

    float GetHeight() const; // 0x140d866a0
    float GetCurrentHeight() const;
};

// The height the actor currently occupies: the response table's value for the current stance,
// or the plain height when the table has none, raised to the node height when that is larger.
float Actor::GetCurrentHeight() const
{
    NiNode_140d86a10* pTorso = pCurrentProcess ? FUN_140e78520(pCurrentProcess) : NULL;
    float height = pTorso ? ReadOptionalFloatAt8Offset3A0((const float* const*)pCurrentProcess) + (pTorso->m_unkA8 - m_unkD8) : 0.0f;

    int stance = GetKnockState();
    int bState = IsSitSleep();
    bool bQuery = (stance >= 2 && stance <= 5) ? QueryAnimationFlag(m_animation, 0x22) : false;

    ResponseKey_140d86a10 key;
    key.m_stance = (unsigned char)stance;
    key.m_field1 = (unsigned char)bState;
    key.m_field2 = bQuery;
    float value = pCurrentProcess ? FUN_140e72980(pCurrentProcess, &key) : 0.0f;
    if (value == 0.0f)
        value = GetHeight();

    if (value > height)
        return value;
    return height;
}
}   // namespace f4m_140d86a10

// @f4 0x140d86b20
namespace f4m_140d86b20 {
class CachedValues {
public:
    char pad00[0x14];
    float fCachedEyeLevel;
    char pad18[0x2c - 0x18];
    unsigned int iFlags;
    bool QEyeLevelStale() const { return !((iFlags >> 9) & 1); }
};

class AIProcess {
public:
    CachedValues* QCachedValues() const { return pCachedValues; }
    char pad00[0x58];
    CachedValues* pCachedValues;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    // vtable slot 17 (+0x88): called on IAnimationGraphManagerHolder subobject (+0x48) with (0x22, bool&)
    virtual bool GetGraphVariableImpl(unsigned int auiAnimGraphVarID, bool& arOut) const;
};

class ActorStance {
public:
    unsigned char eStance;
    unsigned char eSubStance;
    bool bMirrored;
    ActorStance(unsigned int aStance, unsigned int aSubStance, bool abMirrored)
        : eStance(static_cast<unsigned char>(aStance)),
          eSubStance(static_cast<unsigned char>(aSubStance)),
          bMirrored(abMirrored)
    {
    }
};

class ActorState : public IMovementState {
public:
    unsigned int nMoveBits;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;

    bool IsAiming() const { return nGunState == 6 || nGunState == 8; }
    unsigned int GetStance() const { return nStance; }
};

class TESObjectREFRBases : public TESForm {
public:
    char pad20[0x48 - sizeof(TESForm)];
};

class TESObjectREFR : public TESObjectREFRBases, public IAnimationGraphManagerHolder {
public:
    char pad50[0x128 - 0x50];
};

extern float FUN_140e72980(const AIProcess* apProcess, const ActorStance& arStance);

class Actor : public TESObjectREFR, public ActorState {
public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;

    virtual float GetCurrentEyeLevel() const;
    float CalculateCachedEyeLevel() const;
    float GetHeight() const;

    bool GetGraphBool(unsigned int auiAnimGraphVarID) const
    {
        bool bValue = false;
        GetGraphVariableImpl(auiAnimGraphVarID, bValue);
        return bValue;
    }

    ActorStance GetFullStance() const
    {
        unsigned int uiStance = GetStance();
        unsigned int uiAim = IsAiming();
        bool bMirrored = (uiStance - 2 <= 3u) ? GetGraphBool(0x22) : false;
        return ActorStance(uiStance, uiAim, bMirrored);
    }

    float GetStanceHeight(const ActorStance& arStance) const
    {
        if (pCurrentProcess) {
            float fHeight = FUN_140e72980(pCurrentProcess, arStance);
            if (fHeight != 0.0f)
                return fHeight;
        }
        return GetHeight();
    }

    float GetCachedEyeLevel() const
    {
        CachedValues* pCachedValues = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
        if (pCachedValues && !pCachedValues->QEyeLevelStale())
            return pCachedValues->fCachedEyeLevel;
        return CalculateCachedEyeLevel();
    }

    float GetStanceEyeLevel(const ActorStance& arStance) const
    {
        float fEyeLevel = GetCachedEyeLevel();
        float fDelta = GetHeight() - fEyeLevel;
        return GetStanceHeight(arStance) - fDelta;
    }
};

// src: PC_PDB_2019 0x140d86b20
float Actor::GetCurrentEyeLevel() const
{
    return GetStanceEyeLevel(GetFullStance());
}
}   // namespace f4m_140d86b20

// @f4 0x140d86c30
namespace f4m_140d86c30 {
struct ResponseTableHolder;

float FUN_140e72980(ResponseTableHolder* holder);
void FUN_140d866a0(void* actor);

struct CombatActor_140d86c30
{
    uint8_t unk000[0x300];
    ResponseTableHolder* responseTable;
};

void FUN_140d86c30(CombatActor_140d86c30* actor)
{
    if (actor->responseTable != 0)
    {
        if (FUN_140e72980(actor->responseTable) != 0.0f)
            return;
    }
    FUN_140d866a0(actor);
}
}   // namespace f4m_140d86c30

// @f4 0x140d86c70
namespace f4m_140d86c70 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with 24 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacity;
    union {
        void* data;
        float local[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140d86c70Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<float, 6>.  src: PC_PDB_2019 0x140d86c70 (parameter type)
struct Unknown140d86c70Heights {
    float* Data()
    {
        float* items;
        if (allocator.capacity & 0x80000000) {
            items = allocator.local;
        } else {
            items = static_cast<float*>(allocator.data);
        }
        return items;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(float value)
    {
        Unknown140d86c70Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(float));
        functor.vtable = DAT_142c496c8;
        new (&Data()[index]) float(value);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;
};

struct ResponseTableHolder;

// The key of a combat response: its type split in two bytes and a third byte.
struct ResponseKey {
    explicit ResponseKey(uint32_t type) : typeLow(static_cast<uint8_t>(type)), typeHigh(static_cast<uint8_t>(type >> 8)), unk02(0) {}

    uint8_t typeLow;
    uint8_t typeHigh;
    uint8_t unk02;
};

float GetCombatResponseValue(ResponseTableHolder* apHolder, const ResponseKey* apKey);

// A BSTArray of event sinks.
struct Unknown140d86c70SinkArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
struct Unknown140d86c70EventSource {
    BSSpinLock lock;
    Unknown140d86c70SinkArray sinks;
    Unknown140d86c70SinkArray pendingRegisters;
    Unknown140d86c70SinkArray pendingUnregisters;
    int8_t notifying;
};

// The reference part of an actor (272 bytes).  src: PC_PDB_2019 (TESObjectREFR size)
struct Unknown140d86c70Reference {
    void* vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

// The magic target part of an actor.  src: PC_PDB_2019 (MagicTarget, 24 bytes)
struct Unknown140d86c70MagicTarget {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

// The actor state part of an actor.  src: PC_PDB_2019 (ActorState, 16 bytes)
struct Unknown140d86c70ActorState {
    void* vtable;
    uint32_t uiFlags1;
    uint32_t uiFlags2;
};

class AIProcess;

// A character.  src: PC_PDB_2019 (Actor layout)
class Actor {
public:
    float GetHeight() const;
    void FUN_140d86c70(Unknown140d86c70Heights& arHeightArray) const;

    Unknown140d86c70Reference reference;
    Unknown140d86c70MagicTarget magicTarget;
    Unknown140d86c70ActorState actorState;
    void* movementDataChangedSink;
    void* transformDeltaSink;
    void* subGraphActivationSink;
    void* characterMoveFinishSink;
    void* nonSupportContactSink;
    void* characterStateChangeSink;
    void* postAnimationChannelUpdateFunctor;
    Unknown140d86c70EventSource movementMessageUpdateRequests;
    Unknown140d86c70EventSource perkValueChanged;
    Unknown140d86c70EventSource perkEntryUpdated;
    Unknown140d86c70EventSource actorCPM;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    void* pEditorLocForm;
    void* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Fills the array with the actor's height in each of the six stances: the combat response value of the stance, or
// the actor's height when there is none.  src: PC_PDB_2019 0x140d86c70
void Actor::FUN_140d86c70(Unknown140d86c70Heights& arHeightArray) const
{
    arHeightArray.Clear();
    for (uint32_t i = 0; i < 6; ++i) {
        ResponseKey key(i);
        float height = 0.0f;
        if (pCurrentProcess) {
            height = GetCombatResponseValue(reinterpret_cast<ResponseTableHolder*>(pCurrentProcess), &key);
        }
        if (height == 0.0f) {
            height = GetHeight();
        }
        arHeightArray.Add(height);
    }
}
}   // namespace f4m_140d86c70

// @f4 0x140d86da0
namespace f4m_140d86da0 {
struct Process {
    Process* QInner() const { return *(Process* const*)((const char*)this + 0x58); }
};

float FUN_140d866a0(__int64);
float FUN_140db0da0(__int64, __int64, __int64);
float FUN_140e72980(__int64, __int64);

float FUN_140d86da0(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    float v1011;
    float v1019;
    __int64 v1025;
    float v1033;
    __int64 v1039;
    float v1040;
    float v1041;
    __int64 v1042;
    float v1050;
    float v1056;
    __int64 v1057;
    float v1072;
    unsigned char t3;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 768));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1005 = (__int64)(v1005 != (__int64)0 ? ((Process*)v1005)->QInner() : NULL);
    if (v1005 != (__int64)0) {
        v1008 = (unsigned int)(*(int*)((char*)(v1005) + 44));
        v1009 = (unsigned int)(v1008 >> (unsigned char)9);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t3 = (unsigned char)(v1010 & (unsigned char)1);
        if (t3 == (unsigned char)0) {
            v1011 = (float)(*(float*)((char*)(v1005) + 20));
            goto L140d86dec;
        }
    }
    v1019 = (float)FUN_140db0da0((__int64)((__int64)(a0)), (__int64)((__int64)(a1)), (__int64)(v1005));
    v1011 = (float)(v1019);
    L140d86dec:;
    v1025 = (__int64)(v1007);
    v1033 = (float)FUN_140d866a0((__int64)(v1025));
    v1039 = (__int64)(*(__int64*)((char*)(v1007) + 768));
    v1040 = (float)(v1033);
    v1041 = (float)(v1040 - v1011);
    if (v1039 != (__int64)0) {
        v1042 = (__int64)(v1006);
        v1050 = (float)FUN_140e72980((__int64)(v1039), (__int64)(v1042));
        v1056 = (float)((float)0);
        if (v1050 != v1056) goto L140d86e1f;
    }
    v1057 = (__int64)(v1007);
    v1050 = (float)FUN_140d866a0((__int64)(v1057));
    L140d86e1f:;
    v1072 = (float)(v1050 - v1041);
    return (float)(v1072);
}
}   // namespace f4m_140d86da0

// @f4 0x140d86e40
namespace f4m_140d86e40 {
extern "C" float FUN_140e04dd0(void* self, int a, void* key);
extern "C" float FUN_140e72980(void* holder, void* key);
extern "C" float FUN_140d866a0(void* self);
extern "C" float DAT_14371c620;

struct Cls_140d86e40 {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" float FUN_140d86e40(Cls_140d86e40* self, void* key)
{
    float result = FUN_140e04dd0(self, 2, key);
    if (!(result > 0.0f)) {
        void* holder = self->unk300;
        if (holder != nullptr) {
            result = FUN_140e72980(holder, key);
            if (result == 0.0f) {
                result = FUN_140d866a0(self);
            }
        } else {
            result = FUN_140d866a0(self);
        }
        result = result * DAT_14371c620;
    }
    return result;
}
}   // namespace f4m_140d86e40

// @f4 0x140d86f30
namespace f4m_140d86f30 {
struct Range {
    uint8_t pad0[0x8];
    float threshold;
};

extern "C" float FUN_140410b80();
extern "C" void FUN_1403b4d90(void*, void*, float*);
extern "C" float FUN_140d866a0(void*);

extern "C" float FUN_140d86f30(void* self, Range* range, void* actor)
{
    float value = 0.0f;
    if (actor != nullptr)
    {
        FUN_1403b4d90(actor, range, &value);
    }
    else
    {
        value = FUN_140410b80();
    }
    if (value > range->threshold)
    {
        float span = FUN_140d866a0(self);
        if (span == 0.0f)
        {
            return 0.0f;
        }
        return (value - range->threshold) / span;
    }
    return 0.0f;
}
}   // namespace f4m_140d86f30
