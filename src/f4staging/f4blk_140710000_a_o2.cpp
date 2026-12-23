// src/f4staging/f4blk_140710000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14071a010
namespace f4m_14071a010 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct Created_14071a010;
Created_14071a010* FUN_140723130(void* memory) throw();

struct Owner_14071a010
{
    char pad00[0x30];
    Created_14071a010* created;     // 0x30

    Created_14071a010* FUN_14071a010() throw();
};

Created_14071a010* Owner_14071a010::FUN_14071a010() throw()
{
    Created_14071a010* result = created;
    if (!result)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
        result = memory ? FUN_140723130(memory) : 0;
        created = result;
    }
    return result;
}
}   // namespace f4m_14071a010

// @f4 0x14071a080
namespace f4m_14071a080 {
// The package's own data, for package types 0x12 and 0x13 only; null for the others.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData;

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    TESPackageData* FUN_14071a080() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

TESPackageData* TESPackage::FUN_14071a080() const
{
    if (data.packType != 0x12 && data.packType != 0x13)
        return NULL;
    return packData;
}
}   // namespace f4m_14071a080

// @f4 0x14071a0a0
namespace f4m_14071a0a0 {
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
    uint8_t pad18[0x20 - 0x18];
};

class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    TESObjectREFR* ComputeInitialTarget(Actor* apMob);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071a0a0
TESObjectREFR* TESPackage::ComputeInitialTarget(Actor* apMob)
{
    TESObjectREFR* ref = 0;
    if (pPackTarg) {
        switch (pPackTarg->GetTargType()) {
        case 0: {
            NiPointer<TESObjectREFR> spref = GetRefFromHandle(pPackTarg->GetTargReference());
            ref = spref.m_pObject;
            if (ref)
                ref->DecRefHandle();
            break;
        }
        case 3:
            ref = apMob->GetLinkedRef(0);
            break;
        case 6:
            ref = apMob;
            break;
        }
    }
    return ref;
}
}   // namespace f4m_14071a0a0

// @f4 0x14071a3c0
namespace f4m_14071a3c0 {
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
class TESForm;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    // src: symbol map (TESObjectREFR::GetPackageStartLocationInteriorCell)
    TESObjectCELL* FUN_140482e40() const;

    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;  // b8
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710() const;
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    TESObjectCELL* GetEditorLocationInteriorCell();

    uint8_t padc0[0x300 - 0xc0];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefHandle();
    }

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
    // src: symbol map (PackageLocation::GetLocObject)
    TESForm* FUN_140726790() const;
};

class TESPackage : public TESForm
{
public:
    // src: PC_PDB_2019 (TESPackage::GetLocationCell); the shared symbol map binds that name to 0x14071aed0
    TESObjectCELL* FUN_14071a3c0(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071a3c0 (TESPackage::GetLocationCell)
TESObjectCELL* TESPackage::FUN_14071a3c0(Actor* apActor)
{
    TESObjectCELL* pCell = 0;
    PackageLocation* pLoc = pPackLoc;
    if (pLoc && pLoc->GetLocType() != 2) {
        TESObjectREFR* ref = 0;
        switch (pLoc->GetLocType()) {
            case 1:
                pCell = (TESObjectCELL*)pLoc->FUN_140726790();
                break;
            case 0:
                if (pLoc->GetLocReference())
                    pCell = pLoc->GetLocReference()->parentCell;
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pCell = apActor->GetLinkedRef(0)->parentCell;
                break;
            case 3:
            case 13:
                if (apActor)
                    pCell = apActor->GetEditorLocationInteriorCell();
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pCell = pGeneric->parentCell;
                        pGeneric->DecRefHandle();
                    } else {
                        pCell = apActor->parentCell;
                    }
                }
                break;
            case 8:
            case 9: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
            case 14: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
        }
        if (ref)
            ref->DecRefHandle();
    } else if (apActor) {
        pCell = apActor->FUN_140482e40();
        if (!pCell)
            pCell = apActor->parentCell;
    }
    return pCell;
}
}   // namespace f4m_14071a3c0

// @f4 0x14071a5e0
namespace f4m_14071a5e0 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class DoorTeleportData;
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
class NiPoint3
{
public:
    NiPoint3() {}
    // Q14: the copy is written out member by member; with the implicit copy TESPackage::GetLocationCoord copies
    // its start value with integer moves, saves one register less and keeps its values in other saved registers
    // (different code, 4 bytes longer).
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    // Q14: the assignment is written out member by member; with the implicit assignment
    // TESPackage::GetLocationCoord compiles to the same instructions, but keeps the package location and this in
    // other saved registers.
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
    // table; the slots before it, TESForm's and this class's own, are not used here and carry their number)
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
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69();
    virtual NiPoint3 GetStartingLocation() const;                // 6a

    DoorTeleportData* GetTeleport() const;                       // src: PC_PDB_2019 0x14047fc20
    // src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation)
    // It returns the teleport position of the door this one is linked to, or DAT_145c08da0 without one.
    const NiPoint3& FUN_14047fc40();
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);          // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();              // src: PC_PDB_2019 0x140482e70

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
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071aa30

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members)
    void* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
};

// src: modding-community layout (the pointer to the player character)
extern Actor* DAT_145aa4388;

// src: reasoned name (the point the result starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x14071a5e0
const NiPoint3 TESPackage::GetLocationCoord(Actor* apActor)
{
    // The package's location, and the result with its start value.
    PackageLocation* pLocation = pPackLoc;
    NiPoint3 result(DAT_145c08da0);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a location, or near the package start: the point the actor started its package at.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code (4 bytes longer).
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height 0.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->FUN_140726790());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 8 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->FUN_140726790())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE: {
            // The position of the location's reference; for the player, when that reference has teleport
            // data, the teleport position of the door it is linked to instead.
            TESObjectREFR* pRef = pLocation->GetLocReference();
            if (pRef) {
                result = pRef->location;
                if (apActor == DAT_145aa4388 && pRef->GetTeleport())
                    result = pRef->FUN_14047fc40();
            }
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at (Actor's version of this virtual function returns
            // EditorLocCoord).
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            // While the actor runs this package: the position of the object its process picked as the
            // location, else the actor's own position.
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e2a710() == this) {
                // Q14: the pointer is looked up through the helper, held without ownership and handed to the
                // owning holder inside the found branch. Looked up without the helper, the pointer is zeroed
                // before the handle is fetched, not after it; with one owning holder declared before the test,
                // the release code shared with the alias case moves into this case (4 bytes longer).
                NiPointer<TESObjectREFR> spfound(
                    LookupRefByHandle(apActor->pCurrentProcess->GetGenericLocation()));
                if (spfound) {
                    BSScopedHandleRef<TESObjectREFR> spref(spfound);
                    result = spref->location;
                } else {
                    result = apActor->location;
                }
            }
            break;
        case PACK_LOC_ALIAS_REFERENCE:
        case PACK_LOC_ALIAS_LOCATION:
        case PACK_LOC_ALIAS_REF_COLLECTION: {
            // The position of the package's location reference, which is held counted meanwhile, else the
            // actor's own position.
            // Q14: this case picks the position with a conditional expression and the case above with if/else;
            // if/else here compiles to different code (48 bytes shorter), and so does a conditional expression
            // there (16 bytes shorter).
            BSScopedHandleRef<TESObjectREFR> spref(GetLocationReference(apActor));
            result = spref ? spref->location : apActor->location;
            break;
        }
        }
    }
    return result;
}
}   // namespace f4m_14071a5e0

// @f4 0x14071a8e0
namespace f4m_14071a8e0 {
struct Object;
struct Result0;
struct Type2_e0;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

struct Result0
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* FUN_140728190(unsigned __int64);
float FUN_140325170(Type2_e0*);
unsigned int FUN_1407289b0(unsigned __int64);

unsigned int FUN_14071a8e0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u38;
	if (v0)
	{
	Result0* r0 = FUN_140728190(v0);
	if (r0)
	{
	Type2_e0* v1 = r0->pe0;
	if (r0->pe0->u1a == 0x1b)
	{
	float r1 = FUN_140325170(v1);
	return (unsigned int)(__int64)(r1);
	}
	}
	return FUN_1407289b0(v0);

	}
	return 0;
}
}   // namespace f4m_14071a8e0
