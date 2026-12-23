#define HK_MASKTOCMP_F DAT_142d3f0a0   // this unit's float mask table
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiMatrix3.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <DirectXMath.h>

class Actor;
class TESObjectREFR;
class NiAVObject;
class bhkCharacterController;

template<class T> inline T& Member(void* owner, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(owner) + offset);
}
class AIProcess {
public:
    void SetKillQueued(bool queued);
    bhkCharacterController* GetCharController();
    unsigned GetProcessLevel() const { return Member<unsigned char>(const_cast<AIProcess*>(this), 0xdf); }
};
inline bool HasBit(unsigned flags, unsigned mask) {
    return (flags & mask) != 0;
}

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() {
        if (!((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};

struct Counted {
    virtual ~Counted();
    volatile long count;
    static void Release(Counted* object) {
        if (object && !_InterlockedDecrement(&object->count))
            delete object;
    }
};

class CountedOwner {
public:
    CountedOwner() : pointer(0) {}
    ~CountedOwner() { Counted::Release(pointer); }
    operator Counted*() const { return pointer; }
    Counted** Receive() { return &pointer; }

private:
    CountedOwner(const CountedOwner&);
    CountedOwner& operator=(const CountedOwner&);
    Counted* pointer;
};

struct IAnimationGraphManagerHolder {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual bool GetAnimationGraphManagerImpl(Counted**);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual bool GetGraphVariableBool(unsigned, bool*);
};

struct IKeywordFormBase {
    virtual void vf00();
    virtual bool HasKeyword(void*, bool);
};

struct ActorValueOwner {
    virtual void vf00();
    virtual float GetValue(void*);
    virtual void vf10();
    virtual float GetPermanentValue(void*);
    virtual void vf20();
    virtual void vf28();
    virtual void ModValue(unsigned, void*, float);
};

struct ActorState {
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100();
    virtual void SetMode(unsigned);
    virtual void vf110(); virtual void vf118();
    virtual unsigned ReadState();
    unsigned int uiStateFlags1;
    unsigned int uiStateFlags2;
};

struct ActionObject {
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170();
    virtual void Stop();
};

class CFilter {
public:
    CFilter() : flags(0) {}
    union {
        unsigned flags;
        struct { unsigned short layerAndFlags; unsigned short group; };
    };
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0();
    virtual void GetLinearVelocityImpl(hkVector4f& velocity);
    virtual void vf1d0(); virtual void vf1d8(); virtual void vf1e0(); virtual void vf1e8();
    virtual void vf1f0(); virtual void vf1f8(); virtual void vf200(); virtual void vf208();
    virtual void vf210(); virtual void vf218(); virtual void vf220(); virtual void vf228();
    virtual void vf230(); virtual void vf238(); virtual void vf240(); virtual void vf248();
    virtual void SetPosition(void*, bool);
};

class Actor {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060();
    virtual void MarkChanged(unsigned);
    virtual void vf070(); virtual void vf078(); virtual void vf080(); virtual void vf088();
    virtual void vf090(); virtual void vf098(); virtual void vf0a0(); virtual void vf0a8();
    virtual void vf0b0(); virtual void vf0b8(); virtual void vf0c0(); virtual void vf0c8();
    virtual void vf0d0(); virtual void vf0d8(); virtual void vf0e0(); virtual void vf0e8();
    virtual void vf0f0(); virtual void vf0f8(); virtual void vf100(); virtual void vf108();
    virtual void vf110(); virtual void vf118(); virtual void vf120(); virtual void vf128();
    virtual void vf130(); virtual void vf138(); virtual void vf140(); virtual void vf148();
    virtual void vf150(); virtual void vf158(); virtual void vf160(); virtual void vf168();
    virtual void vf170(); virtual void vf178(); virtual void vf180(); virtual void vf188();
    virtual void vf190(); virtual void vf198(); virtual void vf1a0(); virtual void vf1a8();
    virtual void vf1b0(); virtual void vf1b8(); virtual void vf1c0(); virtual void vf1c8();
    virtual void vf1d0(); virtual void vf1d8(); virtual void vf1e0(); virtual void vf1e8();
    virtual void vf1f0(); virtual void vf1f8(); virtual void vf200(); virtual void vf208();
    virtual void vf210(); virtual void vf218(); virtual void vf220(); virtual void vf228();
    virtual void vf230(); virtual void vf238(); virtual void vf240(); virtual void vf248();
    virtual void vf250(); virtual void vf258(); virtual void vf260(); virtual void vf268();
    virtual void vf270(); virtual void vf278(); virtual void vf280(); virtual void vf288();
    virtual void vf290(); virtual void vf298(); virtual void vf2a0(); virtual void vf2a8();
    virtual void vf2b0(); virtual void vf2b8(); virtual void vf2c0(); virtual void vf2c8();
    virtual void vf2d0(); virtual void vf2d8();
    virtual void* GetObject();
    virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8(); virtual void vf300();
    virtual void SetState(bool);
    virtual void vf310(); virtual void vf318(); virtual void vf320(); virtual void vf328();
    virtual void vf330(); virtual void vf338(); virtual void vf340(); virtual void vf348();
    virtual void vf350(); virtual void vf358(); virtual void vf360(); virtual void vf368();
    virtual void vf370(); virtual void vf378(); virtual void vf380(); virtual void vf388();
    virtual void vf390(); virtual void vf398(); virtual void vf3a0(); virtual void vf3a8();
    virtual void vf3b0(); virtual void vf3b8(); virtual void vf3c0(); virtual void vf3c8();
    virtual void vf3d0(); virtual void vf3d8(); virtual void vf3e0(); virtual void vf3e8();
    virtual bool CheckActor();
    virtual void vf3f8(); virtual void vf400(); virtual void vf408(); virtual void vf410();
    virtual void vf418(); virtual void vf420(); virtual void vf428(); virtual void vf430();
    virtual void vf438(); virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual void vf458();
    virtual void* Get3D();
    virtual void vf468();
    virtual bool CheckPlayer();
    virtual void vf478(); virtual void vf480(); virtual void vf488(); virtual void vf490();
    virtual void vf498(); virtual void vf4a0(); virtual void vf4a8(); virtual void vf4b0();
    virtual void vf4b8(); virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0();
    virtual void vf4d8(); virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0();
    virtual void vf4f8(); virtual void vf500(); virtual void vf508(); virtual void vf510();
    virtual void vf518(); virtual void vf520(); virtual void vf528(); virtual void vf530();
    virtual void vf538(); virtual void vf540(); virtual void vf548(); virtual void vf550();
    virtual void vf558(); virtual void vf560(); virtual void vf568(); virtual void vf570();
    virtual void vf578(); virtual void vf580(); virtual void vf588(); virtual void vf590();
    virtual void vf598(); virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0();
    virtual void vf5b8(); virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0();
    virtual void vf5d8(); virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0();
    virtual void vf5f8();
    virtual bool IsDead(bool);
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630();
    virtual float GetHeading();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6a0(); virtual void vf6a8(); virtual void vf6b0(); virtual void vf6b8();
    virtual void vf6c0(); virtual void vf6c8(); virtual void vf6d0(); virtual void vf6d8();
    virtual void vf6e0(); virtual void vf6e8(); virtual void vf6f0(); virtual void vf6f8();
    virtual void vf700(); virtual void vf708(); virtual void vf710(); virtual void vf718();
    virtual void vf720(); virtual void vf728(); virtual void vf730(); virtual void vf738();
    virtual void vf740(); virtual void vf748(); virtual void vf750(); virtual void vf758();
    virtual void vf760(); virtual void vf768(); virtual void vf770(); virtual void vf778();
    virtual void vf780(); virtual void vf788();
    virtual void* GetHandler();
    virtual void vf798(); virtual void vf7a0(); virtual void vf7a8(); virtual void vf7b0();
    virtual void vf7b8(); virtual void vf7c0(); virtual void vf7c8(); virtual void vf7d0();
    virtual void vf7d8(); virtual void vf7e0(); virtual void vf7e8(); virtual void vf7f0();
    virtual void vf7f8();
    virtual void Update();
    virtual void vf808(); virtual void vf810(); virtual void vf818(); virtual void vf820();
    virtual void SetLife(unsigned);
    virtual void vf830(); virtual void vf838(); virtual void vf840(); virtual void vf848();
    virtual void vf850(); virtual void vf858(); virtual void vf860(); virtual void vf868();
    virtual void vf870(); virtual void vf878(); virtual void vf880(); virtual void vf888();
    virtual void vf890(); virtual void vf898(); virtual void vf8a0(); virtual void vf8a8();
    virtual void vf8b0();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant); // src: PC_PDB_2019 0x140db27b0
public:
    bool IsDeferredKill();
    bool InitiateProceduralFlightCrashLanding();
    void CalculateEssentialProtected();
    void SetCommandState(bool commanded, bool update);
    bool IsSneaking() const;
    char pad08[0x18];
    BSHandleRefObject refObj;
    char pad30[0x2d0];
    AIProcess* pCurrentProcess;
    char pad308[0x134];
    unsigned uiFlags;
    AIProcess*& CurrentProcess() { return pCurrentProcess; }
    int GetProcessLevel() { return CurrentProcess() ? CurrentProcess()->GetProcessLevel() : 4; }
    unsigned& State() { return Member<unsigned>(this, 0x130); }
    unsigned& Flags() { return Member<unsigned>(this, 0x2d0); }
    IAnimationGraphManagerHolder* GraphHolder() { return &Member<IAnimationGraphManagerHolder>(this, 0x48); }
    IKeywordFormBase* KeywordBase() { return &Member<IKeywordFormBase>(this, 0x50); }
    ActorValueOwner* AVOwner() { return &Member<ActorValueOwner>(this, 0x58); }
    ActorState* GetActorState() { return &Member<ActorState>(this, 0x128); }
    void IncRefCount() {
        _InterlockedIncrement(&refObj.m_uiRefCount);
    }
    void DecRefCount() {
        refObj.DecRefCount();
    }
    void ReleaseHandle() {
        refObj.DecRefCount();
    }
};

extern Actor* DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern void* DAT_1458e2a30;
extern void* DAT_1459d9dc8;
extern __declspec(thread) unsigned char DAT_146a8d539;
extern void FUN_140e03e60(Actor*);
extern unsigned* FUN_140411410(Actor*, unsigned*);
struct ActorHandle {
    unsigned value;
    explicit ActorHandle(unsigned id) : value(id) {}
};
extern void FUN_14000ac90(const unsigned*, NiPointer<Actor>*), FUN_140435640(const NiPointer<Actor>*, const NiPointer<Actor>*);
extern void* FUN_14040f290(Actor*);
extern void FUN_1404967c0(void*, Actor*);
namespace ActorSounds { void ReleaseLivingSounds(Actor& actor); }
struct UnequipFunctor {};
struct EquippedItemVisitor {
    explicit EquippedItemVisitor(const UnequipFunctor& aFunctor) : pFunctor(&aFunctor) {}
    const UnequipFunctor* pFunctor;
};
extern void FUN_140dd7e20(AIProcess*, unsigned char, const EquippedItemVisitor&);
extern void FUN_140dd6240(void*, Actor**);
extern bool FUN_140e2a4d0(AIProcess*);
extern void FUN_140d892e0(Actor*, bool), FUN_140e3aaf0(AIProcess*), FUN_140e47a70(AIProcess*, bool);
extern void FUN_140e78340(AIProcess*), FUN_140e70e40(AIProcess*), FUN_140e46a30(AIProcess*);
extern void FUN_140dd57d0(Counted*, bool*);
extern void* FUN_1403b49a0(void*);
extern void FUN_141d6d890(void*), FUN_141d6d8b0(void*), FUN_141d8e160(void*, bool);
extern void FUN_141d6d8f0(void*);
struct WorldLock {
    enum Mode { Read, Write, Disabled };
    Mode mode;
    void* lock;
    explicit WorldLock(void* world) : mode(Write) {
        if (!DAT_146a8d539) {
            if (world) {
                lock = Member<void*>(world, 0x60);
                if (lock) FUN_141d6d890(lock);
            } else {
                lock = 0;
            }
        } else {
            mode = Disabled;
            lock = 0;
        }
    }
    void Release() {
        if (lock) {
            if (mode == Read) FUN_141d6d8f0(lock);
            else FUN_141d6d8b0(lock);
        }
    }
};
extern bool FUN_140023f90(Actor*), FUN_1403f74a0(Actor*, Counted**), FUN_140f1c740(Counted*, Actor*);
extern void* FUN_14019bf60();
extern void* FUN_140493df0(void*, NiPoint3*);
extern void FUN_140e73f40(AIProcess*, Actor*, NiPoint3*, float), FUN_140e0eaa0(Actor*, bool, bool, bool);
struct __declspec(align(16)) ActorVisitor {
    void* allocator;
    void* first;
    void** cursor;
    size_t count;
    __m128i elements01;
    void* element2;
    unsigned capacity;
};
extern void FUN_141b13830(ActorVisitor*), FUN_140dd8ee0(Actor*, ActorVisitor*), FUN_140dd2510(ActorVisitor*, void*), FUN_140de4240(ActorVisitor*);
extern bool FUN_140e72e30(AIProcess*, Counted**);
extern void FUN_141db5490(Counted*, void*, unsigned);
extern void FUN_140e13670(Actor*, bool), FUN_140e13c90(Actor*, unsigned, bool), FUN_140e13e10(Actor*, bool);

extern Actor* DAT_1459d6fd0;
extern void *DAT_1459d7608, *DAT_1458cee98;
extern bool DAT_143795bb8;
extern SettingT<GameSettingCollection> fEssentialHealthPercentReGain;
extern float DAT_142c5b754;
extern bool FUN_140d71fd0(Actor*, Actor*), FUN_140e23070(void*, unsigned);
extern void* FUN_14006b1f0();
extern void* FUN_140d7f780(Actor*);
extern void FUN_140094a60(void*, Actor*);
extern void FUN_140e3b2b0(AIProcess*, float), FUN_140d98c60(Actor*, bool);
extern unsigned* FUN_140e75370(AIProcess*, unsigned*);
extern unsigned FUN_140e75750(AIProcess*);
extern void FUN_14047bec0(Actor*, unsigned, Actor*, void*, bool);
extern void FUN_14000ac90(const unsigned*, Actor**);
extern ActionObject* FUN_140e78eb0(AIProcess*);
extern void FUN_1405b3d00(void*), FUN_1403f7a80(Actor*), FUN_14058d890(void*, Actor*, void*, void*);
struct Item { void* base; Counted* instance; };
extern void FUN_1402f7b50(Item*, Actor*, void*), FUN_140560d00(unsigned, Actor*, Item*, void*);
extern bool FUN_14089df50(void*, Actor*), FUN_140d90bd0(Actor*, Actor*);
extern void* FUN_140d7ed10(Actor*);
extern unsigned FUN_140da2fb0(Actor*, Actor*);
extern void FUN_1400229c0(unsigned*, Actor*), FUN_140f06310(void*, unsigned*), FUN_140e3b320(AIProcess*, bool);
extern unsigned* FUN_140e77d60(AIProcess*, unsigned*);
extern void FUN_140023870(unsigned*, NiPointer<Actor>*);
struct ActorPair { Actor* attacker; Actor* victim; };
extern void* FUN_140dc6010();
extern void FUN_140decb80(void*, ActorPair*), FUN_140ea6b50(Actor*);
extern bool FUN_140811b00(void*, unsigned*, unsigned*), FUN_140664db0(float, float);
extern void* FUN_14008a430(void*);
extern short FUN_1405b3240(void*, void*);
extern unsigned FUN_140eb06b0(Actor*);
extern float FUN_140664b80(unsigned, unsigned, float);
extern unsigned DAT_1458e2998;
extern void FUN_140dffd00(Actor*, Item*, unsigned), FUN_140db90f0(Actor*, float, unsigned, Actor*, void*);
extern void FUN_1401e4420(Counted*, bool*);
extern void FUN_140811bc0(void*, unsigned*), FUN_140d79c90(Actor*);
extern void* FUN_140d6fdc0(Actor*);
extern void FUN_14055d170(void*, Actor*);
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
private:
    BSReadWriteLock* pLock;
};
extern bool FUN_140080710(void*, unsigned char);
extern void FUN_14000ab60(unsigned*, Actor**);
struct ActionTarget { Actor* target; bool secondary, queued, force; };
extern void FUN_140d70010(Actor*, ActionTarget*);
extern void* FUN_14006b2a0();
class TESActionData {
public:
    const void* dispatch;
    TESObjectREFR* actorRef;
    TESObjectREFR* targetRef;
    void* definition;
    unsigned priority;
    unsigned inputFlags;
    BSFixedString start, end;
    unsigned phase;
    void* unk40;
    void* unk48;
    unsigned result;
    unsigned actionFlags;
    unsigned context;
    struct Data {
        float f[1];
        Data() { f[0] = 0.0f; }
    };
    TESActionData(Actor* actor, void* definition, Actor* target);
    ~TESActionData();
};

static_assert(sizeof(TESActionData) == 96, "Animation action data layout");

typedef TESActionData::Data ActionFlags;
extern const char DAT_142c4a2a8, DAT_142c4a270;
extern void FUN_14016a990(TESActionData*, unsigned, Actor*, void*, Actor*, ActionFlags);
extern void FUN_141b41ca0(BSFixedString*), FUN_141b41e60(BSFixedString*), FUN_14016a880(TESActionData*);
inline TESActionData::TESActionData(Actor* actor, void* type, Actor* target) {
    Data fl;
    FUN_14016a990(this, 2, actor, type, target, fl);
    FUN_141b41ca0(&start);
    FUN_141b41ca0(&end);
    phase = 0;
    unk40 = 0;
    unk48 = 0;
    result = 0;
    context = 0;
    dispatch = &DAT_142c4a2a8;
}
inline TESActionData::~TESActionData() {
    dispatch = &DAT_142c4a270;
    FUN_141b41e60(&end);
    FUN_141b41e60(&start);
    FUN_14016a880(this);
}
extern bool FUN_140f92190(Actor*, TESActionData*, bool), FUN_140f1e880(TESActionData*);
namespace AnimationSystemUtils { float GetAnimationMaxDuration(const TESObjectREFR& actor); }
extern void FUN_140e457c0(AIProcess*, Actor*), FUN_140e3a750(AIProcess*, Actor*), FUN_140e49510(AIProcess*, bool, bool);
extern unsigned DAT_145aa4258;
extern float DAT_14372bca0;
extern float FUN_14040f6f0(Actor*, Actor*, bool, bool, bool);
extern void FUN_1404357e0(const NiPointer<Actor>*, const NiPointer<Actor>*);
struct DeathEvent { unsigned victim, killer; void* location; unsigned flags, relationship; };
extern int FUN_140588c20(void*, void*);
extern unsigned DAT_143714428[], DAT_14374ab08;
extern void* FUN_14040eff0(Actor*), *FUN_14038ad70(), *FUN_1401e2990();
extern void FUN_1407e62e0(DeathEvent*, Actor*, Actor*, void*, unsigned, unsigned), FUN_1407ed840(void*, unsigned, DeathEvent*);
extern void FUN_140e79570(AIProcess*, bool), FUN_140e743e0(AIProcess*, Actor*, bool);
extern bool FUN_1409cc980(Actor*);
extern void FUN_1409cc6a0(Actor*), FUN_140481020(Actor*, void*, void*);
extern NiAVObject* FUN_140405e50(Actor*);
extern void *DAT_1458d0898, *DAT_1458ceb28, *DAT_1459d75c8, *DAT_1458d0ac0, *DAT_145aa4288;
extern bool DAT_1437b3150;
extern float DAT_143719a10, DAT_14371b7f8;
extern unsigned DAT_14372b058;
extern void FUN_142043f30(void*), FUN_141d81150(void*, bool), FUN_140fe1e30(void*), FUN_1402bfcd0(void*), FUN_14124bad0(void*);
extern bool FUN_140fe2290(void*, void**), FUN_140d8fc20(Actor*);
struct StopCollisionVelocityFunctor {};
extern void FUN_140dde420(void*, const StopCollisionVelocityFunctor&);
enum SOUND_LEVEL { SOUND_LEVEL_SNEAK_KILL = 2, SOUND_LEVEL_KILL = 4 };
class AiFormulas {
public:
    static int GetSoundLevelValue(SOUND_LEVEL level, float multiplier);
};
extern const float DAT_142c48d60;
extern unsigned FUN_141b12c80(unsigned);
extern void FUN_141029300(void*, Actor*, Actor*), FUN_140d70af0(Actor*), FUN_140d78810(Actor*);
extern void* FUN_140e11710(Actor*, unsigned);
extern void FUN_140e1c270(void*, Actor*, void*, void*), FUN_140da35a0(Actor*, bool);
extern void FUN_140e78c30(AIProcess*, Actor*), FUN_140e29120(AIProcess*), FUN_140e2bad0(AIProcess*, float);
extern float FUN_140d1dba0(void*);
extern void* FUN_14008f820(void*);
extern void FUN_1400f9750(void*, void*, unsigned), FUN_140380cd0(unsigned, unsigned, bool), FUN_14037ffc0(void*, bool, bool);
extern bool FUN_140480d10(Actor*, bool), FUN_14037f2a0(Actor*);
extern void FUN_140094a10(void*), FUN_140e3cf90(AIProcess*, float), FUN_140da8870(Actor*);
struct GraphWorld { void* world; bool enabled; GraphWorld(void* apWorld, bool abEnabled) : world(apWorld), enabled(abEnabled) {} };
struct GraphMode { unsigned mode; bool immediate; };
struct GraphBlend { bool blendIn, blendOut; };
struct RagdollSetup { unsigned mode; void* skeleton; void* pose; unsigned short f0, f1; RagdollSetup() : mode(0), skeleton(0), pose(0), f0(0), f1(0) {} };
extern void FUN_141d8da30(void*, unsigned), FUN_14063bbe0(Actor*, bool);
extern void FUN_140d64280(Counted*, bool*), FUN_140dd4f80(Counted*, GraphMode*), FUN_14041d9a0(Counted*, GraphBlend*);
extern void FUN_141ba3be0(void*, RagdollSetup*), FUN_141d70e90(void*, unsigned, bool, bool, bool);
extern bool FUN_140e45ff0(AIProcess*);
extern void FUN_140e45f60(AIProcess*);
extern float FUN_140e45f10(AIProcess*);
extern void* FUN_140e45f90(AIProcess*);
extern void FUN_140e074f0(Actor*, Actor*, float, float, void*, NiPoint3*, bool, void*);
namespace bhkUtilFunctions {
    void AddVelocity(NiAVObject* object, const hkVector4f& velocity, bool update);
    void AddVelocity(NiAVObject* object, const NiPoint3& velocity, bool update);
}
extern hkVector4f DAT_145ac6720;
extern float DAT_143794d80, DAT_143728a90, DAT_143792610, DAT_1437289d0;
extern NiPoint3 DAT_145c08da0, DAT_1438487b0;

void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}


extern void FUN_140d643b0(Counted*, GraphWorld*), FUN_140d64490(void*, GraphWorld*), FUN_140d759b0(Actor*), FUN_140e749c0(AIProcess*, Actor*, bool);

inline void ConvertVel(const hkVector4f& v, NiPoint3& d) {
    float vx = v.getComponent(0).getReal(); d.x = DAT_143792610 * vx;
    float vy = v.getComponent(1).getReal(); d.y = DAT_143792610 * vy;
    float vz = v.getComponent(2).getReal(); d.z = DAT_143792610 * vz;
}
inline void NotifyProcessTarget(Actor* actor) {
    unsigned handle;
    const unsigned* furnitureHandle = FUN_140e75370(actor->CurrentProcess(), &handle);
    Actor* target = 0;
    FUN_14000ac90(furnitureHandle, &target);
    Actor* furniture = target;
    if (furniture) {
        FUN_14047bec0(furniture, FUN_140e75750(actor->CurrentProcess()), actor, 0, true);
        furniture->ReleaseHandle();
    }
}

// src: PC_PDB_2019 0x140db27b0
void Actor::KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant) {
    if (CurrentProcess()) CurrentProcess()->SetKillQueued(false);
    if (IsDeferredKill()) {
        unsigned state = (State() >> 14) & 7;
        void* combat = Member<void*>(this, 0x418);
        if (state && state != 5 && combat && HasBit(Member<unsigned>(combat, 0x1d8), 0x8000u))
            InitiateProceduralFlightCrashLanding();
        FUN_140e03e60(this);
        unsigned handle;
        const ActorHandle& sourceHandle = apAttacker ? ActorHandle(*FUN_140411410(apAttacker, &handle)) : ActorHandle(DAT_1438cce04);
        unsigned source = sourceHandle.value;
        NiPointer<Actor> sourceRef;
        FUN_14000ac90(&source, &sourceRef);
        unsigned victimHandle;
        unsigned* victimId = FUN_140411410(this, &victimHandle);
        NiPointer<Actor> victimRef;
        FUN_14000ac90(victimId, &victimRef);
        FUN_140435640(&victimRef, &sourceRef);
        return;
    }
    if (IsDead(false)) return;
    if (CheckActor() && this != DAT_145aa4388) return;
    if (FUN_14040f290(this) && Member<void*>(this, 0xb8) &&
        HasBit(Member<unsigned>(Member<void*>(this, 0xb8), 0x10), 0x2000u)) {
        FUN_1404967c0(FUN_14040f290(this), this);
    }
    CalculateEssentialProtected();
    uiFlags &= ~0x4000u;
    ActorState* pState = GetActorState();
    pState->uiStateFlags2 &= ~0x3a00u;
    Actor* originalAttacker = apAttacker;
    bool proxy = apAttacker && apAttacker == Member<Actor*>(DAT_1458e2a30, 0xa0);
    if (apAttacker && (HasBit(apAttacker->Flags(), 1u << 26) || proxy)) apAttacker = DAT_145aa4388;
    SetCommandState(false, false);
    if (CurrentProcess()) {
        FUN_140dd7e20(CurrentProcess(), 0x2b, EquippedItemVisitor(UnequipFunctor()));
    }
    ActorSounds::ReleaseLivingSounds(*this);
    Flags() &= ~4u;
    Actor* eventActor = this;
    FUN_140dd6240(DAT_1459d9dc8, &eventActor);
    bool active = false;
    if (CurrentProcess() && FUN_140e2a4d0(CurrentProcess())) active = true;
    SetState(false);
    FUN_140d892e0(this, false);
    if (CurrentProcess()) {
        FUN_140e3aaf0(CurrentProcess());
        FUN_140e47a70(CurrentProcess(), false);
        FUN_140e78340(CurrentProcess());
        FUN_140e70e40(CurrentProcess());
        FUN_140e46a30(CurrentProcess());
    }
    if (HasBit(Flags(), 0x80000000u)) {
        bool enabled = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) FUN_140dd57d0(graph, &enabled);
        Counted::Release(graph);
        void* cell = Member<void*>(this, 0xb8);
        void* world = cell ? FUN_1403b49a0(cell) : 0;
        WorldLock worldLock(world);
        FUN_141d8e160(Get3D(), false);
        worldLock.Release();
    }
    unsigned killerHandle = 0;
    CountedOwner interaction;
    if (FUN_140023f90(this) && FUN_1403f74a0(this, interaction.Receive())) {
        if (FUN_140f1c740(interaction, this)) {
            ActorVisitor visitor;
            FUN_141b13830(&visitor);
            visitor.first = 0;
            visitor.cursor = &visitor.first;
            visitor.count = 0;
            visitor.elements01 = _mm_setzero_si128();
            visitor.element2 = 0;
            visitor.capacity = 0;
            FUN_140dd8ee0(this, &visitor);
            struct CanRagdollFunctor {} canRagdollAtCurrentLocation;
            CanRagdollFunctor* output = &canRagdollAtCurrentLocation;
            FUN_140dd2510(&visitor, &output);
            killerHandle = Member<unsigned>(interaction, 0x10);
            FUN_140de4240(&visitor);
        } else {
            if (!KeywordBase()->HasKeyword(FUN_14019bf60(), false)) {
                NiPoint3* position = &Member<NiPoint3>(this, 0xd0);
                void* world = FUN_14040f290(this);
                void* cell = world ? FUN_140493df0(world, position) : 0;
                if (cell && Member<unsigned char>(cell, 0x44) == 8)
                    FUN_140e73f40(CurrentProcess(), this, position, 0);
                else FUN_140e0eaa0(this, true, true, true);
            }
            killerHandle = Member<unsigned>(interaction, 0x14);
        }
    }
    if (apAttacker) {
        unsigned handle;
        killerHandle = *FUN_140411410(apAttacker, &handle);
    }
    CountedOwner controller;
    if (CurrentProcess() && FUN_140e72e30(CurrentProcess(), controller.Receive())) {
        const bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
        FUN_141db5490(controller, Get3D(), (body
            ? reinterpret_cast<const bhkNPCollisionObject*>(body)->GetCollisionFilterInfo()
            : CFilter()).group);
    }
    FUN_140e13670(this, false);
    for (unsigned channel = 0; channel < 4; ++channel) FUN_140e13c90(this, channel, false);
    FUN_140e13e10(this, false);
    bool playerVictim = this == DAT_1459d6fd0;
    bool playerAttacker = apAttacker && apAttacker == DAT_1459d6fd0;
    if (DAT_143795bb8 && !FUN_140d71fd0(this, originalAttacker)) {
        if (!(HasBit(Flags(), 1u << 26) && FUN_140e23070(pState, 0x400))) {
            unsigned life = (State() >> 17) & 15;
            if ((life == 3 || life == 6) && !HasBit(Member<unsigned>(this, 0x440), 0x100u)) {
                void* stat = Member<void*>(FUN_14006b1f0(), 0xd8);
                float perm = AVOwner()->GetPermanentValue(stat);
                float pct = fEssentialHealthPercentReGain.Float();
                float desired = pct * perm;
                void* stat2 = Member<void*>(FUN_14006b1f0(), 0xd8);
                float actual = AVOwner()->GetValue(stat2);
                void* stat3 = Member<void*>(FUN_14006b1f0(), 0xd8);
                AVOwner()->ModValue(2, stat3, desired - actual);
                return;
            }
            void* package = FUN_140d7f780(this);
            FUN_140094a60(Member<void*>(this, 0x100), this);
            if (package && Member<unsigned char>(package, 0x24) != 15) FUN_140d892e0(this, false);
            if (CurrentProcess()) {
                FUN_140e3b2b0(CurrentProcess(), DAT_142c5b754);
                unsigned handle;
                const unsigned* furnitureHandle = FUN_140e75370(CurrentProcess(), &handle);
                Actor* target = 0;
                FUN_14000ac90(furnitureHandle, &target);
                Actor* furniture = target;
                if (furniture) FUN_14047bec0(furniture, FUN_140e75750(CurrentProcess()), this, 0, true);
                if (pState->ReadState()) {
                    life = (State() >> 17) & 15;
                    if (life != 6 && life != 3 && !playerVictim) FUN_140e0eaa0(this, false, false, true);
                }
                if (furniture) furniture->ReleaseHandle();
            }
            FUN_140d98c60(this, true);
        }
    } else {
        if (CurrentProcess()) {
            ActionObject* action = FUN_140e78eb0(CurrentProcess());
            if (action) action->Stop();
        }
        if (playerAttacker) FUN_1405b3d00(Member<void*>(this, 0xe0));
        void* attached = GetObject();
        if (attached) {
            FUN_1403f7a80(this);
            FUN_14058d890(attached, this, 0, 0);
        }
        if (playerAttacker && !playerVictim) {
            Item victim;
            FUN_1402f7b50(&victim, this, 0);
            FUN_140560d00(9, DAT_145aa4388, &victim, this);
            if (Member<unsigned>(DAT_1458e2a30, 0x40) == 1) ++Member<unsigned>(DAT_1458e2a30, 0x80);
            Counted::Release(victim.instance);
        }
        if (apAttacker && (!Member<void*>(this, 0x328) || FUN_14089df50(Member<void*>(this, 0x328), apAttacker))) {
            if (active || FUN_140d90bd0(this, apAttacker)) Flags() &= ~4u;
            else if (FUN_140d7ed10(this)) Flags() |= 4;
            if (playerAttacker) {
                unsigned rel = FUN_140da2fb0(this, DAT_145aa4388);
                if ((rel == 2 || rel == 3) && HasBit(Member<unsigned>(this, 0x10), 0x100000u)) Flags() &= ~4u;
            }
        }
        unsigned handle;
        if (!(Member<unsigned>(this, 0x28) & 0x3ff)) handle = DAT_1438cce04;
        else FUN_1400229c0(&handle, this);
        FUN_140f06310(DAT_1458cee98, &handle);
        if (CurrentProcess()) FUN_140e3b320(CurrentProcess(), false);
        if (apAttacker && apAttacker->CurrentProcess()) {
            unsigned ownerHandle;
            unsigned* pOwnerHandle = FUN_140e77d60(apAttacker->CurrentProcess(), &ownerHandle);
            NiPointer<Actor> owner;
            FUN_140023870(pOwnerHandle, &owner);
            if (owner) {
                apAttacker = owner;
            }
        }
        if ((State() & 0x1e0000) != 0x20000) {
            ActorPair event = { apAttacker, this };
            FUN_140decb80(FUN_140dc6010(), &event);
            if (playerAttacker && HasBit(Flags(), 4u)) FUN_140ea6b50(DAT_145aa4388);
            if (!playerVictim && (!HasBit(Flags(), 1u << 26) || playerAttacker)) {
                float damage = CurrentProcess() ? Member<float>(CurrentProcess(), 0xa0) : 0;
                void* syncMgr = DAT_1459d7608;
                unsigned victimHandle, sourceHandle;
                unsigned* source = FUN_140411410(originalAttacker, &sourceHandle);
                if (FUN_140811b00(syncMgr, FUN_140411410(this, &victimHandle), source)) {
                    void* stat = Member<void*>(FUN_14006b1f0(), 0xd8);
                    damage += AVOwner()->GetValue(stat);
                }
                if (proxy || (damage > 0 && FUN_140664db0(damage, AVOwner()->GetPermanentValue(Member<void*>(FUN_14006b1f0(), 0xd8))))) {
                    short level = FUN_1405b3240(Member<void*>(this, 0xe0), FUN_14008a430(Member<void*>(this, 0x100)));
                    float reward = FUN_140664b80(0, FUN_140eb06b0(DAT_145aa4388), static_cast<float>(level));
                    if (originalAttacker == DAT_1459d6fd0) {
                        Item victim;
                        FUN_1402f7b50(&victim, this, 0);
                        FUN_140560d00(0x52, DAT_145aa4388, &victim, &reward);
                        Counted::Release(victim.instance);
                    }
                    Item weapon;
                    FUN_140dffd00(DAT_145aa4388, &weapon, DAT_1458e2998);
                    FUN_140db90f0(DAT_145aa4388, reward, 0, this, weapon.base);
                    Counted::Release(weapon.instance);
                }
            }
        }
        if (CurrentProcess()) NotifyProcessTarget(this);
        unsigned sourceHandle;
        Member<unsigned>(this, 0x384) = (apAttacker ? ActorHandle(*FUN_140411410(apAttacker, &sourceHandle)) : ActorHandle(DAT_1438cce04)).value;
        bool skipAnimation = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) FUN_1401e4420(graph, &skipAnimation);
        Counted::Release(graph);
        bool played = false;
        float animationTime = 0;
        if (!skipAnimation) {
            unsigned targetHandle = 0;
            Counted* pair = 0;
            void* extras = Member<void*>(this, 0x100);
            bool hasPair;
            {
                BSAutoReadLock locker(&Member<BSReadWriteLock>(extras, 0x20));
                hasPair = FUN_140080710(&Member<void*>(extras, 8), 0xa9);
            }
            if (hasPair && FUN_1403f74a0(this, &pair)) {
                unsigned partner = Member<unsigned>(pair, 0x14);
                targetHandle = partner;
                unsigned self;
                if (!(Member<unsigned>(this, 0x28) & 0x3ff)) self = DAT_1438cce04;
                else FUN_1400229c0(&self, this);
                if (partner == self) targetHandle = Member<unsigned>(pair, 0x10);
            }
            Actor* target = 0;
            FUN_14000ab60(&targetHandle, &target);
            Actor* pTarget;
            if (abRagdollInstant) {
                pTarget = target;
                ActionTarget choice = { pTarget, false, false, true };
                FUN_140d70010(this, &choice);
            } else {
                void* def = Member<void*>(FUN_14006b2a0(), 0x300);
                pTarget = target;
                TESActionData primary(this, def, pTarget);
                if (FUN_140f92190(this, &primary, false)) {
                    played = true;
                    animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*primary.actorRef);
                } else {
                    void* fallbackDef = Member<void*>(FUN_14006b2a0(), 0x2f8);
                    TESActionData fallback(this, fallbackDef, pTarget);
                    if (FUN_140f1e880(&fallback))
                        animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*fallback.actorRef);
                }
            }
            if (pTarget) pTarget->ReleaseHandle();
            Counted::Release(pair);
        }
        if (CurrentProcess()) {
            FUN_140e457c0(CurrentProcess(), this);
            if (GetProcessLevel() == 0) {
                bool bQueue = true;
                if (!playerVictim && DAT_145aa4258) {
                    float fDist = DAT_14372bca0;
                    if (FUN_14040f6f0(this, DAT_145aa4388, false, false, true) > fDist * fDist)
                        bQueue = false;
                }
                if (bQueue)
                    FUN_140e3a750(CurrentProcess(), this);
            }
            FUN_140e49510(CurrentProcess(), false, false);
        }
        {
            unsigned killer = Member<unsigned>(this, 0x384);
            NiPointer<Actor> sourceRef;
            FUN_14000ac90(&killer, &sourceRef);
            unsigned self;
            unsigned* victimId = FUN_140411410(this, &self);
            NiPointer<Actor> victimRef;
            FUN_14000ac90(victimId, &victimRef);
            FUN_1404357e0(&victimRef, &sourceRef);
        }

        bool wasDown = (State() & 0x1e0000) == 0x80000;
        NiAVObject* character = FUN_140405e50(this);
        if (playerVictim) {
            FUN_142043f30(DAT_1458d0898);
            if (DAT_1437b3150) {
                bool change = !DAT_145aa4388->CheckPlayer();
                if (change) FUN_141d81150(FUN_140405e50(this), true);
                void* command = 0;
                if (Member<unsigned>(DAT_1458e2a30, 0x40) != 1 || !FUN_140fe2290(DAT_1458e2a30, &command) || Member<unsigned>(command, 4) != 9) {
                    FUN_140fe1e30(DAT_1458e2a30);
                    if (change) {
                        void* cell = Member<void*>(this, 0xb8);
                        void* world = cell ? FUN_1403b49a0(cell) : 0;
                        WorldLock worldLock(world);
                        FUN_140dde420(FUN_140405e50(this), StopCollisionVelocityFunctor());
                        worldLock.Release();
                    }
                }
                FUN_1402bfcd0(command);
            } else FUN_14124bad0(DAT_1458ceb28);
        }
        SetLife(1);
        const SOUND_LEVEL killVolume = apAttacker && apAttacker->IsSneaking()
            ? SOUND_LEVEL_SNEAK_KILL : SOUND_LEVEL_KILL;
        Member<unsigned>(this, 0x39c) = AiFormulas::GetSoundLevelValue(killVolume, DAT_142c48d60);
        Member<float>(this, 0x3a0) = DAT_143719a10;
        void* handler = GetHandler();
        if (handler) FUN_141029300(handler, this, apAttacker);
        Update();
        if (!wasDown) FUN_140d70af0(this);
        if (CurrentProcess() && FUN_140d8fc20(this)) {
            unsigned owner;
            if (!skipAnimation || (character &&
                GetProcessLevel() == 0 && !*FUN_140e77d60(CurrentProcess(), &owner) &&
                FUN_141b12c80(~0u) % 100 < DAT_14372b058)) FUN_140d78810(this);
        }
        ActorState* state = GetActorState();
        state->SetMode(0);
        void* left = Member<void*>(this, 0x3e8);
        void* equipMgr1 = DAT_1459d75c8;
        FUN_140e1c270(equipMgr1, this, left, FUN_140e11710(this, 0));
        void* right = Member<void*>(this, 0x3f0);
        void* equipMgr2 = DAT_1459d75c8;
        FUN_140e1c270(equipMgr2, this, right, FUN_140e11710(this, 1));
        if (HasBit(uiFlags, 0x800u)) FUN_140da35a0(DAT_145aa4388, true);
        uiFlags &= ~0x800u;
        if (CurrentProcess()) {
            FUN_140e78c30(CurrentProcess(), this);
            FUN_140e29120(CurrentProcess());
            float time = FUN_140d1dba0(DAT_1458d0ac0);
            FUN_140e2bad0(CurrentProcess(), time);
        }
        void* base = FUN_14008f820(Member<void*>(this, 0x100));
        FUN_1400f9750(DAT_145aa4288, base ? base : Member<void*>(this, 0xe0), 1);
        if (FUN_140480d10(this, false)) {
            FUN_140380cd0(Member<unsigned>(this, 0x14), 0, true);
            if (Member<void*>(this, 0x2f8) && !Member<bool>(Member<void*>(this, 0x2f8), 0x134) && FUN_14037f2a0(this))
                FUN_14037ffc0(Member<void*>(this, 0x2f8), false, true);
        }
        if (HasBit(uiFlags, 0x1000u)) FUN_140094a10(Member<void*>(this, 0x100));
        hkVector4f charVelocity;
        charVelocity.set(0.0f, 0.0f, 0.0f, 0.0f);
        if (CurrentProcess() && CurrentProcess()->GetCharController()) {
            bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
            body->GetLinearVelocityImpl(charVelocity);
        }
        if (playerVictim && CurrentProcess()) {
            bhkCharacterController* body = CurrentProcess()->GetCharController();
            if (body) Member<unsigned>(body, 0x300) |= 0x800;
        }
        if ((GetProcessLevel() == 1 || GetProcessLevel() == 0) && character) {
            float delay;
            if (abRagdollInstant) {
                delay = 0;
            } else {
                delay = DAT_14371b7f8;
                if (animationTime > delay && !skipAnimation) delay = animationTime;
            }
            FUN_140e3cf90(CurrentProcess(), delay);
            if (state->ReadState()) {
                void* cell = Member<void*>(this, 0xb8);
                GraphWorld world(cell ? FUN_1403b49a0(cell) : 0, false);
                Counted* graphManager = 0;
                if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) FUN_140d643b0(graphManager, &world);
                Counted::Release(graphManager);
            }
            struct LoadedRefData { char pad[0x20]; unsigned char bHas3D : 1; };
            LoadedRefData* attachment = Member<LoadedRefData*>(this, 0xf0);
            bool bHas3D = attachment ? (attachment->bHas3D != 0) : false;
            if (bHas3D) {
                void* cell = Member<void*>(this, 0xb8);
                void* world = cell ? FUN_1403b49a0(cell) : 0;
                WorldLock worldLock(world);
                FUN_141d8da30(character, 32);
                unsigned movement = (State() >> 21) & 15;
                bool inTransition = movement - 5 <= 1;
                if (!played && (movement == 0 || movement == 7 || inTransition)) {
                    if (skipAnimation) {
                        {
                            bool enabled = false;
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) FUN_140d64280(graphManager, &enabled);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphMode mode = { 1, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) FUN_140dd4f80(graphManager, &mode);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphBlend blend = { false, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) FUN_14041d9a0(graphManager, &blend);
                            Counted::Release(graphManager);
                        }
                        if (!abRagdollInstant && !inTransition && !HasBit(Member<unsigned>(this, 0x134), 0x200000u)) {
                            uiFlags |= 0x20000000;
                            Actor* target = 0;
                            FUN_14000ab60(&killerHandle, &target);
                            void* def = Member<void*>(FUN_14006b2a0(), 0x300);
                            Actor* pTarget = target;
                            {
                                TESActionData action(this, def, pTarget);
                                if (!FUN_140f92190(this, &action, false))
                                    uiFlags &= ~0x20000000u;
                            }
                            if (pTarget) pTarget->ReleaseHandle();
                        } else {
                            Actor* target = 0;
                            FUN_14000ab60(&killerHandle, &target);
                            Actor* pTarget = target;
                            ActionTarget choice = { pTarget, false, false, true };
                            FUN_140d70010(this, &choice);
                            if (pTarget) pTarget->ReleaseHandle();
                        }
                    } else {
                        uiFlags &= ~0x100u;
                        FUN_14063bbe0(this, true);
                        RagdollSetup setup;
                        FUN_141ba3be0(character, &setup);
                        FUN_141d70e90(character, 1, true, true, true);
                    }
                    bool applyImpulse = CurrentProcess() ? FUN_140e45ff0(CurrentProcess()) : true;
                    if (GetProcessLevel() == 0 && applyImpulse) {
                        if (abRagdollInstant) {
                            FUN_140e45f60(CurrentProcess());
                            hkSimdFloat32 minSq;
                            minSq = DAT_145ac6720.lengthSquared<3>();
                            hkSimdFloat32 minLen = minSq.sqrt();
                            if (charVelocity.length<3>().isLess(minLen))
                                bhkUtilFunctions::AddVelocity(character, DAT_145ac6720, false);
                        } else {
                            float magnitude = FUN_140e45f10(CurrentProcess());
                            if (magnitude != DAT_143794d80) {
                                float forceMult = DAT_143728a90;
                                FUN_140e074f0(this, apAttacker, magnitude, forceMult, FUN_140e45f90(CurrentProcess()),
                                              &Member<NiPoint3>(this, 0xd0), true, 0);
                                FUN_140e45f60(CurrentProcess());
                            } else {
                                NiPoint3 direction = DAT_145c08da0;
                                if (charVelocity.length<3>().getReal() == 0.0f) {
                                    NiMatrix3 rot;
                                    rot.MakeZRotation(GetHeading());
                                    direction = rot * DAT_1438487b0;
                                } else {
                                    ConvertVel(charVelocity, direction);
                                    direction.Unitize();
                                }
                                direction.x *= DAT_1437289d0;
                                direction.y *= DAT_1437289d0;
                                direction.z *= DAT_1437289d0;
                                bhkUtilFunctions::AddVelocity(character, direction, false);
                            }
                        }
                    }
                    MarkChanged(4);
                }
                worldLock.Release();
            }
            if (Member<unsigned>(this, 0x134) & 0xc0000) {
                void* stayKw = FUN_14019bf60();
                if (!KeywordBase()->HasKeyword(stayKw, false) && CurrentProcess())
                    FUN_140e749c0(CurrentProcess(), this, false);
            }
            bool enabled = false;
            if (GraphHolder()->GetGraphVariableBool(0x21, &enabled) && enabled && skipAnimation) {
                if (CurrentProcess() && CurrentProcess()->GetCharController()) {
                    bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
                    body->SetPosition(&Member<NiPoint3>(this, 0x158), true);
                    GraphWorld world(0, false);
                    FUN_140d64490(GraphHolder(), &world);
                }
            } else FUN_140d759b0(this);
        } else {
            FUN_140da8870(this);
            Flags() |= 0x800;
        }
        if (!HasBit(Flags(), 4u) && abSendEvent && !HasBit(Member<unsigned>(Member<void*>(this, 0xe0), 0x70), 0x100000u)) {
            unsigned relationship = 0;
            if (apAttacker)
                relationship = DAT_143714428[FUN_140588c20(Member<void*>(this, 0xe0), Member<void*>(apAttacker, 0xe0))];
            DeathEvent event;
            FUN_1407e62e0(&event, this, apAttacker, FUN_14040eff0(this), 0, relationship);
            FUN_1407ed840(FUN_14038ad70(), DAT_14374ab08, &event);
        }
        if (CurrentProcess()) {
            FUN_140e79570(CurrentProcess(), false);
            FUN_140e743e0(CurrentProcess(), this, false);
        }
        if (FUN_1409cc980(this)) FUN_1409cc6a0(this);
        FUN_140481020(this, 0, FUN_1401e2990());
    }
    if ((State() & 0x1e0000) != 0xe0000) {
        void* syncMgr = DAT_1459d7608;
        unsigned handle;
        FUN_140811bc0(syncMgr, FUN_140411410(this, &handle));
    }
    FUN_140d79c90(this);
    void* slots = FUN_140d6fdc0(this);
    if (slots) {
        void** entries = &Member<void*>(slots, 0x58);
        for (unsigned i = 0; i < 26; ++i)
            if (entries[i]) FUN_14055d170(entries[i], this);
    }
}
