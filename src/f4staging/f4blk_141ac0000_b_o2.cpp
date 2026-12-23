// src/f4staging/f4blk_141ac0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141acb010
namespace f4m_141acb010 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char DAT_145c08da0[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void FUN_141acb010(uint32_t value);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x8 to the current target while posting is enabled.
void EventSource::FUN_141acb010(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x8, value, 0, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acb010

// @f4 0x141acb0d0
namespace f4m_141acb0d0 {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct RenderCommand {};
struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0;

struct Self141acb0d0 {
    int32_t idx;
    uint32_t unk4;
    RenderCommandList* cmdLists[2];
    uint8_t unk18[0x20c - 0x18];
    uint8_t flags20c;
};

extern RenderCommand* FUN_141ad2080(Self141acb0d0* self, uint32_t op, uint32_t a, uint64_t t, uint64_t b, uint64_t c, void* d);

void FUN_141acb0d0(Self141acb0d0* self, uint32_t arg2, uint64_t arg3) {
    uint64_t now = GetTickCount64();
    uint64_t t = now + (arg3 < 10000 ? arg3 : 10000);
    if (self->flags20c & 1) {
        DAT_145b0d300.Lock();
        RenderCommand* cmd = FUN_141ad2080(self, 0xc, arg2, t, 0, 0, &DAT_145c08da0);
        self->cmdLists[self->idx]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb0d0

// @f4 0x141acb1a0
namespace f4m_141acb1a0 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char DAT_145c08da0[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void FUN_141acb1a0(uint32_t value);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x9 to the current target while posting is enabled.
void EventSource::FUN_141acb1a0(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x9, value, 0, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acb1a0

// @f4 0x141acb260
namespace f4m_141acb260 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct AttachPoint;
struct AttachRequest;
struct AttachSource;

extern SpinLock DAT_145b0d300;  // lock guarding the attach queue
extern AttachSource DAT_145c08da0;

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);
AttachRequest* FUN_141ad2080(void* owner, uint32_t kind, uint32_t value, uint32_t flags, uint64_t first,
                             uint64_t second, AttachSource* source);
void FUN_141aee650(AttachPoint* point, AttachRequest* request);

struct AttachOwner
{
    int32_t selectedIndex;
    uint32_t unk04;
    AttachPoint* points[0x40];
    uint32_t unk208;
    uint8_t flags;

    void FUN_141acb260(uint32_t value);
};

void AttachOwner::FUN_141acb260(uint32_t value)
{
    if (flags & 1)
    {
        FUN_1400244d0(&DAT_145b0d300, 0);
        AttachRequest* request = FUN_141ad2080(this, 10, value, 0, 0, 0, &DAT_145c08da0);
        FUN_141aee650(points[selectedIndex], request);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb260

// @f4 0x141acb320
namespace f4m_141acb320 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char DAT_145c08da0[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void FUN_141acb320(uint32_t value);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0xb to the current target while posting is enabled.
void EventSource::FUN_141acb320(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0xb, value, 0, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acb320

// @f4 0x141acb540
namespace f4m_141acb540 {
// src: PC_PDB_2019 0x141acb540

extern BSSpinLock DAT_145b0d300;
extern unsigned char DAT_145c08da0;

class BSSoundMessage;
class NiAVObject;
class NiPoint3;

struct RenderCommand;
class RenderCommandList {
public:
    void PushBack(RenderCommand* cmd);
};

enum SOUND_MSG {
    SOUND_MSG_6 = 6,
    SOUND_MSG_8 = 8
};

class BSAudioManager {
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG msg, unsigned int id, long long a3, void* a4, NiAVObject* obj, const NiPoint3& pt);
public:
    int activeIdx;
    unsigned int unk04;
    RenderCommandList* lists[2];
    unsigned char unk18[0x1F4];
    unsigned int flags20C;

    void FadeTo(unsigned int id, unsigned short a2, unsigned short vol, unsigned int a4);
    void FadeInPlay(unsigned int id, unsigned short vol);
};

void BSAudioManager::FadeInPlay(unsigned int id, unsigned short vol) {
    if (flags20C & 1) {
        DAT_145b0d300.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_6, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&DAT_145c08da0));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
    if (flags20C & 1) {
        DAT_145b0d300.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_8, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&DAT_145c08da0));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
    FadeTo(id, 0, vol, 0);
}
}   // namespace f4m_141acb540

// @f4 0x141acb680
namespace f4m_141acb680 {
struct BSReadWriteLock_141acb680
{
    void FUN_141b10930() throw();     // LockForRead
    void FUN_141b10bf0() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acb680 DAT_145b0d280;

struct Key_141acb680 { uint32_t hash; };
Key_141acb680* FUN_141b107a0(Key_141acb680* out, uint32_t id, int flag) throw();

struct Sound_141acb680
{
    char pad[0x24];
    bool flag;      // 0x24
};

struct Entry_141acb680
{
    uint32_t key;               // 0x00
    char pad04[4];
    Sound_141acb680* value;     // 0x08
    Entry_141acb680* next;      // 0x10
};

static Entry_141acb680* Find_141acb680(Entry_141acb680* sentinel, uint32_t mask, Entry_141acb680* table, uint32_t hash, uint32_t key)
{
    Entry_141acb680* result = 0;
    if (table)
    {
        Entry_141acb680* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class BSAudioManager
{
public:
    bool IsPlaying(unsigned int auiSoundID) const;
    uint32_t FUN_141ad3280() const throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acb680* sentinel;     // 0x70
    char pad78[8];
    Entry_141acb680* entries;      // 0x80
};

// src: PC_PDB_2019 0x141acb680
bool BSAudioManager::IsPlaying(unsigned int auiSoundID) const
{
    uint32_t id = FUN_141ad3280();
    DAT_145b0d280.FUN_141b10930();
    Key_141acb680 k;
    FUN_141b107a0(&k, id, 0);
    Entry_141acb680* found = Find_141acb680(sentinel, mask, entries, k.hash, id);
    bool result;
    if (found && found->value && found->value->flag)
        result = true;
    else
        result = false;
    DAT_145b0d280.FUN_141b10bf0();
    return result;
}
}   // namespace f4m_141acb680

// @f4 0x141acb7e0
namespace f4m_141acb7e0 {
struct LookupValue {
    uint8_t pad[0x1c];
    uint32_t result; // +0x1c
};

struct LookupEntry {
    uint32_t key;        // +0
    LookupValue* value;  // +8
    LookupEntry* next;   // +0x10
};

struct LookupTable {
    uint8_t pad0[0x64];
    uint32_t capacity;       // +0x64
    uint8_t pad1[4];
    LookupEntry* sentinel;   // +0x70
    uint8_t pad2[8];
    LookupEntry* entries;    // +0x80
};

struct LookupLock;
extern LookupLock DAT_145b0d280;
extern uint32_t FUN_141ad3280(LookupTable* table);
extern void FUN_141b10930(LookupLock* lock);
extern void FUN_141b10bf0(LookupLock* lock);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline LookupEntry* Find(LookupTable* table, uint32_t key, uint32_t hash)
{
    if (table->entries) {
        LookupEntry* e = &table->entries[(uint64_t)hash & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) return e;
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    return 0;
}
static inline uint32_t FindResult(LookupTable* table, uint32_t key, uint32_t hash)
{
    LookupEntry* found = Find(table, key, hash);
    LookupValue* value = 0;
    if (found) value = found->value;
    if (value) return value->result;
    return 0;
}
uint32_t FUN_141acb7e0(LookupTable* table)
{
    uint32_t key = FUN_141ad3280(table);
    FUN_141b10930(&DAT_145b0d280);
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    uint32_t result = FindResult(table, key, hash);
    FUN_141b10bf0(&DAT_145b0d280);
    return result;
}
}   // namespace f4m_141acb7e0

// @f4 0x141acbb00
namespace f4m_141acbb00 {
uint64_t FUN_141acd110(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_145c08da0[];

void FUN_141acbb00(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg3 == 0) {
        return;
    }
    FUN_141acd110(arg1, 0x2a, static_cast<uint32_t>(arg2), static_cast<uint32_t>(static_cast<uint16_t>(arg4)), arg3, 0, reinterpret_cast<uintptr_t>(DAT_145c08da0));
    return;
}
}   // namespace f4m_141acbb00

// @f4 0x141acbb40
namespace f4m_141acbb40 {
uint64_t FUN_141acd110(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_145c08da0[];

void FUN_141acbb40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return;
    }
    FUN_141acd110(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2b), static_cast<uint32_t>(arg2), 0, arg3, 0, reinterpret_cast<uintptr_t>(DAT_145c08da0));
    return;
}
}   // namespace f4m_141acbb40

// @f4 0x141acbb80
namespace f4m_141acbb80 {
struct RenderQueue;
struct RenderCommand;

struct RenderContext
{
    int32_t activeQueue;
    RenderQueue* queues[64];
    uint32_t queuedCommandCount;
    uint32_t flags;

    void FUN_141acbb80(uint32_t type, const void* data);
};

extern uint32_t DAT_145b0d300;
extern long DAT_145b0d304;
extern const char DAT_145c08da0[];

void FUN_1400244d0(uint32_t* lock, int32_t spinCount);
RenderCommand* FUN_141ad2080(RenderContext* context, size_t size, uint32_t type,
                             uint32_t options, const void* data, const void* userContext, const char* label);
void FUN_141aee650(RenderQueue* queue, RenderCommand* command);

inline void ReleaseQueueLock()
{
    uint32_t count = DAT_145b0d304;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145b0d300 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}

void RenderContext::FUN_141acbb80(uint32_t type, const void* data)
{
    if (flags & 1)
    {
        FUN_1400244d0(&DAT_145b0d300, 0);
        RenderCommand* command = FUN_141ad2080(this, 0x2c, type, 0, data, 0, DAT_145c08da0);
        FUN_141aee650(queues[activeQueue], command);
        ReleaseQueueLock();
    }
}
}   // namespace f4m_141acbb80

// @f4 0x141acbc30
namespace f4m_141acbc30 {
struct BSReadWriteLock_141acbc30
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acbc30 DAT_145b0d280;

struct Key_141acbc30 { uint32_t hash; };
Key_141acbc30* FUN_141b107a0(Key_141acbc30* out, uint32_t id, int flag) throw();

struct Value_141acbc30
{
    char pad[0x14];
    float result;        // 0x14
};

struct Entry_141acbc30
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value_141acbc30* value;     // 0x08
    Entry_141acbc30* next;      // 0x10
};

static Entry_141acbc30* Find_141acbc30(Entry_141acbc30* sentinel, uint32_t mask, Entry_141acbc30* table, uint32_t hash, uint32_t key)
{
    Entry_141acbc30* result = 0;
    if (table)
    {
        Entry_141acbc30* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class Owner_141acbc30
{
public:
    float FUN_141acbc30() throw();
    uint32_t FUN_141ad3280() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acbc30* sentinel;     // 0x70
    char pad78[8];
    Entry_141acbc30* entries;      // 0x80
};

float Owner_141acbc30::FUN_141acbc30() throw()
{
    uint32_t id = FUN_141ad3280();
    DAT_145b0d280.FUN_141b10930();
    Key_141acbc30 k;
    FUN_141b107a0(&k, id, 0);
    Entry_141acbc30* found = Find_141acbc30(sentinel, mask, entries, k.hash, id);
    float result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0.0f;
    DAT_145b0d280.FUN_141b10bf0();
    return result;
}
}   // namespace f4m_141acbc30

// @f4 0x141acbce0
namespace f4m_141acbce0 {
struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0;
extern RenderCommand* FUN_141ad2080(void* ctx, uint32_t a1, uint32_t a2, int64_t a3, uint64_t a4, uint64_t a5, void* a6);

struct Class_141acbce0 {
    int32_t m_o00;
    uint32_t m_o04;
    RenderCommandList* m_o08[64];
    uint8_t m_o208[4];
    uint32_t m_o20c;

    void FUN_141acbce0(uint32_t arg1, float arg2);
};

void Class_141acbce0::FUN_141acbce0(uint32_t arg1, float arg2) {
    if ((m_o20c & 1) == 0) {
        return;
    }
    DAT_145b0d300.Lock(0);
    int32_t ms = (int32_t)(arg2 * 1000.0f);
    RenderCommand* cmd = FUN_141ad2080(this, 0xd, arg1, (int64_t)ms, 0, 0, &DAT_145c08da0);
    m_o08[m_o00]->PushBack(cmd);
    DAT_145b0d300.Unlock();
}
}   // namespace f4m_141acbce0
