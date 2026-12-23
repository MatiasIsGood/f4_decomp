// src/f4staging/f4blk_140710000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14071a150
namespace f4m_14071a150 {
class TESWorldSpace;
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESPackage;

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

    // src: reasoned name (adds one reference, as IncRefCount does on the engine's other counted classes)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28, the cell flags at 40 and the worldspace at c8)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    // src: reasoned name (the worldspace an exterior cell belongs to; an interior cell has none. The game also
    // has this getter out of line, as TESObjectCELL::GetWorldSpace at 0x140008880)
    TESWorldSpace* GetExteriorWorldSpace() const
    {
        if (IsInterior())
            return 0;
        return worldSpace;
    }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t unk42;             // 42
    uint32_t unk44;             // 44
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    TESWorldSpace* worldSpace;  // c8
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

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

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    TESWorldSpace* GetEditorLocationWorld();          // src: PC_PDB_2019 0x140d75470
    TESObjectCELL* GetEditorLocationInteriorCell();   // src: PC_PDB_2019 0x140d75490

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

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added, or adds one of its own to an object handed
// over as a plain pointer, and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* FUN_140726790() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackage : public TESForm
{
public:
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071aa30

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members)
    void* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
};

// src: reasoned name (0x140482e10: the form kept as the reference's package start location when that form is a
// worldspace, form type 74; null otherwise)
void* GetTypedExtraForm74(const void* apRef);

// src: PC_PDB_2019 0x14071a150
TESWorldSpace* TESPackage::GetLocationWorld(Actor* apActor)
{
    PackageLocation* pLocation = pPackLoc;
    TESWorldSpace* pWorld = 0;
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a location, or near the package start: the worldspace kept as the actor's package start
        // location, else the worldspace the actor is in.
        if (apActor) {
            pWorld = static_cast<TESWorldSpace*>(GetTypedExtraForm74(apActor));
            if (!pWorld)
                pWorld = apActor->GetWorldSpace();
        }
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 8 bytes shorter.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL:
            // The location's object is the cell.
            // Q14: this case returns at once; assigning to pWorld and leaving the switch like the other cases
            // compiles to different code, 4 bytes longer (the interior test and the worldspace load that the two
            // cell cases share then stand in this case, not in the editor location cell case).
            if (pLocation->FUN_140726790())
                return static_cast<TESObjectCELL*>(pLocation->FUN_140726790())->GetExteriorWorldSpace();
            break;
        case PACK_LOC_NEAR_REFERENCE:
            // The worldspace of the location's reference.
            if (pLocation->GetLocReference())
                pWorld = pLocation->GetLocReference()->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The worldspace of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                pWorld = apActor->GetLinkedRef(0)->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
            // The worldspace that is the actor's editor location.
            if (apActor)
                pWorld = apActor->GetEditorLocationWorld();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The worldspace of the cell that is the actor's editor location.
            if (apActor) {
                TESObjectCELL* pCell = apActor->GetEditorLocationInteriorCell();
                if (pCell)
                    pWorld = pCell->GetExteriorWorldSpace();
            }
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            // While the actor runs this package: the worldspace of the object its process picked as the
            // location, else the worldspace the actor is in.
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                // Q14: the looked-up pointer is copied into a second holder that owns the release; a single
                // holder with a destructor, filled by the lookup, is read back from the stack after the calls and
                // compiles to different code, 36 bytes shorter.
                BSScopedHandleRef<TESObjectREFR> spref(
                    LookupRefByHandle(apActor->pCurrentProcess->GetGenericLocation()));
                if (spref)
                    pWorld = spref->GetWorldSpace();
                else
                    pWorld = apActor->GetWorldSpace();
            }
            break;
        case PACK_LOC_ALIAS_REFERENCE:
        case PACK_LOC_ALIAS_LOCATION:
        case PACK_LOC_ALIAS_REF_COLLECTION: {
            // The worldspace of the package's location reference, which is held counted meanwhile, else the
            // worldspace the actor is in.
            BSScopedHandleRef<TESObjectREFR> spref(GetLocationReference(apActor));
            if (spref)
                pWorld = spref->GetWorldSpace();
            else
                pWorld = apActor->GetWorldSpace();
            break;
        }
        }
    }
    return pWorld;
}
}   // namespace f4m_14071a150

// @f4 0x14071ac90
namespace f4m_14071ac90 {
class TESWorldSpace;
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESPackage;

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

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28, the cell flags at 40 and the worldspace at c8)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    // src: reasoned name (the worldspace an exterior cell belongs to; an interior cell has none. The game also
    // has this getter out of line, as TESObjectCELL::GetWorldSpace at 0x140008880)
    TESWorldSpace* GetExteriorWorldSpace() const
    {
        if (IsInterior())
            return 0;
        return worldSpace;
    }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t unk42;             // 42
    uint32_t unk44;             // 44
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    TESWorldSpace* worldSpace;  // c8
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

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

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;   // src: PC_PDB_2019 0x140e2b8e0
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    TESWorldSpace* GetEditorLocationWorld();          // src: PC_PDB_2019 0x140d75470
    TESObjectCELL* GetEditorLocationInteriorCell();   // src: PC_PDB_2019 0x140d75490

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

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);         // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (the same lookup for a handle that is stored in an object and so is not const)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* FUN_140726790() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0; 0xc8 bytes)
class TESPackage : public TESForm
{
public:
    TESWorldSpace* GetSecondLocationWorld(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();   // src: PC_PDB_2019 0x140717ee0

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    // src: modding-community layout (the package flags at 20 and the package type at 24)
    uint32_t packFlags;             // 20
    uint8_t packType;               // 24
    uint8_t unk25;                  // 25
    uint16_t unk26;                 // 26
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members; the member structures are written as plain words)
    void* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
    void* pPackTarg;                // 40  PackageTarget
    void* pIdleCollection;          // 48  BGSIdleCollection
    uint64_t packSched;             // 50  PackageSchedule, 50 to 60
    uint64_t unk58;                 // 58
    void* packConditions;           // 60  TESCondition
    void* pCombatStyle;             // 68  TESCombatStyle
    void* pOwnerQuest;              // 70  TESQuest
    uint64_t OnBegin;               // 78  PackageEventAction, 78 to 90
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t OnEnd;                 // 90  PackageEventAction, 90 to a8
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t OnChange;              // a8  PackageEventAction, a8 to c0
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint32_t ePROCEDURE_TYPE;       // c0
    uint32_t uiRefCount;            // c4
};

// src: RTTI (DialoguePackage: TESPackage at 0)
// src: reasoned name (hTarget: a package of type 0x1c is taken to be of this class, the package of a running
// conversation, and the reference handle it carries at cc to be the reference the conversation is with)
class DialoguePackage : public TESPackage
{
public:
    uint32_t unkc8;                             // c8
    BSPointerHandle<TESObjectREFR> hTarget;     // cc
};

// src: modding-community layout (the pointer to the player character)
extern Actor* DAT_145aa4388;

// src: reasoned name (0x140482e10: the form kept as the reference's package start location when that form is a
// worldspace, form type 74; null otherwise)
void* GetTypedExtraForm74(const void* apRef);

// src: PC_PDB_2019 0x14071ac90
TESWorldSpace* TESPackage::GetSecondLocationWorld(Actor* apActor)
{
    TESWorldSpace* pWorld = 0;
    PackageLocation* pLocation = GetPackageSecondLocation();
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a second location, or near the package start: the worldspace kept as the actor's package start
        // location.
        if (apActor)
            pWorld = static_cast<TESWorldSpace*>(GetTypedExtraForm74(apActor));
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 8 bytes shorter.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL:
            // The location's object is the cell.
            // Q14: this case leaves with a return of the result where the other cases break; with a break here the
            // code is as long but ordered differently (the interior test and the worldspace load that the two cell
            // cases share then stand in this case, not in the editor location cell case).
            if (pLocation->FUN_140726790())
                pWorld = static_cast<TESObjectCELL*>(pLocation->FUN_140726790())->GetExteriorWorldSpace();
            return pWorld;
        case PACK_LOC_NEAR_REFERENCE:
            // The worldspace of the location's reference.
            if (pLocation->GetLocReference())
                pWorld = pLocation->GetLocReference()->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The worldspace of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                pWorld = apActor->GetLinkedRef(0)->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
            // The worldspace that is the actor's editor location.
            if (apActor)
                pWorld = apActor->GetEditorLocationWorld();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The worldspace of the cell that is the actor's editor location.
            if (apActor) {
                TESObjectCELL* pCell = apActor->GetEditorLocationInteriorCell();
                if (pCell)
                    pWorld = pCell->GetExteriorWorldSpace();
            }
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                // While the actor runs this package: the worldspace of the object its process picked as the
                // second location, else the worldspace the actor is in.
                // Q14: the looked-up pointer is copied into a second holder that owns the release; a single
                // holder with a destructor, filled by the lookup, is read back from the stack after the calls and
                // compiles to different code, 16 bytes longer.
                BSScopedHandleRef<TESObjectREFR> spgenericsecondloc(
                    LookupRefByHandle(apActor->pCurrentProcess->GetSecondGenericLocation()));
                if (spgenericsecondloc)
                    pWorld = spgenericsecondloc->GetWorldSpace();
                else
                    pWorld = apActor->GetWorldSpace();
            } else if (apActor == DAT_145aa4388 && packType == 0x1c) {
                // The player under a package of type 0x1c: the worldspace of the reference that package holds.
                // Q14: the same two holders as above.
                BSScopedHandleRef<TESObjectREFR> spref(
                    LookupRefByHandle(static_cast<DialoguePackage*>(this)->hTarget));
                if (spref)
                    pWorld = spref->GetWorldSpace();
            }
            break;
        }
    }
    return pWorld;
}
}   // namespace f4m_14071ac90

// @f4 0x14071aed0
namespace f4m_14071aed0 {
class AIProcess;
class BGSKeyword;
class PackageLocation;
class TESObjectCELL;
class TESObjectREFR;
class Actor;
class TESPackage;

struct ObjectRefHandle {
    uint32_t value;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    uint8_t pad30[0x88];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t padC0[0x240];
    AIProcess* currentProcess;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* ptr;
};

class TESPackage {
public:
    TESObjectCELL* GetLocationCell(Actor* actor);

    uint8_t pad00[0x24];
    uint8_t packType;
    uint8_t pad25[0xA7];
    ObjectRefHandle targetHandle;
};

extern Actor* DAT_145aa4388;

PackageLocation* FUN_140717ee0(TESPackage* package);
int32_t FUN_140726610(PackageLocation* location);
TESObjectCELL* FUN_140726790(PackageLocation* location);
TESObjectREFR* FUN_140726700(PackageLocation* location);
TESObjectCELL* FUN_140d75490(Actor* actor);
TESPackage* FUN_140e2a710(AIProcess* process);
ObjectRefHandle* FUN_140e2b870(AIProcess* process, ObjectRefHandle* outHandle);
bool FUN_14000ac90(const ObjectRefHandle* handle, NiPointer<TESObjectREFR>* outRef);
bool FUN_14000ab60(ObjectRefHandle* handle, NiPointer<TESObjectREFR>* outRef);
TESObjectCELL* FUN_140482e40(Actor* actor);

// src: reasoned name (TESPackage from RTTI; resolves PackageLocation cell for an actor)
TESObjectCELL* TESPackage::GetLocationCell(Actor* actor) {
    TESObjectCELL* result = 0;
    PackageLocation* location = FUN_140717ee0(this);
    if (!location || FUN_140726610(location) == 2) {
        if (actor) {
            result = FUN_140482e40(actor);
        }
        return result;
    }

    switch (FUN_140726610(location)) {
    case 1:
        result = FUN_140726790(location);
        break;
    case 0:
        if (FUN_140726700(location)) {
            result = FUN_140726700(location)->parentCell;
        }
        break;
    case 3:
    case 13:
        if (actor) {
            result = FUN_140d75490(actor);
        }
        break;
    case 6:
        if (actor && actor->GetLinkedRef(0)) {
            result = actor->GetLinkedRef(0)->parentCell;
        }
        break;
    case 4:
    case 5:
        if (actor && actor->currentProcess && FUN_140e2a710(actor->currentProcess) == this) {
            ObjectRefHandle handle;
            ObjectRefHandle* handlePtr = FUN_140e2b870(actor->currentProcess, &handle);
            NiPointer<TESObjectREFR> targetRef;
            FUN_14000ac90(handlePtr, &targetRef);
            if (targetRef.ptr) {
                result = targetRef.ptr->parentCell;
            } else {
                result = actor->parentCell;
            }
        } else if (actor == DAT_145aa4388 && packType == 0x1C) {
            NiPointer<TESObjectREFR> targetRef;
            FUN_14000ab60(&targetHandle, &targetRef);
            if (targetRef.ptr) {
                result = targetRef.ptr->parentCell;
            }
        }
        break;
    default:
        break;
    }

    return result;
}
}   // namespace f4m_14071aed0
