#include "f4_common.h"
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "Setting.h"
#include <type_traits>

// src: PC_PDB_2019 0x140e60860
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
class TESNPC;
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer;
extern TESObjectREFR* DAT_1459d6fd0;
extern bool DAT_143733ce0;
extern TESNPC* DAT_1459dad98;
inline TESNPC* GetPlayerNPC() { return DAT_1459dad98; }
extern bool DAT_1458d4b00;

// src: reasoned scope for the thread's allocation context
struct MemoryContext
{
    unsigned int previous;

    explicit MemoryContext(unsigned int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned names for the model update bits and partial process records.
// Only the end of each block of process state is known here.
enum ModelUpdate
{
    kReplaceModel = 1,
    kForceUpdate = 2,
    kQueueHead = 0xC,
    kScale = 0x10,
    kReload3D = 0x20,
    kUpdateEquipment = 0x100,
    kKeepHead = 0x400,
    kResetLimbs = 0x800
};

struct HighProcessData
{
    std::aligned_storage<0x59B, 1>::type runtimeState;
    bool bHeadQueued;
};

struct MiddleHighProcessData
{
    std::aligned_storage<0x4B9, 1>::type animationState;
    bool bLoadGraphs;
};

struct LOADED_REF_DATA
{
    std::aligned_storage<0x20, 8>::type sceneData;
    unsigned char flags;
    bool IsAttached() const { return (flags & 1) != 0; }
};

inline bool TestFlag(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}

struct GameState
{
    std::aligned_storage<0x360, 8>::type gameData;
    unsigned int flags;
};
extern GameState* DAT_145a73360;

// src: reasoned partial scene graph layouts
class NiAVObject : public NiRefObject
{
public:
    std::aligned_storage<0x30, 8>::type sceneLinks;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    void* pCollisionObject;
    uint64_t flags;
};

class BSFaceGenNiNode : public NiAVObject
{
public:
    std::aligned_storage<0x6C, 4>::type faceData;
    unsigned short faceFlags;
};

// src: PC_PDB_2019 0x140e60860
class BSFaceGenAnimationData
{
public:
    void SetDead(bool, bool);
};

class TESObjectCELL
{
public:
    void AttachReference3D(TESObjectREFR*, bool, bool);
};

class PlayerCamera
{
public:
    void Init3rdPersonCamera3D(NiAVObject&);
};
extern PlayerCamera* DAT_1458ceb28;

namespace ActiveTriggers { void IgnoreActiveTriggerDeletion(TESObjectREFR*); }
namespace BSFaceGenUtils { void AttachHeadHelper(const TESNPC*, BSFaceGenNiNode*, TESObjectREFR*, Actor*); }
namespace MagicUtilities { void SendSwitchRaceComplete(Actor&); }

class BSShaderProperty
{
public:
    enum EShaderPropertyFlag { kModelFlag = 28, kNoFilter = 54 };
    static bool SetFlagRecurse(NiAVObject*, EShaderPropertyFlag, bool, bool, EShaderPropertyFlag);
};

class BGSEquipIndex
{
public:
    unsigned int index;
};
extern BGSEquipIndex DAT_1458e2998;
extern BSFixedString DAT_1458d5338;

enum BIPED_OBJECT { kWeapon = 41 };
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    bool SetBipObjectGraphVar(BIPED_OBJECT, const BSFixedString&, int);
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

// src: reasoned scoped copy of the actor's biped pointer
struct BipedRef
{
    BipedAnim* pPtr;

    BipedRef(BipedAnim* ptr) : pPtr(ptr)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
    }

    ~BipedRef()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
};

// src: PC_PDB_2019 0x140e60860
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
};

template<> class BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSAnimationGraphManager* pPtr;
    BSTSmartPointer() : pPtr(NULL) {}
    ~BSTSmartPointer()
    {
        BSAnimationGraphManager* graph = pPtr;
        if (graph && !graph->DecRef())
            delete graph;
    }
};
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphPointer;

class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static bool GetSmartPointer(const Handle&, NiPointer<T>&);

    static bool GetSmartPointer(Handle& handle, NiPointer<T>& out)
    {
        NiPointer<T> resolved;
        bool valid = GetSmartPointer(static_cast<const Handle&>(handle), resolved);
        if (!valid)
            handle.iBits = 0;
        out = resolved;
        return valid;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char) const;
    BSExtraData* head;
    BSExtraData** tail;
    void* presence;
};

class ExtraRefractionProperty : public BSExtraData
{
public:
    float refraction;
};

class ExtraDismemberedLimbs : public BSExtraData
{
public:
    unsigned short limbs;
    unsigned short hiddenLimbs;
};

class ExtraAnimGraphPreload : public BSExtraData, public IAnimationGraphManagerHolder
{
public:
    std::aligned_storage<0x130, 8>::type graphState;
    RefHandle hFurniture;
    unsigned short state;
    bool ready;
};

// src: reasoned scoped read lock
struct BSAutoReadLock
{
    BSReadWriteLock* pLock;
    explicit BSAutoReadLock(BSReadWriteLock* lock) : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList list;
    BSReadWriteLock lock;

    ExtraRefractionProperty* GetRefractionPropertyExtra();
    ExtraDismemberedLimbs* GetDismembermentExtra();
    bool RemoveExtra(unsigned char);
};

// src: reasoned typed dispatch for virtual members missing from the shared declarations
template<class Method, class T> inline Method& Virtual(T* object, unsigned int slot)
{
    return (*reinterpret_cast<Method**>(object))[slot];
}

inline NiAVObject* Get3D(Actor* actor)
{
    return Virtual<NiAVObject* (*)(Actor*)>(actor, 140)(actor);
}

inline NiAVObject* Get3D(Actor* actor, bool firstPerson)
{
    return Virtual<NiAVObject* (*)(Actor*, bool)>(actor, 139)(actor, firstPerson);
}

inline BSFaceGenNiNode* GetFaceNodeSkinned(Actor* actor)
{
    return Virtual<BSFaceGenNiNode* (*)(Actor*)>(actor, 129)(actor);
}

inline const BipedPointer& GetBiped(Actor* actor, bool firstPerson)
{
    return Virtual<const BipedPointer& (*)(Actor*, bool)>(actor, 161)(actor, firstPerson);
}

// src: PC_PDB_2019 0x140e60860
enum IO_TASK_PRIORITY { kDefaultPriority, kImmediate = 7 };
enum SIT_SLEEP_STATE { kClearState = 9 };
unsigned short FUN_140e749a0(const AIProcess*); // GetAll3DUpdateFlags
bool FUN_140e2a340(const AIProcess*); // QUpdateEditorDeadActorModel
void FUN_140e74960(AIProcess*); // ClearAll3DUpdateFlags
void FUN_140e2a330(AIProcess*, bool); // SetEditorDeadActorActive
void FUN_140e6fbc0(AIProcess*, Actor&, SIT_SLEEP_STATE); // ClearFurniture
bool FUN_140e386a0(const AIProcess*, const Actor&, IO_TASK_PRIORITY); // AreInitialSubGraphsLoaded
unsigned int FUN_140e70580(const AIProcess*, BGSEquipIndex); // GetCurrentAmmoCount
BSFaceGenAnimationData* FUN_140e703c0(AIProcess*, Actor&); // GetFaceAnimationData
TESNPC* FUN_140da4320(const Actor*); // GetNPC
RefHandle* FUN_140411410(TESObjectREFR*, RefHandle*); // GetHandle
inline TESNPC* GetBaseNPC(Actor* actor) { return reinterpret_cast<TESNPC*>(actor->data.pObjectReference); }
inline bool GetFaceFlag(Actor* actor) { return TestFlag(actor->uiMoreFlags, 5); }
bool FUN_14081df00(IAnimationGraphManagerHolder*, GraphPointer&); // SetAndReinitializeGraphManager
bool FUN_140e22fe0(ActorState*, unsigned short); // DoSetMoveMode
void FUN_140407d80(TESObjectREFR*); // UpdateReference3D
bool FUN_140408270(TESObjectREFR*); // ReplaceModel
bool FUN_1403f3ae0(const TESObjectREFR*); // GetEditorDead
bool FUN_140e10e50(Actor*); // IsRefractive
void FUN_140d70870(Actor*, NiAVObject*); // InitLightingPropertyPtr
void FUN_1403f85b0(TESObjectREFR*, float); // SetScale
void FUN_140dae080(Actor*, NiAVObject*, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>*); // ScaleSkinBones

class QueuedFile
{
public:
    void QueueMe();
    struct Operations
    {
        void (*destroy)(QueuedFile*, unsigned int);
    };
    const Operations* operations;
    std::aligned_storage<0x28, 8>::type taskState;
    long refCount;
};

extern const QueuedFile::Operations DAT_142d424a8;
void FUN_14067abf0(QueuedFile*, TESNPC*, const RefHandle&, bool, bool, bool, IO_TASK_PRIORITY, QueuedFile*);

class PendingActorHeadData : public QueuedFile
{
public:
    std::aligned_storage<0x50, 8>::type pendingHead;
    unsigned short updateFlags;
};

// AIProcess::DoUpdate3dModel
// src: PC_PDB_2019 0x140e60860
void DoUpdate3dModel(AIProcess* process, Actor* apActor, unsigned short ausUpdateFlags) // Q14: no exception frame
{
    unsigned short flags = FUN_140e749a0(process);
    flags |= ausUpdateFlags;
    if ((!process->pHigh || !flags) && !FUN_140e2a340(process))
        return;

    if (flags & kQueueHead)
    {
        bool allowBackground = !DAT_143733ce0 || apActor == DAT_1459d6fd0 || FUN_140da4320(apActor) == GetPlayerNPC();
        PendingActorHeadData* head = static_cast<PendingActorHeadData*>(
            MemoryManager::Instance().Allocate(sizeof(PendingActorHeadData), 0, false));
        if (head)
        {
            bool faceFlag = GetFaceFlag(apActor);
            TESNPC* npc = GetBaseNPC(apActor);
            RefHandle result;
            FUN_14067abf0(head, npc, RefHandle(*FUN_140411410(apActor, &result)), faceFlag, true,
                allowBackground, kDefaultPriority, NULL);
            head->updateFlags = flags;
            head->operations = &DAT_142d424a8;
            _InterlockedIncrement(&head->refCount);
        }
        else
            head = NULL;
        if (process->pHigh)
            process->pHigh->bHeadQueued = true;
        head->QueueMe();
        if (head && !_InterlockedDecrement(&head->refCount))
            head->operations->destroy(head, 1);
    }
    else
    {
        MemoryContext context(101);
        if (flags & kReload3D)
        {
            NiPointer<BSFaceGenNiNode> spHead;
            if (flags & kKeepHead)
                spHead = GetFaceNodeSkinned(apActor);

            ActiveTriggers::IgnoreActiveTriggerDeletion(apActor);
            Virtual<void (*)(Actor*, NiAVObject*, bool)>(apActor, 136)(apActor, NULL, false);
            ActiveTriggers::IgnoreActiveTriggerDeletion(NULL);

            bool usedPreload = false;
            ExtraDataList* extras = apActor->spExtraList.pPtr;
            ExtraAnimGraphPreload* preload;
            {
                BSAutoReadLock locker(&extras->lock);
                preload = static_cast<ExtraAnimGraphPreload*>(extras->list.GetExtraData(0xCE));
            }
            if (preload && preload->ready)
            {
                NiPointer<TESObjectREFR> spfurniture;
                RefHandles::GetSmartPointer(preload->hFurniture, spfurniture);
                if (spfurniture)
                    FUN_140e6fbc0(process, *apActor, kClearState);

                GraphPointer spgraphManager;
                IAnimationGraphManagerHolder* holder = preload;
                if (Virtual<bool (*)(IAnimationGraphManagerHolder*, GraphPointer&)>(holder, 4)(holder, spgraphManager))
                    FUN_14081df00(apActor, spgraphManager);
                usedPreload = true;
            }

            Virtual<NiAVObject* (*)(Actor*, bool)>(apActor, 134)(apActor, false);
            if ((flags & kKeepHead) && spHead && Get3D(apActor))
                BSFaceGenUtils::AttachHeadHelper(FUN_140da4320(apActor), spHead, apActor, apActor);
            FUN_140e22fe0(apActor, 0);

            if (usedPreload)
            {
                if (FUN_140e386a0(process, *apActor, kImmediate))
                {
                    NiPointer<TESObjectREFR> spfurniture;
                    RefHandles::GetSmartPointer(preload->hFurniture, spfurniture);
                    if (!spfurniture || !Virtual<bool (*)(Actor*, TESObjectREFR*, unsigned int)>(apActor, 205)(apActor, spfurniture, 0))
                    {
                        IAnimationGraphManagerHolder* holder = apActor;
                        Virtual<void (*)(IAnimationGraphManagerHolder*, bool)>(holder, 3)(holder, false);
                    }
                }
                apActor->spExtraList.pPtr->RemoveExtra(0xCE);
            }
            process->pMiddleHigh->bLoadGraphs = !usedPreload && !(DAT_145a73360 && TestFlag(DAT_145a73360->flags, 1));

            if (apActor->pParentCell)
            {
                bool attached = apActor->pLoadedData ? apActor->pLoadedData->IsAttached() : false;
                if (!attached)
                    FUN_140407d80(apActor);
                apActor->pParentCell->AttachReference3D(apActor, false, false);
            }

            {
                BipedRef thirdPerson = GetBiped(apActor, false).pPtr;
                BipedRef firstPerson = GetBiped(apActor, true).pPtr;
                if (thirdPerson.pPtr)
                    thirdPerson.pPtr->SetBipObjectGraphVar(kWeapon, DAT_1458d5338, FUN_140e70580(process, DAT_1458e2998));
                if (firstPerson.pPtr)
                    firstPerson.pPtr->SetBipObjectGraphVar(kWeapon, DAT_1458d5338, FUN_140e70580(process, DAT_1458e2998));

                if (apActor == DAT_1459d6fd0)
                {
                    NiAVObject* firstPersonRoot = Get3D(pPlayer, true);
                    if (Get3D(apActor) != firstPersonRoot)
                    {
                        PlayerCamera* camera = DAT_1458ceb28;
                        camera->Init3rdPersonCamera3D(*Get3D(apActor));
                    }
                }
                MagicUtilities::SendSwitchRaceComplete(*apActor);
            }
        }

        if (FUN_140e2a340(process) || (flags & ~(kQueueHead | kReload3D)))
        {
            NiPointer<NiAVObject> spRoot = Get3D(apActor);
            if (spRoot)
            {
                if ((flags & kReplaceModel) || FUN_140e2a340(process))
                {
                    bool resetForce = false;
                    if ((flags & kForceUpdate) && !DAT_1458d4b00)
                    {
                        DAT_1458d4b00 = true;
                        resetForce = true;
                    }
                    if (FUN_140e2a340(process) || (flags & kResetLimbs))
                    {
                        ExtraDismemberedLimbs* extra = apActor->spExtraList.pPtr->GetDismembermentExtra();
                        if (extra)
                            extra->hiddenLimbs = 0;
                    }
                    FUN_140408270(apActor);
                    if (resetForce)
                        DAT_1458d4b00 = false;

                    BSFaceGenAnimationData* face = FUN_140e703c0(process, *apActor);
                    if (face)
                    {
                        ActorState* state = apActor;
                        bool unconscious = Virtual<int (*)(ActorState*)>(state, 36)(state) == 7;
                        bool dead = Virtual<bool (*)(Actor*, bool)>(apActor, 192)(apActor, false);
                        face->SetDead(dead | unconscious, true);
                        BSFaceGenNiNode* node = GetFaceNodeSkinned(apActor);
                        if (node)
                            node->faceFlags |= 0x100;
                    }
                    if (FUN_1403f3ae0(apActor))
                        FUN_140e2a330(process, false);
                    if (FUN_140e10e50(apActor))
                    {
                        typedef void (*SetRefraction)(Actor*, bool, float);
                        SetRefraction* functions = *reinterpret_cast<SetRefraction**>(apActor);
                        functions[232](apActor, true, apActor->spExtraList.pPtr->GetRefractionPropertyExtra()->refraction);
                    }
                    else
                        Virtual<void (*)(Actor*)>(apActor, 251)(apActor);
                    FUN_140d70870(apActor, Get3D(apActor));
                }

                if (flags & kScale)
                {
                    FUN_1403f85b0(apActor, apActor->usRefScale * 0.01f);
                    FUN_140dae080(apActor, NULL, NULL);
                }
            }
            if (flags & kUpdateEquipment)
                Virtual<void (*)(Actor*)>(apActor, 289)(apActor);
            spRoot = Get3D(apActor);
            if (spRoot)
                spRoot->flags &= ~(uint64_t(1) << 30);
            BSShaderProperty::SetFlagRecurse(Get3D(apActor, false), BSShaderProperty::kModelFlag, true, false, BSShaderProperty::kNoFilter);
        }
    }
    FUN_140e74960(process);
}
