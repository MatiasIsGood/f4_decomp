// src/f4staging/f4blk_140d50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

// @f4 0x140d51240
namespace f4m_140d51240 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d51240Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d51240Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d51240;
class Unknown140d51240;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d51240 {
public:
    virtual ~UnknownSink140d51240();
    virtual int ProcessEvent(const UnknownEvent140d51240* event, Unknown140d51240* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d51240 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d51240*> sinks;
    BSTArray<UnknownSink140d51240*> pendingRegisters;
    BSTArray<UnknownSink140d51240*> pendingUnregisters;
    int8_t notifying;

    void FUN_140d51240(const UnknownEvent140d51240* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d51240::FUN_140d51240(const UnknownEvent140d51240* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d51240

// @f4 0x140d51590
namespace f4m_140d51590 {
struct LockedCaller_140d51590;
typedef bool (*Fn_140d51590)(LockedCaller_140d51590* self, void* arg);
struct LockedCaller_140d51590 { Fn_140d51590* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller_140d51590::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace f4m_140d51590

// @f4 0x140d516d0
namespace f4m_140d516d0 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown140d516d0ContextScope {
    explicit Unknown140d516d0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown140d516d0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent when the player is moved.  src: PC_PDB_2019 (PositionPlayerEvent)
struct PositionPlayerEvent {
    // The real value names are not known; 0 is sent before the move and 3 after it.
    enum EVENT_TYPE {
        EVENT_TYPE_0 = 0,
        EVENT_TYPE_3 = 3
    };

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

// The character collision message handler; the class is not identified yet.
struct Unknown140d516d0Handler {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0a;
};

extern Unknown140d516d0Handler* DAT_145aa4720;

// Pauses character collision messages while the player is repositioned.  src: PC_PDB_2019
class CharacterCollisionMessagePlayerAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d516d0
BSEventNotifyControl CharacterCollisionMessagePlayerAdapter::ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    Unknown140d516d0ContextScope scope(0x47);
    if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_0) {
        DAT_145aa4720->unk0a = false;
    } else if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_3) {
        DAT_145aa4720->unk0a = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140d516d0

// @f4 0x140d51810
namespace f4m_140d51810 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d51810
{
    explicit ScopedMemoryContext_140d51810(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d51810() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Event_140d51810
{
    uint32_t type;
};

struct Manager_140d51810;
extern Manager_140d51810* DAT_145a6bda8;
void FUN_142530c50(Manager_140d51810* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t FUN_140d51810(const Event_140d51810* event);
};

uint32_t MovementAvoidBoxEventAdapter::FUN_140d51810(const Event_140d51810* event)
{
    ScopedMemoryContext_140d51810 scope(0x47);
    if (event->type == 3)
        FUN_142530c50(DAT_145a6bda8, 1);
    return 0;
}
}   // namespace f4m_140d51810

// @f4 0x140d51970
namespace f4m_140d51970 {
// src: PC_PDB_2019 0x140d51970

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
class TESWaitStopEvent;

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

extern "C" {
    extern unsigned int  DAT_1458cd0c8;
    extern unsigned char DAT_1458cd0c1;
    void DAT_142b51850(void);
}

extern BSPathManager DAT_1458cd0a8;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = 0x47; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*)
{
    {
        TlsGuard guard;
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            ::new (&DAT_1458cd0a8) BSPathManager();
            atexit(DAT_142b51850);
        }
    }
    DAT_1458cd0c1 = 1;
    return kControlContinue;
}
}   // namespace f4m_140d51970

// @f4 0x140d519e0
namespace f4m_140d519e0 {
// src: PC_PDB_2019 0x140d519e0

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0c1;
extern "C" char DAT_1458cd0a8[];
extern "C" void* FUN_1424a4830(void*);
extern "C" void DAT_142b51850(void);

enum BSEventNotifyControl { kBSEventNotifyControl_Continue = 0 };

struct TESSleepStopEvent;
template <class T> class BSTEventSource;

class PathManagerPositionPlayerAdapter {
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStopEvent const& arEvent,
                                              BSTEventSource<TESSleepStopEvent>* apSource);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    TESSleepStopEvent const& arEvent, BSTEventSource<TESSleepStopEvent>* apSource)
{
    typedef struct { unsigned int v; } Saved;

    Saved saved;
    saved.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x47;

    unsigned int flags = DAT_1458cd0c8;
    if ((flags & 1) == 0)
    {
        DAT_1458cd0c8 = flags | 1;
        FUN_1424a4830(DAT_1458cd0a8);
        atexit(DAT_142b51850);
    }

    DAT_146a8c9c0 = saved.v;
    DAT_1458cd0c1 = 0;
    return kBSEventNotifyControl_Continue;
}
}   // namespace f4m_140d519e0

// @f4 0x140d51a50
namespace f4m_140d51a50 {
struct RegistryState
{
    void* entries;
    size_t count;
    size_t capacity;
    bool initialized;
    bool ready;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern RegistryState DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;

RegistryState* FUN_1424a4830(RegistryState* registry);
int FUN_142936bcc(void (*cleanup)());
void FUN_142b51850();

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = current;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

int32_t FUN_140d51a50()
{
    AllocationContext context;
    context.Enter(0x47);
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        FUN_1424a4830(&DAT_1458cd0a8);
        FUN_142936bcc(FUN_142b51850);
    }
    context.Leave();
    DAT_1458cd0a8.ready = true;
    return 0;
}
}   // namespace f4m_140d51a50

// @f4 0x140d51ac0
namespace f4m_140d51ac0 {
// src: PC_PDB_2019 0x140d51ac0

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
struct TESWaitStopEvent
{
    bool bInterrupted;
};

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

extern "C" {
    extern unsigned int  DAT_1458cd0c8;
    extern unsigned char DAT_1458cd0c1;
    void DAT_142b51850(void);
}

extern BSPathManager DAT_1458cd0a8;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = 0x47; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*)
{
    {
        TlsGuard guard;
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            ::new (&DAT_1458cd0a8) BSPathManager();
            atexit(DAT_142b51850);
        }
    }
    DAT_1458cd0c1 = 0;
    return kControlContinue;
}
}   // namespace f4m_140d51ac0

// @f4 0x140d51b30
namespace f4m_140d51b30 {
struct Message_140d51b30
{
    int type;
};

class __declspec(novtable) Functor_FUN_140f02db0
{
public:
    ~Functor_FUN_140f02db0() throw();
    virtual void Call() = 0;
};

extern void* DAT_1458cee98;
void FUN_140f10c20(void* owner, Functor_FUN_140f02db0* functor) throw();
void FUN_140d534e0(void* self) throw();

class PlayerSleepWaitMovementControllerAdapter
{
public:
    class SwitchToUnloadedSetControllerFunctor : public Functor_FUN_140f02db0
    {
    public:
        SwitchToUnloadedSetControllerFunctor() throw() {}
        ~SwitchToUnloadedSetControllerFunctor() throw() {}
        virtual void Call();
    };

    virtual void v0();
    virtual int FUN_140d51b30(Message_140d51b30* msg);
};

int PlayerSleepWaitMovementControllerAdapter::FUN_140d51b30(Message_140d51b30* msg)
{
    int type = msg->type;
    if (type == 1)
    {
        SwitchToUnloadedSetControllerFunctor functor;
        FUN_140f10c20(DAT_1458cee98, &functor);
    }
    else if (type == 2)
    {
        FUN_140d534e0((char*)this - 0x20);
    }
    return 0;
}
}   // namespace f4m_140d51b30

// @f4 0x140d51b90
namespace f4m_140d51b90 {
extern "C" const unsigned char DAT_142d3d3d8[];
extern unsigned __int64 DAT_1458cee98;

void FUN_140f10c20(unsigned __int64 instance, const unsigned char** functor);  // ProcessLists::ForEachMovementController  // src: PDB 1.10.155
void FUN_140f02db0(const unsigned char** functor);  // IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor  // src: PDB 1.10.155

// PlayerSleepWaitMovementControllerAdapter::ProcessEvent  // src: PDB 1.10.155
__int64 FUN_140d51b90(void* self, void* event, void* source)
{
    const unsigned char* functor = DAT_142d3d3d8;
    FUN_140f10c20(DAT_1458cee98, &functor);
    functor = DAT_142d3d3d8;
    FUN_140f02db0(&functor);
    return 0;
}
}   // namespace f4m_140d51b90

// @f4 0x140d51bd0
namespace f4m_140d51bd0 {
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor)
struct PlayerSleepWaitMovementControllerAdapter
{
    class SwitchToLoadedSetControllerFunctor
    {
    public:
        virtual bool operator()(const uint32_t& handle);
    };
};

// Reasoned: the list of actor handles the functor runs over (BSTArray: data at 0x40, size at 0x50).
struct FUN_140d51bd0_Manager
{
    uint8_t   unk00[0x40];
    uint32_t* handles; // 0x40
    uint64_t  unk48;
    uint32_t  count;   // 0x50
};

extern FUN_140d51bd0_Manager* DAT_1458cee98;

// A callback (its three arguments are not used). Switches every listed actor to its loaded-set movement controller, stopping when the functor says so.
int32_t FUN_140d51bd0(void*, void*, void*)
{
    FUN_140d51bd0_Manager* manager = DAT_1458cee98;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < manager->count && keepGoing; ++i)
    {
        uint32_t handle = manager->handles[i];
        keepGoing = functor(handle);
    }
    return 0;
}
}   // namespace f4m_140d51bd0

// @f4 0x140d51c30
namespace f4m_140d51c30 {
// The movement controller manager pointer.  src: reasoned name
extern "C" void* DAT_1458cee98;

// The functor's vtable.  src: RTTI (SwitchToUnloadedSetControllerFunctor)
extern "C" char DAT_142d3d3d8[];

// Applies the functor to the manager.  src: traced callee
extern "C" void FUN_140f10c20(void* pManager, void* pFunctor);

// The functor's base destructor.  src: traced callee
extern "C" void FUN_140f02db0(void* pFunctor);

// The functor object; only its vtable pointer is stored.  src: RTTI
struct SwitchToUnloadedSetControllerFunctor {
    void* m_pVTable;   // +0x00
};

// Applies the switch-to-unloaded functor and destroys it.
// src: RTTI (PlayerSleepWaitMovementControllerAdapter, virtual slot 1)
uint32_t FUN_140d51c30(void* self, void* pArg1, void* pArg2)
{
    SwitchToUnloadedSetControllerFunctor functor;
    functor.m_pVTable = DAT_142d3d3d8;

    FUN_140f10c20(DAT_1458cee98, &functor);

    functor.m_pVTable = DAT_142d3d3d8;
    FUN_140f02db0(&functor);
    return 0;
}
}   // namespace f4m_140d51c30

// @f4 0x140d51c70
namespace f4m_140d51c70 {
class Actor;

// A handle to a reference: index and age bits.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

// A typed reference handle.  src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// A BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>.
struct Unknown140d51c70HandleArray {
    BSPointerHandle<Actor>& operator[](uint32_t index) { return static_cast<BSPointerHandle<Actor>*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lists of actors by process level.  src: PC_PDB_2019 (ProcessLists, 536 bytes)
class ProcessLists {
public:
    // Calls the functor for each high-process actor until it returns false.
    template <class Functor>
    void ForEachHighActor(Functor& functor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < HighActorHandleArray.base.size && keepGoing; ++i) {
            keepGoing = functor(HighActorHandleArray[i]);
        }
    }

    void* vtable;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    uint32_t hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown140d51c70HandleArray HighActorHandleArray;
};

extern ProcessLists* DAT_1458cee98;

// Switches the player's movement controllers around sleeping and waiting.  src: PC_PDB_2019
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>,
                                                 public BSTEventSink<TESSleepStopEvent>,
                                                 public BSTEventSink<TESWaitStartEvent>,
                                                 public BSTEventSink<TESWaitStopEvent>,
                                                 public BSTEventSink<PositionPlayerEvent> {
public:
    // Moves an actor back to its loaded movement controller set.  src: RTTI
    struct SwitchToLoadedSetControllerFunctor {
        virtual bool operator()(BSPointerHandle<Actor> hActor);  // src: PC_PDB_2019 0x140d48da0
    };

    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvent, BSTEventSource<TESSleepStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvent, BSTEventSource<TESSleepStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent& arEvent, BSTEventSource<TESWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent& arEvent, BSTEventSource<TESWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d51c70
BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStopEvent&, BSTEventSource<TESWaitStopEvent>*)
{
    SwitchToLoadedSetControllerFunctor functor;
    DAT_1458cee98->ForEachHighActor(functor);
    return BSEventNotify_Continue;
}
}   // namespace f4m_140d51c70

// @f4 0x140d51cd0
#pragma push_macro("ENGINE_LOCKS_H")
namespace f4m_140d51cd0 {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

struct BSPackedTask;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message) = 0;
    virtual bool TryPush(const T& message) = 0;
    virtual bool Pop(T& message) = 0;
    virtual bool TryPop(T& message) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& message)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(message);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x140d51cd0
template bool BSTCommonMessageQueue<BSPackedTask>::Push(const BSPackedTask& message);
}   // namespace f4m_140d51cd0
#pragma pop_macro("ENGINE_LOCKS_H")
