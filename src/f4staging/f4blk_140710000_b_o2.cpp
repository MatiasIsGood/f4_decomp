// src/f4staging/f4blk_140710000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14071b0e0
namespace f4m_14071b0e0 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESPackage;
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

// src: PC_PDB_2019 (TESForm; 0x20 bytes, the members of TESPackage start at 20)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (NiPoint3)
// Q14: the copy constructor and the assignment are written out member by member. With the implicit assignment
// TESPackage::GetSecondLocationCoord compiles to the same instructions, but the actor and the result trade their
// saved registers; with the implicit copy constructor its start value is copied through an integer register, one
// saved register less is used and it is 16 bytes longer.
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    TESObjectREFR* GetFirstRefr();                       // src: PC_PDB_2019 0x1403e3270
    void GetWorldXandY(float& arX, float& arY) const;    // src: PC_PDB_2019 0x1403b10f0

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetStartingLocation is slot 106, hexadecimal 6a, of the primary virtual
    // table, the slot in front of SetStartingPosition; the slots before it, TESForm's and this class's own, are
    // not called here and carry their number)
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0a();
    virtual void Unk0b(); virtual void Unk0c(); virtual void Unk0d(); virtual void Unk0e(); virtual void Unk0f();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1a(); virtual void Unk1b(); virtual void Unk1c(); virtual void Unk1d(); virtual void Unk1e();
    virtual void Unk1f(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2a(); virtual void Unk2b(); virtual void Unk2c(); virtual void Unk2d();
    virtual void Unk2e(); virtual void Unk2f(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3a(); virtual void Unk3b(); virtual void Unk3c();
    virtual void Unk3d(); virtual void Unk3e(); virtual void Unk3f(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4a(); virtual void Unk4b();
    virtual void Unk4c(); virtual void Unk4d(); virtual void Unk4e(); virtual void Unk4f(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5a();
    virtual void Unk5b(); virtual void Unk5c(); virtual void Unk5d(); virtual void Unk5e(); virtual void Unk5f();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual NiPoint3 GetStartingLocation() const;        // 6a

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);  // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();      // src: PC_PDB_2019 0x140482e70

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

// src: reasoned name (looks a reference up by its handle and holds it: the lookup adds a reference to an object it
// finds, and the holder drops that reference when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    // The same for a handle that is not const, which the engine looks up with a function of its own.
    explicit BSScopedHandleRef(BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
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

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0; 0xc8 bytes)
class TESPackage : public TESForm
{
public:
    const NiPoint3 GetSecondLocationCoord(Actor* apActor);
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

// src: RTTI (DialoguePackage, a package class of the game with members of its own behind TESPackage's)
// src: reasoned name (the members; a package of type 0x1c is taken to be of this class, and the reference handle
// read at cc to be the reference the conversation is with)
class DialoguePackage : public TESPackage
{
public:
    uint32_t unkc8;                             // c8
    BSPointerHandle<TESObjectREFR> hTarget;     // cc
};

// src: modding-community layout (the pointer to the player character)
extern Actor* DAT_145aa4388;

// src: reasoned name (the point the answer starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x14071b0e0
const NiPoint3 TESPackage::GetSecondLocationCoord(Actor* apActor)
{
    PackageLocation* pLocation = GetPackageSecondLocation();
    // The answer starts as the point declared above and stays that when nothing below applies.
    NiPoint3 result(DAT_145c08da0);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a second location, or near the package start: the point kept as the actor's package start
        // location.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes longer.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height zero.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->FUN_140726790());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 4 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->FUN_140726790())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE:
            // The position of the location's reference.
            if (pLocation->GetLocReference())
                result = pLocation->GetLocReference()->location;
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at: for an actor this virtual gives its EditorLocCoord.
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                // While the actor runs this package: the position of the object its process picked as the second
                // location, else the actor's own position.
                BSScopedHandleRef<TESObjectREFR> spgenericsecondloc(
                    apActor->pCurrentProcess->GetSecondGenericLocation());
                if (spgenericsecondloc)
                    result = spgenericsecondloc->location;
                else
                    result = apActor->location;
            } else if (apActor == DAT_145aa4388 && packType == 0x1c) {
                // The player in a package of type 0x1c, taken to be a conversation package: the position of
                // the reference that package holds.
                BSScopedHandleRef<TESObjectREFR> spref(static_cast<DialoguePackage*>(this)->hTarget);
                if (spref)
                    result = spref->location;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14071b0e0

// @f4 0x14071b380
namespace f4m_14071b380 {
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

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;
class TESPackage;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710() const;
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    FUN_14000ac90(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    TESObjectREFR* GetSecondLocationReference(Actor* apActor);
};

// src: PC_PDB_2019 0x14071b380
TESObjectREFR* TESPackage::GetSecondLocationReference(Actor* apActor)
{
    PackageLocation* pLoc = GetPackageSecondLocation();
    TESObjectREFR* pRef = 0;
    if (pLoc && pLoc->GetLocType() != 2) {
        switch (pLoc->GetLocType()) {
            case 0:
                if (pLoc->GetLocReference())
                    pRef = pLoc->GetLocReference();
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pRef = apActor->GetLinkedRef(0);
                break;
            case 3:
            case 13:
                if (apActor)
                    pRef = apActor;
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetSecondGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pRef = pGeneric;
                        pGeneric->DecRefHandle();
                    } else {
                        pRef = apActor;
                    }
                }
                break;
        }
    } else if (apActor) {
        pRef = apActor;
    }
    return pRef;
}
}   // namespace f4m_14071b380

// @f4 0x14071b530
namespace f4m_14071b530 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

unsigned __int64 FUN_140717f60();
void FUN_14071a3c0(Object*, unsigned __int64);
void FUN_14071aed0(Object*, unsigned __int64);

void FUN_14071b530(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140717f60();
	if (r0 == apThis->u38)
	{
	FUN_14071a3c0(apThis, auiArg1);
	return;
	}
	FUN_14071aed0(apThis, auiArg1);
}
}   // namespace f4m_14071b530

// @f4 0x14071b580
namespace f4m_14071b580 {
struct Arg1;
struct Object;
struct Localm28;
struct Result2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

struct Memberc_Localm28
{
	char data[0x8];
};

struct Localm28
{
	char pad00[0xc];
	Memberc_Localm28 kc;
	char pad14[0xc];
};

struct Result2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

unsigned __int64 FUN_140717f60();
unsigned __int64 FUN_14071a5e0(Object*, void*, unsigned __int64);
Result2* FUN_14071b0e0(Object*, void*, unsigned __int64);

Arg1* FUN_14071b580(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = FUN_140717f60();
	Result2* v0;
	if (r0 == apThis->u38)
	{
	unsigned __int64 r1 = FUN_14071a5e0(apThis, &kLocalm28, auiArg2);
	v0 = (Result2*)r1;
	}
	else
	{
	Result2* r2 = FUN_14071b0e0(apThis, &kLocalm28.kc, auiArg2);
	v0 = (Result2*)r2;
	}
	apArg1->u0 = v0->u0;
	apArg1->u4 = v0->u4;
	apArg1->u8 = v0->u8;
	return apArg1;
}
}   // namespace f4m_14071b580

// @f4 0x14071b5f0
namespace f4m_14071b5f0 {
// TESPackage::GetSearchLocationRadius  // src: PDB 1.10.155
// Returns the radius of the package's current search location, or that of
// the secondary location when the primary one is not active.

extern void* FUN_140717f60(void* aPackage);        // TESPackage::GetPackageSearchLocation  // src: PDB 1.10.155
extern void* FUN_140717ee0(void* aPackage);        // TESPackage::GetPackageSecondLocation  // src: PDB 1.10.155
extern unsigned int FUN_14071a940(void* aPackage, void* aActor); // TESPackage::GetLocationRadius  // src: PDB 1.10.155
extern unsigned int FUN_1407289b0(void* aLocation); // PackageLocation::GetRadius  // src: PDB 1.10.155

// Layout of TESPackage up to the active search-location pointer. // src: PDB 1.10.155
struct TESPackage
{
    char Reserved[0x38];
    void* pPackLoc;
};

unsigned int FUN_14071b5f0(TESPackage* aPackage, void* aActor)
{
    if (FUN_140717f60(aPackage) == aPackage->pPackLoc)
        return FUN_14071a940(aPackage, aActor);

    void* secondLocation = FUN_140717ee0(aPackage);
    if (secondLocation != nullptr)
        return FUN_1407289b0(secondLocation);
    return 0;
}
}   // namespace f4m_14071b5f0

// @f4 0x14071b650
namespace f4m_14071b650 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* FUN_14071b650(Obj* self) { return self->m_type == 16 ? self->m_value : 0; }
}   // namespace f4m_14071b650

// @f4 0x14071b670
namespace f4m_14071b670 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* FUN_14071b670(Obj* self) { return self->m_type == 13 ? self->m_value : 0; }
}   // namespace f4m_14071b670

// @f4 0x14071b690
namespace f4m_14071b690 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* FUN_14071b690(Obj* self) { return self->m_type == 1 ? self->m_value : 0; }
}   // namespace f4m_14071b690

// @f4 0x14071b6b0
namespace f4m_14071b6b0 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* FUN_14071b6b0(Obj* self) { return self->m_type == 14 ? self->m_value : 0; }
}   // namespace f4m_14071b6b0

// @f4 0x14071b6d0
namespace f4m_14071b6d0 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* FUN_14071b6d0(Obj* self) { return self->m_type == 2 ? self->m_value : 0; }
}   // namespace f4m_14071b6d0
