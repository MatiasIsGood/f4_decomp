// src/f4staging/f4blk_141b20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b2f000
namespace f4m_141b2f000 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_141b2f000(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_141b2f000

// @f4 0x141b2f010
namespace f4m_141b2f010 {
// src: PC_PDB_2019 0x141b2f010
class BSInputDevice {
public:
    virtual void Update();

protected:
    void CreateButtonEvent(int aiButton, float afValue, bool abNewState, bool abOldState);
};

class BSKeyboardDevice : public BSInputDevice {
};

class BSPCKeyboardDevice : public BSKeyboardDevice {
public:
    virtual void Poll(float afPollDelta);

private:
    unsigned char reserved[0x68];
    bool pPrevKeyboardStateA[256];
    bool pCurrKeyboardStateA[256];
};

void BSPCKeyboardDevice::Poll(float afPollDelta) {
    for (uint32_t i = 0; i < 256; ++i) {
        if (i == 9 && (pCurrKeyboardStateA[0xA4] || pCurrKeyboardStateA[0xA5] ||
                       pCurrKeyboardStateA[0xA0] || pCurrKeyboardStateA[0xA1]))
            continue;

        const bool prev = pPrevKeyboardStateA[i];
        if (prev || pCurrKeyboardStateA[i] != prev)
            CreateButtonEvent(static_cast<int>(i), afPollDelta, prev, pCurrKeyboardStateA[i]);
    }

    bool* dst = pPrevKeyboardStateA; const bool* src = pCurrKeyboardStateA;
    memcpy(dst, src, 256);
}
}   // namespace f4m_141b2f010

// @f4 0x141b2f130
namespace f4m_141b2f130 {
class BSPCKeyboardDevice;

void FUN_141b2f130(BSPCKeyboardDevice*)
{
}
}   // namespace f4m_141b2f130

// @f4 0x141b2f140
namespace f4m_141b2f140 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct State_141b2f140 {
    char unk000[0x70];
    char current[0x100];   // 70
    char previous[0x100];  // 170
};

// src: reasoned; clears both 256-byte state tables. Name unknown.
void FUN_141b2f140(State_141b2f140* state)
{
    memset(state->current, 0, 0x100);
    memset(state->previous, 0, 0x100);
}
}   // namespace f4m_141b2f140

// @f4 0x141b2f180
namespace f4m_141b2f180 {
struct RawKeyboardInput_141b2f180
{
    uint8_t header[0x18];       
    uint16_t makeCode;          
    uint16_t flags;             
    uint16_t reserved;          
    uint16_t virtualKey;        
};

struct KeyboardState_141b2f180
{
    uint8_t unk00[0x170];       
    uint8_t keys[0x100];        
};

extern uint32_t (*DAT_142c18100)(uint32_t code, uint32_t mapType);

void FUN_141b2f180(KeyboardState_141b2f180* keyboard, const RawKeyboardInput_141b2f180* input)
{
    uint32_t key = input->virtualKey;
    uint32_t flags = input->flags;
    uint32_t makeCode = input->makeCode;

    if (key == 0xff)
        return;

    if (key == 0x10)
        key = DAT_142c18100(makeCode, 3);
    else if (key == 0x90)
        DAT_142c18100(key, 0);

    uint8_t extended = (flags >> 1) & 1;
    uint8_t mapped = (flags >> 2) & 1;
    if (mapped && key != 0x13)
        DAT_142c18100(key, 0);

    switch (key)
    {
    case 0x11:
        key = 0xa2 + (extended != 0);
        goto store;
    case 0x12:
        key = 0xa4 + (extended != 0);
        goto store;
    case 0x2d:
        if (extended) break;
        key = 0x60;
        goto store;
    case 0x2e:
        if (extended) break;
        key = 0x6e;
        goto store;
    case 0x24:
        if (extended) break;
        key = 0x67;
        goto store;
    case 0x23:
        if (extended) break;
        key = 0x61;
        goto store;
    case 0x21:
        if (extended) break;
        key = 0x69;
        goto store;
    case 0x22:
        if (extended) break;
        key = 0x63;
        goto store;
    case 0x25:
        if (extended) break;
        key = 0x64;
        goto store;
    case 0x27:
        if (extended) break;
        key = 0x66;
        goto store;
    case 0x26:
        if (extended) break;
        key = 0x68;
        goto store;
    case 0x28:
        if (extended) break;
        key = 0x62;
        goto store;
    case 0x0c:
        if (extended) break;
        key = 0x65;
        goto store;
    default:
        break;
    }

    if (key >= 0x100)
        goto done;
store:
    keyboard->keys[key] = static_cast<uint8_t>(~flags & 1);
done:
    ;
}
}   // namespace f4m_141b2f180

// @f4 0x141b2f360
namespace f4m_141b2f360 {
extern void* DAT_145a5fa60;
void FUN_141b2d490(void*);

void FUN_141b2f360()
{
    FUN_141b2d490(DAT_145a5fa60);
}
}   // namespace f4m_141b2f360

// @f4 0x141b2f370
namespace f4m_141b2f370 {
// src: PC_PDB_2019 0x141b2f370
class BSPCMouseDevice
{
public:
    virtual void Initialize();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Reset();  // src: reasoned from the device initialization call
};

// src: PC_PDB_2019 0x141b2f370
void BSPCMouseDevice::Initialize()
{
    Reset();
}
}   // namespace f4m_141b2f370

// @f4 0x141b2f380
namespace f4m_141b2f380 {
// src: PC_PDB_2019 0x141b2f380
class BSInputEventQueue {
public:
    void AddMouseMoveEvent(int deviceId, int dx, int dy);
    void AddCursorMoveEvent(int deviceId, int x, int y);
};

extern "C" BSInputEventQueue* DAT_145a5fa60;

class BSInputDevice {
public:
    virtual ~BSInputDevice();
    int m_deviceType;
    int m_deviceId;

protected:
    void CreateButtonEvent(int keyCode, float dt, bool down, bool prevDown);
    void CreateButtonEvent(int keyCode, float dt, float val, float prevVal);
};

class BSPCMouseDevice : public BSInputDevice {
public:
    unsigned char m_f10[0x60];
    unsigned char m_prevButtons;
    unsigned char m_curButtons;
    short m_wheel;
    int m_dx;
    int m_dy;
    int m_cursorX;
    int m_cursorY;

    virtual void Poll(float dt);
};

void BSPCMouseDevice::Poll(float dt) {
    if (m_dx != 0 || m_dy != 0) {
        DAT_145a5fa60->AddMouseMoveEvent(m_deviceId, m_dx, m_dy);
    }
    unsigned int mask = 1;
    for (int i = 0; i < 5; ++i) {
        bool down = (m_prevButtons & mask) != 0;
        bool cur = (m_curButtons & mask) != 0;
        if (down || cur) {
            CreateButtonEvent(i, dt, down, cur);
        }
        mask = (mask << 1) | (mask >> 31);
    }
    if (m_wheel != 0) {
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, dt, 0.0f, (float)m_wheel);
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, dt, (float)m_wheel, 0.0f);
    }
    if (m_cursorX != -1 && m_cursorY != -1) {
        DAT_145a5fa60->AddCursorMoveEvent(m_deviceId, m_cursorX, m_cursorY);
    }
    m_wheel = 0;
    m_dx = 0;
    m_dy = 0;
    m_cursorX = -1;
    m_cursorY = -1;
    m_prevButtons = m_curButtons;
}
}   // namespace f4m_141b2f380

// @f4 0x141b2f4d0
namespace f4m_141b2f4d0 {
class BSPCMouseDevice;

void FUN_141b2f4d0(BSPCMouseDevice*)
{
}
}   // namespace f4m_141b2f4d0

// @f4 0x141b2f4e0
namespace f4m_141b2f4e0 {
struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    void*    object; // 0x70
    uint32_t count;  // 0x78
    uint32_t id1;    // 0x7c
    uint32_t id2;    // 0x80

    void FUN_141b2f4e0();
};

void Slot::FUN_141b2f4e0()
{
    object = 0;
    id1 = 0xffffffff;
    id2 = 0xffffffff;
    memset(&count, 0, 4);
}
}   // namespace f4m_141b2f4e0

// @f4 0x141b2f500
namespace f4m_141b2f500 {
struct Event_141b2f500
{
    char pad00[0x18];
    uint16_t type;      // 0x18
    char pad1a[2];
    uint16_t flags;     // 0x1c
    uint16_t value;     // 0x1e
    char pad20[4];
    int32_t dx;         // 0x24
    int32_t dy;         // 0x28
};

struct State_141b2f500
{
    char pad00[0x71];
    uint8_t bits;       // 0x71
    uint16_t current;   // 0x72
    int32_t x;          // 0x74
    int32_t y;          // 0x78

    void FUN_141b2f500(Event_141b2f500* e);
};

void State_141b2f500::FUN_141b2f500(Event_141b2f500* e)
{
    if (e->flags & 1)
        bits |= 1;
    if (e->flags & 2)
        bits &= ~1;
    if (e->flags & 4)
        bits |= 2;
    if (e->flags & 8)
        bits &= ~2;
    if (e->flags & 0x10)
        bits |= 4;
    if (e->flags & 0x20)
        bits &= ~4;
    if (e->flags & 0x40)
        bits |= 8;
    if (e->flags & 0x80)
        bits &= ~8;
    if (e->flags & 0x100)
        bits |= 0x10;
    if (e->flags & 0x200)
        bits &= ~0x10;
    if (e->flags == 0x400)
        current = e->value;
    if (e->type == 0)
    {
        x += e->dx;
        y += e->dy;
    }
}
}   // namespace f4m_141b2f500

// @f4 0x141b2f5a0
namespace f4m_141b2f5a0 {
// src: reasoned; four 16-bit values passed by value (two are used)
struct Point16_141b2f5a0 {
    short x;
    short y;
    short z;
    short w;
};

// src: reasoned layout: two 32-bit coordinates at +0x7c
struct Object_141b2f5a0 {
    char unk00[0x7c];
    int x;   // 7c
    int y;   // 80
};

// src: reasoned; widens and stores the two coordinates. Name unknown.
void FUN_141b2f5a0(Object_141b2f5a0* object, void* unused, Point16_141b2f5a0 point)
{
    object->x = point.x;
    object->y = point.y;
}
}   // namespace f4m_141b2f5a0

// @f4 0x141b2f5c0
namespace f4m_141b2f5c0 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x70];
	unsigned char u70;
	unsigned char u71;
	unsigned short u72;
	unsigned __int64 u74;
	unsigned __int64 u7c;
};
#pragma pack(pop)



void FUN_141b2f5c0(Object* apThis)
{
	apThis->u7c = 0xffffffffffffffff;
	apThis->u72 = 0;
	apThis->u74 = 0;
	unsigned char v0 = apThis->u71;
	apThis->u70 = (unsigned char)v0;
}
}   // namespace f4m_141b2f5c0

// @f4 0x141b2f5e0
namespace f4m_141b2f5e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void* FUN_141b31990(void* device);
void* FUN_141b31b20(void* device);
void* FUN_141b32360(void* device);
void* FUN_141b31600(void* device);

extern "C" { extern void* DAT_142e0dd68[]; extern void* DAT_142e0dd30[]; }

struct InputDevice_141b2f5e0
{
    void* vtable;                     
};

struct AllocationContextScope_141b2f5e0
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

static inline void EnsureInitState_141b2f5e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

void* FUN_141b2f5e0(uint32_t type)
{
    AllocationContextScope_141b2f5e0 scope;
    void* result = 0;
    scope.Enter(0x56);

    switch (type)
    {
    case 4:
        EnsureInitState_141b2f5e0();
        {
            void* device = FUN_141b0efd0(&DAT_1438cc980, 0x70, 0, false);
            if (device)
                result = FUN_141b31990(device);
        }
        break;

    case 2:
        EnsureInitState_141b2f5e0();
        {
            void* device = FUN_141b0efd0(&DAT_1438cc980, 0xb8, 0, false);
            if (device)
                result = FUN_141b31b20(device);
        }
        break;

    case 1:
        EnsureInitState_141b2f5e0();
        {
            void* device = FUN_141b0efd0(&DAT_1438cc980, 0x88, 0, false);
            if (device)
            {
                FUN_141b32360(device);
                void* vtable = DAT_142e0dd68;
                static_cast<InputDevice_141b2f5e0*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;

    case 0:
        EnsureInitState_141b2f5e0();
        {
            void* device = FUN_141b0efd0(&DAT_1438cc980, 0x270, 0, false);
            if (device)
            {
                FUN_141b31600(device);
                void* vtable = DAT_142e0dd30;
                static_cast<InputDevice_141b2f5e0*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;
    }

    scope.Leave();
    return result;
}
}   // namespace f4m_141b2f5e0

// @f4 0x141b2f790
namespace f4m_141b2f790 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b31600(ConstructedObject* object);

extern const char DAT_142e0dd30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141b2f790(ConstructedObject* object)
{
    FUN_141b31600(object);
    object->vtable = &DAT_142e0dd30;
    return object;
}
}   // namespace f4m_141b2f790

// @f4 0x141b2f7c0
namespace f4m_141b2f7c0 {
class BSInputDevice;

void FUN_141b32360(BSInputDevice* device) throw();

// Base of every input device; its constructor sets up the shared device state.  src: RTTI
class __declspec(novtable) BSInputDevice
{
public:
    BSInputDevice() { FUN_141b32360(this); }

    virtual ~BSInputDevice();
};

// The PC mouse.  src: RTTI
class BSPCMouseDevice : public BSInputDevice
{
public:
    BSPCMouseDevice* FUN_141b2f7c0();

    virtual ~BSPCMouseDevice();
};

// Constructor: builds the device base, then becomes a mouse device.
BSPCMouseDevice* BSPCMouseDevice::FUN_141b2f7c0()
{
    this->BSPCMouseDevice::BSPCMouseDevice();
    return this;
}
}   // namespace f4m_141b2f7c0

// @f4 0x141b2f7f0
namespace f4m_141b2f7f0 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b2f7f0(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f7f0

// @f4 0x141b2f820
namespace f4m_141b2f820 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b2f820(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f820

// @f4 0x141b2f850
namespace f4m_141b2f850 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b2f850(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f850

// @f4 0x141b2f880
namespace f4m_141b2f880 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b2f880(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2f880

// @f4 0x141b2f8b0
namespace f4m_141b2f8b0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b2f8b0(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b2f8b0

// @f4 0x141b2f930
namespace f4m_141b2f930 {
struct MemoryManager;

struct InputBindingTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
    size_t allocationSize;
};

struct BSInputDevice
{
    const void* dispatch;
    uint32_t deviceType;
    uint32_t deviceIndex;
    const char* deviceName;
    InputBindingTable bindings;
    InputBindingTable namedBindings;
};

extern const void* DAT_142e0db18[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b2ffb0(BSInputDevice* device);
void FUN_141b2eab0(InputBindingTable* table);
void FUN_141b2e9f0(InputBindingTable* table);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BSInputDevice* FUN_141b2f930(BSInputDevice* device, uint32_t flags)
{
    device->dispatch = DAT_142e0db18;
    FUN_141b2ffb0(device);
    FUN_141b2eab0(&device->namedBindings);
    FUN_141b2e9f0(&device->bindings);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, device, false);
    }
    return device;
}
}   // namespace f4m_141b2f930

// @f4 0x141b2f9b0
namespace f4m_141b2f9b0 {
struct HashEntry_141b2f9b0
{
    uint32_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry_141b2f9b0* next;        // 0x10: null when the slot is empty
};

struct HashTable_141b2f9b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    HashEntry_141b2f9b0* sentinel;    // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_141b2f9b0* entries;     // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b42850(void* out, void* value);

inline HashEntry_141b2f9b0* Find_141b2f9b0(HashTable_141b2f9b0* table, HashEntry_141b2f9b0* entries, uint32_t hash, uint32_t key)
{
    HashEntry_141b2f9b0* result = 0;
    if (entries)
    {
        HashEntry_141b2f9b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_141b2f9b0
{
    char pad00[0x18];
    HashTable_141b2f9b0 table;        // 0x18

    bool FUN_141b2f9b0(uint32_t id, void* out);
};

bool Owner_141b2f9b0::FUN_141b2f9b0(uint32_t id, void* out)
{
    uint32_t key = id;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry_141b2f9b0* entry = Find_141b2f9b0(&table, table.entries, hash, key);
    bool found = entry != 0;
    if (found)
        FUN_141b42850(out, entry->value);
    return found;
}
}   // namespace f4m_141b2f9b0

// @f4 0x141b2fa50
namespace f4m_141b2fa50 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 auiData, unsigned int auiSeed);
} // namespace BSCRC32

namespace BSStringPool {
struct Entry;
}

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};

struct ButtonNameIDEntry {
    BSFixedStringCS key;
    unsigned int value;
    ButtonNameIDEntry* pNext;
};

class ButtonNameIDHashMap {
public:
    __forceinline ButtonNameIDEntry* Find(const BSFixedStringCS& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        if (!pTable) {
            return nullptr;
        }
        ButtonNameIDEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return nullptr;
        }
        ButtonNameIDEntry* pFound = nullptr;
        do {
            if (pEntry->key.pData == aKey.pData) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedStringCS& aKey, unsigned int& arValue) const {
        const ButtonNameIDEntry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ButtonNameIDEntry* pSentinel;
    void* pUnknown20;
    ButtonNameIDEntry* pTable;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

    unsigned int GetButtonIDFromName(const BSFixedStringCS& arButtonName) const;

    int eDeviceType;
    int _DeviceID;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    ButtonNameIDHashMap ButtonNameIDMap;
};

// src: PC_PDB_2019 0x141b2fa50
unsigned int BSInputDevice::GetButtonIDFromName(const BSFixedStringCS& arButtonName) const {
    unsigned int uiID = 0xFFFFFFFF;
    ButtonNameIDMap.GetAt(arButtonName, uiID);
    return uiID;
}
}   // namespace f4m_141b2fa50

// @f4 0x141b2fae0
namespace f4m_141b2fae0 {
struct Object;
struct Arg2;
struct Value2;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, unsigned int arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x10];
	HashTable0 k10;
};
#pragma pack(pop)

struct Arg2
{
	unsigned int u0;
};

struct Value2
{
	char pad00[0xc];
	unsigned int uc;
};



unsigned char FUN_141b2fae0(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	Value2* hv0;
	bool r0 = Get(apThis->k10, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	apArg2->u0 = hv0->uc;
	}
	return r0;
}
}   // namespace f4m_141b2fae0

// @f4 0x141b2fb80
namespace f4m_141b2fb80 {
extern "C" {
void FUN_142936d38(void* dst, int val, unsigned int count);
void FUN_141b2ffb0(void* device);
void* FUN_141b3f1f0(void* stream, char* buffer, unsigned int size);
void FUN_141b2fcf0(void* device, char* line, int lineNumber);
}

// BSInputDevice::LoadButtonInfoFromStream  // src: PDB 1.10.155
char BSInputDevice_LoadButtonInfoFromStream(void* device, void* arStream)
{
	void** vtable = *(void***)arStream;
	if (((bool(__fastcall*)(void*))vtable[1])(arStream))
	{
		char buffer[1024];
		buffer[0] = 0;
		FUN_142936d38(&buffer[1], 0, 0x3ff);

		int lineNumber = 1;
		FUN_141b2ffb0(device);

		if (FUN_141b3f1f0(arStream, buffer, 0x400) != nullptr)
		{
			long long mask = 0x100002600i64;
			do
			{
				unsigned char first = (unsigned char)buffer[0];
				if (first != 0)
				{
					if (first == '/')
					{
						if (buffer[1] == '/')
							goto nextLine;
					}
					else if (first <= 0x20 && (mask & (1i64 << first)) != 0)
					{
						goto nextLine;
					}
					FUN_141b2fcf0(device, buffer, lineNumber);
				}
			nextLine:
				++lineNumber;
			} while (FUN_141b3f1f0(arStream, buffer, 0x400) != nullptr);
		}
		return 1;
	}
	return 0;
}
}   // namespace f4m_141b2fb80

// @f4 0x141b2fc90
namespace f4m_141b2fc90 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void FUN_141b93740(void*, unsigned __int64, unsigned int, unsigned int, unsigned char);
unsigned char FUN_141b2fb80(unsigned __int64, void*);
void FUN_141b93a00(void*);

unsigned char FUN_141b2fc90(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	if (auiArg1)
	{
	FUN_141b93740(&kLocalm38, auiArg1, 0, 0, 0);
	unsigned char r1 = FUN_141b2fb80(auiArg0, &kLocalm38);
	unsigned int v0 = (unsigned char)r1;
	FUN_141b93a00(&kLocalm38);
	return (unsigned char)(unsigned char)v0;
	}
	return 0;
}
}   // namespace f4m_141b2fc90

// @f4 0x141b2ffb0
namespace f4m_141b2ffb0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* data;
};

struct InputButton_141b2ffb0
{
    BSFixedStringCS name;
    char rest[0x38];
};

struct NoOpFunctor_141b2ffb0 { char pad[8]; };
void FUN_141b2ef20(void* entry, void* value) throw();

struct ButtonEntry_141b2ffb0
{
    uint32_t key;
    InputButton_141b2ffb0* value;       // 0x08
    void* next;                         // 0x10
};

struct NameEntry_141b2ffb0
{
    BSFixedStringCS key;                // 0x00
    uint32_t value;                     // 0x08
    void* next;                         // 0x10
};

template <class Entry>
struct ScatterTable_141b2ffb0
{
    char pad00[0xc];
    uint32_t capacity;      // 0x0c
    uint32_t free;          // 0x10
    uint32_t freeIndex;     // 0x14
    Entry* sentinel;        // 0x18
    char allocator[8];      // 0x20
    Entry* entries;         // 0x28
};

class BSInputDevice
{
public:
    void ClearButtonMap();

    char pad00[0x10];
    ScatterTable_141b2ffb0<ButtonEntry_141b2ffb0> DeviceButtons;    // 0x10
    ScatterTable_141b2ffb0<NameEntry_141b2ffb0> ButtonNameIDMap;    // 0x40
};

// src: PC_PDB_2019 0x141b2ffb0
void BSInputDevice::ClearButtonMap()
{
    ScatterTable_141b2ffb0<ButtonEntry_141b2ffb0>* buttons = &DeviceButtons;
    ButtonEntry_141b2ffb0* entry = buttons->entries;
    if (entry)
    {
        uint32_t remaining = buttons->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                InputButton_141b2ffb0* button = entry->value;
                if (button)
                {
                    button->name.~BSFixedStringCS();
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(button, false);
                }
                entry->next = 0;
            }
            ++entry;
        }
    }
    else
    {
        buttons->capacity = 0;
    }
    buttons->free = buttons->capacity;
    buttons->freeIndex = buttons->capacity;

    ScatterTable_141b2ffb0<NameEntry_141b2ffb0>* names = &ButtonNameIDMap;
    NameEntry_141b2ffb0* name = names->entries;
    if (name)
    {
        uint32_t remaining = names->capacity;
        while (remaining)
        {
            --remaining;
            if (name->next)
            {
                FUN_141b2ef20(name, &name->value);
                name->next = 0;
                name->key.~BSFixedStringCS();
            }
            ++name;
        }
    }
    else
    {
        names->capacity = 0;
    }
    names->free = names->capacity;
    names->freeIndex = names->capacity;
}
}   // namespace f4m_141b2ffb0
