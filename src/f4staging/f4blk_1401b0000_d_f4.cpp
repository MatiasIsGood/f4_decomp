// src/f4staging/f4blk_1401b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1401bd700
namespace f4m_1401bd700 {
class TESForm;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

// Base of the engine's intrusively counted scene objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// Scene graph object.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject
{
};

// Short-lived visual effect.  src: PC_PDB_2019 (class name)
class BSTempEffect : public NiRefObject
{
};

// A counted reference to an NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiPointer& operator=(T* other)
    {
        if (object != other) {
            T* old = object;
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return object; }

    T* object;
};

// Instance data attached to an object instance; counted, deleted through its virtual destructor.
// src: PC_PDB_2019 (class name)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// Object held by a BIPOBJECT at 0x40; counted at 0x10, deleted through its virtual destructor.
// src: reasoned name
class BipedRefCountedData
{
public:
    virtual ~BipedRefCountedData();

    uint64_t unk08;
    long refCount;
};

// A counted pointer to an intrusively counted object.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    T* object;
};

// A form paired with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance
{
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

// Mod attachment data of an object instance.  src: PC_PDB_2019 (class name)
class BGSObjectInstanceExtra
{
public:
    virtual ~BGSObjectInstanceExtra();
};

namespace BSModelDB
{
    // List of model handles kept alive by their owner.  src: PC_PDB_2019 (class name)
    class HandleListHead
    {
    public:
        ~HandleListHead() { Clear(); }

        // src: PC_PDB_2019 0x1401c85b0
        void Clear();

        void* head;
    };
}

// Owner of the effect queue reached through DAT_1458cee98.  src: reasoned name
class TempEffectQueueOwner;

extern TempEffectQueueOwner* DAT_1458cee98;

// Queues the removal of a temporary effect.  src: reasoned description
void FUN_140f0d940(TempEffectQueueOwner* owner, BSTempEffect* effect);

// One equipped biped object of an actor.  src: PC_PDB_2019 (class name)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance parent;
    BGSObjectInstanceExtra* modExtra;
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiPointer<NiAVObject> partClone;
    BSModelDB::HandleListHead handleList;
    BSTSmartPointer<BipedRefCountedData> data40;
    NiPointer<BSTempEffect> tempEffect;
    bool skinned;
};

// src: PC_PDB_2019 0x1401bd700
BIPOBJECT::~BIPOBJECT()
{
    if (tempEffect) {
        FUN_140f0d940(DAT_1458cee98, tempEffect);
        tempEffect = 0;
    }
    delete modExtra;
}
}   // namespace f4m_1401bd700

// @f4 0x1401bd7d0
namespace f4m_1401bd7d0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class TESForm;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_refCount;       // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && AtomicDecrement(&p->m_refCount) == 0)
            delete p;
    }

    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

class BGSObjectInstanceExtra
{
public:
    virtual ~BGSObjectInstanceExtra();
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

class NiAVObject : public NiRefObject {};
class ModelReferenceEffect : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(int)
    {
        T* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            if (AtomicDecrement(&p->m_uiRefCount) == 0)
                p->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

class WeaponAnimationGraphManagerHolder
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();
    char pad08[8];
    volatile long m_uiRefCount;     // 0x10
};

struct HandleListHead { void* pHead; };

struct BIPOBJECT
{
    void Clear();

    BGSObjectInstance Parent;                           // 0x00
    BGSObjectInstanceExtra* pModExtra;                  // 0x10
    TESObjectARMA* pArmorAddon;                         // 0x18
    TESModel* pPart;                                    // 0x20
    BGSTextureSet* pSkinTexture;                        // 0x28
    NiPointer<NiAVObject> spPartClone;                  // 0x30
    HandleListHead HandleList;                          // 0x38
    WeaponAnimationGraphManagerHolder* spObjectGraphManager; // 0x40
    NiPointer<ModelReferenceEffect> spHitEffect;        // 0x48
    bool bSkinned;                                      // 0x50
};

// src: PC_PDB_2019 0x1401bd7d0
void BIPOBJECT::Clear()
{
    if (pModExtra)
    {
        delete pModExtra;
        pModExtra = 0;
    }
    {
        BGSObjectInstance empty(0, 0);
        Parent = empty;
    }
    pArmorAddon = 0;
    pPart = 0;
    pSkinTexture = 0;
    spPartClone = 0;
    if (WeaponAnimationGraphManagerHolder* p = spObjectGraphManager)
    {
        spObjectGraphManager = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            delete p;
    }
    spHitEffect = 0;
    bSkinned = false;
}
}   // namespace f4m_1401bd7d0

// @f4 0x1401bde30
namespace f4m_1401bde30 {
class BGSLocation;
class AIProcess;
class HandleManager;
class TESObjectCELL;
class NiNode;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    IAnimationGraphManagerHolder animationGraphManagerHolder;   // 48
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void RefreshClothExtraDataCache(const Actor& arActor);   // src: PC_PDB_2019 0x140e78fb0
};

// src: PC_PDB_2019 (NiAVObject)
// src: modding-community layout (the parent at 28; 3c virtual functions before the node's DetachChild, none of them
// used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();                  // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();

    void* pName;                // 08
    void* spControllers;        // 10
    void* ppExtra;              // 18
    uint64_t extraCounts;       // 20
    NiNode* m_pkParent;         // 28
};

// src: PC_PDB_2019 (NiNode)
// src: modding-community layout (DetachChild in virtual slot 3d)
class NiNode : public NiAVObject
{
public:
    virtual void DetachChild(NiAVObject* apChild);   // 3d
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0de40
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: PC_PDB_2019 0x1458cee98 (ProcessLists::pinstance)
extern ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    // src: PC_PDB_2019 0x141d70d60
    static bool RemoveObjects(NiAVObject* apObject, bool abRemoveFromWorld, bool abRecurse);
};

namespace BSClothUtils
{
    bool RemoveClothFromWorld(NiAVObject& arObject);   // src: PC_PDB_2019 0x141daaf90
}

namespace
{
    // src: PC_PDB_2019 (anonymous namespace RemoveDecalsFunctor)
    struct RemoveDecalsFunctor
    {
    };
}

// src: PC_PDB_2019 0x1401c7050 (BSVisit::TraverseScenegraphGeometries<RemoveDecalsFunctor>)
void FUN_1401c7050(NiAVObject* apObject, RemoveDecalsFunctor& arFunctor);

// src: PC_PDB_2019 0x14081d450 (IAnimationGraphManagerHolder::Retarget3D)
bool FUN_14081d450(IAnimationGraphManagerHolder* apHolder, bool abForce);

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D);
};

// src: PC_PDB_2019 0x1401bde30
void BipedAnim::RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D)
{
    if (!ap3D)
        return;

    // Take the geometry out of the physics world, and strip its decals while it is still attached.
    bhkWorld::RemoveObjects(ap3D, true, true);
    if (ap3D->m_pkParent) {
        RemoveDecalsFunctor functor;
        FUN_1401c7050(ap3D, functor);
    }
    // Stop the temporary effects playing on the owner.
    DAT_1458cee98->SuspendReferenceTempEffects(ahOwner);

    // Find the owner.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor handed straight to the lookup compiles to different code.
    NiPointer<TESObjectREFR> splookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahOwner, splookup);
    BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);

    // With an owner, its cloth leaves the world too.
    bool doRemoveDecals = false;
    if (spactorRef)
        doRemoveDecals = BSClothUtils::RemoveClothFromWorld(*ap3D);

    // Detach the geometry from its parent node.
    if (ap3D->m_pkParent)
        ap3D->m_pkParent->DetachChild(ap3D);

    if (spactorRef) {
        // Point the owner's animation graphs at its new 3D.
        if (abShouldRetarget3D)
            FUN_14081d450(&spactorRef->animationGraphManagerHolder, true);
        // An actor whose cloth was removed refreshes its cloth data.
        if (doRemoveDecals) {
            // Q14: the actor cast is a conditional expression; an if that sets the pointer compiles to different code.
            Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (pActor && pActor->pCurrentProcess)
                pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);
        }
    }
}
}   // namespace f4m_1401bde30
