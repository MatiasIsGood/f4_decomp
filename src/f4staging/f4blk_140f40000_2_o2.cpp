// src/f4staging/f4blk_140f40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140f421e0
namespace f4m_140f421e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f421e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f421e0

// @f4 0x140f42230
namespace f4m_140f42230 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f42230(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f42230

// @f4 0x140f42290
namespace f4m_140f42290 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f42290(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f42290

// @f4 0x140f422c0
namespace f4m_140f422c0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f422c0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f422c0

// @f4 0x140f422e0
namespace f4m_140f422e0 {
struct Object;
struct Owner;
Owner* FUN_140f45d10(Object* object);
void FUN_140f4c290(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140f422e0(Object* object)
{
    FUN_140f4c290(FUN_140f45d10(object), object);
}
}   // namespace f4m_140f422e0

// @f4 0x140f42310
namespace f4m_140f42310 {
struct Object;
struct Owner;
Owner* FUN_140f45d10(Object* object);
void FUN_140f4cd20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140f42310(Object* object)
{
    FUN_140f4cd20(FUN_140f45d10(object), object);
}
}   // namespace f4m_140f42310

// @f4 0x140f425e0
namespace f4m_140f425e0 {
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct TESFurnitureEvent;
class UserEventEnabledEvent;
class QuickContainerStateEvent;

class BSInputEventReceiver {
public:
    virtual void Receive();
private:
    int receiverIndex;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual void ProcessEvent();
};

void FUN_1424ef0d0(void*) throw();

class __declspec(novtable) IMovementPlayerControls {
public:
    virtual void SetMovement();
    ~IMovementPlayerControls() throw() {
        FUN_1424ef0d0(this);
    }
};

class PlayerControls;
extern PlayerControls* DAT_1459da218;

class PlayerControlsRegistration {
protected:
    ~PlayerControlsRegistration() throw() {
        DAT_1459da218 = 0;
    }
};

struct BSReadWriteLock {
    uint32_t state;
    uint32_t owner;
};

struct MenuEventSources {
    unsigned char prefix[0x18];
    unsigned char openClose[0x58];
    unsigned char changeMode[8];
};

struct QuickContainerEventSource {
    unsigned char prefix[0x10];
    unsigned char events[8];
};

extern BSReadWriteLock DAT_145ad4280, DAT_145ad4278;
extern MenuEventSources* DAT_1458d0898;
extern void* DAT_1458d0780;
extern QuickContainerEventSource* DAT_145a65868;

void FUN_141b109b0(BSReadWriteLock*);
void FUN_141b10c00(BSReadWriteLock*);
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct PlayerControlArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    ~PlayerControlArray() throw() {
        Clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

void FUN_140a8f580(void*, BSTEventSink<QuickContainerStateEvent>*);
void FUN_140aa6be0(void*, BSTEventSink<MenuModeChangeEvent>*);
void FUN_1405d3ad0(void*, BSTEventSink<MenuOpenCloseEvent>*);
void FUN_140435e80(BSTEventSink<TESFurnitureEvent>*);
void FUN_141b208e0(void*, BSTEventSink<UserEventEnabledEvent>*);
void FUN_140f45350(PlayerControls*);

class PlayerControls : public BSInputEventReceiver,
                       public BSTEventSink<MenuOpenCloseEvent>,
                       public BSTEventSink<MenuModeChangeEvent>,
                       private PlayerControlsRegistration,
                       public BSTEventSink<TESFurnitureEvent>,
                       public BSTEventSink<UserEventEnabledEvent>,
                       public IMovementPlayerControls,
                       public BSTEventSink<QuickContainerStateEvent> {
public:
    virtual ~PlayerControls() throw();
    virtual void Receive();
    virtual void ProcessEvent();
    virtual void SetMovement();

private:
    unsigned char inputState[0x50];
    PlayerControlArray handlers;
    PlayerControlArray pending;
    unsigned char controlData[0x100];
    PlayerControlArray menuHandlers;
};

PlayerControls::~PlayerControls() throw()
{
    FUN_140f45350(this);

    FUN_141b109b0(&DAT_145ad4280);
    pending.Clear();
    FUN_141b10c00(&DAT_145ad4280);

    FUN_141b109b0(&DAT_145ad4278);
    handlers.Clear();
    FUN_141b10c00(&DAT_145ad4278);

    QuickContainerEventSource* quickContainer = DAT_145a65868;
    if (quickContainer)
        FUN_140a8f580(&quickContainer->events, this);

    FUN_140aa6be0(&DAT_1458d0898->changeMode, this);
    FUN_1405d3ad0(&DAT_1458d0898->openClose, this);
    FUN_140435e80(this);
    FUN_141b208e0(DAT_1458d0780, this);
}
}   // namespace f4m_140f425e0

// @f4 0x140f42820
namespace f4m_140f42820 {
struct BSFixedString140f42820
{
    const char* data;
};

struct MenuName140f42820
{
    const char* name;
    uint8_t opening;
};

struct ButtonEvent140f42820
{
    void** vtable;
    int32_t field08;
    int32_t field0c;
    int32_t field10;
    uint64_t field18;
    int32_t field20;
    int32_t field24;
    BSFixedString140f42820 name;
    int32_t field30;
    uint8_t field34;
    uint64_t field38;
};

struct EventDispatcher140f42820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void dispatch(ButtonEvent140f42820* event);
};

struct PlayerControls140f42820
{
    uint8_t field00[0x78];
    uint8_t field78;
    uint8_t field79[0x18f];
    MenuName140f42820* field208;
    EventDispatcher140f42820* field210;

    int ProcessEvent(const MenuName140f42820& arEvent, void* source);
};

extern void* DAT_145aa4388;
extern void* DAT_1459da218;
extern uint32_t DAT_1458d4178;
extern BSFixedString140f42820 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10[];
extern void* DAT_142d1e218[];
extern void* DAT_142d1e238[];

extern "C" BSFixedString140f42820* FUN_14204af50();
extern "C" bool FUN_140db8460(void* actor);
extern "C" void FUN_140f42fe0(void* controls, int32_t action, int32_t priority);
extern "C" void FUN_142936bcc(void* cleanup);
extern "C" void* FUN_140f4bea0();
extern "C" BSFixedString140f42820* FUN_14204c270();
extern "C" void FUN_141b41d40(BSFixedString140f42820* string, const char* text);
extern "C" void FUN_141b41d70(BSFixedString140f42820* string, const BSFixedString140f42820* other);
extern "C" void FUN_141b41ed0(BSFixedString140f42820* string, const void* value);
extern "C" void FUN_141b41e60(BSFixedString140f42820* string);

// src: PC_PDB_2019 0x140f42820
int PlayerControls140f42820::ProcessEvent(const MenuName140f42820& arEvent, void*)
{
    BSFixedString140f42820* dialogueMenu = FUN_14204af50();
    if (arEvent.name == dialogueMenu->data && arEvent.opening != 0)
    {
        if (FUN_140db8460(DAT_145aa4388))
            FUN_140f42fe0(DAT_1459da218, 0x37, 2);

        field78 = 0;

        ButtonEvent140f42820 releaseEvent;
        releaseEvent.vtable = DAT_142d1e218;

        uint32_t state = DAT_1458d4178;

        releaseEvent.field08 = -1;
        releaseEvent.field0c = 0;
        releaseEvent.field10 = 7;
        releaseEvent.field18 = 0;
        releaseEvent.field20 = -1;
        releaseEvent.field24 = 0;

        if (!(state & 1))
        {
            DAT_1458d4178 = state | 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(DAT_142b57d10);
        }

        FUN_141b41d70(&releaseEvent.name, &DAT_1458d4170);

        releaseEvent.vtable = DAT_142d1e238;
        releaseEvent.field30 = -1;
        releaseEvent.field34 = 0;
        releaseEvent.field38 = 0;
        releaseEvent.field10 = 0;

        void* releaseName = FUN_140f4bea0();
        FUN_141b41ed0(&releaseEvent.name, releaseName);
        field210->dispatch(&releaseEvent);
        FUN_141b41e60(&releaseEvent.name);
    }

    BSFixedString140f42820* sitWaitMenu = FUN_14204c270();
    if (arEvent.name == sitWaitMenu->data)
        field208->opening = (arEvent.opening == 0);
    return 0;
}
}   // namespace f4m_140f42820

// @f4 0x140f42980
namespace f4m_140f42980 {
uint64_t FUN_140f435a0(uint64_t);

uint32_t FUN_140f42980(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    if (!(value1 == 0)) {
        FUN_140f435a0((arg1 + 0xffffffffffffffe8ULL));
        return 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x74) = 1;
    return 0;
}
}   // namespace f4m_140f42980

// @f4 0x140f429b0
namespace f4m_140f429b0 {
extern uint64_t DAT_145aa4388;

uint32_t FUN_140f429b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145aa4388;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!(value3 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x68) = static_cast<uint8_t>(0);
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140f429b0

// @f4 0x140f429e0
namespace f4m_140f429e0 {
extern "C" void FUN_140f42fe0(void* self, int a, int b);

extern "C" int FUN_140f429e0(void* self, uint8_t* flags)
{
    if ((flags[4] & 1) != 0 && (flags[0] & 1) == 0) {
        FUN_140f42fe0(reinterpret_cast<uint8_t*>(self) - 0x28, 0x37, 2);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x60) = 0;
    }
    return 0;
}
}   // namespace f4m_140f429e0

// @f4 0x140f42a20
namespace f4m_140f42a20 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout from this function: a player input handler (the flag at +0x18 the event sets)
struct ControlsInputHandlerView {
    uint8_t unk00[0x18];
    bool enabled;  // 18
};

// src: reasoned layout from this function: the event (its byte at +0xB8)
struct PlayerControlsEventView {
    uint8_t unk00[0xb8];
    bool enable;  // B8
};

extern BSReadWriteLock DAT_145ad4280;  // guards the player's input handlers

// src: RTTI (.?AVPlayerControls@@); fields from this function
struct PlayerControlsView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ControlsInputHandlerView** handlers;  // 58 (BSTArray data)
    uint32_t handlerCapacity;             // 60
    uint32_t unk64;
    uint32_t handlerCount;                // 68
};

// src: modding community (BSTEventSink::ProcessEvent, slot 1) and RTTI (PlayerControls). Under the handlers' read
// lock, sets every input handler's flag at +0x18 from the event; continues the event (0).
int ProcessEvent(PlayerControlsView* controls, const PlayerControlsEventView& event, void* source)
{
    bool enable = event.enable;
    BSAutoReadLock locker(&DAT_145ad4280);
    ControlsInputHandlerView** it = controls->handlerCount == 0 ? 0 : controls->handlers;
    ControlsInputHandlerView** end = controls->handlerCount == 0 ? 0 : controls->handlers + controls->handlerCount;
    for (; it != end; ++it) {
        (*it)->enabled = enable;
    }
    return 0;
}
}   // namespace f4m_140f42a20

// @f4 0x140f42b80
namespace f4m_140f42b80 {
// Tests the global object's state.  src: reasoned name
extern "C" bool FUN_141b2bf70(void* object);

// The global object the test runs against.  src: reasoned name
extern "C" void* DAT_145a5f668;

// The holder consulted when the global test fails.  src: reasoned name
struct TestHolder {
    char pad89[0x89];
    uint8_t flag;  // +0x89
};

// True when the global object reports the state or the holder's flag is set.
bool FUN_140f42b80(TestHolder* self)
{
    return FUN_141b2bf70(DAT_145a5f668) || self->flag != 0;
}
}   // namespace f4m_140f42b80

// @f4 0x140f42bc0
namespace f4m_140f42bc0 {
// src: PC_PDB_2019 0x140f42bc0

class PlayerControls {
public:
    enum LERP_GRAPH {
        LERP_GRAPH_0 = 0,
        LERP_GRAPH_1 = 1,
        LERP_GRAPH_2 = 2
    };

#pragma pack(push, 4)
    struct Point {
        union {
            struct {
                float x;
                float y;
            };
            uint64_t raw;
        };
    };

    struct LerpGraph {
        Point m_points[10];
    };
#pragma pack(pop)

    uint32_t m_unk0[48];
    uint32_t m_graphCounts[3];
    LerpGraph m_graphs[3];

    void ClearLerpGraph(LERP_GRAPH aGraph);
};

void PlayerControls::ClearLerpGraph(LERP_GRAPH aGraph) {
    if ((uint32_t)aGraph > 2) {
        aGraph = LERP_GRAPH_0;
    }

    m_graphCounts[aGraph] = 1;
    Point* pts = m_graphs[aGraph].m_points;
    for (int i = 1; i < 10; ++i) {
        pts[i].raw = 0x7f7fffff7f7fffffULL;
    }
    pts[0].raw = 0;
    pts[m_graphCounts[aGraph]].x = 1.0f;
    pts[m_graphCounts[aGraph]].y = 1.0f;
}
}   // namespace f4m_140f42bc0

// @f4 0x140f42c50
namespace f4m_140f42c50 {
struct CurvePoint140f42c50 {
    float x;
    float y;
};

struct CurveTable140f42c50 {
    char unk00[0xc0];
    unsigned int pointCount[3];
    CurvePoint140f42c50 points[3][10];

    bool AddPoint(int curve, float x, float y);
};

// src: reasoned name (appends a point and keeps a (1,1) end sentinel)
bool CurveTable140f42c50::AddPoint(int curve, float x, float y)
{
    if ((unsigned int)curve > 2)
        curve = 0;
    CurvePoint140f42c50* row = points[curve];
    if (pointCount[curve] + 1 < 10) {
        row[pointCount[curve]].x = x;
        row[pointCount[curve]].y = y;
        ++pointCount[curve];
        row[pointCount[curve]].x = 1.0f;
        row[pointCount[curve]].y = 1.0f;
        return true;
    }
    return false;
}
}   // namespace f4m_140f42c50

// @f4 0x140f42cd0
namespace f4m_140f42cd0 {
struct CurveSample {
    float input, output;
};

struct SampleTable {
    char controlState[0xc0];
    unsigned segmentCount[3];
    CurveSample samples[3][10];
};

float FUN_140f42cd0(const SampleTable& table, int channel, float input)
{
    if (static_cast<unsigned>(channel) > 2)
        channel = 0;
    const CurveSample* samples = table.samples[channel];
    unsigned count = table.segmentCount[channel];
    float value = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < count && !found; ++i) {
        float low = samples[i].input;
        if (input >= low && !(input > samples[i + 1].input)) {
            float startValue = samples[i].output;
            float fraction = (input - low) / (samples[i + 1].input - low);
            value = fraction * (samples[i + 1].output - startValue) + startValue;
            found = true;
        }
    }
    return value;
}
}   // namespace f4m_140f42cd0

// @f4 0x140f42ef0
namespace f4m_140f42ef0 {
// Private types until the shared headers define them.
class TESObjectREFR;
class BGSAction;
enum DEFAULT_OBJECT { DEFAULT_OBJECT_NONE = 0 };

class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

class BGSDefaultObjectManager {
public:
    char header[0x20];
    BGSAction* objects[1];
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance() throw();
};

class ActionInput {
public:
    enum ACTIONPRIORITY { PRIORITY_NONE = 0 };
    struct Data {
        float value;
    };
protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw();
public:
    virtual ~ActionInput() throw();
    char body[0x20];
};

struct ActionStrings {
    BSFixedString eventName;
    BSFixedString targetName;
    int stateA;
    long long extraA;
    long long extraB;
    int stateB;
    int reserved;
    int enabled;
    ActionStrings() : stateA(0), extraA(0), extraB(0), stateB(0), enabled(1) {}
};

struct BGSActionData : ActionInput, ActionStrings {
    BGSActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : ActionInput(priority, source, action, target, data) {}
    virtual ~BGSActionData() {}
};

struct TESActionData : BGSActionData {
    TESActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : BGSActionData(priority, source, action, target, data) {}
    virtual bool DoIt() throw();
};

extern TESObjectREFR* DAT_145aa4388;
namespace AnimationSystemUtils {
bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& evt) throw();
}

struct PlayerControls {
    bool CanPerformAction(DEFAULT_OBJECT aeAction) const;
};

// src: PC_PDB_2019 0x140f42ef0
bool PlayerControls::CanPerformAction(DEFAULT_OBJECT aeAction) const {
    BGSDefaultObjectManager& manager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* action = manager.objects[aeAction];
    ActionInput::Data data = {0.0f};
    TESActionData actionData(static_cast<ActionInput::ACTIONPRIORITY>(2), DAT_145aa4388, action, 0, data);
    bool result = false;
    if (actionData.DoIt())
        result = AnimationSystemUtils::WillEventChangeState(*DAT_145aa4388, actionData.eventName);
    return result;
}
}   // namespace f4m_140f42ef0
