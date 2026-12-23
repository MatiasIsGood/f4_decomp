// src/f4staging/f4blk_140ae0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140ae2030
namespace f4m_140ae2030 {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal DAT_145a60bf8;  // the queue

// src: reasoned name. A 64-bit handle.
struct QueuedHandle {
    uint64_t value;  // 00
};

const QueuedHandle* FUN_140a50980();  // the empty handle
void FUN_140ae2ed0(HandleQueueGlobal* queue, bool add, QueuedHandle* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues a remove request for the handle unless it is empty.
void FUN_140ae2030(QueuedHandle* handle)
{
    if (handle->value != FUN_140a50980()->value) {
        FUN_140ae2ed0(&DAT_145a60bf8, false, handle);
    }
}
}   // namespace f4m_140ae2030

// @f4 0x140ae2070
namespace f4m_140ae2070 {
extern "C" void* FUN_140a50980();
extern "C" void FUN_140ae2ed0(void* a, uint8_t b, void* c);
extern "C" char DAT_145a60bf8;

extern "C" void FUN_140ae2070(void* self, uint8_t flag)
{
    void* p = FUN_140a50980();
    void* v = *reinterpret_cast<void**>(p);
    if (*reinterpret_cast<void**>(self) != v) {
        FUN_140ae2ed0(&DAT_145a60bf8, flag, self);
    }
}
}   // namespace f4m_140ae2070

// @f4 0x140ae20c0
namespace f4m_140ae20c0 {
class PlayerWeaponReloadEvent
{
public:
    PlayerWeaponReloadEvent(bool abStarted, bool abSuccess) throw() : bStarted(abStarted), bSuccess(abSuccess) {}

    bool bStarted;
    bool bSuccess;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
    template <class Event>
    class EventSource
    {
    public:
        EventSource(void* owner) throw();
        static void* operator new(size_t, void* p) throw() { return p; }

        char pad[0x10];
        BSTEventSource<Event> source;       // 0x10
    };
};

typedef BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> ReloadSource_140ae20c0;

extern ReloadSource_140ae20c0* DAT_145a60570;
extern char DAT_145a606f0[];
extern char* DAT_1458cec18;

namespace SendHUDMessage
{
    void OnPlayerReloaded();
}

// src: PC_PDB_2019 0x140ae20c0
void SendHUDMessage::OnPlayerReloaded()
{
    PlayerWeaponReloadEvent kEvent(true, true);
    ReloadSource_140ae20c0* reg = DAT_145a60570;
    if (!reg)
    {
        reg = new (DAT_145a606f0) ReloadSource_140ae20c0(DAT_1458cec18 + 0x10);
        DAT_145a60570 = reg;
    }
    reg->source.Notify(kEvent);
}
}   // namespace f4m_140ae20c0

// @f4 0x140ae2110
namespace f4m_140ae2110 {
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_145a60590;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a608b0;
extern "C" void* FUN_140a12be0(void* a, void* b);
extern "C" void FUN_140ae4eb0(void* a, void* b);

struct Cls_140ae2110 {
    uint8_t unk00[0x134];
    uint32_t f134;
};

extern "C" void FUN_140ae2110()
{
    Cls_140ae2110* p = static_cast<Cls_140ae2110*>(DAT_145aa4388);
    uint32_t v = (p->f134 >> 1) & 7;
    void* q = DAT_145a60590;
    struct {
        uint32_t value;
        uint8_t flag;
    } local;
    local.flag = 1;
    local.value = v;
    if (q == nullptr) {
        q = FUN_140a12be0(&DAT_145a608b0, (uint8_t*)DAT_1458cec18 + 0x10);
        DAT_145a60590 = q;
    }
    FUN_140ae4eb0((uint8_t*)q + 0x10, &local);
}
}   // namespace f4m_140ae2110

// @f4 0x140ae2180
namespace f4m_140ae2180 {
extern uint8_t DAT_145a60bf8[];

void** FUN_140a4fd20(); // current
void** FUN_140a50980(); // previous
void   FUN_140ae2ed0(void* manager, bool flag, void** current);

// Notifies the manager when the current value changed.
void FUN_140ae2180(bool flag)
{
    void** current = FUN_140a4fd20();
    if (*current != *FUN_140a50980())
    {
        FUN_140ae2ed0(DAT_145a60bf8, flag, current);
    }
}
}   // namespace f4m_140ae2180

// @f4 0x140ae21d0
namespace f4m_140ae21d0 {
// src: reasoned name. The global the request goes to.
struct RequestQueueGlobal;
extern RequestQueueGlobal DAT_145a60c38;  // the queue

// src: reasoned name. An object with a 32-bit id at +0x14.
struct IdHolder14 {
    char unk00[0x14];
    uint32_t id;  // 14
};

void FUN_140ae2da0(RequestQueueGlobal* queue, bool add, void* extra, uint32_t id);  // queues the request

// src: reasoned name (a forwarder). Queues an add request for the holder's id.
void FUN_140ae21d0(IdHolder14* holder)
{
    FUN_140ae2da0(&DAT_145a60c38, true, 0, holder->id);
}
}   // namespace f4m_140ae21d0

// @f4 0x140ae21f0
namespace f4m_140ae21f0 {
class BSFixedStringCS
{
public:
    void* data;
};

class TESQuest;
class HUDNotificationEvent;
class BSTGlobalEventEventSourceHUDNotificationEvent;
class BSTEventSourceHUDNotificationEvent;

extern "C" HUDNotificationEvent* FUN_140a644c0(HUDNotificationEvent* event, const BSFixedString& name, TESQuest& quest);
extern "C" BSTGlobalEventEventSourceHUDNotificationEvent* FUN_140a6b6f0(BSTGlobalEventEventSourceHUDNotificationEvent* source, void* owner);
extern "C" void FUN_140ae42b0(BSTEventSourceHUDNotificationEvent* source, const HUDNotificationEvent* event);
extern "C" void FUN_141b41e60(BSFixedString* str);
extern "C" void FUN_141b427e0(BSFixedStringCS* str);

extern BSFixedString DAT_145a60bc8;
extern BSTGlobalEventEventSourceHUDNotificationEvent DAT_145a64cc0;
extern void* DAT_1458cec18;
extern BSTGlobalEventEventSourceHUDNotificationEvent* DAT_145a64bf0;

class HUDNotificationEvent
{
public:
    BSFixedString name;
    BSFixedStringCS text;
    uint8_t pad18[0x2C];
    bool valid;
};

class SendHUDMessage
{
public:
    static void DisplayQuestStarted(TESQuest& arQuest);
};

// src: PC_PDB_2019 0x140ae21f0
void SendHUDMessage::DisplayQuestStarted(TESQuest& arQuest)
{
    HUDNotificationEvent event;
    HUDNotificationEvent* result = FUN_140a644c0(&event, DAT_145a60bc8, arQuest);
    if (!result->valid) {
        BSTGlobalEventEventSourceHUDNotificationEvent* source = DAT_145a64bf0;
        if (!source) {
            source = FUN_140a6b6f0(&DAT_145a64cc0, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = source;
        }
        FUN_140ae42b0(reinterpret_cast<BSTEventSourceHUDNotificationEvent*>(reinterpret_cast<uint8_t*>(source) + 0x10), result);
    }
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&event) + 0x38) = 0;
    FUN_141b427e0(reinterpret_cast<BSFixedStringCS*>(reinterpret_cast<uint8_t*>(&event) + 8));
    FUN_141b41e60(&event.name);
}
}   // namespace f4m_140ae21f0

// @f4 0x140ae2270
namespace f4m_140ae2270 {
extern "C" void* DAT_145a60bd8;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* FUN_140a644c0(void* self, void* a, void* b);
extern "C" void* FUN_140a6b6f0(void* self, void* a);
extern "C" void FUN_140ae42b0(void* self, void* a);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140ae2270(void* a)
{
    uint8_t buf[0x38];
    void* r = FUN_140a644c0(buf, &DAT_145a60bd8, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = FUN_140a6b6f0(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        FUN_140ae42b0(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    FUN_141b427e0(buf + 8);
    FUN_141b41e60(buf);
}
}   // namespace f4m_140ae2270

// @f4 0x140ae22f0
namespace f4m_140ae22f0 {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* FUN_140a645d0(void* self, void* a, const void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" void* FUN_140a6b6f0(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void FUN_140ae42b0(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void FUN_141b427e0(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void FUN_141b41e60(void* string);

// Cached global event source.  src: reasoned name
extern "C" void* DAT_145a64bf0;
// Static storage of the global event source.  src: reasoned name
extern "C" char DAT_145a64cc0[];
// The engine's event manager.  src: reasoned name
extern "C" char* DAT_1458cec18;

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void QueueEvent(void* a, const void* b)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)FUN_140a645d0(&event, a, b);

    if (!ev->m_ready) {
        void* source = DAT_145a64bf0;
        if (source == NULL) {
            source = FUN_140a6b6f0(DAT_145a64cc0, DAT_1458cec18 + 0x10);
            DAT_145a64bf0 = source;
        }
        FUN_140ae42b0((char*)source + 0x10, ev);
    }

    event.m_enabled = 0;
    FUN_141b427e0(&event.m_owner);
    FUN_141b41e60(&event);
}
}   // namespace f4m_140ae22f0

// @f4 0x140ae2370
namespace f4m_140ae2370 {
extern "C" void* DAT_145a60be0;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* FUN_140a64710(void* self, void* a, void* b);
extern "C" void* FUN_140a6b6f0(void* self, void* a);
extern "C" void FUN_140ae42b0(void* self, void* a);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140ae2370(void* a)
{
    uint8_t buf[0x38];
    void* r = FUN_140a64710(buf, &DAT_145a60be0, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = FUN_140a6b6f0(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        FUN_140ae42b0(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    FUN_141b427e0(buf + 8);
    FUN_141b41e60(buf);
}
}   // namespace f4m_140ae2370

// @f4 0x140ae23f0
namespace f4m_140ae23f0 {
extern "C" void* DAT_145a60bf0;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* FUN_140a64710(void* self, void* a, void* b);
extern "C" void* FUN_140a6b6f0(void* self, void* a);
extern "C" void FUN_140ae42b0(void* self, void* a);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140ae23f0(void* a)
{
    uint8_t buf[0x38];
    void* r = FUN_140a64710(buf, &DAT_145a60bf0, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = FUN_140a6b6f0(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        FUN_140ae42b0(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    FUN_141b427e0(buf + 8);
    FUN_141b41e60(buf);
}
}   // namespace f4m_140ae23f0

// @f4 0x140ae2470
namespace f4m_140ae2470 {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// The global event source that receives built events.  src: reasoned name
struct EventSource {
    uint8_t m_pad00[0x10];      // +0x00
    void* m_pPendingList;       // +0x10
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* FUN_140a64710(void* self, const void* a, void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" EventSource* FUN_140a6b6f0(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void FUN_140ae42b0(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void FUN_141b427e0(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void FUN_141b41e60(void* string);

// Cached global event source.  src: reasoned name
extern "C" EventSource* DAT_145a64bf0;
// Static storage of the global event source.  src: reasoned name
extern "C" char DAT_145a64cc0[];
// The engine's event manager.  src: reasoned name
extern "C" char* DAT_1458cec18;
// Name of the event this helper queues.  src: reasoned name
extern "C" char DAT_145a60be8[];

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void FUN_140ae2470(void* self)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)FUN_140a64710(&event, DAT_145a60be8, self);

    if (!ev->m_ready) {
        EventSource* source = DAT_145a64bf0;
        if (source == NULL) {
            source = FUN_140a6b6f0(DAT_145a64cc0, DAT_1458cec18 + 0x10);
            DAT_145a64bf0 = source;
        }
        FUN_140ae42b0(&source->m_pPendingList, ev);
    }

    event.m_enabled = 0;
    FUN_141b427e0(&event.m_owner);
    FUN_141b41e60(&event);
}
}   // namespace f4m_140ae2470

// @f4 0x140ae24f0
namespace f4m_140ae24f0 {
extern "C" void* FUN_140a648d0(void* out, void* a2, void* a3);
extern "C" void* FUN_140a6b6f0(void* self, void* a2);
extern "C" void FUN_140ae42b0(void* self, void* a2);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" uint8_t DAT_145a64cc0;

extern "C" void FUN_140ae24f0(void* a1, void* a2)
{
    uint8_t buf[0x40];
    void* result = FUN_140a648d0(buf, a1, a2);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x3C) == 0) {
        void* global = DAT_145a64bf0;
        if (global == nullptr) {
            global = FUN_140a6b6f0(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = global;
        }
        FUN_140ae42b0(reinterpret_cast<uint8_t*>(global) + 0x10, result);
    }
    reinterpret_cast<uint8_t*>(buf)[0x38] = 0;
    FUN_141b427e0(buf + 8);
    FUN_141b41e60(buf);
}
}   // namespace f4m_140ae24f0

// @f4 0x140ae2570
namespace f4m_140ae2570 {
struct HUDMode;
HUDMode* FUN_140a500e0();
HUDMode* FUN_140a50980();
void FUN_140ae2ed0(void* aGlobal, bool aInsideMemory, HUDMode* aMode);

extern unsigned char DAT_145a60bf8;

struct HUDFlags {
    bool insideMemory : 1;
};
struct HUDState {
    char unk000[0xdfc];
    HUDFlags flags;
    void SetInsideMemory(bool a) { flags.insideMemory = a; }
};
extern HUDState* DAT_145aa4388;

namespace SendHUDMessage {
// src: PC_PDB_2019 0x140ae2570
void SetInsideMemoryHUDMode(bool aInsideMemory)
{
    DAT_145aa4388->SetInsideMemory(aInsideMemory);
    HUDMode* mode = FUN_140a500e0();
    HUDMode* invalid = FUN_140a50980();
    if (*reinterpret_cast<void* const*>(mode) != *reinterpret_cast<void* const*>(invalid)) {
        FUN_140ae2ed0(&DAT_145a60bf8, aInsideMemory, mode);
    }
}
}
}   // namespace f4m_140ae2570

// @f4 0x140ae25d0
namespace f4m_140ae25d0 {
extern "C" void* FUN_140a4f4a0(int index);
extern "C" void* FUN_140a50980();
extern "C" void FUN_140ae2ed0(void* a, bool b, void* c);
extern "C" void* DAT_145aa4388;
extern "C" uint8_t DAT_145a60bf8;

extern "C" void FUN_140ae25d0(int index)
{
    uint8_t* base = static_cast<uint8_t*>(DAT_145aa4388);
    *reinterpret_cast<int*>(base + 0xdf8) = index;

    void* p1 = FUN_140a4f4a0(1);
    void* q1 = FUN_140a50980();
    if (*reinterpret_cast<void**>(p1) != *reinterpret_cast<void**>(q1)) {
        FUN_140ae2ed0(&DAT_145a60bf8, index == 1, p1);
    }

    void* p2 = FUN_140a4f4a0(2);
    void* q2 = FUN_140a50980();
    if (*reinterpret_cast<void**>(p2) != *reinterpret_cast<void**>(q2)) {
        FUN_140ae2ed0(&DAT_145a60bf8, index == 2, p2);
    }

    void* p3 = FUN_140a4f4a0(3);
    void* q3 = FUN_140a50980();
    if (*reinterpret_cast<void**>(p3) != *reinterpret_cast<void**>(q3)) {
        FUN_140ae2ed0(&DAT_145a60bf8, index == 3, p3);
    }
}
}   // namespace f4m_140ae25d0

// @f4 0x140ae2690
namespace f4m_140ae2690 {
extern "C" void* FUN_140a50500();
extern "C" void* FUN_140a50980();
extern "C" void FUN_140ae2ed0(void* a, uint8_t b, void* c);
extern "C" void* DAT_145a60bf8;

extern "C" void FUN_140ae2690(uint8_t flag)
{
    void* rbx = FUN_140a50500();
    void* rax = FUN_140a50980();
    void* rdx = *reinterpret_cast<void**>(rax);
    if (*reinterpret_cast<void**>(rbx) != rdx) {
        FUN_140ae2ed0(&DAT_145a60bf8, flag, rbx);
    }
}
}   // namespace f4m_140ae2690

// @f4 0x140ae26e0
namespace f4m_140ae26e0 {
struct OwnerData_140ae26e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ManagedObject_140ae26e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FlagState_140ae26e0 {
    bool flag;
};

extern ManagedObject_140ae26e0* DAT_145a61b68;
extern OwnerData_140ae26e0* DAT_1458cec18;
extern uint8_t DAT_145a61bc0;

ManagedObject_140ae26e0* FUN_140a40fb0(const void* context, const void* data);
void FUN_140ae3fb0(const void* object, bool* flag);

void FUN_140ae26e0()
{
    FlagState_140ae26e0 state = {};

    ManagedObject_140ae26e0* object = DAT_145a61b68;
    if (!object)
    {
        object = FUN_140a40fb0(&DAT_145a61bc0, &DAT_1458cec18->unk10);
        DAT_145a61b68 = object;
    }

    FUN_140ae3fb0(&object->unk10, &state.flag);
}
}   // namespace f4m_140ae26e0

// @f4 0x140ae2730
namespace f4m_140ae2730 {
extern unsigned char DAT_145a60c10[];
void FUN_140ae2da0(void*, int, int, int);

void FUN_140ae2730()
{
    FUN_140ae2da0(DAT_145a60c10, 0, 0, 0);
}
}   // namespace f4m_140ae2730

// @f4 0x140ae2750
namespace f4m_140ae2750 {
extern int DAT_143730358;
extern int DAT_143730340;
extern float DAT_145a61480;
extern float DAT_145a61484;

void FUN_140ae2750()
{
    int a = DAT_143730358;
    a = a * a;
    DAT_145a61480 = (float)a;
    int b = DAT_143730340;
    b = b * b;
    DAT_145a61484 = (float)b;
}
}   // namespace f4m_140ae2750

// @f4 0x140ae2790
namespace f4m_140ae2790 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

extern BSSpinLock DAT_145a66b08;
extern char DAT_145a66aa0[0x40];
extern uint8_t DAT_145a66ae0;
extern uint32_t DAT_145a66b30;
extern uint32_t DAT_145a66b34;
extern uint32_t DAT_145a66b38;
extern uint32_t DAT_145a66b3c;

struct S_140ae2790 {
    uint64_t m_o00, m_o08, m_o10, m_o18, m_o20, m_o28, m_o30, m_o38;
    uint64_t m_o40, m_o48, m_o50, m_o58, m_o60, m_o68, m_o70, m_o78;
    uint64_t m_o80, m_o88, m_o90, m_o98, m_oa0, m_oa8, m_ob0, m_ob8;
    uint64_t m_oc0, m_oc8, m_od0, m_od8, m_oe0, m_oe8, m_of0, m_of8;
    uint64_t m_o100, m_o108, m_o110, m_o118;
    char m_o120[0x40];
    uint64_t m_o160, m_o168, m_o170, m_o178;
    uint32_t m_o180;
    uint32_t m_o184;
    uint32_t m_o188;
    uint32_t m_o18c;
    uint32_t m_o190;
};

void FUN_140ae2790(S_140ae2790* a1) {
    if (!a1) {
        return;
    }
    DAT_145a66b08.Lock(0);
    memcpy_s(DAT_145a66aa0, 0x40, a1->m_o120, 0x40);
    DAT_145a66b30 = a1->m_o184;
    DAT_145a66b34 = a1->m_o188;
    DAT_145a66b38 = a1->m_o18c;
    DAT_145a66b3c = a1->m_o190;
    DAT_145a66ae0 = 1;
    DAT_145a66b08.Unlock();
}
}   // namespace f4m_140ae2790

// @f4 0x140ae2840
namespace f4m_140ae2840 {
extern uint8_t DAT_145a66ae0;
extern BSSpinLock DAT_145a66b08;
extern uint8_t DAT_145a66aa0;
extern uint8_t DAT_145a66b30;
extern float DAT_142c89518;

void FUN_141badb00(void* arg1, void* arg2, void* arg3, float* arg4, float* arg5, float* arg6, float arg7);

void FUN_140ae2840(void* arg1, float* arg2)
{
    if (DAT_145a66ae0)
    {
        DAT_145a66b08.Lock(nullptr);
        FUN_141badb00(&DAT_145a66aa0, &DAT_145a66b30, arg1, arg2, arg2 + 1, arg2 + 2, DAT_142c89518);
        DAT_145a66b08.Unlock();
    }
}
}   // namespace f4m_140ae2840

// @f4 0x140ae2900
namespace f4m_140ae2900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ae2900(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae2900

// @f4 0x140ae2950
namespace f4m_140ae2950 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void FUN_14000e040(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char FUN_140ae2950(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        FUN_14000e040((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_140ae2950

// @f4 0x140ae29a0
namespace f4m_140ae29a0 {
struct FixedString {
    const char* text;
};

extern FixedString DAT_145a60bc8;
extern FixedString DAT_145a60bd0;
extern FixedString DAT_145a60bd8;

bool FUN_140ae29a0(const FixedString& name)
{
    const char* text = name.text;
    return text == DAT_145a60bc8.text ||
           text == DAT_145a60bd0.text ||
           text == DAT_145a60bd8.text;
}
}   // namespace f4m_140ae29a0

// @f4 0x140ae29d0
namespace f4m_140ae29d0 {
extern void* DAT_145a60be0;  // a wanted kind
extern void* DAT_145a60be8;  // a wanted kind
extern void* DAT_145a60bf0;  // a wanted kind

// src: reasoned name. Whether the held kind is one of the three wanted kinds.
bool FUN_140ae29d0(void* const* kind)
{
    void* value = *kind;
    if (value == DAT_145a60be0 || value == DAT_145a60be8 || value == DAT_145a60bf0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ae29d0

// @f4 0x140ae2a00
namespace f4m_140ae2a00 {
extern void *DAT_145a60c40;

bool FUN_140ae2a00(const void *object) {
  return *reinterpret_cast<void *const *>(object) == DAT_145a60c40;
}
}   // namespace f4m_140ae2a00

// @f4 0x140ae2a20
namespace f4m_140ae2a20 {
extern unsigned char DAT_145a60c30[];
void FUN_140ae2da0(void*, int, int, int);

void FUN_140ae2a20()
{
    FUN_140ae2da0(DAT_145a60c30, 0, 0, 0);
}
}   // namespace f4m_140ae2a20

// @f4 0x140ae2a40
namespace f4m_140ae2a40 {
extern unsigned char DAT_145a60c18[];
void FUN_140ae2da0(void*, int, int, int);

void FUN_140ae2a40()
{
    FUN_140ae2da0(DAT_145a60c18, 0, 0, 0);
}
}   // namespace f4m_140ae2a40

// @f4 0x140ae2a60
namespace f4m_140ae2a60 {
extern unsigned char DAT_145a60c20[];
void FUN_140ae2da0(void*, void*, int, int);

void FUN_140ae2a60(int apArg1, void* apArg2)
{
    FUN_140ae2da0(DAT_145a60c20, apArg2, 0, apArg1);
}
}   // namespace f4m_140ae2a60

// @f4 0x140ae2a80
namespace f4m_140ae2a80 {
extern char DAT_145a60c50[];
void FUN_140ae2fe0(void*, unsigned int, unsigned __int64, float);

void FUN_140ae2a80(unsigned __int64 auiArg0, float afArg1, unsigned char auiArg2)
{
	FUN_140ae2fe0(DAT_145a60c50, (unsigned char)auiArg2, auiArg0, afArg1);
}
}   // namespace f4m_140ae2a80

// @f4 0x140ae2aa0
namespace f4m_140ae2aa0 {
extern unsigned char DAT_145a60c58[];
void FUN_140ae2da0(void*, int, int, int);

void FUN_140ae2aa0()
{
    FUN_140ae2da0(DAT_145a60c58, 0, 0, 0);
}
}   // namespace f4m_140ae2aa0

// @f4 0x140ae2ac0
namespace f4m_140ae2ac0 {
class MessageQueue;

extern MessageQueue DAT_145a60c48;  // the queue

void FUN_140ae2da0(MessageQueue* queue, bool flag, const char* text, void* extra);  // posts one message

// src: reasoned name. Posts a non-empty text to the queue.
void FUN_140ae2ac0(const char* text)
{
    if (text && *text) {
        FUN_140ae2da0(&DAT_145a60c48, true, text, 0);
    }
}
}   // namespace f4m_140ae2ac0

// @f4 0x140ae2af0
namespace f4m_140ae2af0 {
extern "C" void* FUN_140a2df00(void* self, void* a, uint32_t b, uint8_t c, uint8_t d, uint8_t e);
extern "C" void* FUN_140a4a710(void* self, void* a);
extern "C" void FUN_140ae48b0(void* self, void* a);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_145a620d8;
extern "C" void* DAT_1458cec18;
extern "C" uint8_t DAT_145a62150;

extern "C" void FUN_140ae2af0(void* self)
{
    uint8_t buf[0x20];
    void* rbx = FUN_140a2df00(buf, self, 0, 1, 0, 1);
    void* rax = DAT_145a620d8;
    if (rax == nullptr) {
        rax = FUN_140a4a710(&DAT_145a62150, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a620d8 = rax;
    }
    FUN_140ae48b0(reinterpret_cast<uint8_t*>(rax) + 0x10, rbx);
    FUN_141b41e60(buf + 8);
    FUN_141b41e60(buf);
}
}   // namespace f4m_140ae2af0

// @f4 0x140ae2b70
namespace f4m_140ae2b70 {
struct BSFixedStringRep {
    void* pData;
};

struct HUDPerkVaultBoyData {
    BSFixedStringRep swfName;
    void* soundForm;
    uint8_t pad28;
    uint8_t pad28_hi;
    uint8_t pad2A;
};

extern void* DAT_145a65370;
extern void* DAT_1458cec18;
extern uint8_t DAT_145a653a0[];

extern "C" void FUN_141b41ca0(void* str);
extern "C" void FUN_141b41e60(void* str);
extern "C" void* FUN_141b41ed0(void* str, const void* other);
extern "C" void* FUN_140a7cbe0(void* owner, void* arg);
extern "C" void FUN_140ae45b0(void* source, const void* data);

struct SendHUDMessage {
    // src: PC_PDB_2019 0x140ae2b70
    static void ShowPerkVaultBoyOnHUD(const BSFixedStringRep& arPerkVaultBoySwfName, const void* apSoundForm);
};

void SendHUDMessage::ShowPerkVaultBoyOnHUD(const BSFixedStringRep& arPerkVaultBoySwfName, const void* apSoundForm)
{
    HUDPerkVaultBoyData perkVBData;
    FUN_141b41ca0(&perkVBData.swfName);
    perkVBData.soundForm = nullptr;
    perkVBData.pad28 = 0x0; perkVBData.pad28_hi = 0x0;
    perkVBData.pad2A = 0;
    FUN_141b41ed0(&perkVBData.swfName, &arPerkVaultBoySwfName);
    void* source = DAT_145a65370;
    perkVBData.soundForm = (void*)apSoundForm;
    if (source == nullptr) {
        source = FUN_140a7cbe0(DAT_145a653a0, (uint8_t*)DAT_1458cec18 + 0x10);
        DAT_145a65370 = source;
    }
    FUN_140ae45b0((uint8_t*)source + 0x10, &perkVBData);
    FUN_141b41e60(&perkVBData.swfName);
}
}   // namespace f4m_140ae2b70

// @f4 0x140ae2cf0
namespace f4m_140ae2cf0 {
// The lazily created singleton.  src: reasoned name
extern "C" void* DAT_145a61330;

// The creation context.  src: reasoned name
extern "C" void* DAT_1458cec18;

// The creation lock.  src: reasoned name
extern "C" char DAT_145a61340;

// Creates the singleton.  src: reasoned name
extern "C" void* FUN_140a35760(void* a1, void* a2);

// Applies the value.  src: reasoned name
extern "C" void FUN_140ae4bb0(void* a1, void* a2);

// Applies the value to the singleton.
// src: reasoned name
struct Flags
{
    unsigned char a;
    unsigned char b;
};

void FUN_140ae2cf0()
{
    void* p = DAT_145a61330;
    Flags f;
    f.a = 1;
    f.b = 1;
    if (p == NULL)
    {
        p = FUN_140a35760(&DAT_145a61340, (char*)DAT_1458cec18 + 0x10);
        DAT_145a61330 = p;
    }
    FUN_140ae4bb0((char*)p + 0x10, &f);
}
}   // namespace f4m_140ae2cf0

// @f4 0x140ae2d40
namespace f4m_140ae2d40 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_140ae2d40(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_140ae2d40(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140ae2d40

// @f4 0x140ae2d70
namespace f4m_140ae2d70 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_140ae2d70(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140ae2d70
