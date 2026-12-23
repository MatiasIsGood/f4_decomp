// src/f4staging/f4blk_141450000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141457000
namespace f4m_141457000 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3de8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3de8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141457000

// @f4 0x141457080
namespace f4m_141457080 {
// src: reasoned name

extern unsigned char DAT_143822f20[];

void* FUN_141457080()
{
    return DAT_143822f20;
}
}   // namespace f4m_141457080

// @f4 0x141457090
namespace f4m_141457090 {
// src: reasoned name

extern unsigned char DAT_143822ee0[];

void* FUN_141457090()
{
    return DAT_143822ee0;
}
}   // namespace f4m_141457090

// @f4 0x1414570a0
namespace f4m_1414570a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1414570a0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1414570a0

// @f4 0x1414570f0
namespace f4m_1414570f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1414570f0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1414570f0

// @f4 0x141457140
namespace f4m_141457140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141457140(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141457140

// @f4 0x141457190
namespace f4m_141457190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141457190(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141457190

// @f4 0x141457200
namespace f4m_141457200 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 8 as "Component".  src: STRING "Component"
void FUN_141457200(Holder* holder)
{
    holder->sink->Report(8, "Component");
}
}   // namespace f4m_141457200

// @f4 0x141457220
namespace f4m_141457220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141457220(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141457220

// @f4 0x141457240
namespace f4m_141457240 {
extern char DAT_141b45660;

struct Node_141457240 { void* ptr; };

struct Ptr_141457240
{
    void* ptr;
    char* Bool() const { return ptr ? &DAT_141b45660 : 0; }
    bool operator!() const { return ptr == 0; }
};

struct Holder_141457240
{
    Ptr_141457240* first;      // 0x00
    Ptr_141457240** second;    // 0x08

    bool FUN_141457240(Ptr_141457240* other);
};

bool Holder_141457240::FUN_141457240(Ptr_141457240* other)
{
    char* a = &DAT_141b45660;
    if (!first->ptr) a = 0;
    char* b = &DAT_141b45660;
    if (!other->ptr) b = 0;
    if (b == a)
        *second = other;
    return *second == 0;
}
}   // namespace f4m_141457240

// @f4 0x141457280
namespace f4m_141457280 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141457280(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141457280

// @f4 0x141457290
namespace f4m_141457290 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141457290(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141457290

// @f4 0x1414572e0
namespace f4m_1414572e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414572e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414572e0

// @f4 0x141457330
namespace f4m_141457330 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_141457330(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141457330

// @f4 0x141457360
namespace f4m_141457360 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_141457360(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141457360

// @f4 0x1414573c0
namespace f4m_1414573c0 {
// src: GameScript::BasicEventHandler base classes from RTTI.
// GameVM and handler member names follow the public CommonLibF4 GameScript layout.
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

enum BSEventNotifyControl { kContinue, kStop };
template<class Event> class BSTEventSource;
template<class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

namespace GameScript {
    class BasicEventHandler;
    struct FragmentSystem { uint8_t data[1]; };
    struct HandlePolicy { uint8_t data[0xa8]; };
    struct ObjectBindPolicy { uint8_t data[0xe0]; };
}

extern GameScript::BasicEventHandler* DAT_145add3b8;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Buffer> struct BSTSDMTraits { typedef T value_type; };
template<class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T, template<class> class Buffer = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T> > > {
    BSTSingletonSDM() { DAT_145add3b8 = static_cast<T*>(this); }
};

namespace BSScript {
    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        long refCount;
    };
}

template<class T>
struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

class GameVM {
public:
    uint8_t beforeImpl[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> impl;
    uint8_t beforePolicies[0x1e0 - 0xb8];
    GameScript::HandlePolicy handlePolicy;
    GameScript::ObjectBindPolicy objectBindPolicy;
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* DAT_1458d3308;

namespace GameScript {
class BasicEventHandler :
    public BSTSingletonSDM<BasicEventHandler>,
    public BSTEventSink<BGSLocationLoadedEvent>,
    public BSTEventSink<BGSOnPlayerCompanionDismiss>,
    public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    public BSTEventSink<BGSOnPlayerFallLongDistances>,
    public BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    public BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    public BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    public BSTEventSink<BGSOnPlayerModRobotEvent>,
    public BSTEventSink<BGSOnPlayerSwimmingEvent>,
    public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    public BSTEventSink<BGSOnSpeechChallengeAvailable>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event>,
    public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    public BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    public BSTEventSink<TESActivateEvent>,
    public BSTEventSink<TESActorLocationChangeEvent>,
    public BSTEventSink<TESBookReadEvent>,
    public BSTEventSink<TESCellAttachDetachEvent>,
    public BSTEventSink<TESCellFullyLoadedEvent>,
    public BSTEventSink<TESCombatEvent>,
    public BSTEventSink<TESCommandModeCompleteCommandEvent>,
    public BSTEventSink<TESCommandModeEnterEvent>,
    public BSTEventSink<TESCommandModeExitEvent>,
    public BSTEventSink<TESCommandModeGiveCommandEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTEventSink<TESDeferredKillEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESEnterBleedoutEvent>,
    public BSTEventSink<TESEnterSneakingEvent>,
    public BSTEventSink<TESEscortWaitStartEvent>,
    public BSTEventSink<TESEscortWaitStopEvent>,
    public BSTEventSink<TESExitFurnitureEvent>,
    public BSTEventSink<TESFurnitureEvent>,
    public BSTEventSink<TESGrabReleaseEvent>,
    public BSTEventSink<TESConsciousnessEvent>,
    public BSTEventSink<TESLimbCrippleEvent>,
    public BSTEventSink<TESLoadGameEvent>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<TESLockChangedEvent>,
    public BSTEventSink<TESObjectLoadedEvent>,
    public BSTEventSink<TESObjectREFRTranslationEvent>,
    public BSTEventSink<TESOnPCDialogueTargetEvent>,
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESPickpocketFailedEvent>,
    public BSTEventSink<TESQuestInitEvent>,
    public BSTEventSink<TESResetEvent>,
    public BSTEventSink<TESSellEvent>,
    public BSTEventSink<TESSpellCastEvent>,
    public BSTEventSink<TESSwitchRaceCompleteEvent>,
    public BSTEventSink<TESTrapHitEvent>,
    public BSTEventSink<TESTriggerEnterEvent>,
    public BSTEventSink<TESTriggerLeaveEvent>,
    public BSTEventSink<Workshop::ItemDestroyedEvent>,
    public BSTEventSink<Workshop::ItemMovedEvent>,
    public BSTEventSink<Workshop::ItemPlacedEvent>,
    public BSTEventSink<Workshop::ItemRepairedEvent>,
    public BSTEventSink<Workshop::ItemGrabbedEvent>,
    public BSTEventSink<Workshop::PowerOffEvent>,
    public BSTEventSink<Workshop::PowerOnEvent>,
    public BSTEventSink<WorkshopNPCTransferEvent>,
    public BSTEventSink<Workshop::WorkshopModeEvent>
{
public:
    BasicEventHandler(GameVM& owner);
    virtual ~BasicEventHandler();
    virtual BSEventNotifyControl ProcessEvent(const BGSLocationLoadedEvent&, BSTEventSource<BGSLocationLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCompanionDismiss&, BSTEventSource<BGSOnPlayerCompanionDismiss>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerEnterVertibirdEvent&, BSTEventSource<BGSOnPlayerEnterVertibirdEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFallLongDistances&, BSTEventSource<BGSOnPlayerFallLongDistances>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFireWeaponEvent&, BSTEventSource<BGSOnPlayerFireWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerHealTeammateEvent&, BSTEventSource<BGSOnPlayerHealTeammateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModArmorWeaponEvent&, BSTEventSource<BGSOnPlayerModArmorWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCreateRobotEvent&, BSTEventSource<BGSOnPlayerCreateRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModRobotEvent&, BSTEventSource<BGSOnPlayerModRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerSwimmingEvent&, BSTEventSource<BGSOnPlayerSwimmingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerUseWorkBenchEvent&, BSTEventSource<BGSOnPlayerUseWorkBenchEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnSpeechChallengeAvailable&, BSTEventSource<BGSOnSpeechChallengeAvailable>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event&, BSTEventSource<PlayerDifficultySettingChanged::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyTransmitterDetectionEvent&, BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent&, BSTEventSource<TESActiveEffectApplyRemoveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActivateEvent&, BSTEventSource<TESActivateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActorLocationChangeEvent&, BSTEventSource<TESActorLocationChangeEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESBookReadEvent&, BSTEventSource<TESBookReadEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellAttachDetachEvent&, BSTEventSource<TESCellAttachDetachEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellFullyLoadedEvent&, BSTEventSource<TESCellFullyLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCombatEvent&, BSTEventSource<TESCombatEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeCompleteCommandEvent&, BSTEventSource<TESCommandModeCompleteCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent&, BSTEventSource<TESCommandModeEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent&, BSTEventSource<TESCommandModeExitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeGiveCommandEvent&, BSTEventSource<TESCommandModeGiveCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent&, BSTEventSource<TESDeathEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeferredKillEvent&, BSTEventSource<TESDeferredKillEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent&, BSTEventSource<TESDestructionStageChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterBleedoutEvent&, BSTEventSource<TESEnterBleedoutEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterSneakingEvent&, BSTEventSource<TESEnterSneakingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStartEvent&, BSTEventSource<TESEscortWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStopEvent&, BSTEventSource<TESEscortWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESExitFurnitureEvent&, BSTEventSource<TESExitFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent&, BSTEventSource<TESFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESGrabReleaseEvent&, BSTEventSource<TESGrabReleaseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESConsciousnessEvent&, BSTEventSource<TESConsciousnessEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent&, BSTEventSource<TESLimbCrippleEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLockChangedEvent&, BSTEventSource<TESLockChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectLoadedEvent&, BSTEventSource<TESObjectLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectREFRTranslationEvent&, BSTEventSource<TESObjectREFRTranslationEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOnPCDialogueTargetEvent&, BSTEventSource<TESOnPCDialogueTargetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent&, BSTEventSource<TESOpenCloseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESPickpocketFailedEvent&, BSTEventSource<TESPickpocketFailedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestInitEvent&, BSTEventSource<TESQuestInitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESResetEvent&, BSTEventSource<TESResetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSellEvent&, BSTEventSource<TESSellEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSpellCastEvent&, BSTEventSource<TESSpellCastEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSwitchRaceCompleteEvent&, BSTEventSource<TESSwitchRaceCompleteEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTrapHitEvent&, BSTEventSource<TESTrapHitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerEnterEvent&, BSTEventSource<TESTriggerEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent&, BSTEventSource<TESTriggerLeaveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemDestroyedEvent&, BSTEventSource<Workshop::ItemDestroyedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemMovedEvent&, BSTEventSource<Workshop::ItemMovedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemPlacedEvent&, BSTEventSource<Workshop::ItemPlacedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemRepairedEvent&, BSTEventSource<Workshop::ItemRepairedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemGrabbedEvent&, BSTEventSource<Workshop::ItemGrabbedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOffEvent&, BSTEventSource<Workshop::PowerOffEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOnEvent&, BSTEventSource<Workshop::PowerOnEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const WorkshopNPCTransferEvent&, BSTEventSource<WorkshopNPCTransferEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent&, BSTEventSource<Workshop::WorkshopModeEvent>*);

    GameVM* gameVM;
    FragmentSystem* fragmentSystem;
    HandlePolicy* handlePolicy;
    ObjectBindPolicy* objectBindPolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
};

static_assert(sizeof(BasicEventHandler) == 0x220, "event handler layout");

BasicEventHandler::BasicEventHandler(GameVM& owner) :
    gameVM(&owner),
    fragmentSystem(&owner.fragmentSystem),
    handlePolicy(&owner.handlePolicy),
    objectBindPolicy(&owner.objectBindPolicy),
    vm()
{
    BSScript::IVirtualMachine* implementation = DAT_1458d3308->impl.ptr;
    if (implementation) {
        _InterlockedIncrement(&implementation->refCount);
        vm.ptr = implementation;
    }
}
}
}   // namespace f4m_1414573c0

// @f4 0x141457780
namespace f4m_141457780 {
class EventHandlerReference {
public:
    virtual ~EventHandlerReference();
    volatile long referenceCount;
};

extern const void* const DAT_142db43f0[];
extern const void* const DAT_142db4408[];
extern const void* const DAT_142db4420[];
extern const void* const DAT_142db4438[];
extern const void* const DAT_142db4450[];
extern const void* const DAT_142db4468[];
extern const void* const DAT_142db4480[];
extern const void* const DAT_142db4498[];
extern const void* const DAT_142db44b0[];
extern const void* const DAT_142db44c8[];
extern const void* const DAT_142db44e0[];
extern const void* const DAT_142db44f8[];
extern const void* const DAT_142db4510[];
extern const void* const DAT_142db4528[];
extern const void* const DAT_142db4540[];
extern const void* const DAT_142db4558[];
extern const void* const DAT_142db4570[];
extern const void* const DAT_142db4588[];
extern const void* const DAT_142db45a0[];
extern const void* const DAT_142db45b8[];
extern const void* const DAT_142db45d0[];
extern const void* const DAT_142db45e8[];
extern const void* const DAT_142db4600[];
extern const void* const DAT_142db4618[];
extern const void* const DAT_142db4630[];
extern const void* const DAT_142db4648[];
extern const void* const DAT_142db4660[];
extern const void* const DAT_142db4678[];
extern const void* const DAT_142db4690[];
extern const void* const DAT_142db46a8[];
extern const void* const DAT_142db46c0[];
extern const void* const DAT_142db46d8[];
extern const void* const DAT_142db46f0[];
extern const void* const DAT_142db4708[];
extern const void* const DAT_142db4720[];
extern const void* const DAT_142db4738[];
extern const void* const DAT_142db4750[];
extern const void* const DAT_142db4768[];
extern const void* const DAT_142db4780[];
extern const void* const DAT_142db4798[];
extern const void* const DAT_142db47b0[];
extern const void* const DAT_142db47c8[];
extern const void* const DAT_142db47e0[];
extern const void* const DAT_142db47f8[];
extern const void* const DAT_142db4810[];
extern const void* const DAT_142db4828[];
extern const void* const DAT_142db4840[];
extern const void* const DAT_142db4858[];
extern const void* const DAT_142db4870[];
extern const void* const DAT_142db4888[];
extern const void* const DAT_142db48a0[];
extern const void* const DAT_142db48b8[];
extern const void* const DAT_142db48d0[];
extern const void* const DAT_142db48e8[];
extern const void* const DAT_142db4900[];
extern const void* const DAT_142db4918[];
extern const void* const DAT_142db4930[];
extern const void* const DAT_142db4948[];
extern const void* const DAT_142db4960[];
extern const void* const DAT_142db4978[];
extern const void* const DAT_142db4990[];
extern const void* const DAT_142db49a8[];
extern const void* const DAT_142d2a440[];
extern const void* const DAT_142db43d8[];
extern const void* const DAT_142db43c0[];
extern const void* const DAT_142db43a8[];
extern const void* const DAT_142db4390[];
extern const void* const DAT_142db4378[];
extern const void* const DAT_142d3e8f0[];
extern const void* const DAT_142db4360[];
extern const void* const DAT_142d358b0[];
extern const void* const DAT_142d11228[];
extern const void* const DAT_142d11210[];
extern const void* const DAT_142db4348[];
extern const void* const DAT_142db4330[];
extern const void* const DAT_142cfa168[];
extern const void* const DAT_142db4318[];
extern const void* const DAT_142db4300[];
extern const void* const DAT_142db42e8[];
extern const void* const DAT_142db42d0[];
extern const void* const DAT_142c66350[];
extern const void* const DAT_142db42b8[];
extern const void* const DAT_142db42a0[];
extern const void* const DAT_142db4288[];
extern const void* const DAT_142db4270[];
extern const void* const DAT_142d2a338[];
extern const void* const DAT_142d33ea0[];
extern const void* const DAT_142db4258[];
extern const void* const DAT_142db4240[];
extern const void* const DAT_142db4228[];
extern const void* const DAT_142cf2490[];
extern const void* const DAT_142db4210[];
extern const void* const DAT_142db41f8[];
extern const void* const DAT_142db41e0[];
extern const void* const DAT_142db41c8[];
extern const void* const DAT_142db41b0[];
extern const void* const DAT_142c66368[];
extern const void* const DAT_142db4198[];
extern const void* const DAT_142d58b40[];
extern const void* const DAT_142db4180[];
extern const void* const DAT_142d19608[];
extern const void* const DAT_142d195f0[];
extern const void* const DAT_142db4168[];
extern const void* const DAT_142db4150[];
extern const void* const DAT_142db4138[];
extern const void* const DAT_142db4120[];
extern const void* const DAT_142db4108[];
extern const void* const DAT_142db40f0[];
extern const void* const DAT_142db40d8[];
extern const void* const DAT_142db40c0[];
extern const void* const DAT_142db40a8[];
extern const void* const DAT_142d2a248[];
extern const void* const DAT_142db4090[];
extern const void* const DAT_142db4078[];
extern const void* const DAT_142db4060[];
extern const void* const DAT_142db4048[];
extern const void* const DAT_142db4030[];
extern const void* const DAT_142db4018[];
extern const void* const DAT_142db4000[];
extern const void* const DAT_142db3fe8[];
extern const void* const DAT_142db3fd0[];
extern const void* const DAT_142db3fb8[];
extern const void* const DAT_142db3fa0[];
extern const void* const DAT_142db3f88[];
extern void* DAT_145add3b8;

// src: RTTI GameScript::BasicEventHandler; resets event interfaces and releases the owned reference.
void DestroyBasicEventHandler(void* object) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[0] = DAT_142db43f0;
    vtables[1] = DAT_142db4408;
    vtables[2] = DAT_142db4420;
    vtables[3] = DAT_142db4438;
    vtables[4] = DAT_142db4450;
    vtables[5] = DAT_142db4468;
    vtables[6] = DAT_142db4480;
    vtables[7] = DAT_142db4498;
    vtables[8] = DAT_142db44b0;
    vtables[9] = DAT_142db44c8;
    vtables[10] = DAT_142db44e0;
    vtables[11] = DAT_142db44f8;
    vtables[12] = DAT_142db4510;
    vtables[13] = DAT_142db4528;
    vtables[14] = DAT_142db4540;
    vtables[15] = DAT_142db4558;
    vtables[16] = DAT_142db4570;
    vtables[17] = DAT_142db4588;
    vtables[18] = DAT_142db45a0;
    vtables[19] = DAT_142db45b8;
    vtables[20] = DAT_142db45d0;
    vtables[21] = DAT_142db45e8;
    vtables[22] = DAT_142db4600;
    vtables[23] = DAT_142db4618;
    vtables[24] = DAT_142db4630;
    vtables[25] = DAT_142db4648;
    vtables[26] = DAT_142db4660;
    vtables[27] = DAT_142db4678;
    vtables[28] = DAT_142db4690;
    vtables[29] = DAT_142db46a8;
    vtables[30] = DAT_142db46c0;
    vtables[31] = DAT_142db46d8;
    vtables[32] = DAT_142db46f0;
    vtables[33] = DAT_142db4708;
    vtables[34] = DAT_142db4720;
    vtables[35] = DAT_142db4738;
    vtables[36] = DAT_142db4750;
    vtables[37] = DAT_142db4768;
    vtables[38] = DAT_142db4780;
    vtables[39] = DAT_142db4798;
    vtables[40] = DAT_142db47b0;
    vtables[41] = DAT_142db47c8;
    vtables[42] = DAT_142db47e0;
    vtables[43] = DAT_142db47f8;
    vtables[44] = DAT_142db4810;
    vtables[45] = DAT_142db4828;
    vtables[46] = DAT_142db4840;
    vtables[47] = DAT_142db4858;
    vtables[48] = DAT_142db4870;
    vtables[49] = DAT_142db4888;
    vtables[50] = DAT_142db48a0;
    vtables[51] = DAT_142db48b8;
    vtables[52] = DAT_142db48d0;
    vtables[53] = DAT_142db48e8;
    vtables[54] = DAT_142db4900;
    vtables[55] = DAT_142db4918;
    vtables[56] = DAT_142db4930;
    vtables[57] = DAT_142db4948;
    vtables[58] = DAT_142db4960;
    vtables[59] = DAT_142db4978;
    vtables[60] = DAT_142db4990;
    vtables[61] = DAT_142db49a8;
    auto ref = *reinterpret_cast<EventHandlerReference**>(static_cast<unsigned char*>(object) + 0x218);
    if (ref && _InterlockedDecrement(&ref->referenceCount) == 0) {
        delete ref;
    }
    vtables[61] = DAT_142d2a440;
    vtables[60] = DAT_142db43d8;
    vtables[59] = DAT_142db43c0;
    vtables[58] = DAT_142db43a8;
    vtables[57] = DAT_142db4390;
    vtables[56] = DAT_142db4378;
    vtables[55] = DAT_142d3e8f0;
    vtables[54] = DAT_142db4360;
    vtables[53] = DAT_142d358b0;
    vtables[52] = DAT_142d11228;
    vtables[51] = DAT_142d11210;
    vtables[50] = DAT_142db4348;
    vtables[49] = DAT_142db4330;
    vtables[48] = DAT_142cfa168;
    vtables[47] = DAT_142db4318;
    vtables[46] = DAT_142db4300;
    vtables[45] = DAT_142db42e8;
    vtables[44] = DAT_142db42d0;
    vtables[43] = DAT_142c66350;
    vtables[42] = DAT_142db42b8;
    vtables[41] = DAT_142db42a0;
    vtables[40] = DAT_142db4288;
    vtables[39] = DAT_142db4270;
    vtables[38] = DAT_142d2a338;
    vtables[37] = DAT_142d33ea0;
    vtables[36] = DAT_142db4258;
    vtables[35] = DAT_142db4240;
    vtables[34] = DAT_142db4228;
    vtables[33] = DAT_142cf2490;
    vtables[32] = DAT_142db4210;
    vtables[31] = DAT_142db41f8;
    vtables[30] = DAT_142db41e0;
    vtables[29] = DAT_142db41c8;
    vtables[28] = DAT_142db41b0;
    vtables[27] = DAT_142c66368;
    vtables[26] = DAT_142db4198;
    vtables[25] = DAT_142d58b40;
    vtables[24] = DAT_142db4180;
    vtables[23] = DAT_142d19608;
    vtables[22] = DAT_142d195f0;
    vtables[21] = DAT_142db4168;
    vtables[20] = DAT_142db4150;
    vtables[19] = DAT_142db4138;
    vtables[18] = DAT_142db4120;
    vtables[17] = DAT_142db4108;
    vtables[16] = DAT_142db40f0;
    vtables[15] = DAT_142db40d8;
    vtables[14] = DAT_142db40c0;
    vtables[13] = DAT_142db40a8;
    vtables[12] = DAT_142d2a248;
    vtables[11] = DAT_142db4090;
    vtables[10] = DAT_142db4078;
    vtables[9] = DAT_142db4060;
    vtables[8] = DAT_142db4048;
    vtables[7] = DAT_142db4030;
    vtables[6] = DAT_142db4018;
    vtables[5] = DAT_142db4000;
    vtables[4] = DAT_142db3fe8;
    vtables[3] = DAT_142db3fd0;
    vtables[2] = DAT_142db3fb8;
    vtables[1] = DAT_142db3fa0;
    vtables[0] = DAT_142db3f88;
    DAT_145add3b8 = nullptr;
}
}   // namespace f4m_141457780

// @f4 0x141457e30
namespace f4m_141457e30 {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

// Each event has its own sink interface.
template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink();
};

namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void FUN_140cc35c0(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void FUN_140e96820(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void FUN_140434900(BSTEventSink<TESActivateEvent>* sink);
void FUN_140434b00(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void FUN_140434c10(BSTEventSink<TESActorLocationChangeEvent>* sink);
void FUN_140434ce0(BSTEventSink<TESBookReadEvent>* sink);
void FUN_140434db0(BSTEventSink<TESCellAttachDetachEvent>* sink);
void FUN_140434ea0(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void FUN_140435020(BSTEventSink<TESCombatEvent>* sink);
void FUN_140435120(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void FUN_140435220(BSTEventSink<TESCommandModeEnterEvent>* sink);
void FUN_1404352e0(BSTEventSink<TESCommandModeExitEvent>* sink);
void FUN_1404353a0(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void FUN_1404356e0(BSTEventSink<TESDeathEvent>* sink);
void FUN_1404355e0(BSTEventSink<TESDeferredKillEvent>* sink);
void FUN_140435880(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void FUN_140435950(BSTEventSink<TESEnterBleedoutEvent>* sink);
void FUN_140435a10(BSTEventSink<TESEnterSneakingEvent>* sink);
void FUN_140435ad0(BSTEventSink<TESEscortWaitStartEvent>* sink);
void FUN_140435b90(BSTEventSink<TESEscortWaitStopEvent>* sink);
void FUN_140435e50(BSTEventSink<TESFurnitureEvent>* sink);
void FUN_140435f50(BSTEventSink<TESGrabReleaseEvent>* sink);
void FUN_140438140(BSTEventSink<TESConsciousnessEvent>* sink);
void FUN_140438240(BSTEventSink<TESLimbCrippleEvent>* sink);
void FUN_1404367a0(BSTEventSink<TESLoadGameEvent>* sink);
void FUN_140436650(BSTEventSink<TESLocationClearedEvent>* sink);
void FUN_140435550(BSTEventSink<BGSLocationLoadedEvent>* sink);
void FUN_1404366e0(BSTEventSink<TESLockChangedEvent>* sink);
void FUN_140436a40(BSTEventSink<TESObjectLoadedEvent>* sink);
void FUN_140438400(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void FUN_140438640(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void FUN_140438820(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void FUN_140438ad0(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void FUN_140438700(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void FUN_1404389b0(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void FUN_140438580(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void FUN_140438790(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void FUN_1404388e0(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void FUN_140438a40(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void FUN_140438b90(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void FUN_140438c50(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void FUN_140436ad0(BSTEventSink<TESOpenCloseEvent>* sink);
void FUN_140436db0(BSTEventSink<TESPickpocketFailedEvent>* sink);
void FUN_140436e70(BSTEventSink<TESQuestInitEvent>* sink);
void FUN_1404370e0(BSTEventSink<TESResetEvent>* sink);
void FUN_140437490(BSTEventSink<TESSellEvent>* sink);
void FUN_140437750(BSTEventSink<TESSpellCastEvent>* sink);
void FUN_140438080(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void FUN_1404379c0(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void FUN_140437a80(BSTEventSink<TESTrapHitEvent>* sink);
void FUN_140437cc0(BSTEventSink<TESTriggerEnterEvent>* sink);
void FUN_140437dc0(BSTEventSink<TESTriggerLeaveEvent>* sink);
void FUN_1401f3e90(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void FUN_1401f3ef0(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void FUN_1401f3dd0(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void FUN_1401f3e30(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void FUN_1401f3f50(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void FUN_1401f4010(BSTEventSink<Workshop::PowerOffEvent>* sink);
void FUN_1401f3fb0(BSTEventSink<Workshop::PowerOnEvent>* sink);
void FUN_1401f4190(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void FUN_1404364c0(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void FUN_140434a00(BSTEventSink<TESExitFurnitureEvent>* sink);

// Registers the script handler with the individual game event sources.
void FUN_141457e30(GameScript::BasicEventHandler* handler)
{
    FUN_140cc35c0(handler); // RadioManager::PipboyTransmitterDetectionEvent
    FUN_140e96820(handler); // PlayerDifficultySettingChanged::Event
    FUN_140434900(handler); // TESActivateEvent
    FUN_140434b00(handler); // TESActiveEffectApplyRemoveEvent
    FUN_140434c10(handler); // TESActorLocationChangeEvent
    FUN_140434ce0(handler); // TESBookReadEvent
    FUN_140434db0(handler); // TESCellAttachDetachEvent
    FUN_140434ea0(handler); // TESCellFullyLoadedEvent
    FUN_140435020(handler); // TESCombatEvent
    FUN_140435120(handler); // TESCommandModeCompleteCommandEvent
    FUN_140435220(handler); // TESCommandModeEnterEvent
    FUN_1404352e0(handler); // TESCommandModeExitEvent
    FUN_1404353a0(handler); // TESCommandModeGiveCommandEvent
    FUN_1404356e0(handler); // TESDeathEvent
    FUN_1404355e0(handler); // TESDeferredKillEvent
    FUN_140435880(handler); // TESDestructionStageChangedEvent
    FUN_140435950(handler); // TESEnterBleedoutEvent
    FUN_140435a10(handler); // TESEnterSneakingEvent
    FUN_140435ad0(handler); // TESEscortWaitStartEvent
    FUN_140435b90(handler); // TESEscortWaitStopEvent
    FUN_140435e50(handler); // TESFurnitureEvent
    FUN_140435f50(handler); // TESGrabReleaseEvent
    FUN_140438140(handler); // TESConsciousnessEvent
    FUN_140438240(handler); // TESLimbCrippleEvent
    FUN_1404367a0(handler); // TESLoadGameEvent
    FUN_140436650(handler); // TESLocationClearedEvent
    FUN_140435550(handler); // BGSLocationLoadedEvent
    FUN_1404366e0(handler); // TESLockChangedEvent
    FUN_140436a40(handler); // TESObjectLoadedEvent
    FUN_140438400(handler); // TESOnPCDialogueTargetEvent
    FUN_140438640(handler); // BGSOnPlayerCompanionDismiss
    FUN_140438820(handler); // BGSOnPlayerCreateRobotEvent
    FUN_140438ad0(handler); // BGSOnPlayerEnterVertibirdEvent
    FUN_140438700(handler); // BGSOnPlayerFallLongDistances
    FUN_1404389b0(handler); // BGSOnPlayerFireWeaponEvent
    FUN_140438580(handler); // BGSOnPlayerHealTeammateEvent
    FUN_140438790(handler); // BGSOnPlayerModArmorWeaponEvent
    FUN_1404388e0(handler); // BGSOnPlayerModRobotEvent
    FUN_140438a40(handler); // BGSOnPlayerSwimmingEvent
    FUN_140438b90(handler); // BGSOnPlayerUseWorkBenchEvent
    FUN_140438c50(handler); // BGSOnSpeechChallengeAvailable
    FUN_140436ad0(handler); // TESOpenCloseEvent
    FUN_140436db0(handler); // TESPickpocketFailedEvent
    FUN_140436e70(handler); // TESQuestInitEvent
    FUN_1404370e0(handler); // TESResetEvent
    FUN_140437490(handler); // TESSellEvent
    FUN_140437750(handler); // TESSpellCastEvent
    FUN_140438080(handler); // TESSwitchRaceCompleteEvent
    FUN_1404379c0(handler); // TESObjectREFRTranslationEvent
    FUN_140437a80(handler); // TESTrapHitEvent
    FUN_140437cc0(handler); // TESTriggerEnterEvent
    FUN_140437dc0(handler); // TESTriggerLeaveEvent
    FUN_1401f3e90(handler); // Workshop::ItemDestroyedEvent
    FUN_1401f3ef0(handler); // Workshop::ItemMovedEvent
    FUN_1401f3dd0(handler); // Workshop::ItemPlacedEvent
    FUN_1401f3e30(handler); // Workshop::ItemRepairedEvent
    FUN_1401f3f50(handler); // Workshop::ItemGrabbedEvent
    FUN_1401f4010(handler); // Workshop::PowerOffEvent
    FUN_1401f3fb0(handler); // Workshop::PowerOnEvent
    FUN_1401f4190(handler); // Workshop::WorkshopModeEvent
    FUN_1404364c0(handler); // WorkshopNPCTransferEvent
    FUN_140434a00(handler); // TESExitFurnitureEvent
}
}   // namespace f4m_141457e30
