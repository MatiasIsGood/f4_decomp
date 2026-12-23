// src/f4staging/f4blk_141b80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b81950
namespace f4m_141b81950 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81950 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t vf40(void* a);
};

struct Node_141b81950 {
    Node_141b81950* next;
    Elem_141b81950* elem;
};

struct Obj_141b81950 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81950* head;
};

uint32_t FUN_141b81950(Obj_141b81950* self, void* arg1) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81950* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf40(arg1);
    }
    return ok;
}
}   // namespace f4m_141b81950

// @f4 0x141b81ae0
namespace f4m_141b81ae0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

class EventSink {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint32_t ProcessEvent(void* event, void* source, void* extra);
};

struct SinkNode {
    SinkNode* next;
    EventSink* sink;
};

struct EventSource {
    uint32_t FUN_141b81ae0(void* event, void* source, void* extra);

    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint32_t unk1c;
    SinkNode* sinks;
};

// Dispatches the event to every sink until one stops it.
uint32_t EventSource::FUN_141b81ae0(void* event, void* source, void* extra) {
    LockGuard guard(&lock);
    uint32_t result = 1;
    for (SinkNode* node = sinks; node && result; node = node->next) {
        result = node->sink->ProcessEvent(event, source, extra);
    }
    return result;
}
}   // namespace f4m_141b81ae0

// @f4 0x141b81b90
namespace f4m_141b81b90 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81b90 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual uint32_t vf38(void* a, void* b, void* c);
};

struct Node_141b81b90 {
    Node_141b81b90* next;
    Elem_141b81b90* elem;
};

struct Obj_141b81b90 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81b90* head;
};

uint32_t FUN_141b81b90(Obj_141b81b90* self, void* arg1, void* arg2, void* arg3) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81b90* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf38(arg1, arg2, arg3);
    }
    return ok;
}
}   // namespace f4m_141b81b90

// @f4 0x141b81d70
namespace f4m_141b81d70 {
// src: PC_PDB_2019 0x141b81d70

// A location that is mounted on demand: Mount() (virtual slot 1) returns non-zero while it cannot be mounted yet.
struct LocationItem_141b81d70
{
	virtual void vf00();
	virtual int Mount();
	bool mounted;  // 08
};

struct LocationNode_141b81d70
{
	LocationNode_141b81d70* next;    // 00
	LocationItem_141b81d70* item;    // 08
};

// The global locations set: pending nodes under a spin lock; nodes that fail to mount move to a second list.
struct GlobalLocations_141b81d70
{
	virtual void vf00();
	virtual int FUN_141b81d70();
	unsigned __int64 unk08;
	unsigned int unk10;
	BSSpinLock lock;                      // 14
	unsigned int unk1c;
	LocationNode_141b81d70* pending;      // 20
	unsigned __int64 unk28;
	LocationNode_141b81d70* retry;        // 30
};

int GlobalLocations_141b81d70::FUN_141b81d70()
{
	LocationNode_141b81d70** link = &pending;
	int result = 3;
	BSAutoLock<BSSpinLock> guard(lock);
	for (LocationNode_141b81d70* node = pending; node; node = *link) {
		LocationItem_141b81d70* item = node->item;
		if (!item->mounted) {
			if (item->Mount() == 0) {
				item->mounted = true;
			} else {
				*link = node->next;
				node->next = retry;
				retry = node;
				continue;
			}
		}
		link = &node->next;
	}
	if (pending)
		result = 0;
	return result;
}
}   // namespace f4m_141b81d70

// @f4 0x141b81e90
namespace f4m_141b81e90 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81e90 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node_141b81e90 {
    Node_141b81e90* next;
    Elem_141b81e90* elem;
};

struct Obj_141b81e90 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81e90* head;
};

uint32_t FUN_141b81e90(Obj_141b81e90* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81e90* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, arg2);
    }
    return ok;
}
}   // namespace f4m_141b81e90

// @f4 0x141b81fc0
namespace f4m_141b81fc0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b81fc0
{
    explicit BSAutoLock_141b81fc0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b81fc0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Location_141b81fc0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char state;
};

struct LocationEntry_141b81fc0
{
    LocationEntry_141b81fc0* next;
    Location_141b81fc0* location;
};

class GlobalLocations_141b81fc0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void FUN_141b81fc0();

    char pad[0x14 - 8];
    BSSpinLock lock;
    LocationEntry_141b81fc0* head;
};

void GlobalLocations_141b81fc0::FUN_141b81fc0()
{
    BSAutoLock_141b81fc0 guard(&lock);
    for (LocationEntry_141b81fc0* e = head; e; e = e->next)
    {
        Location_141b81fc0* loc = e->location;
        if (loc->state)
            loc->Update();
    }
}
}   // namespace f4m_141b81fc0
