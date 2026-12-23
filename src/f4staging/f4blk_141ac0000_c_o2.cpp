// src/f4staging/f4blk_141ac0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141acc160
namespace f4m_141acc160 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t threadId);
extern "C" void* FUN_141ad2080(void* self, uint32_t a, uint32_t b, uint32_t c, void* d, void* e, void* f);
extern "C" void FUN_141aee650(void* a, void* b);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;
extern "C" void* DAT_145c08da0;

struct Cls_141acc160 {
    uint8_t unk00[0x20c];
    uint8_t flags20c;
};

extern "C" void FUN_141acc160(Cls_141acc160* self, uint32_t a, uint8_t b)
{
    if ((self->flags20c & 1) == 0) {
        return;
    }
    FUN_1400244d0(&DAT_145b0d300, 0);
    void* r = FUN_141ad2080(self, 0x10, a, b, nullptr, nullptr, &DAT_145c08da0);
    int32_t idx = *reinterpret_cast<int32_t*>(self);
    void* slot = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
    FUN_141aee650(slot, r);
    long old = DAT_145b0d304;
    if (old - 1 == 0) {
        DAT_145b0d300.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
    } else {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}
}   // namespace f4m_141acc160

// @f4 0x141acc220
namespace f4m_141acc220 {
class BSReadWriteLock
{
public:
	void FUN_141b10930() throw();  // lock for reading
	void FUN_141b10bf0() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->FUN_141b10930(); }
	~BSReadLockGuard() { lock->FUN_141b10bf0(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock DAT_145b0d280;

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct NamedObject
{
	uint64_t unk00;  // 00
	void*    data;   // 08
};

struct MapEntry
{
	uint32_t     key;    // 00
	uint32_t     pad04;  // 04
	NamedObject* value;  // 08
	MapEntry*    next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(uint32_t a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(uint32_t a_key) const
	{
		uint32_t hash;
		FUN_141b107a0(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: reasoned - under the registry read lock, the data of the object registered for this owner's id.
struct RegisteredOwner
{
	uint32_t FUN_141ad3280() throw();  // registry id
	void* FUN_141acc220();

	uint8_t   unk00[0x60];
	ObjectMap objects;  // 60
};

void* RegisteredOwner::FUN_141acc220()
{
	uint32_t key = FUN_141ad3280();
	BSReadLockGuard guard(&DAT_145b0d280);
	MapIterator it = objects.find(key);
	if (it.entry && it.entry->value)
		return it.entry->value->data;
	return 0;
}
}   // namespace f4m_141acc220

// @f4 0x141acc2d0
namespace f4m_141acc2d0 {
void FUN_141acd110(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x13 for the id with the pointer. Name unknown.
void FUN_141acc2d0(void* manager, unsigned int id, void* pointer)
{
    FUN_141acd110(manager, 0x13, id, 0, 0, 0, pointer);
}
}   // namespace f4m_141acc2d0

// @f4 0x141acc300
namespace f4m_141acc300 {
void FUN_141acd110(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x14 for the id with the pointer. Name unknown.
void FUN_141acc300(void* manager, unsigned int id, void* pointer)
{
    FUN_141acd110(manager, 0x14, id, 0, 0, 0, pointer);
}
}   // namespace f4m_141acc300

// @f4 0x141acc330
namespace f4m_141acc330 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t a);
extern "C" void* FUN_141ad2080(void* self, uint32_t a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, void* f);
extern "C" void FUN_141aee650(void* self, void* cmd);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;
extern "C" uint8_t DAT_145c08da0;

struct Cls_141acc330 {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void FUN_141acc330(Cls_141acc330* self, uint32_t a, uint16_t b)
{
    uint16_t count = 0x2710;
    if (b < count) {
        count = b;
    }
    if ((self->unk20c & 1) != 0) {
        FUN_1400244d0(&DAT_145b0d300, 0);
        void* cmd = FUN_141ad2080(self, 0x15, a, count, 0, 0, &DAT_145c08da0);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        FUN_141aee650(list, cmd);
        long old = DAT_145b0d304;
        if (old - 1 == 0) {
            DAT_145b0d300.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
        } else {
            _InterlockedDecrement(&DAT_145b0d304);
        }
    }
}
}   // namespace f4m_141acc330

// @f4 0x141acc3f0
namespace f4m_141acc3f0 {
extern unsigned char DAT_145b0d280[];
int FUN_141ad3280();
void FUN_141b107a0(__int64, int, int);
void FUN_141b10930(__int64);
void FUN_141b10bf0(__int64);

int FUN_141acc3f0(__int64 a0)
{
    __int64 v1003;
    unsigned int v1008;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    unsigned int v1034;
    __int64 v1048;
    unsigned int v1049;
    __int64 v1050;
    int v_lh0;
    __int64 v1051;
    __int64 v1041;
    __int64 v1052;
    __int64 v1053;
    unsigned char v1054;
    __int64 v1055;
    unsigned int v1069;
    __int64 v1072;
    __int64 t6;
    __int64 t7;
    v1003 = (__int64)((__int64)(a0));
    v1008 = (int)FUN_141ad3280();
    v1017 = (__int64)((__int64)DAT_145b0d280);
    v1018 = (unsigned int)(v1008);
    FUN_141b10930((__int64)(v1017));
    v1032 = (__int64)((__int64)&v_lh0);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (unsigned int)(v1018);
    FUN_141b107a0((__int64)(v1032), (int)((int)(v1034)), (int)((int)(v1033)));
    v1048 = (__int64)(*(__int64*)((char*)(v1003) + 128));
    if (v1048 != (__int64)0) {
        v1049 = (unsigned int)(*(int*)((char*)(v1003) + 100));
        v1050 = (unsigned int)(v_lh0);
        v1051 = (unsigned int)(v1049 - (unsigned int)1);
        v1041 = (__int64)(v1051 & v1050);
        t6 = (__int64)(v1041 << (int)1);
        v1052 = (__int64)(v1041 + t6);
        t7 = (__int64)(v1052 << (int)3);
        v1053 = (__int64)(v1048 + t7);
        if (v1053 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1053) + 16) != (__int64)0) {
                L141acc450:;
                if ((int)*(int*)((char*)(v1053)) == (int)(v1018)) goto L141acc47f;
                v1053 = (__int64)(*(__int64*)((char*)(v1053) + 16));
                if (v1053 != (__int64)0) {
                    if (v1053 != (__int64)*(__int64*)((char*)(v1003) + 112)) goto L141acc450;
                }
            }
        }
    }
    L141acc463:;
    v1054 = (unsigned char)((unsigned char)0);
    L141acc465:;
    v1055 = (__int64)((__int64)DAT_145b0d280);
    FUN_141b10bf0((__int64)(v1055));
    v1069 = (unsigned int)(v1054);
    return (int)((int)(v1069));
    L141acc47f:;
    if (v1053 <= (__int64)0 && v1053 >= (__int64)0) goto L141acc463;
    v1072 = (__int64)(*(__int64*)((char*)(v1053) + 8));
    if (v1072 == (__int64)0) goto L141acc463;
    if ((int)*(int*)((char*)(v1072) + 24) != (int)(v1018)) goto L141acc463;
    v1054 = (unsigned char)((unsigned char)1);
    goto L141acc465;
}
}   // namespace f4m_141acc3f0

// @f4 0x141acc4a0
namespace f4m_141acc4a0 {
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

    void FUN_141acc4a0(uint32_t value, bool option);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x18 to the current target while posting is enabled.
void EventSource::FUN_141acc4a0(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x18, value, option, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acc4a0

// @f4 0x141acc560
namespace f4m_141acc560 {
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

    void FUN_141acc560(uint32_t value, bool option);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x19 to the current target while posting is enabled.
void EventSource::FUN_141acc560(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x19, value, option, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acc560

// @f4 0x141acc620
namespace f4m_141acc620 {
extern char DAT_145c08da0[];
void FUN_141acd110(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void FUN_141acc620(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_141acd110(auiArg0, 0x24, (unsigned int)auiArg1, auiArg3, auiArg2, 0, DAT_145c08da0);
}
}   // namespace f4m_141acc620

// @f4 0x141acc660
namespace f4m_141acc660 {
struct Obj_141acc660 {
    int32_t idx;
    uint32_t unk04;
    void* lists[2];
    uint8_t unk18[0x1f4];
    uint32_t flags20c;
};

extern "C" {
extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0;
void* FUN_141ad2080(Obj_141acc660* self, uint32_t type, uint32_t a, uint32_t b, uint64_t z, void* c, void* d);
void FUN_141aee650(void* list, void* cmd);
}

void FUN_141acc660(Obj_141acc660* self, uint32_t a, void* c) {
    if (self->flags20c & 1) {
        DAT_145b0d300.Lock();
        void* cmd = FUN_141ad2080(self, 0x1c, a, 0, 0, c, &DAT_145c08da0);
        FUN_141aee650(self->lists[self->idx], cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acc660

// @f4 0x141acc720
namespace f4m_141acc720 {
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

    void FUN_141acc720(uint32_t value);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x1d to the current target while posting is enabled.
void EventSource::FUN_141acc720(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x1d, value, 0, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141acc720

// @f4 0x141acc7e0
namespace f4m_141acc7e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();

// Holds a spin lock for the lifetime of the scope.
struct ScopedSpinLock
{
    BSSpinLock* lock;

    explicit ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedSpinLock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0;

struct Message;
struct OutputTarget;

// Logger with one output per mode, a current mode index first and an enabled bit at 0x20c.
struct Logger
{
    int32_t mode;
    uint32_t pad04;
    OutputTarget* outputs[0x40];  // 0x08
    uint8_t pad208[4];
    uint32_t flags;               // 0x20c

    void FUN_141acc7e0(void* first, void* second);
};

Message* FUN_141ad2080(Logger* logger, uint32_t kind, void* arg2, void* arg3, void* first, void* second, void* context) throw();
void FUN_141aee650(OutputTarget* target, Message* message) throw();

// When enabled, formats the message under the global lock and sends it to the current output.
void Logger::FUN_141acc7e0(void* first, void* second)
{
    if (flags & 1)
    {
        ScopedSpinLock locker(&DAT_145b0d300);
        Message* message = FUN_141ad2080(this, 0x1f, 0, 0, first, second, &DAT_145c08da0);
        FUN_141aee650(outputs[mode], message);
    }
}
}   // namespace f4m_141acc7e0

// @f4 0x141acc8a0
namespace f4m_141acc8a0 {
// The global lock word and its waiter count.  src: reasoned names
extern "C" int32_t DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;

// The event descriptor global placed in the stack argument.  src: reasoned name
extern "C" char DAT_145c08da0[];

// Acquires the global lock.  src: traced callee
extern "C" void FUN_1400244d0(void* lock, int32_t flag);

// Builds and dispatches the event.  src: traced callee
extern "C" void* FUN_141ad2080(void* self, int32_t kind, int32_t arg2,
                               void* arg3, void* a5, void* a6, void* a7);

// Consumes the dispatched event.  src: traced callee
extern "C" void FUN_141aee650(void* target, void* event);

// The dispatcher object.  src: reasoned name
struct Dispatcher {
    int32_t field0;        // 0x000
    uint8_t pad04[0x04];   // 0x004
    void* slots[0x40];     // 0x008
    uint8_t pad208[0x04];  // 0x208
    uint8_t flag20c;       // 0x20c
};

// Dispatches the event while the flag is set, then releases the lock.
// src: reasoned name
void FUN_141acc8a0(Dispatcher* self, int32_t arg2, void* arg3)
{
    if ((self->flag20c & 1) == 0)
        return;

    FUN_1400244d0(&DAT_145b0d300, 0);

    void* event = FUN_141ad2080(self, 0x25, arg2, arg3, NULL, NULL, DAT_145c08da0);
    FUN_141aee650(self->slots[self->field0], event);

    long old = DAT_145b0d304;
    if (old - 1 == 0) {
        DAT_145b0d300 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
    } else {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}
}   // namespace f4m_141acc8a0

// @f4 0x141acc950
namespace f4m_141acc950 {
struct BSReadWriteLock_141acc950
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acc950 DAT_145b0d280;

struct Key_141acc950 { uint32_t hash; };
Key_141acc950* FUN_141b107a0(Key_141acc950* out, uint32_t id, int flag) throw();

struct Value_141acc950
{
    char pad[0x20];
    uint32_t result;     // 0x20
};

struct Entry_141acc950
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value_141acc950* value;     // 0x08
    Entry_141acc950* next;      // 0x10
};

static Entry_141acc950* Find_141acc950(Entry_141acc950* sentinel, uint32_t mask, Entry_141acc950* table, uint32_t hash, uint32_t key)
{
    Entry_141acc950* result = 0;
    if (table)
    {
        Entry_141acc950* e = &table[hash & (mask - 1)];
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

class Owner_141acc950
{
public:
    uint32_t FUN_141acc950() throw();
    uint32_t FUN_141ad3280() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acc950* sentinel;     // 0x70
    char pad78[8];
    Entry_141acc950* entries;      // 0x80
};

uint32_t Owner_141acc950::FUN_141acc950() throw()
{
    uint32_t id = FUN_141ad3280();
    DAT_145b0d280.FUN_141b10930();
    Key_141acc950 k;
    FUN_141b107a0(&k, id, 0);
    Entry_141acc950* found = Find_141acc950(sentinel, mask, entries, k.hash, id);
    uint32_t result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0;
    DAT_145b0d280.FUN_141b10bf0();
    return result;
}
}   // namespace f4m_141acc950

// @f4 0x141accac0
namespace f4m_141accac0 {
extern BSSpinLock DAT_145b0d300;
extern const void* DAT_145c08da0;

typedef long volatile AtomicLong;

void FUN_1400244d0(BSSpinLock* lock, unsigned int pauseAttempts);
void* FUN_141ad2080(void* self, unsigned int size, unsigned int value, void* first, void* second, void* third, const void* data);
void FUN_141aee650(void* list, void* node);

// Appends a node to the list selected by the index at offset 0, under the global lock.
// src: reasoned from the lock pair and the list link.
class ListOwner {
public:
    int32_t index;
    void FUN_141accac0(unsigned int value);
};

void ListOwner::FUN_141accac0(unsigned int value) {
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<unsigned char*>(this) + 0x20c) & 1) == 0)
        return;

    FUN_1400244d0(&DAT_145b0d300, 0);

    void* node = FUN_141ad2080(this, 0x28, value, 0, 0, 0, &DAT_145c08da0);
    int32_t slot = index;
    void* list = reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 8)[slot];
    FUN_141aee650(list, node);

    unsigned int count = DAT_145b0d300.lockCount;
    if (count - 1 == 0) {
        DAT_145b0d300.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((AtomicLong*)&DAT_145b0d300.lockCount, 0, static_cast<long>(count));
    } else {
        _InterlockedDecrement((AtomicLong*)&DAT_145b0d300.lockCount);
    }
}
}   // namespace f4m_141accac0

// @f4 0x141accb80
namespace f4m_141accb80 {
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

    void FUN_141accb80(uint32_t value, bool option);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x27 to the current target while posting is enabled.
void EventSource::FUN_141accb80(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x27, value, option, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141accb80

// @f4 0x141accd00
namespace f4m_141accd00 {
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

    void FUN_141accd00(uint32_t value, bool option);
};

void* FUN_141ad2080(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void FUN_141aee650(EventTarget* target, void* event) throw();

// Posts an event of type 0x2d to the current target while posting is enabled.
void EventSource::FUN_141accd00(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = FUN_141ad2080(this, 0x2d, value, option, 0, 0, DAT_145c08da0);
        FUN_141aee650(targets[current], event);
    }
}
}   // namespace f4m_141accd00

// @f4 0x141accdc0
namespace f4m_141accdc0 {
extern char DAT_145c08da0[];
void FUN_141acd110(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void FUN_141accdc0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned int auiArg3)
{
	FUN_141acd110(auiArg0, 0x1e, 0, (__int64)(afArg2 * 1000.0f), (unsigned __int64)((unsigned int)auiArg3), auiArg1, DAT_145c08da0);
}
}   // namespace f4m_141accdc0

// @f4 0x141acce10
namespace f4m_141acce10 {
void FUN_141acd110(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x21 (no id) with the pointer. Name unknown.
void FUN_141acce10(void* manager, void* pointer)
{
    FUN_141acd110(manager, 0x21, 0, 0, 0, 0, pointer);
}
}   // namespace f4m_141acce10

// @f4 0x141acce40
namespace f4m_141acce40 {
void FUN_141acd110(void*, uint32_t, int, int, int64_t, int64_t, void*);

void FUN_141acce40(void* object, void* object2, void* object3)
{
    FUN_141acd110(object, 34, 0, 0, 0, 0, object2);
    FUN_141acd110(object, 35, 0, 0, 0, 0, object3);
}
}   // namespace f4m_141acce40

// @f4 0x141acceb0
namespace f4m_141acceb0 {
extern void* DAT_145b0d210;
void FUN_141aee410(void*);

void FUN_141acceb0()
{
    FUN_141aee410(DAT_145b0d210);
}
}   // namespace f4m_141acceb0

// @f4 0x141acced0
namespace f4m_141acced0 {
extern void* DAT_145b0d210;
void FUN_141aee430(void*);

void FUN_141acced0()
{
    FUN_141aee430(DAT_145b0d210);
}
}   // namespace f4m_141acced0

// @f4 0x141accef0
namespace f4m_141accef0 {
extern void* DAT_145b0d210;
void FUN_141aee450(void*);

void FUN_141accef0()
{
    FUN_141aee450(DAT_145b0d210);
}
}   // namespace f4m_141accef0

// @f4 0x141accf70
namespace f4m_141accf70 {
extern "C" void* DAT_145b0d210;
extern "C" float* FUN_141aee410(void* self);

extern "C" float FUN_141accf70(void* self, float* pos)
{
    float* origin = FUN_141aee410(DAT_145b0d210);
    float dx = pos[0] - origin[0];
    float dy = pos[1] - origin[1];
    float dz = pos[2] - origin[2];
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_141accf70

// @f4 0x141accfd0
namespace f4m_141accfd0 {
class Type_145b0d210;

class Type_145b0d210
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
};

extern Type_145b0d210* DAT_145b0d210;

void FUN_141accfd0()
{
	DAT_145b0d210->V6();
}
}   // namespace f4m_141accfd0

// @f4 0x141accff0
namespace f4m_141accff0 {
// The master-volume change notification.  src: PC_PDB_2019 type
namespace BSAudioUtil {
    struct MasterVolumeChangedEvent {
        float fVolume;   // +0x00
    };
}

// The generic event source.  src: shared BSTEventSource
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// src: PC_PDB_2019 0x141accff0 (BSAudioManager)
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);

private:
    uint8_t m_pad000[0x210];
    float fMasterVolume;   // +0x210
};

// The audio-side apply step (no arguments, this in rcx).  src: traced callee
extern "C" void FUN_141acbf50(BSAudioManager* self);

// The global audio notification source.  src: traced global
extern "C" BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent> DAT_145b0d390;

// Clamps the new volume to [0, 1], stores it and notifies the audio system.
void BSAudioManager::SetMasterVolume(float afNewVol)
{
    if (afNewVol > 1.0f)
        afNewVol = 1.0f;
    if (!(afNewVol >= 0.0f))
        afNewVol = 0.0f;

    fMasterVolume = afNewVol;

    FUN_141acbf50(this);

    BSAudioUtil::MasterVolumeChangedEvent ev;
    ev.fVolume = afNewVol;
    DAT_145b0d390.Notify(ev);
}
}   // namespace f4m_141accff0
