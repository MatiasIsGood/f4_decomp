// src/f4staging/f4blk_140d40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140d45040
namespace f4m_140d45040 {
void FUN_140024120();
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_142c4a930[];
extern char* DAT_145edb528;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d45040(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<char**>(arg0) = DAT_142c4a930;
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    char* value3 = DAT_145edb528;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, arg0);
    DAT_146a8c9c0 = value1;
    return arg0;
}
}   // namespace f4m_140d45040

// @f4 0x140d450c0
namespace f4m_140d450c0 {
extern "C" {
    extern void* DAT_142d3d260[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_140d4d290();
}

struct _140d450c0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140d450c0_Coll* DAT_14609bdc0;

struct _140d450c0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140d450c0_Setting(void* a2, void* a3);
};

_140d450c0_Setting::_140d450c0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142d3d260)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140d4d290();
    DAT_14609bdc0->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140d450c0

// @f4 0x140d45140
namespace f4m_140d45140 {
extern "C" {
    void FUN_141b10d00(void*);
    void FUN_141b10fd0(void*);
    extern void* DAT_1459d75c8;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_1459d75c8 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace f4m_140d45140

// @f4 0x140d45280
namespace f4m_140d45280 {
extern unsigned __int64 DAT_1458d4980;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { DAT_1458d4980 = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace f4m_140d45280

// @f4 0x140d45360
namespace f4m_140d45360 {
// src: PC_PDB_2019 0x140d45360
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton (Game/Misc/Main.cpp): registers the singleton, then
// constructs the maps lock and the two empty handle -> follower/leader info maps.

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;   // 00
    volatile unsigned int uiLock;  // 04
};

class Actor;
struct RangeFollowerInfo;
struct RangeLeaderInfo;

// src: PC_PDB_2019 (BSPointerHandle<Actor>, reduced)
class ActorHandle
{
public:
    unsigned int uiHandle;
};

extern const unsigned int DAT_14378f314;   // 0xdeadbeef: end-of-chain sentinel of the follower map type
extern const unsigned int DAT_14378f318;   // 0xdeadbeef: end-of-chain sentinel of the leader map type

// the per-type sentinel of a BSTScatterTable instantiation
template <class V>
struct ScatterTableSentinel;

template <>
struct ScatterTableSentinel<RangeFollowerInfo*>
{
    static const void* Get() { return &DAT_14378f314; }
};

template <>
struct ScatterTableSentinel<RangeLeaderInfo*>
{
    static const void* Get() { return &DAT_14378f318; }
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(ScatterTableSentinel<V>::Get()), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* DAT_1458ceb20;   // BSTSingletonSDM<BGSRangeFormationsSingleton>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_1458ceb20 = static_cast<T*>(this); }

    char bInitialized;   // 00
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton>
{
public:
    BGSRangeFormationsSingleton();

    BSReadWriteLock MapsLock;                                // 04
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

BGSRangeFormationsSingleton::BGSRangeFormationsSingleton()
{
}
}   // namespace f4m_140d45360

// @f4 0x140d453c0
namespace f4m_140d453c0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* DAT_145a057e0;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &DAT_145a057e0> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace f4m_140d453c0

// @f4 0x140d45420
namespace f4m_140d45420 {
void FUN_141b41ca0(char*);
extern char DAT_140d4ce70[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140d45420(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_140d4ce70;
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    FUN_141b41ca0((arg0 + 0x18));
    FUN_141b41ca0((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0x3F800000;
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x4A)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace f4m_140d45420

// @f4 0x140d45490
namespace f4m_140d45490 {
namespace Scaleform { namespace GFx {

// Event classes used by BSGFxEventBuffer. The layouts follow the original
// headers: a leading event-type word, a one-byte flag or character code, and
// then the per-event payload.

class KeyEvent
{
public:
    int Type;                 // +0x00
    bool IsEnabled;           // +0x04
    int KeyCode;              // +0x08
    unsigned char AsciiCode;  // +0x0c
    int KeyModifiers;         // +0x10
    unsigned char IsRepeat;   // +0x14

    void Clear()
    {
        IsEnabled = false;
        Type = 0;
        KeyCode = 0;
        AsciiCode = 0;
        KeyModifiers = 0;
        IsRepeat = 0;
    }
};

class CharEvent
{
public:
    int Type;                 // +0x00
    unsigned char AsciiCode;  // +0x04
    int KeyCode;              // +0x08
    unsigned char IsRepeat;   // +0x0c

    void Clear()
    {
        AsciiCode = 0;
        Type = 29;
        KeyCode = 0;
        IsRepeat = 0;
    }
};

class MouseEvent
{
public:
    int Type;                 // +0x00
    unsigned char Button;     // +0x04
    float X;                  // +0x08
    float Y;                  // +0x0c
    float Z;                  // +0x10
    int WheelDelta;           // +0x14
    int ButtonState;          // +0x18

    void Clear()
    {
        Button = 0;
        Type = 0;
        WheelDelta = 0;
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
        ButtonState = 0;
    }
};

class GamePadAnalogEvent
{
public:
    int Type;                 // +0x00
    unsigned char PadIndex;   // +0x04
    int PadKeyCode;           // +0x08
    unsigned char IsRepeat;   // +0x0c
    float X;                  // +0x10
    float Y;                  // +0x14

    void Clear()
    {
        PadIndex = 0;
        Type = 18;
        PadKeyCode = 0;
        IsRepeat = 0;
        X = 0.0f;
        Y = 0.0f;
    }
};

}}

class BSGFxEventBuffer
{
public:
    int unk00;                                   // +0x000
    unsigned int uiTopKeyEventIndex;             // +0x004
    unsigned int uiTopCharEventIndex;            // +0x008
    unsigned int uiTopMouseEventIndex;           // +0x00c
    unsigned int uiTopGamePadAnalogEventIndex;   // +0x010
    Scaleform::GFx::KeyEvent KeyEventsA[32];     // +0x014
    Scaleform::GFx::CharEvent CharEventsA[32];   // +0x314
    Scaleform::GFx::MouseEvent MouseEventsA[16]; // +0x514
    Scaleform::GFx::GamePadAnalogEvent GamePadAnalogEventsA[4]; // +0x6d4

    BSGFxEventBuffer();
};

extern BSGFxEventBuffer* DAT_145aa46f8;

// src: PC_PDB_2019 0x140d45490
BSGFxEventBuffer::BSGFxEventBuffer()
{
    DAT_145aa46f8 = this;
    int nChar = 32;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;

    int i = 0;
    int nKey = nChar;
    while (--nChar >= 0)
    {
        KeyEventsA[i].Clear();
        ++i;
    }

    i = 0;
    while (--nKey >= 0)
    {
        CharEventsA[i].Clear();
        ++i;
    }

    i = 0;
    int nMouse = 16;
    while (--nMouse >= 0)
    {
        MouseEventsA[i].Clear();
        ++i;
    }

    GamePadAnalogEventsA[0].PadIndex = 0;
    GamePadAnalogEventsA[0].Type = 18;
    GamePadAnalogEventsA[0].PadKeyCode = 0;
    GamePadAnalogEventsA[0].IsRepeat = 0;
    GamePadAnalogEventsA[0].X = 0.0f;
    GamePadAnalogEventsA[0].Y = 0.0f;
    GamePadAnalogEventsA[1].PadIndex = 0;
    GamePadAnalogEventsA[1].Type = 18;
    GamePadAnalogEventsA[1].PadKeyCode = 0;
    GamePadAnalogEventsA[1].IsRepeat = 0;
    GamePadAnalogEventsA[1].X = 0.0f;
    GamePadAnalogEventsA[1].Y = 0.0f;
    BSGFxEventBuffer* self = this;
    self->GamePadAnalogEventsA[2].PadIndex = 0;
    GamePadAnalogEventsA[2].Type = 18;
    GamePadAnalogEventsA[2].PadKeyCode = 0;
    GamePadAnalogEventsA[2].IsRepeat = 0;
    GamePadAnalogEventsA[2].X = 0.0f;
    GamePadAnalogEventsA[2].Y = 0.0f;
    self->GamePadAnalogEventsA[3].PadIndex = 0;
    GamePadAnalogEventsA[3].Type = 18;
    GamePadAnalogEventsA[3].PadKeyCode = 0;
    GamePadAnalogEventsA[3].IsRepeat = 0;
    GamePadAnalogEventsA[3].X = 0.0f;
    GamePadAnalogEventsA[3].Y = 0.0f;
}
}   // namespace f4m_140d45490

// @f4 0x140d455d0
namespace f4m_140d455d0 {
void FUN_142936d38(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d455d0(char* arg0)
{
    FUN_142936d38(arg0, 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d455d0

// @f4 0x140d456a0
namespace f4m_140d456a0 {
void FUN_141b41d40(void*, void*);

void* FUN_140d456a0(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d40(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_140d456a0

// @f4 0x140d45700
namespace f4m_140d45700 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* FUN_140d45700(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self, other);
    FUN_141b42770(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d45700

// @f4 0x140d45750
namespace f4m_140d45750 {
// addr: 0x140d45750
// src: reasoned; PC_PDB_2019 0x140d45750 (HelpMessageManager constructor)

extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fd0(void*);
extern class Mid_140d45750* DAT_1459da118;
extern void* DAT_142d3bb20[];
extern void* DAT_142d3bb30[];

struct BSTArray_140d45750 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140d45750() throw() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};

struct SpinLock_140d45750 {
    BSSpinLock lock;
    SpinLock_140d45750() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

template <class T>
struct Singleton_140d45750 {
    void* pad18;
    Singleton_140d45750() throw() {
        DAT_1459da118 = static_cast<T*>(this);
    }
};

struct Receiver_140d45750 {
    void* vtable;
    int field08;
    int pad0c;
    void* sinkVtable;
};

class Mid_140d45750 : public Receiver_140d45750, public Singleton_140d45750<Mid_140d45750> {
public:
    Mid_140d45750() throw() {
        field08 = -1;
        vtable = DAT_142d3bb20;
        sinkVtable = DAT_142d3bb30;
    }
};

class HMM_140d45750 : public Mid_140d45750 {
public:
    HMM_140d45750() throw();

    BSTArray_140d45750 messages;  // +0x20
    int currentIndex;             // +0x38
    int currentGroup;             // +0x3c
    SpinLock_140d45750 arrayLock; // +0x40
    bool queueRefresh;            // +0x48
};

HMM_140d45750::HMM_140d45750() throw() : currentIndex(-1), currentGroup(0) {
    queueRefresh = false;
}
}   // namespace f4m_140d45750

// @f4 0x140d45800
namespace f4m_140d45800 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace f4m_140d45800

// @f4 0x140d45840
namespace f4m_140d45840 {
extern "C" void FUN_141b15980(void* self);
extern "C" void* DAT_142d3bf18;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attr, int manualReset, int initialState, const char* name);

struct InitGameDataThread_140d45840 {
    void* vtable;
    uint64_t unk08[9];
    void* event;
};

extern "C" InitGameDataThread_140d45840* FUN_140d45840(InitGameDataThread_140d45840* self)
{
    FUN_141b15980(self);
    self->vtable = &DAT_142d3bf18;
    self->event = CreateEventA(nullptr, 1, 0, nullptr);
    return self;
}
}   // namespace f4m_140d45840

// @f4 0x140d45920
namespace f4m_140d45920 {
extern "C" {
    void FUN_141b10d00(void*);
    void FUN_141b10fd0(void*);
    extern void* DAT_145a675a0;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

class LooksMenuEvent {};

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_145a675a0 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace f4m_140d45920

// @f4 0x140d459e0
namespace f4m_140d459e0 {
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);

struct HandleLock {
    HandleLock() : owner(0), count(0) {}

    volatile uint32_t owner;
    volatile uint32_t count;
};

struct HandleManager;
extern HandleManager* DAT_145a6ad70;

struct HandleArray {
    HandleArray() {
        FUN_141b10fd0(this);
        FUN_141b10d00(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct HandleManager;
struct HandleManagerSingleton {
    HandleManagerSingleton();

    uint32_t unk00;
};

struct HandleManager : HandleManagerSingleton {
    HandleManager();

    HandleLock lock;
    HandleArray active;
    HandleArray freed;
};

inline HandleManagerSingleton::HandleManagerSingleton() {
    DAT_145a6ad70 = static_cast<HandleManager*>(this);
}

HandleManager::HandleManager() {
}
}   // namespace f4m_140d459e0

// @f4 0x140d45a40
namespace f4m_140d45a40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace Hazard {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* DAT_145a6bd90;

// Keeps the hazards in the world.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &DAT_145a6bd90> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray hazards;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace f4m_140d45a40

// @f4 0x140d45af0
namespace f4m_140d45af0 {
void FUN_140f30bb0(char*);
void FUN_140f30e30(char*);
void FUN_140f310e0(char*);
void FUN_140f31180(char*);
void FUN_140f31230(char*);
void FUN_140f31840(char*);
void FUN_140f31c30(char*);
void FUN_140f32110(char*);
void FUN_140f325f0(char*);
void FUN_140f32aa0(char*);
void FUN_140f32e70(char*);
void FUN_140f33090(char*);
void FUN_140f33300(char*);
void FUN_140f33750(char*);
void FUN_140f33a60(char*);
void FUN_140f33d90(char*);
void FUN_140f343c0(char*);
void FUN_140f349f0(char*);
void FUN_140f34da0(char*);
void FUN_140f35150(char*);
void FUN_140f35460(char*);
void FUN_140f35770(char*);
void FUN_140f35830(char*);
void FUN_140f358f0(char*);
extern char* DAT_145aa4728;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d45af0(char* arg0)
{
    DAT_145aa4728 = arg0;
    FUN_140f30bb0((arg0 + 0x8));
    FUN_140f30e30((arg0 + 0x168));
    FUN_140f310e0((arg0 + 0x2C8));
    FUN_140f31180((arg0 + 0x428));
    FUN_140f31230((arg0 + 0x588));
    FUN_140f31840((arg0 + 0xBD0));
    FUN_140f31c30((arg0 + 0x11F0));
    FUN_140f32110((arg0 + 0x1830));
    FUN_140f325f0((arg0 + 0x1E70));
    FUN_140f32aa0((arg0 + 0x24A8));
    FUN_140f32e70((arg0 + 0x2AD0));
    FUN_140f33090((arg0 + 0x30F0));
    FUN_140f33300((arg0 + 0x3710));
    FUN_140f33750((arg0 + 0x3D40));
    FUN_140f33a60((arg0 + 0x4368));
    FUN_140f33d90((arg0 + 0x4990));
    FUN_140f343c0((arg0 + 0x4FD8));
    FUN_140f349f0((arg0 + 0x5620));
    FUN_140f34da0((arg0 + 0x5C48));
    FUN_140f35150((arg0 + 0x6270));
    FUN_140f35460((arg0 + 0x6890));
    FUN_140f35770((arg0 + 0x6EB0));
    FUN_140f35830((arg0 + 0x73D0));
    FUN_140f358f0((arg0 + 0x78F0));
    return arg0;
}
}   // namespace f4m_140d45af0

// @f4 0x140d45d50
namespace f4m_140d45d50 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D45D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D45D50();
};

// Starts unlocked with empty lists.
LockedLists140D45D50::LockedLists140D45D50() : flag(false)
{
}
}   // namespace f4m_140d45d50

// @f4 0x140d45dc0
namespace f4m_140d45dc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class SubtitleManager;
// The one SubtitleManager.  src: reasoned (.data)
extern SubtitleManager* DAT_1458d0ae0;

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t DAT_1438cce04;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(DAT_1438cce04) {}

    uint32_t handle;
};

// The events this manager sends.  src: reasoned
class EventSource_140d44f70 {
public:
    EventSource_140d44f70();

    void* unknown00[10];
};

// Keeps the subtitles shown on screen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, &DAT_1458d0ae0> {
public:
    SubtitleManager();

    uint64_t unknown00;
    BSTArray subtitles;
    ObjectRefHandle speaker;
    EventSource_140d44f70 events;
};

// src: modding community (Buffout 4 PDB)
SubtitleManager::SubtitleManager()
{
}
}   // namespace f4m_140d45dc0

// @f4 0x140d45e30
namespace f4m_140d45e30 {
extern void* DAT_1458d32e8;

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

struct TESDataHandlerPostBuildFileListSourceEventSourceSpinLock {
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct TESDataHandlerPostBuildFileListSourceSinkArray {
    TESDataHandlerPostBuildFileListSourceSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandlerPostBuildFileListSource {
public:
    TESDataHandlerPostBuildFileListSource();
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock lock;
    TESDataHandlerPostBuildFileListSourceSinkArray sinks;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingRegisters;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x140d45e30
TESDataHandlerPostBuildFileListSource::TESDataHandlerPostBuildFileListSource() : notifying(false)
{
    TESDataHandlerPostBuildFileListSource* self = reinterpret_cast<TESDataHandlerPostBuildFileListSource*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    if (self)
        DAT_1458d32e8 = reinterpret_cast<uint8_t*>(self) - 0x58;
    else
        DAT_1458d32e8 = 0;
}
}   // namespace f4m_140d45e30

// @f4 0x140d45ed0
namespace f4m_140d45ed0 {
extern "C" void* DAT_142d3bb78;
extern "C" void* DAT_1459da208;
extern "C" void FUN_142114320(void* self);

struct UISaveLoadManager_140d45ed0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    uint32_t unk58;
};

extern "C" UISaveLoadManager_140d45ed0* FUN_140d45ed0(UISaveLoadManager_140d45ed0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rax = p + 8;
    if (rax != nullptr) {
        DAT_1459da208 = rax - 8;
    } else {
        DAT_1459da208 = nullptr;
    }
    self->vtable = &DAT_142d3bb78;
    FUN_142114320(p + 0x10);
    self->unk28 = nullptr;
    (&self->unk30)[0] = 0;
    self->unk48 = 0;
    self->unk50 = nullptr;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_140d45ed0

// @f4 0x140d45f30
namespace f4m_140d45f30 {
void FUN_141b15980();
extern char DAT_142d3bef0[];
extern void* DAT_142c175c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d45f30(char* arg0)
{
    FUN_141b15980();
    *reinterpret_cast<char**>(arg0) = DAT_142d3bef0;
    char* result2 = reinterpret_cast<char* (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(DAT_142c175c8)(0, 0, 0, 0);
    *reinterpret_cast<char**>((arg0 + 0x50)) = result2;
    return arg0;
}
}   // namespace f4m_140d45f30

// @f4 0x140d45f70
namespace f4m_140d45f70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d45f70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d45f70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d45f70

// @f4 0x140d45fb0
namespace f4m_140d45fb0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d45fb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::FUN_140d45fb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d45fb0

// @f4 0x140d45ff0
namespace f4m_140d45ff0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d45ff0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::FUN_140d45ff0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d45ff0
