// src/f4staging/f4blk_141250000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141255850
namespace f4m_141255850 {
class HandleManager;
class TESObjectCELL;
class Actor;
class TESObjectREFR;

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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectACTI: TESBoundObject at 0; its members are not used here)
class TESObjectACTI : public TESBoundObject
{
};

// src: RTTI (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: PC_PDB_2019 0x1403151f0
    bool IsWorkbench(const TESObjectREFR* apRef) const;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047c9a0
    bool IsFurniture() const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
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
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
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
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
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
    void* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>, NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            static_cast<BSHandleRefObject*>(this->m_pObject)->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    // src: PC_PDB_2019 0x14124d2e0
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const;
};

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apResult);

// src: PC_PDB_2019 (PlayerCamera::pinstanceS)
extern PlayerCamera* DAT_1458ceb28;

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Camera/ThirdPersonState.cpp; it captures nothing)
struct lambda_e67d1fa224bd436ede4ab2cd71bd6b6f
{
    bool operator()() const;
};

// src: PC_PDB_2019 0x141255850
// Tells whether the camera's target actor is using a workbench.
bool lambda_e67d1fa224bd436ede4ab2cd71bd6b6f::operator()() const
{
    bool bResult = false;
    // Ask the player camera for the actor it follows.
    BSScopedHandleRef<Actor> spcameraTarget;
    PlayerCamera* pCamera = DAT_1458ceb28;
    if (pCamera && pCamera->GetCameraTarget(spcameraTarget)) {
        AIProcess* pProcess = spcameraTarget->pCurrentProcess;
        if (pProcess) {
            // Find the furniture the actor occupies; the process hands its handle back through a buffer.
            unsigned int uiHandle;
            const BSPointerHandle<TESObjectREFR>* phFurniture =
                reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(
                    AIProcess_GetCurrentFurnitureHandle(pProcess, &uiHandle));
            // Q14: the lookup fills a plain pointer that a second holder takes over; one holder handed straight to the
            // lookup is read back from the stack after every call, and the code differs from the game's.
            BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(*phFurniture));
            // It counts when the reference is a furniture whose base object is a workbench.
            TESFurniture* pFurniture = 0;
            if (spfurniture && spfurniture->IsFurniture())
                pFurniture = static_cast<TESFurniture*>(spfurniture->pObjectReference);
            bResult = pFurniture && pFurniture->IsWorkbench(spfurniture);
        }
    }
    return bResult;
}
}   // namespace f4m_141255850
