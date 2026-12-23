// src/f4staging/f4blk_140710000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14071bb70
namespace f4m_14071bb70 {
class AIProcess;
class Actor;
class NiPoint3;
class PackageLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
class TESWorldSpace;

class NiPoint3 {
public:
    float x,y,z;
    NiPoint3(const NiPoint3 &p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) { x=p.x; y=p.y; z=p.z; return *this; }
};
struct ReferenceCount {
    virtual void Destroy();
    virtual void DeleteThis();
    long count;
    void release() { unsigned n = _InterlockedDecrement(&count); if (!(n & 0x3ff)) DeleteThis(); }
};
struct Form;
struct FormVTable {
    void *baseMethods[30];
    bool (*IsHeadingMarker)(const Form *);
};
struct Form {
    FormVTable *vtable;
    char formData[18];
    unsigned char formType;
};
struct CellData { char header[0x40]; unsigned char flags; };
struct ActorState;
struct StateTable { void *baseMethods[36]; int (*DoGetSitSleepState)(const ActorState *); };
struct ActorState {
    StateTable *vtable;
    int GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};
struct RefVTable { void *baseMethods[265]; bool (*IsAtPoint)(Actor *,const NiPoint3 &,float,bool,bool); };
class TESObjectREFR {
public:
    RefVTable *vtable;
    char formData[18];
    unsigned char formType;
    ReferenceCount handleRefObject;
    char refData[0xb8-0x30];
    TESObjectCELL *pParentCell;
    char transform[16];
    NiPoint3 location;
    Form *pBaseObject;
};
class Actor : public TESObjectREFR {
public:
    char actorBase[0x128-0xe8];
    ActorState state;
    char actorData[0x300-0x130];
    AIProcess *currentProcess;
};
class TESObjectCELL : public CellData {};
template<int,int> class BSUntypedPointerHandle {};
template<class T,class U> class BSPointerHandle {
public:
    unsigned value;
    BSPointerHandle(const BSPointerHandle &h) : value(h.value) {}
    class Pointer {
    public:
        T *ptr;
        Pointer() : ptr(0) {}
        ~Pointer() { if (ptr) ptr->handleRefObject.release(); }
    };
    Pointer get() const;
};
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > RefHandle;
class AIProcess { public: RefHandle FUN_140e753a0() const throw(); };
class TESPackage {
public:
    char formData[0x1c];
    unsigned char packType;
    const NiPoint3 GetSecondLocationCoord(Actor *) throw();
    virtual bool IsActorAtSecondLocation(Actor *,Actor *,bool,float,bool);
};
extern class PackageLocation * FUN_140717ee0(TESPackage *self) throw();
extern int FUN_140726610(PackageLocation const *self) throw();
extern bool FUN_140d755f0(Actor *self) throw();
extern class TESWorldSpace * FUN_14071ac90(TESPackage *self, class Actor * apActor) throw();
extern class TESObjectCELL * FUN_14071aed0(TESPackage *self, class Actor * apActor) throw();
extern class TESWorldSpace * FUN_14040f290(TESObjectREFR const *self) throw();
extern bool FUN_140728300(PackageLocation *self, class Actor * apPackOwner, class TESObjectREFR * apRef, bool & abRefInsideTriggerOut) throw();
extern class TESObjectCELL * FUN_1407270d0(PackageLocation const *self, class Actor & arActor) throw();
extern unsigned int FUN_1407289b0(PackageLocation const *self) throw();
extern class TESObjectREFR * FUN_14071b380(TESPackage *self, class Actor * apActor) throw();
extern bool FUN_14047c9a0(TESObjectREFR const *self) throw();
extern int FUN_140db8920(Actor const *self) throw();
extern class NiPoint3 const & FUN_140e75620(AIProcess const *self) throw();
extern float FUN_140408390(TESObjectREFR const *self) throw();
extern bool FUN_14000ac90(void * aHandle, void * spSmartPointerOut) throw();
template<class T,class U>
inline typename BSPointerHandle<T,U>::Pointer BSPointerHandle<T,U>::get() const {
    Pointer result;
    FUN_14000ac90((void *)this,&result);
    return result;
}
extern Form *DAT_1459d6f18;
extern float DAT_14371b438;
// src: PC_PDB_2019 0x14071bb70
bool TESPackage::IsActorAtSecondLocation(Actor *apMobileObject, Actor *apPackageowner,
                                          bool bignoredistance,float afOtherRadius,bool bInfurniture) {
    if (!apMobileObject) return false;
    Actor *actor = apMobileObject->formType == 65 ? apMobileObject : 0;
    PackageLocation *loc = FUN_140717ee0(this);
    if (!loc) return true;
    if (FUN_140726610(loc)==3 && !FUN_140d755f0(apPackageowner)) return true;
    TESWorldSpace *world = FUN_14071ac90(this,apPackageowner);
    TESObjectCELL *cell = FUN_14071aed0(this,apPackageowner);
    if (cell && !(cell->flags & 1)) cell=0;
    TESWorldSpace *actorWorld=FUN_14040f290(apMobileObject);
    TESObjectCELL *actorCell=apMobileObject->pParentCell;
    if (actorCell && !(actorCell->flags & 1)) actorCell=0;
    if (actorCell) {
        if (actorCell != cell) return false;
        if (FUN_1407270d0(loc,*apMobileObject)) return true;
    } else if (cell || actorWorld != world) return false;
    bool btriggered=false;
    if (FUN_140728300(loc,apPackageowner,apMobileObject,btriggered)) return btriggered;
    PackageLocation *radiusLocation=FUN_140717ee0(this);
    int radius=radiusLocation ? FUN_1407289b0(radiusLocation) : 0;
    bool checkFurniture = radius>0 ? false : bInfurniture;
    if (bignoredistance) radius=0;
    else if (afOtherRadius != -1.0f) radius=static_cast<int>(afOtherRadius);
    bool fixedRadius=false;
    NiPoint3 loccoord=GetSecondLocationCoord(apPackageowner);
    TESObjectREFR *ref=FUN_14071b380(this,apPackageowner);
    if (!radius) {
        if (ref) {
            if (FUN_14047c9a0(ref) && apMobileObject->currentProcess) {
                if (!FUN_140db8920(apPackageowner)) loccoord=FUN_140e75620(apPackageowner->currentProcess);
                radius=20;
                fixedRadius=true;
            } else if (ref->pBaseObject->vtable->IsHeadingMarker(ref->pBaseObject) || ref->pBaseObject == DAT_1459d6f18) {
                radius=20;
                fixedRadius=true;
            } else if (Actor *target=ref->formType==65 ? static_cast<Actor *>(ref) : 0) {
                if (target->state.GetSitSleepState()==7) {
                    radius=90;
                    fixedRadius=true;
                } else radius=static_cast<int>(FUN_140408390(ref))+20;
            } else {
                radius=static_cast<int>(FUN_140408390(ref));
                int type = ref->pBaseObject->formType;
                switch (type) {
                case 27: case 31: case 36: case 37: break;
                default: radius+=20;
                }
                if (radius<0) radius=0;
            }
        } else if (FUN_140726610(loc)==3) { radius=10; fixedRadius=true; }
    }
    float distance=radius ? static_cast<float>(radius) : DAT_14371b438;
    bool result=false;
    if (packType==5 && actorCell && fabsf(apMobileObject->location.z - GetSecondLocationCoord(apPackageowner).z)>100.0f) return false;
    if (checkFurniture && ref && FUN_14047c9a0(ref) && apMobileObject->currentProcess) {
        if (actor) {
            int state=actor->state.GetSitSleepState();
            if ((state==3 || state==7) && actor->currentProcess->FUN_140e753a0().get().ptr==ref) result=true;
        }
    } else if (apMobileObject->vtable->IsAtPoint(apMobileObject,loccoord,distance,!fixedRadius,true)) result=true;
    return result;
}
}   // namespace f4m_14071bb70

// @f4 0x14071bff0
namespace f4m_14071bff0 {
class TESWorldSpace;
class HandleManager;
class DoorTeleportData;
class BGSLocation;
class Actor;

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
// src: modding-community layout (the members; IsHeadingMarker in virtual slot 1E of 4A)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D();
    virtual bool IsHeadingMarker() const;   // 1E
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49();

    // src: reasoned name (form type 41 is a placed actor)
    bool IsActor() const { return formType == 0x41; }

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (virtual slots 4A to C5 are its own)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Unk4A(); virtual void Unk4B(); virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E();
    virtual void Unk4F(); virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53();
    virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58();
    virtual void Unk59(); virtual void Unk5A(); virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D();
    virtual void Unk5E(); virtual void Unk5F(); virtual void Unk60(); virtual void Unk61(); virtual void Unk62();
    virtual void Unk63(); virtual void Unk64(); virtual void Unk65(); virtual void Unk66(); virtual void Unk67();
    virtual void Unk68(); virtual void Unk69(); virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C();
    virtual void Unk6D(); virtual void Unk6E(); virtual void Unk6F(); virtual void Unk70(); virtual void Unk71();
    virtual void Unk72(); virtual void Unk73(); virtual void Unk74(); virtual void Unk75(); virtual void Unk76();
    virtual void Unk77(); virtual void Unk78(); virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B();
    virtual void Unk7C(); virtual void Unk7D(); virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80();
    virtual void Unk81(); virtual void Unk82(); virtual void Unk83(); virtual void Unk84(); virtual void Unk85();
    virtual void Unk86(); virtual void Unk87(); virtual void Unk88(); virtual void Unk89(); virtual void Unk8A();
    virtual void Unk8B(); virtual void Unk8C(); virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F();
    virtual void Unk90(); virtual void Unk91(); virtual void Unk92(); virtual void Unk93(); virtual void Unk94();
    virtual void Unk95(); virtual void Unk96(); virtual void Unk97(); virtual void Unk98(); virtual void Unk99();
    virtual void Unk9A(); virtual void Unk9B(); virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E();
    virtual void Unk9F(); virtual void UnkA0(); virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3();
    virtual void UnkA4(); virtual void UnkA5(); virtual void UnkA6(); virtual void UnkA7(); virtual void UnkA8();
    virtual void UnkA9(); virtual void UnkAA(); virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD();
    virtual void UnkAE(); virtual void UnkAF(); virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2();
    virtual void UnkB3(); virtual void UnkB4(); virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7();
    virtual void UnkB8(); virtual void UnkB9(); virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC();
    virtual void UnkBD(); virtual void UnkBE(); virtual void UnkBF(); virtual void UnkC0(); virtual void UnkC1();
    virtual void UnkC2(); virtual void UnkC3(); virtual void UnkC4(); virtual void UnkC5();

    TESWorldSpace* GetWorldSpace() const;       // src: PC_PDB_2019 0x14040f290
    DoorTeleportData* GetTeleport() const;      // src: PC_PDB_2019 0x14047fc20
    bool IsFurniture() const;                   // src: PC_PDB_2019 0x14047c9a0
    // src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation, a name not bound to its
    // address yet)
    // Answers the teleport position stored with the linked door.
    const NiPoint3& FUN_14047fc40();
    // src: PC_PDB_2019 0x140408390 (TESObjectREFR::GetModelBoundXYSize, a name not bound to its address yet)
    float FUN_140408390();

    // src: reasoned name (the reference as an actor, null when it is not one)
    Actor* GetAsActor();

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
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the block's last 8 bytes
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE, the type Actor::DoGetSitSleepState answers with)
// src: modding-community layout (the two states asked about here; their names are reasoned)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();                  // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    // src: PC_PDB_2019 0x140dc2ac0 (Actor::DoGetSitSleepState, the function an actor has in this slot)
    // src: RTTI (virtual slot 24 of the ActorState part of Actor)
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // 24

    // src: reasoned name (the public way to the state; the virtual function behind it is protected in Actor)
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e75620 (AIProcess::GetFurnitureEntryPosition, a name not bound to its address yet)
    const NiPoint3& FUN_140e75620();
};

// src: RTTI (BSTEventSource<Event>, 58 bytes)
// src: modding-community layout (a lock, three arrays of sinks and a flag)
template <class Event>
class BSTEventSource
{
public:
    uint64_t lock;                          // 00
    void* pSinks;                           // 08
    uint64_t uiSinksCapacity;               // 10
    uint64_t uiSinksCount;                  // 18
    void* pPendingRegisters;                // 20
    uint64_t uiPendingRegistersCapacity;    // 28
    uint64_t uiPendingRegistersCount;       // 30
    void* pPendingUnregisters;              // 38
    uint64_t uiPendingUnregistersCapacity;  // 40
    uint64_t uiPendingUnregistersCount;     // 48
    uint64_t uiNotifying;                   // 50
};

// src: PC_PDB_2019 (Actor: base sub-objects and members up to pCurrentProcess)
// src: modding-community layout (virtual slots C6 and up are its own)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void UnkC6(); virtual void UnkC7(); virtual void UnkC8(); virtual void UnkC9(); virtual void UnkCA();
    virtual void UnkCB(); virtual void UnkCC(); virtual void UnkCD(); virtual void UnkCE(); virtual void UnkCF();
    virtual void UnkD0(); virtual void UnkD1(); virtual void UnkD2(); virtual void UnkD3(); virtual void UnkD4();
    virtual void UnkD5(); virtual void UnkD6(); virtual void UnkD7(); virtual void UnkD8(); virtual void UnkD9();
    virtual void UnkDA(); virtual void UnkDB(); virtual void UnkDC(); virtual void UnkDD(); virtual void UnkDE();
    virtual void UnkDF(); virtual void UnkE0(); virtual void UnkE1(); virtual void UnkE2(); virtual void UnkE3();
    virtual void UnkE4(); virtual void UnkE5(); virtual void UnkE6(); virtual void UnkE7(); virtual void UnkE8();
    virtual void UnkE9(); virtual void UnkEA(); virtual void UnkEB(); virtual void UnkEC(); virtual void UnkED();
    virtual void UnkEE(); virtual void UnkEF(); virtual void UnkF0(); virtual void UnkF1(); virtual void UnkF2();
    virtual void UnkF3(); virtual void UnkF4(); virtual void UnkF5(); virtual void UnkF6(); virtual void UnkF7();
    virtual void UnkF8(); virtual void UnkF9(); virtual void UnkFA(); virtual void UnkFB(); virtual void UnkFC();
    virtual void UnkFD(); virtual void UnkFE(); virtual void UnkFF(); virtual void Unk100(); virtual void Unk101();
    virtual void Unk102(); virtual void Unk103(); virtual void Unk104(); virtual void Unk105(); virtual void Unk106();
    virtual void Unk107(); virtual void Unk108();
    // src: PC_PDB_2019 0x140da2650
    // src: RTTI (virtual slot 109 of Actor)
    // src: modding-community layout (the parameter names)
    virtual bool IsAtPoint(const NiPoint3& arPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);

    BSPointerHandle<TESObjectREFR> GetCurrentTarget();   // src: PC_PDB_2019 0x140d7f650
    // src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel, a name not bound to its address yet)
    int FUN_140db8920();

    // src: PC_PDB_2019 (further base sub-objects, kept as members: six event sinks and a functor with one virtual
    // table pointer each, then four event sources; the two perk events belong to PerkValueEvents)
    void* movementDataChangedEventSink;         // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;              // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;         // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;         // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;           // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;        // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;    // 168  IPostAnimationChannelUpdateFunctor
    BSTEventSource<class MovementMessageUpdateRequestImmediate> movementMessageSource;   // 170
    BSTEventSource<class PerkValueChangedEvent> perkValueChangedSource;                  // 1c8
    BSTEventSource<class PerkEntryUpdatedEvent> perkEntryUpdatedSource;                  // 220
    BSTEventSource<class ActorCPMEvent> actorCPMEventSource;                             // 278
    uint32_t m_uFlags;                          // 2d0
    float fUpdateTargetTimer;                   // 2d4
    NiPoint3 EditorLocCoord;                    // 2d8
    NiPoint3 EditorLocRot;                      // 2e4
    TESForm* pEditorLocForm;                    // 2f0
    BGSLocation* pEditorLocation;               // 2f8
    AIProcess* pCurrentProcess;                 // 300
};

inline Actor* TESObjectREFR::GetAsActor()
{
    return IsActor() ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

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

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : m_spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (m_spObject.m_pObject)
            m_spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return m_spObject.m_pObject; }
    T* operator->() const { return m_spObject.m_pObject; }

    NiPointer<T> m_spObject;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (distance between two points in the XY plane)
inline float GetXYDistance(const NiPoint3& a, const NiPoint3& b)
{
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// src: modding-community layout (the pointer to the player character)
extern Actor* DAT_145aa4388;
// A base object whose references are reached like heading markers.
extern TESForm* DAT_1459d6f18;

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
// src: RTTI (IsActorAtRefTarget in virtual slot 4C)
class TESPackage : public TESForm
{
public:
    virtual void Unk4A(); virtual void Unk4B();
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);   // 4C

    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool);   // src: PC_PDB_2019 0x14071e7e0
};

// src: PC_PDB_2019 0x14071bff0
bool TESPackage::IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius)
{
    if (!apMobileObject)
        return false;

    // The mobile object as an actor, null when its form type is not that of a placed actor; its sit and sleep
    // state is asked further down.
    Actor* pActor = apMobileObject->GetAsActor();
    bool bExactRadius = false;
    // Q14: the looked-up pointer is copied into a second holder that keeps it as a member and owns the release;
    // a smart pointer released by its own destructor, or a holder derived from the pointer class, compiles to
    // different code.
    BSScopedHandleRef<TESObjectREFR> sptargref(LookupRefByHandle(apMobileObject->GetCurrentTarget()));
    if (!sptargref)
        return false;

    // A door that teleports is reached at the teleport position stored with its linked door.
    NiPoint3 targloc = sptargref->location;
    if (sptargref->GetTeleport())
        targloc = sptargref->FUN_14047fc40();

    // Only an interior cell counts as the target's cell; outdoors its worldspace is compared instead.
    TESWorldSpace* pTargetWorld = sptargref->GetWorldSpace();
    TESObjectCELL* pTargetCell = sptargref->parentCell;
    if (pTargetCell && !pTargetCell->IsInterior())
        pTargetCell = 0;

    // The actor must be in the target's interior cell or, outdoors, in the target's worldspace.
    TESWorldSpace* pActorWorld = apMobileObject->GetWorldSpace();
    TESObjectCELL* pActorCell = apMobileObject->parentCell;
    if (pActorCell && pActorCell->IsInterior()) {
        if (pActorCell != pTargetCell)
            return false;
    } else if (pTargetCell || pActorWorld != pTargetWorld) {
        return false;
    }

    // Start from the package's radius; the kind of target can replace it below.
    int iRadius = (int)GetPackageRadiusActorToRefTarget(apMobileObject, false);
    // Q14: the answer goes through a local flag that is declared at this point; declared earlier or later, or
    // set straight from the result of IsAtPoint, it compiles to different code.
    bool bAtTarget = false;
    Actor* pTargetActor = sptargref->GetAsActor();
    SIT_SLEEP_STATE eSitSleepState = pActor->GetSitSleepState();
    if (sptargref->IsFurniture() && apMobileObject->pCurrentProcess) {
        // Furniture is reached within 10 units; at process level 0 the point is the furniture's entry position.
        if (apMobileObject->FUN_140db8920() == 0)
            targloc = apMobileObject->pCurrentProcess->FUN_140e75620();
        iRadius = 10;
        bExactRadius = true;
    } else if (sptargref->pObjectReference->formType == 0x31) {
        // An idle marker is reached within 10 units.
        iRadius = 10;
        bExactRadius = true;
    } else if (iRadius <= 20 && pTargetActor && sptargref != DAT_145aa4388) {
        // Another actor than the player, with a small package radius: 90 units when the target sleeps, 200 when
        // this actor sits, otherwise the target's XY bound size and 20 more.
        if (pTargetActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SLEEPING) {
            iRadius = 90;
            bExactRadius = true;
        } else if (eSitSleepState == SIT_SLEEP_STATE_IS_SITTING) {
            iRadius = 200;
            bExactRadius = true;
        } else {
            iRadius = (int)sptargref->FUN_140408390() + 20;
        }
    } else if (sptargref->pObjectReference->IsHeadingMarker() || sptargref->pObjectReference == DAT_1459d6f18) {
        // A heading marker is reached within 20 units.
        iRadius = 20;
        bExactRadius = true;
    }

    // The actor is at the target when it is within the radius plus the extra radius; the fixed radii above are
    // not expanded.
    if (apMobileObject->IsAtPoint(targloc, (float)(aiExtraRadius + iRadius), !bExactRadius, false))
        bAtTarget = true;

    // A sitting or sleeping actor within 100 units of the furniture's point, measured in the XY plane, is there
    // as well.
    if (sptargref->IsFurniture() && apMobileObject->pCurrentProcess) {
        if (GetXYDistance(targloc, apMobileObject->location) < 100.0f) {
            if (eSitSleepState == SIT_SLEEP_STATE_IS_SITTING || eSitSleepState == SIT_SLEEP_STATE_IS_SLEEPING)
                bAtTarget = true;
        }
    }
    return bAtTarget;
}
}   // namespace f4m_14071bff0
