// src/f4staging/f4blk_141b20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x141b2d050
namespace f4m_141b2d050 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x14];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    float m38; // +0x38
    float m3c; // +0x3c
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*, int, int);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_141b2d050(Object* apArg1, int apArg2, int apArg3, int apArg4, float apArg5, float apArg6)
{
    apArg1->m8 = apArg2;
    apArg1->m24 = 0;
    apArg1->mc = apArg3;
    apArg1->m30 = apArg4;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83, apArg3, apArg4);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m28, DAT_1458d4170);
    apArg1->m34 = 0;
}
}   // namespace f4m_141b2d050

// @f4 0x141b2d0e0
namespace f4m_141b2d0e0 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
void DAT_142b57d10();
int FUN_142936bcc(void (*cleanup)());
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41ed0(FixedString* destination, const FixedString* source);

inline const FixedString* EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    return &DAT_1458d4170;
}

struct NamedRequest
{
    void* owner;
    uint32_t state;
    uint32_t requestId;
    std::aligned_storage<0x14, 4>::type requestState;
    uint32_t progress;
    FixedString name;
    uint32_t nameFlags;
    bool complete;
    uint32_t firstValue;
    uint32_t secondValue;

    void FUN_141b2d0e0(uint32_t id, uint32_t first, uint32_t second);
};

void NamedRequest::FUN_141b2d0e0(uint32_t id, uint32_t first, uint32_t second)
{
    state = 1;
    requestId = id;
    progress = 0;
    firstValue = first;
    secondValue = second;
    FUN_141b41ed0(&name, EmptyString());
    complete = false;
}
}   // namespace f4m_141b2d0e0

// @f4 0x141b2d160
namespace f4m_141b2d160 {
extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

extern void FUN_141b41d40(void* aString, const void* aSource);
extern void FUN_141b41ed0(void* aThis, const void* aOther);
extern void FUN_142936bcc(void (*aFunc)());
extern void FUN_142b57d10();

// CursorMoveEvent // src: PDB 1.10.155
struct CursorMoveEvent {
    void* vtable;
    int eDevice;
    int iDeviceID;
    char reserved0[0x14];
    int eHandled;
    char strUserEvent[0xc];
    bool bDisabled;
    char reserved1[3];
    int iCursorPosX;
    int iCursorPosY;
};

// CursorMoveEvent::Init // src: PDB 1.10.155
void FUN_141b2d160(CursorMoveEvent* event, int aDeviceID, int aiPosX, int aiPosY)
{
    event->eDevice = 1;
    event->iDeviceID = aDeviceID;
    event->eHandled = 0;
    event->iCursorPosX = aiPosX;
    event->iCursorPosY = aiPosY;

    unsigned guard = DAT_1458d4178;
    CursorMoveEvent* self = event;
    if ((guard & 1) == 0) {
        DAT_1458d4178 = guard | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&self->strUserEvent, DAT_1458d4170);
    self->bDisabled = false;
}
}   // namespace f4m_141b2d160

// @f4 0x141b2d1e0
namespace f4m_141b2d1e0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41ed0(FixedString* string, const FixedString* other);
int FUN_142936bcc(void (*function)());
void DAT_142b57d10();

// The empty name, built on first use and released at exit.
inline const FixedString* EmptyName()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    return &DAT_1458d4170;
}

struct TimedEvent
{
    uint64_t unknown00;
    uint32_t type;      // 0x08
    uint32_t id;        // 0x0c
    uint8_t unknown10[0x14];
    uint32_t counter;   // 0x24
    FixedString name;   // 0x28
    uint32_t target;    // 0x30
    bool handled;       // 0x34
    float start;        // 0x38
    float duration;     // 0x3c
    uint32_t flags;     // 0x40
    uint32_t priority;  // 0x44

    void FUN_141b2d1e0(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                       uint32_t eventFlags, uint32_t eventPriority);
};

// Sets the event up as a type 2 event with the given timing and an empty name.
void TimedEvent::FUN_141b2d1e0(uint32_t eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                               uint32_t eventFlags, uint32_t eventPriority)
{
    type = 2;
    id = eventID;
    counter = 0;
    target = eventTarget;
    start = eventStart;
    duration = eventDuration;
    flags = eventFlags;
    priority = eventPriority;
    FUN_141b41ed0(&name, EmptyName());
    handled = false;
}
}   // namespace f4m_141b2d1e0

// @f4 0x141b2d2b0
namespace f4m_141b2d2b0 {
void FUN_141b41ed0(void* target, void* source);

struct Event_141b2d2b0 {
    char unk00[0x24];
    unsigned int value;  // 24
    char first[0xc];     // 28
    bool handled;        // 34
    char unk35[3];
    char second[8];      // 38
};

// src: reasoned; resets the event value, copies both names (FUN_141b41ed0) and clears the handled flag. Name unknown.
void FUN_141b2d2b0(Event_141b2d2b0* event, void* first, void* second)
{
    event->value = 0;
    FUN_141b41ed0(event->first, first);
    FUN_141b41ed0(event->second, second);
    event->handled = false;
}
}   // namespace f4m_141b2d2b0

// @f4 0x141b2d3a0
namespace f4m_141b2d3a0 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ScopedReadLock_141b2d3a0
{
    ScopedReadLock_141b2d3a0(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedReadLock_141b2d3a0()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;
};

struct OwnerState_141b2d3a0
{
    char pad000[0xed8];
    void* lock;
    char pad_ee0[0xef0 - 0xed8 - sizeof(void*)];
    uint32_t value;
};

struct OutputState_141b2d3a0
{
    uint64_t unk00;
    uint32_t unk08;
};

void FUN_141b2d3a0(OwnerState_141b2d3a0* self, OutputState_141b2d3a0* output)
{
    ScopedReadLock_141b2d3a0 lock((void*)&self->lock);

    output->unk08 = self->value;
}
}   // namespace f4m_141b2d3a0

// @f4 0x141b2d3f0
namespace f4m_141b2d3f0 {
struct Cmd { void FUN_141b2d050(unsigned int, unsigned int, unsigned int, float, float); };
struct Queue {
    void* vt; char pool[8];
    Cmd* FUN_141b2d8b0(unsigned int, void*, unsigned char);
    void FUN_141b2d810(Cmd*);
    void FUN_141b2d3f0(unsigned int a, unsigned int b, unsigned int c, float d, float e);
};
void Queue::FUN_141b2d3f0(unsigned int a, unsigned int b, unsigned int c, float d, float e) {
    Cmd* cmd = FUN_141b2d8b0(0, pool, 0x1e);
    if (cmd) {
        cmd->FUN_141b2d050(a, b, c, d, e);
        FUN_141b2d810(cmd);
    }
}
}   // namespace f4m_141b2d3f0

// @f4 0x141b2d490
namespace f4m_141b2d490 {
extern "C" void* FUN_141b2d9b0(void* self, uint32_t a, void* b, uint8_t c);
extern "C" void FUN_141b2d810(void* self, void* node);

struct Cls_141b2d490 {
    uint8_t unk00[0x788];
    uint8_t unk788;
};

struct Node_141b2d490 {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t unk0c[0x18];
    uint32_t f24;
    uint32_t f28;
};

extern "C" void FUN_141b2d490(Cls_141b2d490* self, uint32_t value)
{
    Node_141b2d490* node = static_cast<Node_141b2d490*>(FUN_141b2d9b0(self, 3, &self->unk788, 0xF));
    if (node != nullptr) {
        node->f28 = value;
        node->f08 = 0;
        node->f24 = 0;
        FUN_141b2d810(self, node);
    }
}
}   // namespace f4m_141b2d490

// @f4 0x141b2d4e0
namespace f4m_141b2d4e0 {
extern "C" void* FUN_141b2ddd0(void* self, uint32_t a2, void* a3, uint8_t a4);
extern "C" void FUN_141b2d0e0(void* self, uint32_t a2, uint32_t a3, uint32_t a4);
extern "C" void FUN_141b2d810(void* self, void* a2);

extern "C" void FUN_141b2d4e0(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* result = FUN_141b2ddd0(self, 1, (uint8_t*)self + 0xa58, 3);
    if (result != nullptr) {
        FUN_141b2d0e0(result, a2, a3, a4);
        FUN_141b2d810(self, result);
    }
}
}   // namespace f4m_141b2d4e0

// @f4 0x141b2d560
namespace f4m_141b2d560 {
struct FUN_141b2d560_Entry
{
    void FUN_141b2d160(int32_t a, int32_t b, int32_t c); // sets the entry's values
};

// Reasoned: takes a type-2 entry from the pool at 0xb18, fills it in and queues it.
struct FUN_141b2d560_Queue
{
    FUN_141b2d560_Entry* FUN_141b2dac0(int32_t type, void* pool, uint8_t flags);
    void                 FUN_141b2d810(FUN_141b2d560_Entry* entry);
    void                 FUN_141b2d560(int32_t a, int32_t b, int32_t c);

    uint8_t unk000[0xb18];
    uint8_t pool[8]; // 0xb18
};

void FUN_141b2d560_Queue::FUN_141b2d560(int32_t a, int32_t b, int32_t c)
{
    FUN_141b2d560_Entry* entry = FUN_141b2dac0(2, pool, 3);
    if (entry)
    {
        entry->FUN_141b2d160(a, b, c);
        FUN_141b2d810(entry);
    }
}
}   // namespace f4m_141b2d560

// @f4 0x141b2d5e0
namespace f4m_141b2d5e0 {
struct Owner_141b2d5e0 {
    uint8_t unk00[0xbd8];
    uint8_t unkBD8[8];
};

struct Item_141b2d5e0;

Item_141b2d5e0* FUN_141b2ded0(Owner_141b2d5e0* owner, int type, void* container, uint8_t flags);
void FUN_141b2d1e0(Item_141b2d5e0* item, int a, int b, float x, float y, int c, int d);
void FUN_141b2d810(Owner_141b2d5e0* owner, Item_141b2d5e0* item);

void FUN_141b2d5e0(Owner_141b2d5e0* owner, int a, int b, float x, float y, int c, int d)
{
    Item_141b2d5e0* item = FUN_141b2ded0(owner, 4, owner->unkBD8, 6);
    if (item)
    {
        FUN_141b2d1e0(item, a, b, x, y, c, d);
        FUN_141b2d810(owner, item);
    }
}
}   // namespace f4m_141b2d5e0

// @f4 0x141b2d690
namespace f4m_141b2d690 {
// src: RTTI (DeviceConnectEvent); fields from the queue code that fills and links them
class DeviceConnectEvent {
public:
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    DeviceConnectEvent* next;
    uint32_t timeCode;
    uint32_t handled;
    bool connected;
};

struct DeviceConnectEventPool {
    DeviceConnectEvent first;
};

struct BSInputEventQueue {
    DeviceConnectEvent* FUN_141b2dbc0(uint32_t eventType, DeviceConnectEventPool* pool, uint8_t poolSize);
    void FUN_141b2d810(DeviceConnectEvent* event);
    void AddConnectEvent(uint32_t device, int32_t deviceID, bool connected);

    DeviceConnectEventPool* GetConnectEvents()
    {
        return reinterpret_cast<DeviceConnectEventPool*>(reinterpret_cast<uint8_t*>(this) + 0xd88);
    }
};

// Takes a free device-connect event (type 5) from the three-entry pool, fills it and queues it.
void BSInputEventQueue::AddConnectEvent(uint32_t device, int32_t deviceID, bool connected)  // src: reasoned name
{
    DeviceConnectEvent* event = FUN_141b2dbc0(5, GetConnectEvents(), 3);
    if (event) {
        event->device = device;
        event->deviceID = deviceID;
        event->connected = connected;
        event->handled = 0;
        FUN_141b2d810(event);
    }
}
}   // namespace f4m_141b2d690

// @f4 0x141b2d700
namespace f4m_141b2d700 {
struct Object;
struct Result0;

struct Membere18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe18];
	Membere18_Object ke18;
};

struct Member28_Result0
{
	char data[0xc];
};

struct Member38_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
	Member28_Result0 k28;
	unsigned char u34;
	char pad35[0x3];
	Member38_Result0 k38;
};

Result0* FUN_141b2dcd0(Object*, unsigned int, void*, unsigned char);
void FUN_141b41ed0(void*, unsigned __int64);
void FUN_141b2d810(Object*, Result0*);

void FUN_141b2d700(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_141b2dcd0(apThis, 6, &apThis->ke18, 3);
	if (r0)
	{
	r0->u24 = 0;
	FUN_141b41ed0(&r0->k28, auiArg1);
	FUN_141b41ed0(&r0->k38, auiArg2);
	r0->u34 = 0;
	FUN_141b2d810(apThis, r0);
	}
}
}   // namespace f4m_141b2d700

// @f4 0x141b2d790
namespace f4m_141b2d790 {
struct ListNode_141b2d790 {
    uint8_t pad0[0x18];
    void* pNext;
    uint32_t uiCount;
};

void FUN_141b10930(void*);
void FUN_141b10bf0(void*);

struct ReadGuard_141b2d790 {
    void* pLock;

    ReadGuard_141b2d790(void* lock) : pLock(lock) { FUN_141b10930(pLock); }
    ~ReadGuard_141b2d790() { if (pLock) FUN_141b10bf0(pLock); }
};

struct Queue_141b2d790 {
    char pad0[0xed8];
    char lock;
    ListNode_141b2d790* pHead;
    ListNode_141b2d790* pTail;
    uint32_t uiCount;

    void* FUN_141b2d790(uint32_t& arTimeCount);
};

static inline bool ShouldAdvance_141b2d790(ListNode_141b2d790* cur, uint32_t* time) {
    return cur != 0 && cur->uiCount < *time;
}

void* Queue_141b2d790::FUN_141b2d790(uint32_t& arTimeCount) {
    ReadGuard_141b2d790 guard(&lock);

    ListNode_141b2d790* cur = pHead;
    while (ShouldAdvance_141b2d790(cur, &arTimeCount))
        cur = (ListNode_141b2d790*)cur->pNext;

    arTimeCount = uiCount;

    return cur;
}
}   // namespace f4m_141b2d790

// @f4 0x141b2d810
namespace f4m_141b2d810 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Node_141b2d810 {
    uint8_t unk00[0x0c];
    uint32_t type0c;
    uint8_t unk10[8];
    Node_141b2d810* next18;
    uint32_t id20;
};

struct Obj_141b2d810 {
    uint8_t unk00[0xed8];
    BSReadWriteLock lock;
    Node_141b2d810* head;
    Node_141b2d810* tail;
    uint32_t nextId;
};

extern "C" {
extern uint8_t DAT_143846358;
extern void* DAT_1459da210;
void FUN_141b282d0(void* p, Node_141b2d810* node);
}

void FUN_141b2d810(Obj_141b2d810* self, Node_141b2d810* node) {
    AutoWriteLock guard(&self->lock);
    if (!self->head) {
        self->head = node;
    }
    if (self->tail) {
        self->tail->next18 = node;
    }
    self->tail = node;
    node->id20 = self->nextId++;
    node->next18 = 0;
    if (!DAT_143846358 || node->type0c != 1) {
        FUN_141b282d0(DAT_1459da210, node);
    }
}
}   // namespace f4m_141b2d810

// @f4 0x141b2d8b0
namespace f4m_141b2d8b0 {
struct BSReadWriteLock_141b2d8b0 {
    uint8_t data[8];
};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock_141b2d8b0* lock);
    void FUN_141b10c00(BSReadWriteLock_141b2d8b0* lock);
}

struct AutoWriteLock_141b2d8b0 {
    BSReadWriteLock_141b2d8b0* lock;
    AutoWriteLock_141b2d8b0(BSReadWriteLock_141b2d8b0* l) : lock(l) {
        FUN_141b109b0(lock);
    }
    ~AutoWriteLock_141b2d8b0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct InputEvent_141b2d8b0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2d8b0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2d8b0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2d8b0 rwLock;
    InputEvent_141b2d8b0* head;
    InputEvent_141b2d8b0* tail;

    InputEvent_141b2d8b0* GetCachedEvent(uint32_t eventType, InputEvent_141b2d8b0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d8b0
InputEvent_141b2d8b0* BSInputEventQueue_141b2d8b0::GetCachedEvent(uint32_t eventType, InputEvent_141b2d8b0* cache, uint8_t count) {
    InputEvent_141b2d8b0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2d8b0 guard(&rwLock);
        InputEvent_141b2d8b0* cur = head;
        InputEvent_141b2d8b0* found = 0;
        InputEvent_141b2d8b0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2d8b0

// @f4 0x141b2d9b0
namespace f4m_141b2d9b0 {
struct BSReadWriteLock_141b2d9b0 {
    uint8_t data[8];
};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock_141b2d9b0* lock);
    void FUN_141b10c00(BSReadWriteLock_141b2d9b0* lock);
}

struct AutoWriteLock_141b2d9b0 {
    BSReadWriteLock_141b2d9b0* lock;
    AutoWriteLock_141b2d9b0(BSReadWriteLock_141b2d9b0* l) : lock(l) {
        FUN_141b109b0(lock);
    }
    ~AutoWriteLock_141b2d9b0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct InputEvent_141b2d9b0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2d9b0* next;
    int32_t state;
    uint8_t pad24[0xc];
};

struct BSInputEventQueue_141b2d9b0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2d9b0 rwLock;
    InputEvent_141b2d9b0* head;
    InputEvent_141b2d9b0* tail;

    InputEvent_141b2d9b0* GetCachedEvent(uint32_t eventType, InputEvent_141b2d9b0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d9b0
InputEvent_141b2d9b0* BSInputEventQueue_141b2d9b0::GetCachedEvent(uint32_t eventType, InputEvent_141b2d9b0* cache, uint8_t count) {
    InputEvent_141b2d9b0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2d9b0 guard(&rwLock);
        InputEvent_141b2d9b0* cur = head;
        InputEvent_141b2d9b0* found = 0;
        InputEvent_141b2d9b0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2d9b0

// @f4 0x141b2dac0
namespace f4m_141b2dac0 {
struct BSReadWriteLock_141b2dac0 {
    uint8_t data[8];
};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock_141b2dac0* lock);
    void FUN_141b10c00(BSReadWriteLock_141b2dac0* lock);
}

struct AutoWriteLock_141b2dac0 {
    BSReadWriteLock_141b2dac0* lock;
    AutoWriteLock_141b2dac0(BSReadWriteLock_141b2dac0* l) : lock(l) {
        FUN_141b109b0(lock);
    }
    ~AutoWriteLock_141b2dac0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct InputEvent_141b2dac0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2dac0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2dac0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2dac0 rwLock;
    InputEvent_141b2dac0* head;
    InputEvent_141b2dac0* tail;

    InputEvent_141b2dac0* GetCachedEvent(uint32_t eventType, InputEvent_141b2dac0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2dac0
InputEvent_141b2dac0* BSInputEventQueue_141b2dac0::GetCachedEvent(uint32_t eventType, InputEvent_141b2dac0* cache, uint8_t count) {
    InputEvent_141b2dac0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2dac0 guard(&rwLock);
        InputEvent_141b2dac0* cur = head;
        InputEvent_141b2dac0* found = 0;
        InputEvent_141b2dac0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2dac0

// @f4 0x141b2dbc0
namespace f4m_141b2dbc0 {
enum INPUT_EVENT_TYPE {
    INPUT_EVENT_TYPE_BUTTON = 0
};

// src: PC_PDB_2019 (InputEvent: queued events are chained through pNext; a cached event is free while its
// timestamp is -1)
class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t unk08[8];
    INPUT_EVENT_TYPE eEventType;   // 10
    InputEvent* pNext;             // 18
    int iTimeCode;                 // 20
};

// src: PC_PDB_2019 (0x30 bytes)
class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;   // 28
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForWrite
    void FUN_141b109b0();
    // src: BSReadWriteLock::UnlockWrite
    void FUN_141b10c00();

    uint32_t uiWriterThread;
    volatile int32_t uiLock;
};

// Holds a read-write lock for writing while in scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->FUN_141b109b0(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->FUN_141b10c00();
    }
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (layout, 0xef8 bytes)
class BSInputEventQueue {
public:
    DeviceConnectEvent* GetCachedEvent(INPUT_EVENT_TYPE aeType, DeviceConnectEvent* const aArrayHeadA,
                                       unsigned char aCacheSize);

    uint8_t unk000[0xed8];
    BSReadWriteLock InputLock;   // ed8
    InputEvent* pQueueHead;      // ee0
    InputEvent* pQueueTail;      // ee8
    unsigned int uiEventTimeCounter;
};

// Returns a free event from the cache array; when all of them are in use, takes the oldest queued event of the
// same type out of the queue and reuses it.
// src: PC_PDB_2019 0x141b2dbc0
DeviceConnectEvent* BSInputEventQueue::GetCachedEvent(INPUT_EVENT_TYPE aeType,
                                                                          DeviceConnectEvent* const aArrayHeadA,
                                                                          unsigned char aCacheSize)
{
    DeviceConnectEvent* event = aArrayHeadA;
    unsigned char i = 1;
    while (event && event->iTimeCode != -1 && i < aCacheSize)
        event = &aArrayHeadA[i++];
    if (!event || event->iTimeCode != -1) {
        BSAutoWriteLock lock(&InputLock);
        InputEvent* found = 0;
        InputEvent* previous = 0;
        InputEvent* current = pQueueHead;
        while (!found && current) {
            if (current->eEventType == aeType && current->iTimeCode != -1) {
                found = current;
            } else {
                previous = current;
                current = current->pNext;
            }
        }
        if (found) {
            if (previous)
                previous->pNext = found->pNext;
            if (found == pQueueHead)
                pQueueHead = pQueueHead->pNext;
            if (found == pQueueTail)
                pQueueTail = previous;
            found->iTimeCode = -1;
            found->pNext = 0;
            event = (DeviceConnectEvent*)found;
        }
    }
    return event;
}
}   // namespace f4m_141b2dbc0

// @f4 0x141b2dcd0
namespace f4m_141b2dcd0 {
class BSReadWriteLock
{
public:
    uint32_t writerThread;
    uint32_t lockCount;

    void FUN_141b109b0();
    void UnlockWrite();
};

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct InputEvent
{
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    uint32_t unk14;
    InputEvent* next;
    uint32_t timeCode;
    uint32_t handled;
};

struct KinectEvent : InputEvent
{
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct BSInputEventQueue
{
    uint8_t unk000[0xed8];
    BSReadWriteLock inputLock;
    InputEvent* queueHead;
    InputEvent* queueTail;

    KinectEvent* FUN_141b2dcd0(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize);
};

KinectEvent* BSInputEventQueue::FUN_141b2dcd0(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize)
{
    KinectEvent* result = cache;
    uint8_t index = 1;
    while (result && result->timeCode != 0xFFFFFFFF)
    {
        if (index >= cacheSize)
            break;
        result = &cache[index++];
    }
    if (result && result->timeCode == 0xFFFFFFFF)
        return result;

    WriteLockScope scope = {&inputLock};
    scope.lock->FUN_141b109b0();
    InputEvent* current = queueHead;
    InputEvent* found = 0;
    InputEvent* previous = 0;
    while (!found && current)
    {
        if (current->eventType == eventType && current->timeCode != 0xFFFFFFFF)
        {
            found = current;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
    if (found)
    {
        if (previous)
            previous->next = found->next;
        if (found == queueHead)
            queueHead = queueHead->next;
        if (found == queueTail)
            queueTail = previous;
        found->timeCode = 0xFFFFFFFF;
        found->next = 0;
        result = static_cast<KinectEvent*>(found);
    }
    if (scope.lock)
        scope.lock->UnlockWrite();
    return result;
}
}   // namespace f4m_141b2dcd0

// @f4 0x141b2ddd0
namespace f4m_141b2ddd0 {
struct BSReadWriteLock_141b2ddd0 {
    uint8_t data[8];
};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock_141b2ddd0* lock);
    void FUN_141b10c00(BSReadWriteLock_141b2ddd0* lock);
}

struct AutoWriteLock_141b2ddd0 {
    BSReadWriteLock_141b2ddd0* lock;
    AutoWriteLock_141b2ddd0(BSReadWriteLock_141b2ddd0* l) : lock(l) {
        FUN_141b109b0(lock);
    }
    ~AutoWriteLock_141b2ddd0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct InputEvent_141b2ddd0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2ddd0* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue_141b2ddd0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2ddd0 rwLock;
    InputEvent_141b2ddd0* head;
    InputEvent_141b2ddd0* tail;

    InputEvent_141b2ddd0* GetCachedEvent(uint32_t eventType, InputEvent_141b2ddd0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ddd0
InputEvent_141b2ddd0* BSInputEventQueue_141b2ddd0::GetCachedEvent(uint32_t eventType, InputEvent_141b2ddd0* cache, uint8_t count) {
    InputEvent_141b2ddd0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2ddd0 guard(&rwLock);
        InputEvent_141b2ddd0* cur = head;
        InputEvent_141b2ddd0* found = 0;
        InputEvent_141b2ddd0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2ddd0

// @f4 0x141b2ded0
namespace f4m_141b2ded0 {
struct BSReadWriteLock_141b2ded0 {
    uint8_t data[8];
};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock_141b2ded0* lock);
    void FUN_141b10c00(BSReadWriteLock_141b2ded0* lock);
}

struct AutoWriteLock_141b2ded0 {
    BSReadWriteLock_141b2ded0* lock;
    AutoWriteLock_141b2ded0(BSReadWriteLock_141b2ded0* l) : lock(l) {
        FUN_141b109b0(lock);
    }
    ~AutoWriteLock_141b2ded0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct InputEvent_141b2ded0 {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent_141b2ded0* next;
    int32_t state;
    uint8_t pad24[0x24];
};

struct BSInputEventQueue_141b2ded0 {
    uint8_t pad00[0xed8];
    BSReadWriteLock_141b2ded0 rwLock;
    InputEvent_141b2ded0* head;
    InputEvent_141b2ded0* tail;

    InputEvent_141b2ded0* GetCachedEvent(uint32_t eventType, InputEvent_141b2ded0* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ded0
InputEvent_141b2ded0* BSInputEventQueue_141b2ded0::GetCachedEvent(uint32_t eventType, InputEvent_141b2ded0* cache, uint8_t count) {
    InputEvent_141b2ded0* result = cache;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= count) {
            break;
        }
        result = &cache[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock_141b2ded0 guard(&rwLock);
        InputEvent_141b2ded0* cur = head;
        InputEvent_141b2ded0* found = 0;
        InputEvent_141b2ded0* prev = 0;
        while (!found && cur) {
            if (cur->eventType == eventType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace f4m_141b2ded0
