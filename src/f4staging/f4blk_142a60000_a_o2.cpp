// src/f4staging/f4blk_142a60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a6a050
namespace f4m_142a6a050 {
// Thread-local event dispatch guard: save the depth, mark it, dispatch, restore.
// src: reasoned name (TLS slot at .tls+0x9c0 holds the event-dispatch guard value).
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab5c;
extern const char DAT_145a57eb0[];

void FUN_1407e9ca0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* pListener, const char* pEvent, const char* pTag, const void* pData, bool bImmediate);

void FUN_142a6a050()
{
    int previousGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9ca0();
    void* pListener = FUN_14038ad70();
    int status = FUN_1407ed0b0(pListener, "Attraction Object Event", "AOBJ", DAT_145a57eb0, false);
    DAT_146a8c9c0 = previousGuard;
    DAT_14374ab5c = status;
}
}   // namespace f4m_142a6a050

// @f4 0x142a6a0c0
namespace f4m_142a6a0c0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57d58[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab20;

void FUN_1407e9e50() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Bribe", id "BRIB"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterBribeEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e9e50();
    DAT_14374ab20 = FUN_1407ed0b0(FUN_14038ad70(), "Bribe", "BRIB", DAT_145a57d58, false);
}
}   // namespace f4m_142a6a0c0

// @f4 0x142a6a130
namespace f4m_142a6a130 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e50[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab48;

void FUN_1407e9f50() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Cast Magic Event", id "CAST"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCastMagicEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407e9f50();
    DAT_14374ab48 = FUN_1407ed0b0(FUN_14038ad70(), "Cast Magic Event", "CAST", DAT_145a57e50, false);
}
}   // namespace f4m_142a6a130

// @f4 0x142a6a1a0
namespace f4m_142a6a1a0 {
struct StoryEventRegistry;
struct StoryEventFields;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern StoryEventFields DAT_145a57ba8;
extern uint32_t DAT_14374ab4c;

void FUN_1407ea100();
StoryEventRegistry* FUN_14038ad70();
uint32_t FUN_1407ed0b0(StoryEventRegistry*, const char* name, const char* code,
                       StoryEventFields* fields, bool hidden);

void FUN_142a6a1a0()
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;

    FUN_1407ea100();
    StoryEventRegistry* registry = FUN_14038ad70();
    const uint32_t eventId = FUN_1407ed0b0(registry, "Change Location Event", "CLOC",
                                          &DAT_145a57ba8, false);

    *context = previous;
    DAT_14374ab4c = eventId;
}
}   // namespace f4m_142a6a1a0

// @f4 0x142a6a210
namespace f4m_142a6a210 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57bc8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab6c;

void FUN_1407ea260() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Clear Location Event", id "CLRL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterClearLocationEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea260();
    DAT_14374ab6c = FUN_1407ed0b0(FUN_14038ad70(), "Clear Location Event", "CLRL", DAT_145a57bc8, false);
}
}   // namespace f4m_142a6a210

// @f4 0x142a6a280
namespace f4m_142a6a280 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c70[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab88;

void FUN_1407ea2e0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Craft Item", id "CRFT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCraftItemEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea2e0();
    DAT_14374ab88 = FUN_1407ed0b0(FUN_14038ad70(), "Craft Item", "CRFT", DAT_145a57c70, false);
}
}   // namespace f4m_142a6a280

// @f4 0x142a6a2f0
namespace f4m_142a6a2f0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e20[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab40;

void FUN_1407ea440() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Crime Gold Event", id "ADCR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCrimeGoldEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea440();
    DAT_14374ab40 = FUN_1407ed0b0(FUN_14038ad70(), "Crime Gold Event", "ADCR", DAT_145a57e20, false);
}
}   // namespace f4m_142a6a2f0

// @f4 0x142a6a360
namespace f4m_142a6a360 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id
extern uint32_t DAT_14374ab94;
extern char DAT_145a57cc0[];

void FUN_1407ea650();
void* FUN_14038ad70();
uint32_t FUN_1407ed0b0(void* manager, const char* name, const char* code, void* owner, bool flag);

// src: STRING "Player Cured" (registers the player-cured event under memory context 0x6c)
void RegisterPlayerCuredEvent()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea650();
    DAT_14374ab94 = FUN_1407ed0b0(FUN_14038ad70(), "Player Cured", "CURE", DAT_145a57cc0, false);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_142a6a360

// @f4 0x142a6a3d0
namespace f4m_142a6a3d0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57bf8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab74;

void FUN_1407ea6d0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Dialogue Event", id "ADIA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorDialogueEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea6d0();
    DAT_14374ab74 = FUN_1407ed0b0(FUN_14038ad70(), "Actor Dialogue Event", "ADIA", DAT_145a57bf8, false);
}
}   // namespace f4m_142a6a3d0

// @f4 0x142a6a440
namespace f4m_142a6a440 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57cf0[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab9c;

void FUN_1407ea820() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Dead Body", id "DEAD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterDeadBodyEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea820();
    DAT_14374ab9c = FUN_1407ed0b0(FUN_14038ad70(), "Dead Body", "DEAD", DAT_145a57cf0, false);
}
}   // namespace f4m_142a6a440

// @f4 0x142a6a4b0
namespace f4m_142a6a4b0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57de8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab38;

void FUN_1407ea970() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Escape Jail", id "ESJA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterEscapeJailEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ea970();
    DAT_14374ab38 = FUN_1407ed0b0(FUN_14038ad70(), "Escape Jail", "ESJA", DAT_145a57de8, false);
}
}   // namespace f4m_142a6a4b0

// @f4 0x142a6a520
namespace f4m_142a6a520 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c28[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab7c;

void FUN_1407eaa70() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Activate Actor", id "AFAV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerActivateActorEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eaa70();
    DAT_14374ab7c = FUN_1407ed0b0(FUN_14038ad70(), "Player Activate Actor", "AFAV", DAT_145a57c28, true);
}
}   // namespace f4m_142a6a520

// @f4 0x142a6a590
namespace f4m_142a6a590 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57d70[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab24;

void FUN_1407eab70() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Flatter", id "FLAT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterFlatterEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eab70();
    DAT_14374ab24 = FUN_1407ed0b0(FUN_14038ad70(), "Flatter", "FLAT", DAT_145a57d70, false);
}
}   // namespace f4m_142a6a590

// @f4 0x142a6a600
namespace f4m_142a6a600 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57ee8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab64;

void FUN_1407eabf0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Hack Computer", id "HACK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterHackComputerEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eabf0();
    DAT_14374ab64 = FUN_1407ed0b0(FUN_14038ad70(), "Hack Computer", "HACK", DAT_145a57ee8, false);
}
}   // namespace f4m_142a6a600

// @f4 0x142a6a670
namespace f4m_142a6a670 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c10[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab78;

void FUN_1407eacf0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Hello Event", id "AHEL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorHelloEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eacf0();
    DAT_14374ab78 = FUN_1407ed0b0(FUN_14038ad70(), "Actor Hello Event", "AHEL", DAT_145a57c10, false);
}
}   // namespace f4m_142a6a670

// @f4 0x142a6a6e0
namespace f4m_142a6a6e0 {
// src: reasoned name -- sets a thread-local context before reporting a scripted level change
extern "C" void FUN_1407eae40();
extern "C" void* FUN_14038ad70();
extern "C" int FUN_1407ed0b0(void* a1, const char* a2, const char* a3, const void* a4, bool a5);

extern "C" __declspec(thread) int DAT_146a8c9c0;
extern "C" int DAT_14374ab14;
extern "C" char DAT_145a57d08;

int FUN_142a6a6e0()
{
    int old = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eae40();
    void* ctx = FUN_14038ad70();
    int result = FUN_1407ed0b0(ctx, "Increase Level", "LEVL", &DAT_145a57d08, false);
    DAT_146a8c9c0 = old;
    DAT_14374ab14 = result;
    return result;
}
}   // namespace f4m_142a6a6e0

// @f4 0x142a6a750
namespace f4m_142a6a750 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57ca8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab90;

void FUN_1407eaec0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Infected", id "INFC"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerInfectedEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eaec0();
    DAT_14374ab90 = FUN_1407ed0b0(FUN_14038ad70(), "Player Infected", "INFC", DAT_145a57ca8, false);
}
}   // namespace f4m_142a6a750

// @f4 0x142a6a7c0
namespace f4m_142a6a7c0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57d38[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab1c;

void FUN_1407eafc0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Intimidate", id "INTM"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIntimidateEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eafc0();
    DAT_14374ab1c = FUN_1407ed0b0(FUN_14038ad70(), "Intimidate", "INTM", DAT_145a57d38, false);
}
}   // namespace f4m_142a6a7c0

// @f4 0x142a6a830
namespace f4m_142a6a830 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57ec8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab60;

void FUN_1407eb040() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Iron Sights", id "IRON"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIronSightsEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb040();
    DAT_14374ab60 = FUN_1407ed0b0(FUN_14038ad70(), "Iron Sights", "IRON", DAT_145a57ec8, false);
}
}   // namespace f4m_142a6a830

// @f4 0x142a6a8a0
namespace f4m_142a6a8a0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57db8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab30;

void FUN_1407eb140() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Jail Event", id "JAIL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterJailEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb140();
    DAT_14374ab30 = FUN_1407ed0b0(FUN_14038ad70(), "Jail Event", "JAIL", DAT_145a57db8, false);
}
}   // namespace f4m_142a6a8a0

// @f4 0x142a6a910
namespace f4m_142a6a910 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e80[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab54;

void FUN_1407eb300() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Location Loaded", id "LCLD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLocationLoadedEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb300();
    DAT_14374ab54 = FUN_1407ed0b0(FUN_14038ad70(), "Location Loaded", "LCLD", DAT_145a57e80, false);
}
}   // namespace f4m_142a6a910

// @f4 0x142a6a980
namespace f4m_142a6a980 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57cd8[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab98;

void FUN_1407eb380() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("New Voice Power", id "NVPE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterNewVoicePowerEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb380();
    DAT_14374ab98 = FUN_1407ed0b0(FUN_14038ad70(), "New Voice Power", "NVPE", DAT_145a57cd8, false);
}
}   // namespace f4m_142a6a980

// @f4 0x142a6a9f0
namespace f4m_142a6a9f0 {
class StoryEventRegistry;
class StoryEventDescription;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern StoryEventDescription DAT_145a57e68;
extern uint32_t DAT_14374ab58;

void FUN_1407eb480();
StoryEventRegistry* FUN_14038ad70();
uint32_t FUN_1407ed0b0(StoryEventRegistry* registry, const char* name, const char* tag,
                      StoryEventDescription* description, bool option);

// src: string "On Actor Attach" and its OAAT event tag.
void RegisterOnActorAttachStoryEvent()
{
    const uint32_t previousMemoryContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;

    FUN_1407eb480();
    StoryEventRegistry* registry = FUN_14038ad70();
    const uint32_t eventId = FUN_1407ed0b0(registry, "On Actor Attach", "OAAT", &DAT_145a57e68, false);

    DAT_146a8c9c0 = previousMemoryContext;
    DAT_14374ab58 = eventId;
}
}   // namespace f4m_142a6a9f0

// @f4 0x142a6aa60
namespace f4m_142a6aa60 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57da0[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab2c;

void FUN_1407eb580() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Pay Fine Event", id "PFIN"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPayFineEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb580();
    DAT_14374ab2c = FUN_1407ed0b0(FUN_14038ad70(), "Pay Fine Event", "PFIN", DAT_145a57da0, false);
}
}   // namespace f4m_142a6aa60

// @f4 0x142a6aad0
namespace f4m_142a6aad0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c90[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab8c;

void FUN_1407eb730() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Lock Pick", id "LOCK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLockPickEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb730();
    DAT_14374ab8c = FUN_1407ed0b0(FUN_14038ad70(), "Lock Pick", "LOCK", DAT_145a57c90, false);
}
}   // namespace f4m_142a6aad0

// @f4 0x142a6ab40
namespace f4m_142a6ab40 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57f00[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab68;

void FUN_1407eb880() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("PickPocket", id "PICK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPickPocketEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb880();
    DAT_14374ab68 = FUN_1407ed0b0(FUN_14038ad70(), "PickPocket", "PICK", DAT_145a57f00, false);
}
}   // namespace f4m_142a6ab40

// @f4 0x142a6abb0
namespace f4m_142a6abb0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57d88[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab28;

void FUN_1407eb980() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Recieves Favor", id "PRFV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRecievesFavorEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eb980();
    DAT_14374ab28 = FUN_1407ed0b0(FUN_14038ad70(), "Player Recieves Favor", "PRFV", DAT_145a57d88, false);
}
}   // namespace f4m_142a6abb0

// @f4 0x142a6ac20
namespace f4m_142a6ac20 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57d20[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab18;

void FUN_1407eba00() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Change Relationship Rank", id "CHRR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterChangeRelationshipRankEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407eba00();
    DAT_14374ab18 = FUN_1407ed0b0(FUN_14038ad70(), "Change Relationship Rank", "CHRR", DAT_145a57d20, false);
}
}   // namespace f4m_142a6ac20

// @f4 0x142a6ac90
namespace f4m_142a6ac90 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57c58[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab84;

void FUN_1407ebbb0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Remove Item", id "REMP"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRemoveItemEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ebbb0();
    DAT_14374ab84 = FUN_1407ed0b0(FUN_14038ad70(), "Player Remove Item", "REMP", DAT_145a57c58, false);
}
}   // namespace f4m_142a6ac90

// @f4 0x142a6ad00
namespace f4m_142a6ad00 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57be0[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab70;

void FUN_1407ebe20() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Script Event", id "SCPT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterScriptEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ebe20();
    DAT_14374ab70 = FUN_1407ed0b0(FUN_14038ad70(), "Script Event", "SCPT", DAT_145a57be0, false);
}
}   // namespace f4m_142a6ad00

// @f4 0x142a6ad70
namespace f4m_142a6ad70 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57dd0[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab34;

void FUN_1407ec090() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Served Time", id "STIJ"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterServedTimeEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ec090();
    DAT_14374ab34 = FUN_1407ed0b0(FUN_14038ad70(), "Served Time", "STIJ", DAT_145a57dd0, false);
}
}   // namespace f4m_142a6ad70

// @f4 0x142a6ade0
namespace f4m_142a6ade0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e98[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab50;

void FUN_1407ec250() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Quest Start", id "QSTR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterQuestStartEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ec250();
    DAT_14374ab50 = FUN_1407ed0b0(FUN_14038ad70(), "Quest Start", "QSTR", DAT_145a57e98, true);
}
}   // namespace f4m_142a6ade0

// @f4 0x142a6ae50
namespace f4m_142a6ae50 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char DAT_145a57e00[];
// The story event index the registration hands back.
extern uint32_t DAT_14374ab3c;

void FUN_1407ec2d0() throw();
BGSStoryEventManager* FUN_14038ad70() throw();
uint32_t FUN_1407ed0b0(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trespass Actor Event", id "TRES"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTrespassActorEvent()
{
    MemoryContextScope scope(0x6c);
    FUN_1407ec2d0();
    DAT_14374ab3c = FUN_1407ed0b0(FUN_14038ad70(), "Trespass Actor Event", "TRES", DAT_145a57e00, false);
}
}   // namespace f4m_142a6ae50

// @f4 0x142a6af20
namespace f4m_142a6af20 {
extern unsigned char DAT_145a57f20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6af20()
{
	FUN_1414a5bf0(DAT_145a57f20, 0);
}
}   // namespace f4m_142a6af20

// @f4 0x142a6af30
namespace f4m_142a6af30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc1ec0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6af30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc1ec0);
}
}   // namespace f4m_142a6af30

// @f4 0x142a6af60
namespace f4m_142a6af60 {
extern uint8_t DAT_142bc1f20;
void* FUN_142936bcc(void*);

void* FUN_142a6af60(void) {
    return FUN_142936bcc(&DAT_142bc1f20);
}
}   // namespace f4m_142a6af60

// @f4 0x142a6af70
namespace f4m_142a6af70 {
extern uint8_t DAT_142bc1f30;
void* FUN_142936bcc(void*);

void* FUN_142a6af70(void) {
    return FUN_142936bcc(&DAT_142bc1f30);
}
}   // namespace f4m_142a6af70

// @f4 0x142a6af80
namespace f4m_142a6af80 {
extern unsigned char DAT_145a57f30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6af80()
{
	FUN_1414a5bf0(DAT_145a57f30, 0);
}
}   // namespace f4m_142a6af80

// @f4 0x142a6af90
namespace f4m_142a6af90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc1f40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6af90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc1f40);
}
}   // namespace f4m_142a6af90

// @f4 0x142a6afc0
namespace f4m_142a6afc0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6afc0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6afc0

// @f4 0x142a6afd0
namespace f4m_142a6afd0 {
extern uint8_t DAT_142bc1fa0;
void* FUN_142936bcc(void*);

void* FUN_142a6afd0(void) {
    return FUN_142936bcc(&DAT_142bc1fa0);
}
}   // namespace f4m_142a6afd0

// @f4 0x142a6afe0
namespace f4m_142a6afe0 {
extern uint8_t DAT_142bc1fb0;
void* FUN_142936bcc(void*);

void* FUN_142a6afe0(void) {
    return FUN_142936bcc(&DAT_142bc1fb0);
}
}   // namespace f4m_142a6afe0

// @f4 0x142a6aff0
namespace f4m_142a6aff0 {
extern uint8_t DAT_142bc1fc0;
void* FUN_142936bcc(void*);

void* FUN_142a6aff0(void) {
    return FUN_142936bcc(&DAT_142bc1fc0);
}
}   // namespace f4m_142a6aff0
