// src/f4staging/f4blk_140590000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"

// @f4 0x140590080
namespace f4m_140590080 {
class Actor;
class TESObjectREFR;
class BGSScene;
class TESQuest;
class BGSBaseAlias;
class PlayerCamera;
class ExtraDataList;
class AIProcess;
class TESIdleForm;
class BGSSoundOutput;

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRef() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESForm {
public:
    struct Methods {
        void* beforeScene[0x5c];
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void (*SetCurrentScene)(TESObjectREFR*, BGSScene*);
        void* dialogue[3];
        void (*StopCurrentDialogue)(TESObjectREFR*, bool);
        void* actorMethods[0xfe - 0x62];
        bool (*IsInCombat)(Actor*);
    };
    virtual ~TESForm();
    const Methods* Dispatch() const { return *reinterpret_cast<const Methods* const*>(this); }
    char formData[0x12];
    unsigned char formType;
    char formTail[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0];
    ExtraDataList* spExtraList;
};
struct BSNonReentrantSpinLock {
    volatile long lock;
    bool TryLock() {
        bool acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (acquired) _mm_mfence();
        return acquired;
    }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lock, 0); }
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x1f8];
    AIProcess* pCurrentProcess;
    char processState[0x128];
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRef();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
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
      NiPointer<T> &out) {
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
struct AliasReference : NiPointer<TESObjectREFR> {
    explicit AliasReference(const RefHandle& handle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TESQuest { public: RefHandle GetAliasedRef(unsigned) const; };
class BGSBaseAlias { public: char aliasData[0x1c]; unsigned uiFlags;
    bool hasFlag(unsigned bit) const { return ((unsigned char)(uiFlags >> bit) & 1) != 0; }
};
class PlayerCamera;
struct DialogueCameraState { char state[0x4c]; bool active; };
extern DialogueCameraState* DAT_1458ceb30;
extern PlayerCamera* DAT_1458ceb28;
extern TESObjectREFR* DAT_145aa4388;
extern bool FUN_1402c21f0(const BGSScene*);

extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern unsigned int FUN_14058f5e0(BGSScene const *self, class TESObjectREFR const * apRef);
extern class BGSBaseAlias * FUN_1405d98e0(TESQuest const *self, unsigned int aiAliasID);
extern bool FUN_14058c7a0(BGSScene const *self, unsigned int aiAliasID, int aeFlag);
extern void FUN_14058d890(BGSScene *self, class TESObjectREFR const * apRef, int aeAction, bool abActionDone);
extern int FUN_140d73dd0(Actor const *self);
extern bool FUN_140023f30(ExtraDataList const *self, unsigned char acType);
extern void FUN_140e35eb0(AIProcess *self, float afDelay);
extern void FUN_140daeda0(Actor *self, float afDecelerationMult);
extern void FUN_140e35d50(AIProcess *self, bool abNew);
extern bool FUN_140e35510(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESIdleForm * apIdle, bool abTestConditions, class TESObjectREFR * apTargetOverride);
extern void FUN_140e3c4a0(AIProcess *self, class BGSSoundOutput * apModel);
class BGSScene {
public:
    char formData[0x28];
    unsigned m_uFlags;
    char sceneData[0x7c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;
    TESQuest* GetParentQuest() const { return pParentQuest; }
    bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    __forceinline bool dialogueScene() const {
        if (pTemplateScene) return FUN_1402c21f0(pTemplateScene);
        return ((uiFlags >> 5) & 1) != 0;
    }
    __forceinline bool ignoresAction(TESObjectREFR* ref) const {
        unsigned id = FUN_14058f5e0(this, ref);
        BGSBaseAlias* alias = FUN_1405d98e0(pParentQuest, id);
        bool protectedAlias = alias ? alias->hasFlag(24) : false;
        if (protectedAlias) return true;
        return FUN_14058c7a0(this, id, 1);
    }
    struct AddorRemoveSceneOnActorsFunctor {
        BGSScene* pScene;
        bool bAdd;
        BSContainer::ForEachResult operator()(unsigned auiAliasID);
    };
};
// src: PC_PDB_2019 0x140590080
BSContainer::ForEachResult BGSScene::AddorRemoveSceneOnActorsFunctor::operator()(unsigned auiAliasID) {
    if (auiAliasID != ~0u) {
        const unsigned& aliasID = auiAliasID;
        AliasReference spref(pScene->GetParentQuest()->GetAliasedRef(aliasID));
        if (spref.ptr) {
            Actor* actor = spref.ptr->formType == 0x41 ? static_cast<Actor*>(spref.ptr) : 0;
            if (!actor || actor->AddingToOrRemovingFromScene.TryLock()) {
                if (bAdd) {
                    BGSScene* playerScene = DAT_145aa4388->Dispatch()->GetCurrentScene(DAT_145aa4388);
                    if (playerScene && playerScene->dialogueScene() &&
                        (DAT_1458ceb30->active || FUN_14124e7f0(DAT_1458ceb28, 12)) && !pScene->ignoresAction(spref.ptr))
                        FUN_14058d890(pScene, spref.ptr, 2, false);
                    if (actor && FUN_140d73dd0(actor) == 0 && actor->Dispatch()->IsInCombat(actor) && !pScene->ignoresAction(spref.ptr))
                        FUN_14058d890(pScene, spref.ptr, 1, false);
                    if (pScene->flag(0) && !pScene->flag(2)) {
                        if (FUN_140023f30(spref.ptr->spExtraList, 100))
                            pScene->uiFlags |= 0x100;
                        BGSScene* previous = spref.ptr->Dispatch()->GetCurrentScene(spref.ptr);
                        bool ignore = false;
                        if (previous && previous->ignoresAction(spref.ptr)) ignore = true;
                        if (!previous || previous->flag(2) || !previous->flag(0) || previous->flag(4) ||
                            (ignore && !pScene->ignoresAction(spref.ptr))) {
                            spref.ptr->Dispatch()->SetCurrentScene(spref.ptr, pScene);
                            if (actor && actor->pCurrentProcess)
                                FUN_140e35eb0(actor->pCurrentProcess, 0.0f);
                        }
                        if (actor && pScene->dialogueScene())
                            FUN_140daeda0(actor, 1.0f);
                    }
                } else if (spref.ptr->Dispatch()->GetCurrentScene(spref.ptr) == pScene) {
                    if (pScene->dialogueScene() && actor && actor->pCurrentProcess) {
                        FUN_140e35eb0(actor->pCurrentProcess, 20.0f);
                        FUN_140e35d50(actor->pCurrentProcess, true);
                        FUN_140e35510(actor->pCurrentProcess, *actor, 90, 0, true, 0);
                        FUN_140e3c4a0(actor->pCurrentProcess, 0);
                    }
                    if (!actor) spref.ptr->Dispatch()->StopCurrentDialogue(spref.ptr, false);
                    spref.ptr->Dispatch()->SetCurrentScene(spref.ptr, 0);
                }
                if (actor) actor->AddingToOrRemovingFromScene.Unlock();
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140590080

// @f4 0x140590810
namespace f4m_140590810 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class HandleManager;
class TESQuest;
class BGSScene;
class BGSScenePhase;

template <class T>
class NiPointer;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Q14: interprocedural non-escape of arSmartPtr (inlined/LTCG in the original build)
    __declspec(noalias) static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPtr);
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) : m_pObject(0) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void ClearData();
    virtual void VFunc04();
    virtual void Copy(BGSSceneAction* apCopy);
    virtual bool QLoops() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene) const;
    virtual unsigned int GetType() const = 0;
    virtual void VFunc09();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor) const;
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void Reset(void* apData);
    virtual void InitLoadGame(BGSScene* apScene, BGSLoadFormBuffer* apBuffer);
    virtual void ResetActionData(BGSScene* apScene);
    virtual void VFunc16();
    virtual float GetActionPercentDone(const BGSScene* apScene) const;
    virtual void StartAction(BGSScene* apScene);
    virtual void EndAction(BGSScene* apScene);
    virtual void CleanUpActionActor(BGSScene* apScene);
    virtual void UpdateAction(BGSScene* apScene);

    unsigned int iActorID;
    unsigned short iStartPhase;
    unsigned short iEndPhase;
    unsigned int iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30;
};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    class StopAllActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);
        BGSScene* pParentScene;
    };

    TESQuest* GetParentQuest() const { return pParentQuest; }

    unsigned int uiFlags;
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorBehaviorFlagsA;
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;
    TESQuest* pParentQuest;
};

static inline Actor* CastRefToActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x140590810
BSContainer::ForEachResult BGSScene::StopAllActionsFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction->bActive) {
        NiPointer<TESObjectREFR> spref(pParentScene->GetParentQuest()->GetAliasedRef(apAction->iActorID));
        if ((!spref || !CastRefToActor(spref)) && !apAction->QLoops()) {
            apAction->bActionComplete = true;
        }
        apAction->EndAction(pParentScene);
    }
    if (apAction) {
        apAction->ResetActionData(pParentScene);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140590810

// @f4 0x140590990
namespace f4m_140590990 {
// Checks whether the reference behind a handle may join the owner's group and
// records the answer in the request's result flag.

struct BSHandleRefObject
{
    virtual void V0();
    virtual void DeleteThis();
    long refCount;      // +0x08
};

struct GroupMember
{
    uint8_t unk00[0x1f];
    uint8_t memberFlags;         // +0x1f
};

struct Group
{
    uint8_t  unk00[0x28];
    uint32_t flags;              // +0x28
    uint8_t  unk2c[0x7c];
    void*    members;            // +0xa8
    Group*   parent;             // +0xb0
    uint32_t groupFlags;         // +0xb8
};

class TESObjectREFR
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual struct Group* GetGroup();
    virtual void SetGroup(struct Group* group);
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual bool IsInCombatState(bool any);
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual void V242();
    virtual void V243();
    virtual void V244();
    virtual void V245();
    virtual void ClearGroupState();

    uint8_t  unk08[0x12];
    uint8_t  formType;           // +0x1a
    uint8_t  unk1b[5];
    BSHandleRefObject handleRef; // +0x20
    uint8_t  unk30[0x100];
    uint32_t actorFlags;         // +0x130
    uint8_t  unk134[0x308];
    uint32_t actorFlags2;        // +0x43c
};

struct RefRelease
{
    explicit RefRelease(TESObjectREFR* r) : ref(r) {}
    ~RefRelease()
    {
        BSHandleRefObject* handleRef = &ref->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
            handleRef->DeleteThis();
    }
    TESObjectREFR* ref;
};

struct GroupRequest
{
    Group* owner;
    bool   result;
};

void*  FUN_1405dcf60(void* members, uint32_t* handleOut, uint32_t handle);
void   FUN_14000ac90(void* handle, TESObjectREFR** refOut);
bool   FUN_1402c21f0(Group* group);
int    FUN_14058f5e0(Group* group, TESObjectREFR* ref);
int    FUN_14058c6c0(Group* group, int index, int mode);
void   FUN_14058d8f0(Group* group, int index, int unused, int mode);
GroupMember* FUN_1405d98e0(void* members, int index);
bool   FUN_14058c7a0(Group* group, int index, int mode);
Group* FUN_140eb99b0(void* manager);
int    FUN_140db8920(TESObjectREFR* actor);
extern TESObjectREFR* DAT_1459d6fd0;
extern void* DAT_145aa4388;

static inline bool IsLocked(GroupMember* member)
{
    if (!member)
        return false;
    return (bool)(member->memberFlags & 1);
}

static inline bool GroupFlag6(Group* group, Group* parent)
{
    if (parent)
        return (bool)((parent->groupFlags >> 6) & 1);
    return (bool)((group->groupFlags >> 6) & 1);
}

static inline bool GroupFlag5(Group* group)
{
    if (group->parent)
        return FUN_1402c21f0(group->parent);
    return (bool)((group->groupFlags >> 5) & 1);
}

int FUN_140590990(GroupRequest* request, uint32_t handle)
{
    if (handle != 0xffffffff && request->owner) {
        uint32_t handleCopy;
        void* refHandle = FUN_1405dcf60(request->owner->members, &handleCopy, handle);
        TESObjectREFR* found = 0;
        FUN_14000ac90(refHandle, &found);
        TESObjectREFR* ref = found;
        if (ref) {
            RefRelease release(ref);
            Group* group = ref->GetGroup();
            if (group != request->owner) {
                TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
                if (group) {
                    if (!(group->flags & 1)) {
                        ref->SetGroup(0);
                        group = 0;
                    } else if (GroupFlag5(request->owner)) {
                        int index = FUN_14058f5e0(group, ref);
                        if (index != -1)
                            FUN_14058d8f0(group, FUN_14058c6c0(group, index, 2), 0, 2);
                    }
                }
                if (actor && (actor->IsInCombatState(true) || (actor->actorFlags & 0x1e0000) == 0x80000)) {
                    Group* owner = request->owner;
                    int index = FUN_14058f5e0(owner, actor);
                    if (index != -1)
                        FUN_14058d8f0(owner, FUN_14058c6c0(owner, index, 0), 0, 0);
                }
                if (!(request->owner->flags & 1)) {
                    request->result = false;
                } else if (group) {
                    int index = FUN_14058f5e0(group, actor);
                    GroupMember* member = FUN_1405d98e0(group->members, index);
                    if (IsLocked(member) || FUN_14058c7a0(group, index, 1)
                        || GroupFlag5(group) || !(bool)((group->groupFlags >> 4) & 1)) {
                        request->result = false;
                    } else {
                        if (actor) {
                            actor->ClearGroupState();
                            actor->actorFlags2 &= ~0x10;
                        }
                        group->flags |= 0x100000;
                        ref->SetGroup(0);
                    }
                }
                bool join;
                if (request->result) {
                    join = false;
                } else if (actor && actor == DAT_1459d6fd0) {
                    join = true;
                } else if (group && (bool)((group->flags >> 2) & 1)) {
                    join = true;
                } else {
                    join = false;
                    if (group) {
                        int index = FUN_14058f5e0(group, ref);
                        GroupMember* member = FUN_1405d98e0(group->members, index);
                        if (IsLocked(member) || FUN_14058c7a0(group, index, 1))
                            join = true;
                    }
                    if (!join) {
                        Group* owner = request->owner;
                        int index = FUN_14058f5e0(owner, ref);
                        GroupMember* member = FUN_1405d98e0(owner->members, index);
                        if (IsLocked(member) || FUN_14058c7a0(owner, index, 1))
                            join = true;
                    }
                }
                if (join) {
                    if (actor && actor == DAT_1459d6fd0 && group) {
                        Group* parent = group->parent;
                        bool flag5 = parent ? FUN_1402c21f0(parent) : (bool)((group->groupFlags >> 5) & 1);
                        if (flag5 && GroupFlag6(group, parent)) {
                            group->flags |= 0x400004;
                        } else if (request->owner != FUN_140eb99b0(DAT_145aa4388)
                                   && group != FUN_140eb99b0(DAT_145aa4388)) {
                            group->flags |= 0x100000;
                        }
                        actor->SetGroup(0);
                    }
                    request->result = true;
                } else if (GroupFlag5(request->owner) && actor && FUN_140db8920(actor)) {
                    Group* owner = request->owner;
                    int index = FUN_14058f5e0(owner, ref);
                    GroupMember* member = FUN_1405d98e0(owner->members, index);
                    if (!IsLocked(member) && !FUN_14058c7a0(owner, index, 1))
                        request->result = false;
                }
            }
        }
    }
    return request->result != 0;
}
}   // namespace f4m_140590990

// @f4 0x140590f40
namespace f4m_140590f40 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


class Actor;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public TESForm {
public:
    // src: f4decomp_symbols.json (TESQuest::GetAliasedRef)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 NiTFlags<unsigned int,BGSScene>
template <class T, class Owner>
class NiTFlags {
public:
    T m_uFlags;
};

class BGSScenePhase;
class BGSSceneAction;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown140590f40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A scene: its phases, actors and actions; the members up to its quest.  src: PC_PDB_2019 BGSScene
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    // Finds the speaker and the target among the scene's aliases; fails on an alias that is not an actor.
    // src: PC_PDB_2019 BGSScene::IsDialogueWaitFunctor
    class IsDialogueWaitFunctor {
    public:
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);

        BGSScene* pScene;
        Actor* pSpeaker;
        Actor* pTarget;
        bool bResult;
    };

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    Unknown140590f40Array<BGSScenePhase*> PhasesA;
    Unknown140590f40Array<unsigned int> ActorsA;
    Unknown140590f40Array<unsigned int> ActorFlagsA;
    Unknown140590f40Array<unsigned int> ActorProgressionFlagsA;
    Unknown140590f40Array<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};

// Takes the actor of the alias as the speaker, else as the target; an alias that is not an actor ends the search.
// src: PC_PDB_2019 0x140590f40
BSContainer::ForEachResult BGSScene::IsDialogueWaitFunctor::operator()(unsigned int auiAliasID)
{
    if (auiAliasID != 0xffffffff && pScene) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pScene->pParentQuest->GetAliasedRef(auiAliasID));
        if (spref) {
            Actor* pActor = spref->AsActor();
            if (pActor) {
                if (!pSpeaker) {
                    pSpeaker = pActor;
                } else if (!pTarget) {
                    pTarget = pActor;
                }
            } else {
                bResult = false;
            }
        }
    }
    return bResult ? BSContainer::FOR_EACH_CONTINUE : BSContainer::FOR_EACH_STOP;
}
}   // namespace f4m_140590f40
