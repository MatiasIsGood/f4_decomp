// src/f4staging/f4blk_140e90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <windows.h>
#include <time.h>
#include <float.h>
#include <type_traits>

// @f4 0x140e97440
namespace f4m_140e97440 {
// The player's constructor. The base classes below are declared only as far as this constructor needs them:
// their own constructors live in other units, so they are declared novtable and Actor forwards to its constructor.

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;
class PlayerCommandTypeEvent;
class PlayerAutoAimActorEvent;
class Actor;
class PlayerCharacter;
struct MemoryManager;
struct GlobalValueEventSource;
struct UserInterface;
struct InputEnableManager;
struct PerkEventSource;
struct WorldManager;
struct AuxiliaryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);   // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);                        // src: symbol map (MemoryManager::Deallocate)
void* FUN_141b3d6c0(size_t size);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

static inline void* AllocateGameMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static inline void FreeGameMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// A spin lock as its constructor leaves it.
struct InitializedSpinLock : BSSpinLock {
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    __forceinline void SetSize(uint32_t count)
    {
        if (count == 0) {
            Clear();
        } else {
            const uint32_t oldSize = base.size;
            if (count != oldSize) {
                const uint32_t capacity = allocator.capacity;
                if (count > capacity) {
                    bool allocated;
                    if (capacity == 0)
                        allocated = FUN_141b10ff0(&allocator, count, sizeof(T));
                    else
                        allocated = FUN_141b11070(&allocator, count, oldSize, 0, 0, sizeof(T));
                    if (!allocated)
                        return;
                }
            }
        }
        base.size = count;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class Event>
class BSTEventSink {
public:
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: PC_PDB_2019 PlayerCharacter
template <class Event>
struct BSTEventSource {
    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(InitializedSpinLock()), notifying(false) {}
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) TESForm {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014(); virtual void Unk015();
    virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019(); virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029(); virtual void Unk030(); virtual void Unk031();
    virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054(); virtual void Unk055();
    virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059(); virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095();
    virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103();
    virtual void Unk104(); virtual void Unk105(); virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109(); virtual void Unk110(); virtual void Unk111();
    virtual void Unk112(); virtual void Unk113(); virtual void Unk114(); virtual void Unk115(); virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123(); virtual void Unk124(); virtual void Unk125(); virtual void Unk126(); virtual void Unk127();
    virtual void Unk128(); virtual void Unk129(); virtual void Unk130(); virtual void Unk131(); virtual void Unk132(); virtual void Unk133(); virtual void Unk134(); virtual void Unk135();
    virtual void Unk136(); virtual void Unk137(); virtual void Unk138(); virtual void Unk139(); virtual void Unk140(); virtual void Unk141(); virtual void Unk142(); virtual void Unk143();
    virtual void Unk144(); virtual void Unk145(); virtual void Unk146(); virtual void Unk147(); virtual void Unk148(); virtual void Unk149(); virtual void Unk150(); virtual void Unk151();
    virtual void Unk152(); virtual void Unk153(); virtual void Unk154(); virtual void Unk155(); virtual void Unk156(); virtual void Unk157(); virtual void Unk158(); virtual void Unk159();
    virtual void Unk160(); virtual void Unk161(); virtual void Unk162(); virtual void Unk163(); virtual void Unk164(); virtual void Unk165(); virtual void Unk166(); virtual void Unk167();
    virtual void Unk168(); virtual void Unk169(); virtual void Unk170(); virtual void Unk171(); virtual void Unk172(); virtual void Unk173(); virtual void Unk174(); virtual void Unk175();
    virtual void Unk176(); virtual void Unk177(); virtual void Unk178(); virtual void Unk179(); virtual void Unk180(); virtual void Unk181(); virtual void Unk182(); virtual void Unk183();
    virtual void Unk184(); virtual void Unk185(); virtual void Unk186(); virtual void Unk187(); virtual void Unk188(); virtual void Unk189(); virtual void Unk190(); virtual void Unk191();
    virtual void Unk192(); virtual void Unk193(); virtual void Unk194(); virtual void Unk195(); virtual void Unk196(); virtual void Unk197(); virtual void Unk198(); virtual void Unk199();
    virtual void SetAIControlled(bool controlled);

    void* unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) BSHandleRefObject {
public:
    virtual void Unk0();
    uint32_t refCount;
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IAnimationGraphManagerHolder {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IKeywordFormBase {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) ActorValueOwner {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) MagicTarget {
public:
    virtual void Unk0();
    void* unk08;
    void* unk10;
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) ActorState {
public:
    virtual void Unk0();
    uint64_t unk08;
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IPostAnimationChannelUpdateFunctor {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class IMovementPlayerControlsFilter {
public:
    virtual void Unk0() = 0;
};

// src: PC_PDB_2019 PlayerCharacter
struct BSPointerHandle {
    uint32_t handle;

    BSPointerHandle() : handle(0) {}
    explicit BSPointerHandle(uint32_t h) : handle(h) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        handle = other.handle;
        return *this;
    }
};

// src: reasoned name (the reference class between TESForm and Actor)
class __declspec(novtable) TESObjectREFR : public TESForm,
                                           public BSHandleRefObject,
                                           public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                                           public BSTEventSink<BSAnimationGraphEvent>,
                                           public BSTEventSink<BGSInventoryListEvent::Event>,
                                           public IAnimationGraphManagerHolder,
                                           public IKeywordFormBase,
                                           public ActorValueOwner {
public:
    std::aligned_storage<0xb0, 8>::type unk060;
};

void FUN_140d6e9a0(Actor* actor, bool backgroundActor);

struct ProcessLists;
extern ProcessLists* DAT_1458cee98;

struct ProcessLists {
    static ProcessLists* GetSingleton() { return DAT_1458cee98; }

    void FUN_140f03950(const BSPointerHandle& handle, uint32_t level);
};

// src: PC_PDB_2019 PlayerCharacter
class __declspec(novtable) Actor : public TESObjectREFR,
                                   public MagicTarget,
                                   public ActorState,
                                   public BSTEventSink<BSMovementDataChangedEvent>,
                                   public BSTEventSink<BSTransformDeltaEvent>,
                                   public BSTEventSink<BSSubGraphActivationUpdate>,
                                   public BSTEventSink<bhkCharacterMoveFinishEvent>,
                                   public BSTEventSink<bhkNonSupportContactEvent>,
                                   public BSTEventSink<bhkCharacterStateChangeEvent>,
                                   public IPostAnimationChannelUpdateFunctor {
public:
    explicit Actor(bool backgroundActor);

    BSPointerHandle FUN_140d89690();
    uint32_t FUN_140d73dd0();

    std::aligned_storage<0xb0, 8>::type unk170;
    PerkEventSource* unk220Storage[22];
    uint32_t unk2d0;
    std::aligned_storage<0x28, 8>::type unk2d8;
    void* unk300;
    std::aligned_storage<0x130, 8>::type unk308;
    uint32_t unk438;
    uint32_t unk43c;
    std::aligned_storage<0x50, 8>::type unk440;
};

// src: PC_PDB_2019 PlayerCharacter
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

// src: PC_PDB_2019 PlayerCharacter
struct NiPoint3A : NiPoint3 {
    float pad;

    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487e0;

extern const BSPointerHandle DAT_1438cce04;
BSPointerHandle FUN_14000a8a0(void* reference);

// src: PC_PDB_2019 PlayerCharacter
struct AITimeStamp {
    float time;

    AITimeStamp() : time(-FLT_MAX) {}
};

// src: PC_PDB_2019 PlayerCharacter
struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
};

extern const BSSoundHandle DAT_143841aa8;

// src: PC_PDB_2019 PlayerCharacter
struct BSTHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const uint32_t* sentinel;
    uint64_t unk20;
    void* entries;

    explicit BSTHashMap(const uint32_t* endSentinel) : capacity(0), freeCount(0), freeIndex(0), sentinel(endSentinel), entries(nullptr) {}
};

extern const uint32_t DAT_1437962ec;
extern const uint32_t DAT_1437962f0;
extern const uint32_t DAT_1437962f4;
extern const uint32_t DAT_1437962f8;
extern const uint32_t DAT_1437962fc;

// src: PC_PDB_2019 PlayerCharacter
struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    AITimeStamp peekTime;
    float unk1c;
    float unk20;
    uint32_t unk24;
    bool unk28;

    PlayerCoverData() : coverLocation(DAT_145c08da0), peekLocation(DAT_145c08da0), unk1c(0.0f), unk20(0.0f), unk24(0), unk28(false) {}
};

// A list head as its constructor leaves it.
template <class T>
struct InitializedList : BSSimpleList<T> {
    InitializedList()
    {
        this->m_item = T();
        this->m_pkNext = nullptr;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class TKey, class TVal>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

// src: symbol map (the map's vtable name)
template <class T>
class DFALL {};

// src: symbol map (the map's vtable name)
template <class TAlloc, class TKey, class TVal>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize = 37)
    {
        m_uiHashSize = hashSize;
        m_uiCount = 0;
        const size_t size = sizeof(NiTMapItem<TKey, TVal>*) * hashSize;
        m_ppkHashTable = static_cast<NiTMapItem<TKey, TVal>**>(FUN_141b3d6c0(size));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*));
    }

    virtual void Unk0();

    uint32_t m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHashTable;
    uint32_t m_uiCount;
};

// src: PC_PDB_2019 PlayerCharacter
template <class TKey, class TVal>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKey, TVal> >, TKey, TVal> {
public:
    NiTMap() {}
};

// src: PC_PDB_2019 PlayerCharacter
struct BSTSmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint64_t inlineItems[2];
    BSTArrayBase base;

    BSTSmallArray() : capacity(0), local(1) { FUN_141b10d00(&base); }
};

// src: PC_PDB_2019 PlayerCharacter
struct PLAYER_TARGET_LOC {
    void* unk00;
    void* unk08;
    void* unk10;
    NiPoint3 location;
    NiPoint3 angle;
    void* unk30;
    void* unk38;
    void* unk40;
    BSPointerHandle unk48;
    BSPointerHandle unk4c;
    uint32_t unk50;
    bool unk54;
    bool unk55;
    bool unk56;
    bool unk57;
    bool unk58;

    PLAYER_TARGET_LOC()
        : unk00(nullptr), unk08(nullptr), unk10(nullptr), location(DAT_145c08da0), angle(DAT_145c08da0), unk30(nullptr),
          unk38(nullptr), unk40(nullptr), unk48(DAT_1438cce04), unk4c(DAT_1438cce04), unk50(0), unk54(false),
          unk55(true), unk56(false), unk57(false), unk58(true)
    {
    }
};

// src: reasoned name (reference-counted scene object)
class NiAVObject {
public:
    virtual void Unk0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 PlayerCharacter
template <class T>
struct NiPointer {
    T* object;

    NiPointer() : object(nullptr) {}

    void Reset()
    {
        T* const released = object;
        if (released) {
            object = nullptr;
            if (_InterlockedDecrement(&released->m_uiRefCount) == 0)
                released->DeleteThis();
        }
    }
};

// src: PC_PDB_2019 PlayerCharacter
struct PlayerActionObject {
    float timer;
    BSPointerHandle reference;
    uint32_t action;

    PlayerActionObject() : timer(-1.0f), reference(DAT_1438cce04), action(16) {}
};

struct GlobalEventOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern GlobalEventOwner* DAT_1458cec18;

struct GlobalValueEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: symbol map (the vtable names of both instantiations)
template <class Event>
class BSTValueEventSource;

template <class Event>
struct BSTValueRequestEvent;

extern GlobalValueEventSource* DAT_145a66348;
extern GlobalValueEventSource DAT_145a66420;
GlobalValueEventSource* FUN_140ac3220(GlobalValueEventSource* source, void* owner);
void FUN_140ef1ec0(void* registrations, BSTValueEventSource<PlayerCommandTypeEvent>* sink);
void FUN_140de9150(BSTValueEventSource<PlayerCommandTypeEvent>* source);

template <>
class BSTValueEventSource<PlayerCommandTypeEvent> : public BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > {
public:
    __forceinline BSTValueEventSource() : value(0), valid(true), lock(InitializedSpinLock())
    {
        GlobalValueEventSource* source = DAT_145a66348;
        if (!source) {
            source = FUN_140ac3220(&DAT_145a66420, &DAT_1458cec18->unk10);
            DAT_145a66348 = source;
        }
        FUN_140ef1ec0(&source->unk10, this);
        FUN_140de9150(this);
    }

    virtual int ProcessEvent(const BSTValueRequestEvent<PlayerCommandTypeEvent>&, void*);

    uint32_t value;
    bool valid;
    InitializedSpinLock lock;
};

extern GlobalValueEventSource* DAT_145a64318;
extern GlobalValueEventSource DAT_145a645c0;
GlobalValueEventSource* FUN_140a57220(GlobalValueEventSource* source, void* owner);
void FUN_140ef1d10(void* registrations, BSTValueEventSource<PlayerAutoAimActorEvent>* sink);
void FUN_140ee1170(BSTValueEventSource<PlayerAutoAimActorEvent>* source);

template <>
class BSTValueEventSource<PlayerAutoAimActorEvent> : public BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent> > {
public:
    __forceinline explicit BSTValueEventSource(uint32_t initialValue) : value(initialValue), valid(true), lock(InitializedSpinLock())
    {
        GlobalValueEventSource* source = DAT_145a64318;
        if (!source) {
            source = FUN_140a57220(&DAT_145a645c0, &DAT_1458cec18->unk10);
            DAT_145a64318 = source;
        }
        FUN_140ef1d10(&source->unk10, this);
        FUN_140ee1170(this);
    }

    virtual int ProcessEvent(const BSTValueRequestEvent<PlayerAutoAimActorEvent>&, void*);

    BSPointerHandle value;
    bool valid;
    InitializedSpinLock lock;
};

// src: PC_PDB_2019 PlayerCharacter
struct BSTOptional {
    uint32_t value[4];
    bool hasValue;

    BSTOptional() : hasValue(false) {}
};

// src: symbol map
class TeleportPath {
public:
    TeleportPath();

    static void* operator new(size_t size) { return AllocateGameMemory(size); }

    std::aligned_storage<0x50, 8>::type unk00;
};

// src: PC_PDB_2019 PlayerCharacter
struct TintEntries {
    BSTArray<void*> entries;

    TintEntries()
    {
        entries.Clear();
        entries.base.size = 0;
    }

    static void* operator new(size_t size) { return AllocateGameMemory(size); }
};

struct DroppedReferenceNode;
void FUN_1400aa980(BSSimpleList<BSPointerHandle>* node);

struct UserInterface {
    std::aligned_storage<0x18, 8>::type unk00;
    std::aligned_storage<0x58, 8>::type menuOpenCloseSource;
    std::aligned_storage<0x58, 8>::type menuModeChangeSource;
};

extern float DAT_145ac7bb0;
extern AuxiliaryManager* DAT_1458ceb28;
extern AuxiliaryManager DAT_145ac8bc0;
AuxiliaryManager* FUN_141248a50(AuxiliaryManager* manager);
void FUN_14124d2f0(AuxiliaryManager* manager, PlayerCharacter* player);
extern WorldManager* DAT_1458e2b30;
extern WorldManager DAT_145ac8b40;
WorldManager* FUN_1409de1f0(WorldManager* manager);
void FUN_140e34d00(void* process, Actor* actor);
void FUN_140436010(BSTEventSink<TESHitEvent>* sink);
void FUN_140153d70(TESForm* form, bool set);
void FUN_140eff9d0(PlayerCharacter* player);
void FUN_141c91e10(Setting* setting);
void FUN_140dc24e0(PlayerCharacter* player);
void FUN_14047f540(PlayerCharacter* player, void* group);
extern void* DAT_1459d6470;
extern UserInterface* DAT_1458d0898;
void FUN_1405d12a0(void* source, BSTEventSink<MenuOpenCloseEvent>* sink);
void FUN_140aa5400(void* source, BSTEventSink<MenuModeChangeEvent>* sink);
void FUN_140c1b510(void* source, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>* sink);
extern InputEnableManager* DAT_1458d0780;
void FUN_141b20890(InputEnableManager* manager, BSTEventSink<UserEventEnabledEvent>* sink);     // src: symbol map (BSInputEnableManager::RegisterForUserEventEnabled)
void FUN_141b20930(InputEnableManager* manager, BSTEventSink<OtherEventEnabledEvent>* sink);    // src: symbol map (BSInputEnableManager::RegisterForOtherEventEnabled)
extern PlayerCharacter* DAT_1459d6fd0;
extern SettingT<GameSettingCollection> DAT_14371ba00;   // src: symbol map (fSortActorDistanceListTimer)
extern SettingT<GameSettingCollection> DAT_14372c088;   // src: symbol map (fDialogueChangeRateFOV)
extern SettingT<INISettingCollection> DAT_143795c88;    // src: symbol map (iPlayerCharacterImagespaceModifierAnimCount)

// src: PC_PDB_2019 PlayerCharacter
class PlayerCharacter : public Actor,
                        public BSTEventSource<BGSActorCellEvent>,
                        public BSTEventSource<BGSActorDeathEvent>,
                        public BSTEventSource<PositionPlayerEvent>,
                        public BSTEventSource<PickRefUpdateEvent>,
                        public BSTEventSink<MenuOpenCloseEvent>,
                        public BSTEventSink<MenuModeChangeEvent>,
                        public BSTEventSink<UserEventEnabledEvent>,
                        public BSTEventSink<OtherEventEnabledEvent>,
                        public BSTEventSink<TESHitEvent>,
                        public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                        public IMovementPlayerControlsFilter {
public:
    PlayerCharacter();
    virtual int ProcessEvent(const BSActiveGraphIfInactiveEvent&, void*);
    virtual int ProcessEvent(const BSAnimationGraphEvent&, void*);
    virtual int ProcessEvent(const BGSInventoryListEvent::Event&, void*);
    virtual int ProcessEvent(const BSMovementDataChangedEvent&, void*);
    virtual int ProcessEvent(const BSTransformDeltaEvent&, void*);
    virtual int ProcessEvent(const BSSubGraphActivationUpdate&, void*);
    virtual int ProcessEvent(const bhkCharacterMoveFinishEvent&, void*);
    virtual int ProcessEvent(const bhkNonSupportContactEvent&, void*);
    virtual int ProcessEvent(const bhkCharacterStateChangeEvent&, void*);
    virtual int ProcessEvent(const MenuOpenCloseEvent&, void*);
    virtual int ProcessEvent(const MenuModeChangeEvent&, void*);
    virtual int ProcessEvent(const UserEventEnabledEvent&, void*);
    virtual int ProcessEvent(const OtherEventEnabledEvent&, void*);
    virtual int ProcessEvent(const TESHitEvent&, void*);
    virtual int ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent&, void*);
    virtual void Unk0();

    void SetAIControlledToPos(bool controlled)
    {
        if (bAiControlledToPos)
            DAT_145ac7bb0 = 0.0f;
        bAiControlledToPos = controlled;
        SetAIControlled(!bAiControlledFromPos && !bAiControlledToPos && !bAiControlledPackage);
    }

    void SetAIControlledFromPos(bool controlled)
    {
        if (bAiControlledFromPos)
            DAT_145ac7bb0 = 0.0f;
        bAiControlledFromPos = controlled;
        SetAIControlled(!bAiControlledFromPos && !bAiControlledToPos && !bAiControlledPackage);
    }

    InitializedSpinLock ActorToDisplayOnHUDLock;
    InitializedSpinLock QuestTargetLock;
    BSTHashMap CrimeGoldMap;
    BSTHashMap StolenItemValueMap;
    PlayerCoverData CoverData;
    BSPointerHandle hCommandWaitMarker;
    BSTHashMap FactionOwnerFriendsMap;
    uint64_t pad6f8;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    BSTArray<BSPointerHandle> CurrentMapMarkers;
    BSTArray<void*> VelocityArray;
    BSTArray<BSPointerHandle> RunesCast;
    BSTArray<void*> pAnimationImageSpaceModifierA;
    BSTArray<void*> pAnimationImageSpaceInstanceA;
    BSTArray<void*> PlayerLights;
    InitializedList<void*> listQuestLog;
    BSTArray<void*> listObjectives;
    BSTHashMap QuestTargets;
    BSTHashMap CurrentSayOnceInfosMap;
    BSTHashMap CurrentSpeechRepeatMap;
    InitializedList<BSPointerHandle> DroppedRefList;
    NiTMap<uint32_t, uint8_t> RandomDoorSpaceMap;
    void* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    BSTSmallArray PipboyAnimSubGraph;
    PLAYER_TARGET_LOC kQueuedTargetLoc;
    PLAYER_TARGET_LOC QueuedFlightLoc;
    uint64_t pad9a8;
    NiPoint3A FlightGridCenter;
    void* pFlightMountPathingSolution;
    const void* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    BSTArray<uint32_t> RumorTopicInfoList;
    uint32_t TestChallangeInfoID;
    void* pClosestConversation;
    void* pAIConversationRunning;
    int32_t iNumberofStealWarnings;
    float fStealWarningTimer;
    int32_t iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    AITimeStamp WarnToLeaveTimeStamp;
    AITimeStamp UsingTeleportDoorTimeStamp;
    NiPointer<NiAVObject> spIronsightsDOFInstance;
    void* pCurrentPrisonFaction;
    uint32_t iJailSentence;
    NiPointer<NiAVObject> spAutoAimDebugSphere;
    void* pCurrHolotape;
    BSSoundHandle soundHand;
    int32_t iVampireFeedDetection;
    uint32_t uiMapMarkerIterator;
    BSPointerHandle hForceActivateRef;
    BSPointerHandle hLoopingActivateRef;
    uint32_t uiDialogueCameraLastSceneID;
    PlayerActionObject PlayerActionObjectsA[15];
    uint32_t eMostRecentAction;
    BSPointerHandle hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTArray<void*> GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    uint32_t uiSecondsToSleepPerUpdate;
    uint32_t uiSleepSeconds;
    NiPointer<NiAVObject> sp1stPersonBipedAnim;
    NiPointer<NiAVObject> sp1stPerson3D;
    void* p1stPersonTorso;
    void* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int32_t ihourstosleep;
    int32_t iAmountStolenSold;
    uint32_t uiValueStolen;
    BSPointerHandle hLastRiddenMount;
    BSPointerHandle hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    uint32_t uiSkillTrainingsThisLevel;
    void* pDefaultClass;
    uint32_t pCrimeCounts[7];
    void* pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint32_t iCharacterSeed;
    void* pLastKnownGoodLocation;
    NiPointer<NiAVObject> sp1stPersonLight;
    NiPointer<NiAVObject> sp3rdPersonLight;
    NiPointer<NiAVObject> spPipboyLight;
    NiPointer<NiAVObject> spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
    BSPointerHandle hHomingTarget;
    float fHomingTargetTimer;
    NiPointer<NiAVObject> spTargeted3D;
    void* pCombatGroup;
    BSTArray<BSPointerHandle> ActorsToDisplayOnTheHUDArray;
    BSTArray<void*> LastOneHandItemArray;
    uint32_t iTeammateCount;
    float fCombatTimer;
    float fYieldTimer;
    float fChaseTimer;
    float fDrawSheatheSafetyTimer;
    uint32_t uiActiveCombatantCount;
    void* pCurrentLocation;
    AITimeStamp fCachedVelocityTimeStamp;
    float fTelekinesisDistance;
    float fCommandTimer;
    float fDialogueCameraChangeRate;
    float fFireWeaponEventTimer;
    uint32_t aeAnimationObjectAction;
    uint32_t eGrabType;
    BSPointerHandle hAssumedIdentity;
    char cMurder;
    uint8_t _PerkCount;
    uint8_t byCharGenFlag;
    void* pResistArrestCrime;
    TintEntries* pTintingData;
    void* pComplexion;
    void* pCharGenRace;
    void* pCurrentAlchemyEffect;
    void* pCurrentTemperingInventoryItem;
    void* pCommandTarget;
    void* pWalkThroughDoor;
    uint32_t eCurrentCommand;
    uint32_t ePlayerDialogueInput;
    const void* pStimpakTarget;
    float fVATSCriticalCharge;
    uint32_t uiVATSCriticalCount;
    uint32_t uiMaxVATSCriticalCount;
    float fTimeBlendingOutFirstPersonOffset;
    BSPointerHandle hLastMagnetismActor;
    NiPoint3 MagnetismActorPos;
    BSPointerHandle hWorkstationBeingLeft;
    BSPointerHandle hActorLeavingWorkstation;
    void* pAllowDialogueCameraScene;
    BSPointerHandle hHelloActor;
    void* pWeaponAmmoRef;
    int32_t EquippingAmmoCount;
    float fDialogueCameraResumeTimer;
    BSPointerHandle hLastUsedPowerArmor;
    TeleportPath* pLastUsedPowerArmorMarkerPath;
    void* pLastUsedThrownWeapon;
    BSSoundHandle hPowerArmorInteriorSoundHandle;
    BSTArray<void*> LockedTerminalsA;
    BSTArray<void*> BoneMapping1stTo3rdA;
    BSTOptional SyncedXPChange;
    uint8_t eQueuedSwitch;
    uint32_t CharGenHUDMode;
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
    bool bPlayingTimeFrozen : 1;
    bool bEverModded : 1;
};

// src: PC_PDB_2019 0x140e97440
PlayerCharacter::PlayerCharacter()
    : Actor(false),
      ActorToDisplayOnHUDLock(InitializedSpinLock()),
      QuestTargetLock(InitializedSpinLock()),
      CrimeGoldMap(&DAT_1437962ec),
      StolenItemValueMap(&DAT_1437962f0),
      hCommandWaitMarker(),
      FactionOwnerFriendsMap(&DAT_1437962f4),
      LastKnownGoodPosition(DAT_145c08da0),
      LastKnownGoodNavmeshPosition(DAT_145c08da0),
      BulletAutoAim(DAT_145c08da0),
      QuestTargets(&DAT_1437962f8),
      CurrentSayOnceInfosMap(&DAT_1437962fc),
      CurrentSpeechRepeatMap(&DAT_1437962fc),
      pCachedWorldspace(nullptr),
      ExteriorPosition(DAT_1438487e0),
      FlightGridCenter(DAT_145c08da0),
      pFlightMountPathingSolution(nullptr),
      pFlightMountPreloadCell(nullptr),
      TestChallangeInfoID(0),
      pClosestConversation(nullptr),
      pCurrentPrisonFaction(nullptr),
      iJailSentence(0),
      pCurrHolotape(nullptr),
      uiMapMarkerIterator(0),
      hForceActivateRef(),
      hLoopingActivateRef(),
      uiDialogueCameraLastSceneID(0),
      eMostRecentAction(15),
      hActorDoingPlayerCommand(),
      GrabUserRotation(DAT_145c08da0),
      hGrabbedObject(DAT_1438cce04),
      fGrabObjectWeight(0.0f),
      fGrabDistance(0.0f),
      uiSleepSeconds(0),
      p1stPersonTorso(nullptr),
      p1stPersonEye(nullptr),
      fEyeHeight(118.0f),
      fEncumberedTimer(0.0f),
      fPowerAttackTimer(0.0f),
      fAutoReloadTimer(-1.0f),
      fPivotToFaceCamera(0.0f),
      ihourstosleep(0),
      iAmountStolenSold(0),
      uiValueStolen(0),
      hLastRiddenMount(),
      hLightTarget(),
      fSortActorDistanceTimer(0.0f),
      fSitHeadingDelta(0.0f),
      hPlayerMapMarker(),
      uiSkillTrainingsThisLevel(0),
      pDefaultClass(nullptr),
      pPendingPoison(nullptr),
      iTotalPlayingTime(0),
      pLastKnownGoodLocation(nullptr),
      hAutoAimActor(DAT_1438cce04.handle),
      hHomingTarget(DAT_1438cce04),
      fHomingTargetTimer(0.0f),
      fDrawSheatheSafetyTimer(-FLT_MAX),
      fTelekinesisDistance(0.0f),
      fDialogueCameraChangeRate(DAT_14372c088.uValue.f),
      fFireWeaponEventTimer(0.0f),
      eGrabType(0),
      hAssumedIdentity(),
      cMurder(0),
      _PerkCount(0),
      byCharGenFlag(0),
      pComplexion(nullptr),
      pCharGenRace(nullptr),
      pCurrentAlchemyEffect(nullptr),
      pCurrentTemperingInventoryItem(nullptr),
      pCommandTarget(nullptr),
      pWalkThroughDoor(nullptr),
      ePlayerDialogueInput(4),
      pStimpakTarget(nullptr),
      fVATSCriticalCharge(0.0f),
      uiVATSCriticalCount(0),
      uiMaxVATSCriticalCount(0),
      fTimeBlendingOutFirstPersonOffset(0.0f),
      hLastMagnetismActor(DAT_1438cce04),
      MagnetismActorPos(DAT_145c08da0),
      hWorkstationBeingLeft(),
      hActorLeavingWorkstation(),
      pAllowDialogueCameraScene(nullptr),
      hHelloActor(DAT_1438cce04),
      EquippingAmmoCount(-1),
      fDialogueCameraResumeTimer(0.0f),
      hLastUsedPowerArmor(),
      pLastUsedThrownWeapon(nullptr)
{
    bForceQuestTargetRepath = false;
    bIsSleeping = false;
    bGreetingPlayer = false;
    bBeenAttacked = false;
    bInsideMemoryHUDMode = false;
    bXPSyncedWithHUDNotification = false;
    bTravelUseDoor = false;
    bTransporting = false;
    bAiControlledPackage = false;
    bReturnToLastKnownGoodPosition = false;
    bIs3rdPersonModelShown = false;
    bHideFirstPersonGeometry = false;
    bAllowEGMCacheClear = true;
    bCrimeReporting = true;
    bAttemptedYieldInCurrentCombat = false;
    bCurrentAlchemyIsPoison = false;
    bPositioning = false;
    bHealthTutorialShown = false;
    bMagickaTutorialShown = false;
    eQueuedSwitch = 0;
    CharGenHUDMode = 0;
    bStaminaTutorialShown = false;
    bGoToJailQueued = false;
    bDoorAutosaveQueued = false;
    bSprintToggled = false;
    bUseHighSpeedLoading = false;
    bSceneActionActive = false;
    bSayingHello = false;
    bDisabledRadio = false;
    bUpdateAutoAimActor = true;
    bAutoReload = true;
    bUsingScopeWithOverlay = false;
    bSteadyingWeapon = false;
    bBlendOutFirstPersonOffset = false;
    bDialogueCameraConsiderResume = false;
    bShouldFollowerSupressIdleChatter = false;
    bIdleChatter = false;
    bSwitchingPerspectives = false;
    bOnElevator = false;
    bSayCommandResponse = false;
    bInLooksMenu = false;
    bPlayingTimeFrozen = false;
    bEverModded = false;

    FUN_140436010(this);
    FUN_140153d70(this, false);

    AuxiliaryManager* auxiliaryManager = DAT_1458ceb28;
    if (!auxiliaryManager) {
        auxiliaryManager = FUN_141248a50(&DAT_145ac8bc0);
        DAT_1458ceb28 = auxiliaryManager;
    }
    FUN_14124d2f0(auxiliaryManager, this);

    if (!DAT_1458e2b30)
        DAT_1458e2b30 = FUN_1409de1f0(&DAT_145ac8b40);

    ProcessLists::GetSingleton()->FUN_140f03950(FUN_140d89690(), FUN_140d73dd0());
    FUN_140e34d00(unk300, this);
    ProcessLists::GetSingleton()->FUN_140f03950(FUN_140d89690(), FUN_140d73dd0());
    BSPointerHandle emptyHandle = FUN_14000a8a0(nullptr);
    hForceActivateRef = emptyHandle;

    if (!bPlayingTimeFrozen)
        iLastPlayingTimeUpdate = GetTickCount64();
    for (int i = 0; i < 7; ++i)
        pCrimeCounts[i] = 0;
    iCharacterSeed = static_cast<uint32_t>(_time64(nullptr));

    PlayerCharacter* __restrict self = this;
    self->SetAIControlledToPos(false);
    self->SetAIControlledFromPos(false);
    unk2d0 &= ~0x400000u;
    FUN_140eff9d0(this);

    bShowQuestItemsInInventory = true;
    bBeingChased = false;
    bEscaping = false;
    MagicFailureSound = DAT_143841aa8;

    while (DroppedRefList.m_pkNext) {
        BSSimpleList<BSPointerHandle>* const next = DroppedRefList.m_pkNext->m_pkNext;
        DroppedRefList.m_pkNext->m_pkNext = nullptr;
        BSSimpleList<BSPointerHandle>* const node = DroppedRefList.m_pkNext;
        if (node) {
            FUN_1400aa980(node);
            FreeGameMemory(node);
        }
        DroppedRefList.m_pkNext = next;
    }
    DroppedRefList.m_item = BSPointerHandle();

    bInsufficientChargeMessageShownL = false;
    bInsufficientChargeMessageShownR = false;
    DAT_14371ba00.uValue.f = 0.0f;
    FUN_141c91e10(&DAT_14371ba00);
    formFlags |= 0x400;
    fDropAngleMod = 0.0f;
    fLastDropAngleMod = 0.0f;
    FUN_140dc24e0(this);

    iNumberofStealWarnings = 0;
    fStealWarningTimer = -1.0f;
    iNumberofPickpocketWarnings = 0;
    fPickPocketWarningTimer = -1.0f;
    WarnToLeaveTimeStamp.time = -FLT_MAX;
    UsingTeleportDoorTimeStamp.time = -FLT_MAX;

    pAnimationImageSpaceModifierA.SetSize(DAT_143795c88.uValue.u);
    pAnimationImageSpaceInstanceA.SetSize(DAT_143795c88.uValue.u);
    for (int index = 0; index < DAT_143795c88.uValue.i; ++index) {
        pAnimationImageSpaceModifierA[index] = nullptr;
        pAnimationImageSpaceInstanceA[index] = nullptr;
    }

    bSpeaking = false;
    kQueuedTargetLoc.unk58 = false;
    QueuedFlightLoc.unk58 = false;
    pCombatGroup = nullptr;
    iTeammateCount = 0;
    fCombatTimer = 0.0f;
    bPlayerInCombat = false;
    uiActiveCombatantCount = 0;
    fYieldTimer = 0.0f;
    fChaseTimer = 0.0f;
    FUN_14047f540(this, DAT_1459d6470);
    pAIConversationRunning = nullptr;
    bHostileDetection = false;
    iVampireFeedDetection = 0;
    spTargeted3D.Reset();
    bTarget3DDistant = false;
    pCurrentLocation = nullptr;

    pPlayerMarkerPath = new TeleportPath;
    pLastUsedPowerArmorMarkerPath = new TeleportPath;

    FUN_1405d12a0(&DAT_1458d0898->menuOpenCloseSource, this);
    FUN_140aa5400(&DAT_1458d0898->menuModeChangeSource, this);
    FUN_140c1b510(&unk220Storage, this);
    FUN_141b20890(DAT_1458d0780, this);
    FUN_141b20930(DAT_1458d0780, this);

    hActorDoingPlayerCommand = DAT_1438cce04;
    aeAnimationObjectAction = 0x35;
    CachedVelocity = DAT_145c08da0;
    hLastRiddenMount = DAT_1438cce04;
    hLightTarget = DAT_1438cce04;
    pResistArrestCrime = nullptr;
    fCommandTimer = 0.0f;
    hCommandWaitMarker = DAT_1438cce04;
    unk43c |= 0x2000;
    DAT_1459d6fd0 = this;
    pTintingData = new TintEntries;
}
}   // namespace f4m_140e97440
