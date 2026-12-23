// src/f4staging/f4blk_1405b0000_6_f4_mbsintrusiverefcounted-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"

// @f4 0x1405b6050
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1405b6050 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// TESNPC::Activate: activation of an actor whose base is this NPC.

template <class T> static inline T& At(const void* p, size_t offset) { return *(T*)((uint8_t*)p + offset); }
template <class F> static inline F& VFn(const void* obj, size_t slot) { return (*(F**)obj)[slot]; }

class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectREFR;
typedef TESObjectREFR Actor;
class PlayerCharacter;

class TESNPC : public TESBoundObject {
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);
};

static inline Actor* GetAsActor(TESObjectREFR* ref) {
    return At<uint8_t>(ref, 0x1a) == 0x41 ? (Actor*)ref : 0;
}
static inline bool Bit(uint32_t value, int bit) { return (bool)((value >> bit) & 1); }

struct ActorStateFlags {
    uint32_t nMoveMode : 14;
    uint32_t nFlyState : 3;
    uint32_t nLifeState : 4;
    uint32_t nKnockState : 4;
};

static inline uint32_t LifeState(const Actor* a) { return At<ActorStateFlags>(a, 0x130).nLifeState; }

template <uint32_t N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
    BSTSmallArrayHeapAllocator() : capacity(0), local(1) {}
    void* GetData() { return local ? (void*)buffer : heap; }
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(BSTSmallArrayHeapAllocator<16>* alloc);

struct RemoveItemData {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    TESBoundObject* object;
    int32_t count;
    int32_t kind;
    Actor* actor;
    void* extra0;
    void* extra1;

    RemoveItemData(TESBoundObject* a_object, int32_t a_count, int32_t a_kind, Actor* a_actor)
    {
        FUN_141b10d00(&base);
        object = a_object;
        count = a_count;
        kind = a_kind;
        actor = a_actor;
        extra0 = 0;
        extra1 = 0;
    }
    void PushZero() {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        uint32_t index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xffffffff) {
            uint32_t* slot = (uint32_t*)alloc.GetData() + index;
            if (slot) *slot = 0;
        }
    }
    ~RemoveItemData() {
        if (alloc.GetData()) {
            FUN_141b11be0(&alloc);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

struct ObjectInstance {
    void* object;
    TBO_InstanceData* instanceData;

    ~ObjectInstance() {
        TBO_InstanceData* p = instanceData;
        if (p && p->DecRef() == 0) {
            delete p;
        }
    }
};

class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();

    void* unk00;
    void* unk08;
    void* unk10;
    void* pCurrentTopicInfo;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct RefHandleObject {
    virtual ~RefHandleObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) DeleteThis();
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
    friend class TESNPC;
    static TESObjectREFR* pPlayerRefr;
public:
    virtual void unkV00();
    virtual void unkV01();
    virtual void unkV02();
    virtual void unkV03();
    virtual void unkV04();
    virtual void unkV05();
    virtual void unkV06();
    virtual void unkV07();
    virtual void unkV08();
    virtual void unkV09();
    virtual void unkV0a();
    virtual void unkV0b();
    virtual void unkV0c();
    virtual void unkV0d();
    virtual void unkV0e();
    virtual void unkV0f();
    virtual void unkV10();
    virtual void unkV11();
    virtual void unkV12();
    virtual void unkV13();
    virtual void unkV14();
    virtual void unkV15();
    virtual void unkV16();
    virtual void unkV17();
    virtual void unkV18();
    virtual void unkV19();
    virtual void unkV1a();
    virtual void unkV1b();
    virtual void unkV1c();
    virtual void unkV1d();
    virtual void unkV1e();
    virtual void unkV1f();
    virtual void unkV20();
    virtual void unkV21();
    virtual void unkV22();
    virtual void unkV23();
    virtual void unkV24();
    virtual void unkV25();
    virtual void unkV26();
    virtual void unkV27();
    virtual void unkV28();
    virtual void unkV29();
    virtual void unkV2a();
    virtual void unkV2b();
    virtual void unkV2c();
    virtual void unkV2d();
    virtual void unkV2e();
    virtual void unkV2f();
    virtual void unkV30();
    virtual void unkV31();
    virtual void unkV32();
    virtual void unkV33();
    virtual void unkV34();
    virtual void unkV35();
    virtual void unkV36();
    virtual void unkV37();
    virtual void unkV38();
    virtual void unkV39();
    virtual void unkV3a();
    virtual void unkV3b();
    virtual void unkV3c();
    virtual void unkV3d();
    virtual void unkV3e();
    virtual void unkV3f();
    virtual void unkV40();
    virtual void unkV41();
    virtual void unkV42();
    virtual void unkV43();
    virtual void unkV44();
    virtual void unkV45();
    virtual void unkV46();
    virtual void unkV47();
    virtual void unkV48();
    virtual void unkV49();
    virtual void unkV4a();
    virtual void unkV4b();
    virtual void unkV4c();
    virtual void unkV4d();
    virtual void unkV4e();
    virtual void unkV4f();
    virtual void unkV50();
    virtual void unkV51();
    virtual void unkV52();
    virtual void unkV53();
    virtual void unkV54();
    virtual void unkV55();
    virtual void unkV56();
    virtual void unkV57();
    virtual void unkV58();
    virtual void unkV59();
    virtual void unkV5a();
    virtual void unkV5b();
    virtual void unkV5c();
    virtual void unkV5d();
    virtual void unkV5e();
    virtual void unkV5f();
    virtual void unkV60();
    virtual void unkV61();
    virtual void unkV62();
    virtual void unkV63();
    virtual void unkV64();
    virtual void unkV65();
    virtual void unkV66();
    virtual void unkV67();
    virtual void unkV68();
    virtual void unkV69();
    virtual void unkV6a();
    virtual void unkV6b();
    virtual void unkV6c();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);

    ObjectRefHandle FUN_140d89690();
    void IncRefCount() { At<RefHandleObject>(this, 0x20).IncRefCount(); }
    void DecRefCount() { At<RefHandleObject>(this, 0x20).DecRefCount(); }
};

class PlayerCharacter : public TESObjectREFR {
};

struct HandleEntry {
    uint32_t uiFlags;
    uint32_t pad;
    RefHandleObject* pObj;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) {
        uint32_t bits = arHandle.iBits;
        if (!bits) {
            arOut = 0;
            return false;
        }
        uint32_t idx = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[idx];
        RefHandleObject* hobj = entry.pObj;
        T* ptr = hobj ? (T*)((uint8_t*)hobj - 0x20) : 0;
        arOut = ptr;
        if (!(entry.uiFlags & 0x4000000) || (entry.uiFlags & 0x3e00000) != age ||
            ((uint32_t)At<RefHandleObject>(arOut, 0x20).uiRefCount >> 11) != idx) {
            arOut = 0;
        }
        return (T*)arOut != 0;
    }
};

class AIProcess {
public:
    ObjectRefHandle FUN_140e77d60() const;
    ObjectRefHandle FUN_140e2a230() const;
    float FUN_140e3ce70() const;
    bool FUN_140e3a4d0(Actor* speaker, int a, int b, TESObjectREFR* c, void* d, bool e, bool f, bool g, bool h);
};

struct IdList {
    void* data;
    uint32_t size;
};

struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t type;
    uint8_t pad25[0x50 - 0x25];
    IdList idles;
    IdList* GetIdles() { return &idles; }
};

struct UILayout {
    uint8_t pad00[0x18];
    uint8_t menuEvents;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern void* DAT_1458d0ac0;
extern UILayout* DAT_1458d0898;
extern void* DAT_1458d0778;
extern void* DAT_1458ceb30;
extern const char* DAT_143731ea0;
extern const char DAT_142c4bb83[];
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142cbb420;
extern float DAT_14371c428;

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

bool FUN_1400243e0(Actor* actor);
bool FUN_140d96070(Actor* actor);
int FUN_140e44ad0(void* process);
TESPackage* FUN_140e2a710(void* process);
void FUN_140e451f0(void* process, Actor* a, Actor* b);
void FUN_140e48920(void* process, bool on);
bool FUN_140d828a0(Actor* actor);
float FUN_140d1dae0(void* p);
void FUN_140e291d0(void* process, float time, bool flag);
bool FUN_140d97220(Actor* actor);
bool FUN_14089df50(void* p, Actor* player);
void* FUN_14008b6a0(void* p);
void* FUN_14008b790(void* p, uint32_t* out);
void FUN_140087ed0(void* a, void* b, int c, void* d, bool e, bool f, bool g);
bool FUN_140717cc0(void* p);
bool FUN_140d1dac0(void* p);
void FUN_140da6e10(Actor* actor, void* p, bool flag);
void FUN_140e43b10(void* process, Actor* a, void* p);
void FUN_140e2b850(void* process, bool flag);
bool FUN_140d89d90(Actor* actor);
void FUN_141264f40(Actor* actor, int a, int b);
void FUN_14082f530(void* p, int a, void* b, int c);
void FUN_1405d12a0(void* p, void* q);
void* FUN_140da8e60(Actor* actor);
bool FUN_140d906e0(Actor* a, Actor* b, char c);
bool FUN_140e3b430(void* process, Actor* a, Actor* b, int c);
bool FUN_14071c7d0(void* p);
void FUN_1402f7b50(ObjectInstance* inst, TESBoundObject* object, void* data);
void FUN_140d83530(Actor* a, Actor* b, ObjectInstance* inst, int32_t count);
void FUN_140e2a800(void* process, Actor* actor, int kind);
bool FUN_140d73f50(Actor* actor);
bool FUN_140db9060(Actor* actor);
bool FUN_140d96510(Actor* actor);
bool FUN_140e701a0(void* process);
void* FUN_140da4320(Actor* actor);
void FUN_140ae1e90(const char* text, void* a, bool b, bool c);
void* FUN_140eb5ce0(Actor* player);
bool FUN_140d889d0(Actor* actor);
void* FUN_1407fa8e0(void* p, int a, int b, TESObjectREFR* c, TESObjectREFR* d, void* e, void* f, void* g);
void FUN_140e3b290(void* process, bool flag);
float FUN_140e398c0(void* process);
void* FUN_1403ee9f0(Actor* actor);
bool FUN_1402c21f0(void* p);
void* FUN_140622620(void* p);
void FUN_14058ed90(void* p, bool flag);
bool FUN_14061a310(void* a, DialogueItem* t, Actor* b, Actor* c, void* d, void* e, void* f);
bool FUN_140ca0bd0(void* t);
void FUN_140d7e0e0(Actor* actor, void* speaker, bool flag);
void FUN_140daa730(Actor* a, Actor* b, int c, float d);
bool FUN_140d86f00(Actor* actor, void* pos, void* p, float d);
void FUN_140dfd2e0(Actor* actor);
void FUN_140e13670(Actor* actor, int a);
void FUN_140e3ce90(void* process, float value);

static inline NiPointer<TESObjectREFR> ResolveHandle(const ObjectRefHandle& h) {
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, sp);
    return sp;
}

static inline bool IsPlayerTarget(Actor* target) {
    uint32_t id = At<uint32_t>((PlayerCharacter*)pPlayer, 0xd78);
    return target->FUN_140d89690().iBits == id;
}

static inline bool UsesFurniture(void* p) {
    void* inner = At<void*>(p, 0xb0);
    return inner ? FUN_1402c21f0(inner) : (bool)Bit(At<uint32_t>(p, 0xb8), 5);
}

static inline PlayerCharacter* GetPlayerSingleton() {
    return (PlayerCharacter*)pPlayer;
}

static inline float ActorGetTimer(Actor* a) {
    AIProcess* p = At<AIProcess*>(a, 0x300);
    return p->FUN_140e3ce70();
}

static inline int SelectGreetingTopic(TESObjectREFR* apItemActivated, void*& toPlayer, void*& fromPlayer) {
    int topic = 0x76;
    toPlayer = FUN_1407fa8e0(DAT_1458d0778, 7, topic, pPlayer, apItemActivated, 0, 0, 0);
    fromPlayer = FUN_1407fa8e0(DAT_1458d0778, 7, topic, apItemActivated, pPlayer, 0, 0, 0);
    if (!toPlayer ||
        (fromPlayer &&
         At<uint8_t>(At<void*>(At<void*>(fromPlayer, 0x20), 0x40), 0xf6) >
             At<uint8_t>(At<void*>(At<void*>(toPlayer, 0x20), 0x40), 0xf6)))
        topic = 0x58;
    return topic;
}

// src: PC_PDB_2019 0x1405b6050
bool TESNPC::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet,
                      int aicount) {
    Actor* activator = apActionRef ? GetAsActor(apActionRef) : 0;
    Actor* target = apItemActivated ? GetAsActor(apItemActivated) : 0;
    if (target && activator && At<void*>(activator, 0x300) && (FUN_1400243e0(activator) || FUN_140d96070(target)) &&
        !Bit(At<uint32_t>(target, 0x440), 3)) {

    AIProcess* process = At<AIProcess*>(target, 0x300);
    if (!process) return false;
    if (process->FUN_140e77d60().iBits != 0 && !VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) return false;
    if (At<uint32_t>(target, 0x378) == 0 && FUN_140e44ad0(process) != 0) return false;
    TESPackage* activatorPackage = FUN_140e2a710(At<void*>(activator, 0x300));
    TESPackage* targetPackage = FUN_140e2a710(process);
    if (activator == TESObjectREFR::pPlayerRefr && !VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) {
        FUN_140e451f0(At<void*>(activator, 0x300), activator, target);
        FUN_140e48920(process, true);
    }
    if (target == pPlayer && (At<uint8_t>((PlayerCharacter*)pPlayer, 0xdfc) & 8)) {
        if (Bit(At<uint32_t>(target, 0x2d0), 30) && FUN_140d828a0(target)) {
            FUN_140e291d0(process, FUN_140d1dae0(DAT_1458d0ac0) - DAT_142c48d60, true);
        }
        return false;
    }
    if (!VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) {
        if (LifeState(target) == 3) return false;
        if (Bit(At<uint32_t>(target, 0x2d0), 31)) return false;
        if (FUN_140d97220(target) && !Bit(At<uint32_t>(target, 0x43c), 1)) {
            void* owner = At<void*>(target, 0x328);
            if (!owner) return false;
            if (!FUN_14089df50(owner, pPlayer)) return false;
        }
    }

    void* furniture = FUN_14008b6a0(At<void*>(activator, 0x100));
    if (activator != pPlayer && furniture && At<uint8_t>(furniture, 0x24) == 0xf) {
        void* actExtra = At<void*>(activator, 0x100);
        uint32_t slot;
        FUN_140087ed0(actExtra, furniture, 4, FUN_14008b790(At<void*>(target, 0x100), &slot), true,
                      true, false);
        if (FUN_140717cc0(furniture)) FUN_140da6e10(activator, furniture, FUN_140d1dac0(DAT_1458d0ac0));
        FUN_140e43b10(At<void*>(target, 0x300), activator, furniture);
        VFn<void (*)(Actor*, uint32_t)>(target, 0xd)(target, 0x80000000);
    }
    if (activator != pPlayer && At<void*>(activator, 0x300)) FUN_140e2b850(At<void*>(activator, 0x300), true);

    if ((VFn<bool (*)(Actor*)>(target, 0xfe)(target) && LifeState(target) != 7 && !FUN_140d89d90(target)) ||
        (LifeState(target) == 7 && !Bit(At<uint32_t>(target, 0x43c), 9))) {
        if (activator == TESObjectREFR::pPlayerRefr) FUN_140e48920(process, false);
        return true;
    }

    void* sub = &At<uint8_t>(target, 0x128);
    uint32_t mood = VFn<uint32_t (*)(void*)>(sub, 0x24)(sub);
    if (activator == pPlayer && !(mood == 0 || mood == 3 || mood == 7)) return true;
    if (LifeState(target) == 4) return false;

    if (VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0) &&
        !(LifeState(target) == 7 && Bit(At<uint32_t>(target, 0x43c), 9))) {
        if (activator == pPlayer) {
            void* race = At<void*>(this, 0x1b8);
            if (race && At<void*>(race, 0x3c8)) FUN_14082f530(At<void*>(race, 0x3c8), 0, &At<uint8_t>(apItemActivated, 0xd0), 0);
            FUN_141264f40(target, 0, 0);
            FUN_1405d12a0(&DAT_1458d0898->menuEvents, &At<uint8_t>(this, 0x218));
        } else if (apObjecttoGet && !dynamic_cast<TESNPC*>(apObjecttoGet)) {
            RemoveItemData data(apObjecttoGet, aicount, 4, activator);
            data.PushZero();
            apItemActivated->RemoveItem(data);
        }
        return true;
    }

    void* base = FUN_140da8e60(activator);
    if (At<ActorStateFlags>(target, 0x130).nLifeState != 6 &&
        At<ActorStateFlags>(target, 0x130).nLifeState != 7 &&
        !Bit(At<uint32_t>(target, 0x2d0), 31)) {
        if (activator != pPlayer && FUN_140d906e0(activator, target, (char)0xff)) {
            if (FUN_140e3b430(At<void*>(activator, 0x300), activator, target, 0)) return true;
        } else if (!Bit(At<uint32_t>(target, 0x2d0), 30) && FUN_140d906e0(target, activator, (char)0xff) &&
                   !FUN_1400243e0(activator) && FUN_140e3b430(At<void*>(target, 0x300), target, activator, 0)) {
            return true;
        }
    }

    if (activator != TESObjectREFR::pPlayerRefr &&
        !(target == TESObjectREFR::pPlayerRefr && base &&
          (FUN_14071c7d0(base) || At<uint8_t>(base, 0x24) == 0 || At<uint8_t>(base, 0x24) == 9))) {
        if (apObjecttoGet && !dynamic_cast<TESNPC*>(apObjecttoGet)) {
            RemoveItemData data(apObjecttoGet, aicount, 1, activator);
            data.PushZero();
            target->RemoveItem(data);
            ObjectInstance objInstance;
            FUN_1402f7b50(&objInstance, apObjecttoGet, 0);
            FUN_140d83530(activator, target, &objInstance, aicount);
        } else if (base && At<uint8_t>(base, 0x24) == 2) {
            FUN_140e2a800(At<void*>(activator, 0x300), activator, 2);
        }
        return true;
    }

    if (activator == pPlayer && FUN_1400243e0(pPlayer) && !Bit(At<uint32_t>(target, 0x2d0), 26) &&
        !FUN_140d73f50(target) && !Bit(At<uint32_t>(target, 0x43c), 1)) {
        if (!FUN_140db9060(target)) return true;
        if (FUN_140d96510(target) || (!FUN_140d89d90(target) && FUN_140e701a0(At<void*>(target, 0x300)))) {
            void* name = &At<uint8_t>(FUN_140da4320(target), 0x120);
            const char* text = VFn<const char* (*)(void*)>(name, 8)(name);
            char strTemp[0x104];
            FormatTextBuffer(strTemp, 0x104, "%s%s", text ? text : DAT_142c4bb83, DAT_143731ea0);
            FUN_140ae1e90(strTemp, 0, true, true);
            return false;
        }
        FUN_141264f40(target, 2, 0);
        return true;
    }

    if (FUN_140d89d90(target)) return true;
    if (FUN_140eb5ce0(pPlayer) == target) return true;
    if (!FUN_140d889d0(target)) return true;

    void* toPlayer;
    void* fromPlayer;
    int topic = SelectGreetingTopic(apItemActivated, toPlayer, fromPlayer);

    bool bGreeted = false;
    if (!toPlayer) {
        if (apActionRef == TESObjectREFR::pPlayerRefr &&
            (!VFn<bool (*)(Actor*)>(target, 0x4e)(target) || VFn<void* (*)(Actor*)>(target, 0x5c)(target))) {
            if (!(ActorGetTimer(pPlayer) > 0.0f) || IsPlayerTarget(target)) {
                bGreeted = true;
            } else {
                PlayerCharacter* p = GetPlayerSingleton();
                AIProcess* proc = At<AIProcess*>(p, 0x300);
                if (proc->FUN_140e3a4d0(p, 7, topic, target, 0, false, false, false, false))
                    bGreeted = true;
            }
        }
    } else {
        bGreeted = true;
    }

    if (!bGreeted) {
        if (activator == pPlayer) {
            FUN_140e3b290(At<void*>(target, 0x300), true);
            if (!(FUN_140e398c0(At<void*>(target, 0x300)) > 0.0f)) {
                toPlayer = FUN_1403ee9f0(target);
                if (toPlayer && VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer) &&
                    UsesFurniture(VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer)) &&
                    FUN_140622620(toPlayer) &&
                    FUN_140622620(toPlayer) != VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer))
                    FUN_14058ed90(VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer), true);
            }
            DialogueItem greetDialogue;
            bool started = false;
            if (toPlayer && activator == pPlayer)
                started = FUN_14061a310(At<void*>(toPlayer, 0x20), &greetDialogue, target, pPlayer, toPlayer, 0, 0);
            FUN_140e3b290(At<void*>(target, 0x300), false);
            if (started && greetDialogue.FirstResponse() && FUN_140ca0bd0(&greetDialogue)) {
                if (target == pPlayer) {
                    FUN_140d7e0e0(activator, greetDialogue.pCurrentTopicInfo, true);
                } else {
                    FUN_140daa730(target, pPlayer, 0, DAT_142c4b1f0);
                    FUN_140d7e0e0(target, greetDialogue.pCurrentTopicInfo, true);
                }
            } else if (activator == pPlayer) {
                if (!FUN_140d86f00(target, &At<uint8_t>(target, 0xd0), At<void*>(target, 0xb8), DAT_142cbb420)) {
                    FUN_140dfd2e0(activator);
                    FUN_140dfd2e0(target);
                    NiPointer<TESObjectREFR> sptarget = ResolveHandle(At<AIProcess*>(target, 0x300)->FUN_140e2a230());
                    if (sptarget == pPlayer && targetPackage && targetPackage->type == 0) {
                        if (targetPackage->GetIdles() && targetPackage->GetIdles()->size == 0)
                            FUN_140e2a800(process, activator, 2);
                        else
                            FUN_140e2a800(process, target, 1);
                    }
                    FUN_140e13670(target, 0);
                    FUN_140d7e0e0(target, 0, true);
                }
            } else {
                FUN_140dfd2e0(activator);
                FUN_140dfd2e0(target);
                if (activatorPackage->GetIdles() && activatorPackage->GetIdles()->size == 0)
                    FUN_140e2a800(At<void*>(activator, 0x300), activator, 2);
                else
                    FUN_140e2a800(At<void*>(activator, 0x300), activator, 1);
                VFn<void (*)(Actor*, bool, bool, int)>(activator, 0x52)(activator, true, true, 0);
                FUN_140e13670(target, 0);
            }
        }
    } else {
        if (topic != 0x76 && IsPlayerTarget(target) && ActorGetTimer(pPlayer) > 0.0f) {
            FUN_140daa730(target, pPlayer, 0, DAT_142c4b1f0);
            FUN_140d7e0e0(target, fromPlayer, true);
        } else {
            VFn<void (*)(Actor*, int)>(target, 0x61)(target, 0);
            VFn<void (*)(Actor*, int)>(pPlayer, 0x61)(pPlayer, 0);
            PlayerCharacter* p = GetPlayerSingleton();
            AIProcess* proc = At<AIProcess*>(p, 0x300);
            if (!proc->FUN_140e3a4d0(p, 7, topic, apItemActivated, 0, false, false, false, false)) {
                FUN_140daa730(target, pPlayer, 0, DAT_142c4b1f0);
                FUN_140d7e0e0(target, fromPlayer, true);
            } else {
                At<uint8_t>((PlayerCharacter*)pPlayer, 0xe00) |= 0x40;
                At<uint32_t>((PlayerCharacter*)pPlayer, 0xd78) = target->FUN_140d89690().iBits;
            }
            FUN_140e3ce90(At<void*>((PlayerCharacter*)pPlayer, 0x300), DAT_14371c428);
            At<uint8_t>(DAT_1458ceb30, 0x56) = 1;
        }
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1405b6050
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
