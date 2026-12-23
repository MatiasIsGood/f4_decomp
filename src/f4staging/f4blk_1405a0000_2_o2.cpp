// src/f4staging/f4blk_1405a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <stdint.h>

// @f4 0x1405a2170
namespace f4m_1405a2170 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1405a2170(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1405a2170

// @f4 0x1405a21e0
namespace f4m_1405a21e0 {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CREATURE_SOUNDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CREATURE_SOUND) */);
}
}   // namespace f4m_1405a21e0

// @f4 0x1405a2220
namespace f4m_1405a2220 {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CREATURE_SOUNDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405a2220

// @f4 0x1405a22a0
namespace f4m_1405a22a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1405a22a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1405a22a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1405a22a0

// @f4 0x1405a22e0
namespace f4m_1405a22e0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool FUN_141b10ff0(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool FUN_141b11070(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool FUN_1405a22e0(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::FUN_1405a22e0(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = FUN_141b10ff0(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = FUN_141b11070(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1405a22e0

// @f4 0x1405a24c0
namespace f4m_1405a24c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405a24c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a24c0

// @f4 0x1405a2510
namespace f4m_1405a2510 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405a2510(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a2510

// @f4 0x1405a2560
namespace f4m_1405a2560 {
// An actor's sex.  src: Fallout 3 twin (SEX)
enum SEX {
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// A non-player character form: form type at 0x1a, base data flags at 0x70.  src: modding community (F4SE TESNPC)
class TESNPC {
public:
    SEX GetSex();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t actorBaseFlags;
};

// Female (1) or male (0) for an NPC form (type 0x2d), else none.  src: modding community (F4SE 0.6.23)
SEX TESNPC::GetSex()
{
    if (formType == 0x2D) {
        return static_cast<SEX>(actorBaseFlags & 1);
    }
    return SEX_NONE;
}
}   // namespace f4m_1405a2560

// @f4 0x1405a2580
namespace f4m_1405a2580 {
// Reasoned: a form of type 0x2D whose flag bit 4 (at 0x70) is set.
struct FUN_1405a2580_Form
{
    bool FUN_1405a2580() const;

    uint8_t  unk00[0x1a];
    uint8_t  formType; // 0x1a
    uint8_t  unk1B[0x55];
    uint32_t unk70Low : 4; // 0x70
    uint32_t flag4 : 1;
    uint32_t unk70High : 27;
    bool IsFlag4() const { return (bool)flag4; }
};

bool FUN_1405a2580_Form::FUN_1405a2580() const
{
    if (formType == 0x2D && IsFlag4())
        return true;
    return false;
}
}   // namespace f4m_1405a2580

// @f4 0x1405a25a0
namespace f4m_1405a25a0 {
extern "C" {
    extern void FUN_140149720(void* rcx, int32_t rdx, uint8_t r8, uint8_t r9);
}

struct FUN_1405a25a0_Object
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
};

extern "C" void FUN_1405a25a0(FUN_1405a25a0_Object* self, uint8_t rdx)
{
    if (self->unk1a == 0x2d)
    {
        FUN_1405a25a0_Object* arg_rcx = (FUN_1405a25a0_Object*)((uint8_t*)self + 0x68);
        int32_t arg_rdx = rdx;
        uint8_t arg_r8 = rdx;
        uint8_t arg_r9 = 1;
        int32_t arg_edx = 0x10;
        FUN_140149720(arg_rcx, arg_edx, arg_r8, arg_r9);
    }
}
}   // namespace f4m_1405a25a0

// @f4 0x1405a25d0
namespace f4m_1405a25d0 {
struct ActorValueInfo1405a25d0;

// The actor value singletons (ActorValue global lists).
struct ActorValues1405a25d0 {
    char pad000[0x10];
    ActorValueInfo1405a25d0* value10;   // 010
    char pad018[0x28];
    ActorValueInfo1405a25d0* value40;   // 040
    char pad048[0x50];
    ActorValueInfo1405a25d0* value98;   // 098
    char pad0a0[0xb8];
    ActorValueInfo1405a25d0* value158;  // 158
    char pad160[0x1b0];
    ActorValueInfo1405a25d0* value310;  // 310
};
ActorValues1405a25d0* FUN_14006b1f0();

// TESActorBaseData queries (take the TESActorBaseData base at -0x38).
bool FUN_14014ca70(void* actorData);
bool FUN_14014cab0(void* actorData);
bool FUN_14014cbf0(void* actorData);
bool FUN_14014cc40(void* actorData);
// The base value from the actor value list at +0x70.
float FUN_140054d70(void* values, ActorValueInfo1405a25d0* actorValue);

// The ActorValueOwner interface of TESActorBase (0x38 bytes into the object).
struct ActorValueOwner1405a25d0 {
    void* vftable;          // 00
    char pad08[0x68];
    char baseValues[0x10];  // 70

    char* ActorData() { return reinterpret_cast<char*>(this) - 0x38; }

    float FUN_1405a25d0(ActorValueInfo1405a25d0* actorValue);
};

// src: RTTI - TESActorBase, virtual function slot 1 (ActorValueOwner): the base value of an actor value.
float ActorValueOwner1405a25d0::FUN_1405a25d0(ActorValueInfo1405a25d0* actorValue)
{
    if (actorValue == FUN_14006b1f0()->value10)
    {
        return static_cast<float>(FUN_14014ca70(ActorData()));
    }
    if (actorValue == FUN_14006b1f0()->value40)
    {
        return static_cast<float>(FUN_14014cab0(ActorData()));
    }
    if (actorValue == FUN_14006b1f0()->value98)
    {
        return static_cast<float>(FUN_14014cbf0(ActorData()));
    }
    if (actorValue == FUN_14006b1f0()->value310)
    {
        return static_cast<float>(FUN_14014cc40(ActorData()));
    }
    if (actorValue == FUN_14006b1f0()->value158)
    {
        uint32_t flags = *reinterpret_cast<uint32_t*>(ActorData() + 8);
        return static_cast<float>(static_cast<uint8_t>((flags >> 13) & 3));
    }
    return FUN_140054d70(baseValues, actorValue);
}
}   // namespace f4m_1405a25d0

// @f4 0x1405a2830
namespace f4m_1405a2830 {
// Reasoned: the record that holds this part at 0x11c; its state word is at 0x00.
struct FUN_1405a2830_Outer
{
    int32_t state; // 0x00
};

struct FUN_1405a2830_Inner
{
    bool FUN_1405a2830() const;
};

bool FUN_1405a2830_Inner::FUN_1405a2830() const
{
    const FUN_1405a2830_Outer* outer = reinterpret_cast<const FUN_1405a2830_Outer*>(reinterpret_cast<const char*>(this) - 0x11c);
    return outer->state == 7;
}
}   // namespace f4m_1405a2830

// @f4 0x1405a2850
namespace f4m_1405a2850 {
// src: PC_PDB_2019 0x1405a2850

class Actor;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class MovementControllerNPC;
class BipedAnim;
class SpellItem;

class BGSChangeFlags {
public:
    BGSChangeFlags() : uiChangeFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : uiChangeFlags(auiFlags) {}

    uint32_t uiChangeFlags;
};

class BGSSaveLoadReferencesMap {
public:
    uint8_t aReferencesMapData[0x98];
};

class BGSSaveLoadChangesMap;

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aChangeFlags) const;

    uint8_t aPreReferencesData[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    uint8_t aMidSaveGameData[0x1d8];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

extern BGSSaveLoadGame* DAT_145a73360;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint32_t uiRefCount;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct OBJ_REFR {
    uint8_t aObjRefData[0x30];
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool abNotEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    uint32_t uiMoveFlags;
    uint32_t uiActionFlags;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

template <class T, class Owner>
struct NiTFlags {
    T m_uFlags;
};

class ActorValueStorage {
public:
    uint8_t aStorageData[0x38];
};

struct BSPointerHandleBase {
    uint32_t uiHandle;
};

struct AITimeStamp {
    float fTimeStamp;
};

template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        uint8_t localData[sizeof(T) * N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    BSTSmallArrayHeapAllocator<T, N> allocator;
    BSTArrayBase base;
};

class BSNonReentrantSpinLock {
public:
    uint32_t uiLock;
};

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<uint32_t, Actor> m_uFlags;
    uint8_t aPreMovementData[0x44];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    uint8_t aPostMovementData[0x18];
    ActorValueStorage AVStorage;
    uint8_t aPreTargetHandlesData[0x0c];
    BSPointerHandleBase hDialogueItemTarget;
    BSPointerHandleBase hCurrentCombatTarget;
    BSPointerHandleBase hMyKiller;
    uint8_t aPostKillerData[0x1c];
    AITimeStamp fCalculateVendorFactionTimer;
    uint8_t aPreAddedSpellsData[0x08];
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    uint8_t aPostAddedSpellsData[0x60];
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
};

class TESActorBase {
public:
    bool ShouldRunInitDefaultWorn(TESObjectREFR* apRef);
};

bool TESActorBase::ShouldRunInitDefaultWorn(TESObjectREFR* apRef) {
    bool bResult = true;
    Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
    if (pActor && ((unsigned char)(pActor->uiMoreFlags >> 12) & 1)) {
        bResult = false;
    } else if ((unsigned char)(DAT_145a73360->iGlobalFlags >> 1) & 1) {
        if (((unsigned char)(apRef->iFormFlags >> 21) & 1) &&
            DAT_145a73360->GetChange(apRef, BGSChangeFlags(0x8000020))) {
            bResult = false;
        }
    } else if (pActor &&
               ((unsigned char)(pActor->m_uFlags.m_uFlags >> 26) & 1) &&
               DAT_145a73360->GetChange(apRef, BGSChangeFlags(0x8000020))) {
        bResult = false;
    } else if (apRef->IsDead(true)) {
        if (DAT_145a73360->GetChange(apRef, BGSChangeFlags(0x400))) {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_1405a2850

// @f4 0x1405a2950
namespace f4m_1405a2950 {
struct Object_1405a2950;

struct Object_1405a2950
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x50];
    unsigned char m68; // +0x68
};

extern void* DAT_1458cf080;
extern void* DAT_145a73360;
unsigned char FUN_14011b060(void*, int);
void FUN_140149cd0(void*, int);
bool FUN_140152950(Object_1405a2950*, int);
unsigned char FUN_140cdce40(void*, Object_1405a2950*, int);

bool FUN_1405a2950(Object_1405a2950* apArg1, int apArg2)
{
    if ((FUN_14011b060(DAT_1458cf080, apArg1->m14)) != 0)
    {
        if ((FUN_140cdce40(DAT_145a73360, apArg1, 0)) != 0)
        {
            FUN_140149cd0(&apArg1->m68, apArg2);
            return true;
        }
        return false;
    }
    return FUN_140152950(apArg1, apArg2);
}
}   // namespace f4m_1405a2950

// @f4 0x1405a29d0
namespace f4m_1405a29d0 {
extern "C" void* DAT_1458cf080;
extern "C" void* DAT_145a73360;
extern "C" bool FUN_14011b060(void* self, uint32_t id);
extern "C" bool FUN_140cdcfc0(void* self, void* obj);
extern "C" void FUN_140149ce0(void* self, uint32_t flags);
extern "C" void FUN_1401529b0(void* self, uint32_t flags);

struct Cls_1405a29d0 {
    uint8_t unk00[0x14];
    uint32_t id;
};

extern "C" void FUN_1405a29d0(Cls_1405a29d0* self, uint32_t flags)
{
    if (FUN_14011b060(DAT_1458cf080, self->id)) {
        if (FUN_140cdcfc0(DAT_145a73360, self)) {
            FUN_140149ce0(reinterpret_cast<uint8_t*>(self) + 0x68, flags);
            return;
        }
    }
    FUN_1401529b0(self, flags);
}
}   // namespace f4m_1405a29d0

// @f4 0x1405a2a40
namespace f4m_1405a2a40 {
uint64_t FUN_140152a00();
uint64_t FUN_140149cf0(uint64_t, uint64_t);
uint64_t FUN_140167ce0(uint64_t, uint64_t);
uint64_t FUN_14014cfa0(uint64_t, uint64_t);
class DispatchInterface1405a2a40_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140d09b30(uint64_t, uint64_t, uint32_t);

void FUN_1405a2a40(uint64_t arg1, uint64_t arg2)
{
    FUN_140152a00();
    FUN_140149cf0(arg1 + 0x68, arg2);
    FUN_140167ce0(arg1 + 0xe8, arg2);
    FUN_14014cfa0(arg1 + 0xf8, arg2);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if ((static_cast<uint8_t>((value5 >> 5)) & 1) == 0) {
        return;
    }
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface1405a2a40_53*>(arg1 + 0x120)->Invoke();
    FUN_140d09b30(arg2, callResult5, 0);
    return;
}
}   // namespace f4m_1405a2a40

// @f4 0x1405a2ac0
namespace f4m_1405a2ac0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SourceFile1405a2ac0
{
    char pad00[0x40];
    uint32_t flags;

    bool HasExtraData() const { return ((flags >> 5) & 1) != 0; }
};

struct LoadedForm1405a2ac0
{
    char base00[0x68];
    char component68[0x80];
    char componentE8[0x10];
    char componentF8[0x30];
    char extraData128[8];
};

void FUN_140152a90(LoadedForm1405a2ac0* form, SourceFile1405a2ac0* file);
void FUN_140149dc0(void* component, SourceFile1405a2ac0* file);
void FUN_140167e20(void* component, SourceFile1405a2ac0* file);
void FUN_14014d060(void* component, SourceFile1405a2ac0* file);
void FUN_140d06c40(SourceFile1405a2ac0* file, char* buffer);
void FUN_1401b2e60(void* extraData, char* buffer);

// Loads the form's base data and components, then its extra data when the file has it.
void FUN_1405a2ac0(LoadedForm1405a2ac0* form, SourceFile1405a2ac0* file)
{
    FUN_140152a90(form, file);
    FUN_140149dc0(form->component68, file);
    FUN_140167e20(form->componentE8, file);
    FUN_14014d060(form->componentF8, file);
    if (file->HasExtraData()) {
        char buffer[0x110];
        FUN_140d06c40(file, buffer);
        uint32_t savedContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x62;
        FUN_1401b2e60(form->extraData128, buffer);
        DAT_146a8c9c0 = savedContext;
    }
}
}   // namespace f4m_1405a2ac0

// @f4 0x1405a2b80
namespace f4m_1405a2b80 {
void FUN_140152bb0();

void FUN_1405a2b80(void)
{
    FUN_140152bb0();
    return;
}
}   // namespace f4m_1405a2b80

// @f4 0x1405a2b90
namespace f4m_1405a2b90 {
extern "C" {
extern void* DAT_1458cee98;
extern void* DAT_145aa4388;
extern char DAT_142cb82d8;

void FUN_140f07000(void* queue, void* iterator);
void* FUN_140d702a0(void* state);
void FUN_140e74920(void* target, bool reset);
}

// Stack iterator whose vtable is the Reset3DMobIterator RTTI class.
// src: RTTI (Reset3DMobIterator vtable at 0x142cb82d8)
struct Reset3DMobIterator {
    void* vtable;
    int32_t phase;
    void* owner;
    bool reset;
};

// Global state; the reset callback lives at +0x300.
struct GlobalMobState {
    uint8_t reservedBytes[0x300];
    void* resetHandler;
};

void FUN_1405a2b90(void* owner, bool reset)
{
    if (!reset)
        return;

    Reset3DMobIterator iterator;
    iterator.vtable = &DAT_142cb82d8;
    iterator.phase = 0;
    iterator.owner = owner;
    iterator.reset = reset;

    FUN_140f07000(DAT_1458cee98, &iterator);
    iterator.phase = 1;
    FUN_140f07000(DAT_1458cee98, &iterator);

    if (FUN_140d702a0(DAT_145aa4388) == owner) {
        void* handler = ((GlobalMobState*)DAT_145aa4388)->resetHandler;
        if (handler)
            FUN_140e74920(handler, reset);
    }
}
}   // namespace f4m_1405a2b90

// @f4 0x1405a2c40
namespace f4m_1405a2c40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405a2c40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1405a2c40

// @f4 0x1405a2c70
namespace f4m_1405a2c70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405a2c70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1405a2c70

// @f4 0x1405a2ca0
namespace f4m_1405a2ca0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405a2ca0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a2ca0

// @f4 0x1405a2d20
namespace f4m_1405a2d20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405a2d20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a2d20

// @f4 0x1405a2db0
namespace f4m_1405a2db0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405a2db0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a2db0

// @f4 0x1405a2dd0
namespace f4m_1405a2dd0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405a2dd0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a2dd0

// @f4 0x1405a2e20
namespace f4m_1405a2e20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1405a2e20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a2e20

// @f4 0x1405a2e70
namespace f4m_1405a2e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405a2e70(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405a2e70

// @f4 0x1405a2f10
namespace f4m_1405a2f10 {
class TESForm;
class FormEntryArray;

struct FormEntry1405a2f10 {
    TESForm* form;
};

struct FormTypeCollector1405a2f10 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1405a2f10* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405a2f10(FormTypeCollector1405a2f10* collector, const FormEntry1405a2f10& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405a2f10

// @f4 0x1405a2f50
namespace f4m_1405a2f50 {
void FUN_1400115b0(void* apArg1);

int FUN_1405a2f50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1405a2f50

// @f4 0x1405a2f90
namespace f4m_1405a2f90 {
struct Form_1405a2f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1405a2f90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1405a2f90** form);

struct Functor_1405a2f90
{
    const uint8_t* formType;
    Collector_1405a2f90** collector;

    uint32_t operator()(Form_1405a2f90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1405a2f90(Functor_1405a2f90* self, Form_1405a2f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_1405a2f90
