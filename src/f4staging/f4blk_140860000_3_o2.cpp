// src/f4staging/f4blk_140860000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140863000
namespace f4m_140863000 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140863000(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140863000

// @f4 0x1408631e0
namespace f4m_1408631e0 {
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

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct LockedRefs {
    void FUN_1408631e0();

    BSSpinLock* outer;
    BSSpinLock* inner;
    TESObjectREFR* first;
    uint64_t unk18;
    TESObjectREFR* second;
};

// Drops both references and releases the held locks.
void LockedRefs::FUN_1408631e0() {
    if (second) {
        second->handleRef.DecRefHandle();
    }
    if (first) {
        first->handleRef.DecRefHandle();
    }
    if (outer && inner) {
        UnlockSpinLock(inner);
        FUN_1400244d0(outer, 0);
        outer = 0;
        inner = 0;
    }
}
}   // namespace f4m_1408631e0

// @f4 0x140863320
namespace f4m_140863320 {
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    ~CombatAutoSwapSpinlocks();
    void Unlock()
    {
        if (pSpinLock1 != NULL && pSpinLock2 != NULL)
        {
            pSpinLock2->Unlock();
            pSpinLock1->Lock();
            pSpinLock1 = NULL;
            pSpinLock2 = NULL;
        }
    }
};

// src: PC_PDB_2019 0x140863320
CombatAutoSwapSpinlocks::~CombatAutoSwapSpinlocks()
{
    Unlock();
}
}   // namespace f4m_140863320

// @f4 0x140863380
namespace f4m_140863380 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; FUN_140863380 releases them last to first.
struct PointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_140863380();
};

void PointerPair::FUN_140863380()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140863380

// @f4 0x1408633d0
namespace f4m_1408633d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Four reference-counted pointers; FUN_1408633d0 releases them last to first.
struct PointerQuad
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;   // 10
	NiPointer<NiRefObject> m_fourth;  // 18

	void FUN_1408633d0();
};

void PointerQuad::FUN_1408633d0()
{
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1408633d0

// @f4 0x140863440
namespace f4m_140863440 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; FUN_140863440 releases them last to first.
struct SecondPointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_140863440();
};

void SecondPointerPair::FUN_140863440()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140863440

// @f4 0x1408634b0
namespace f4m_1408634b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a594e8;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x28 and +0x20, then posts event DAT_145a594e8 with a handle to itself to the thread's
// queue and returns what the queue returns.
struct ReleasingEventSource : EmptyTag, EventTag
{
	void*                  m_unk08;   // 08
	void*                  m_unk10;   // 10
	void*                  m_unk18;   // 18
	NiPointer<NiRefObject> m_first;   // 20
	NiPointer<NiRefObject> m_second;  // 28

	void* FUN_1408634b0();
};

void* ReleasingEventSource::FUN_1408634b0()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	ReleasingEventSource* source = static_cast<ReleasingEventSource*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a594e8, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_1408634b0

// @f4 0x140863590
namespace f4m_140863590 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a594e8;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +0x08, then posts event DAT_145a594e8 with a handle to itself to the thread's
// queue and returns what the queue returns.
struct ReleasingEventSourceAt08 : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* FUN_140863590();
};

void* ReleasingEventSourceAt08::FUN_140863590()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	ReleasingEventSourceAt08* source = static_cast<ReleasingEventSourceAt08*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a594e8, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_140863590

// @f4 0x140863640
namespace f4m_140863640 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a594e8;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x28, +0x20, +0x18, +0x10 and +0x08, then posts event DAT_145a594e8 with a handle to
// itself to the thread's queue and returns what the queue returns.
struct FiveReleasingEventSource : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10
	NiPointer<NiRefObject> m_third;   // 18
	NiPointer<NiRefObject> m_fourth;  // 20
	NiPointer<NiRefObject> m_fifth;   // 28

	void* FUN_140863640();
};

void* FiveReleasingEventSource::FUN_140863640()
{
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	FiveReleasingEventSource* source = static_cast<FiveReleasingEventSource*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a594e8, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_140863640

// @f4 0x140863720
namespace f4m_140863720 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a594e8;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +0x08, then posts event DAT_145a594e8 with a handle to itself to the thread's
// queue and returns what the queue returns.
struct ReleasingEventSourceAt08B : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* FUN_140863720();
};

void* ReleasingEventSourceAt08B::FUN_140863720()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	ReleasingEventSourceAt08B* source = static_cast<ReleasingEventSourceAt08B*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a594e8, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_140863720

// @f4 0x140863820
namespace f4m_140863820 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a594e8;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x20, +0x18 and +0x10, then posts event DAT_145a594e8 with a handle to itself to the
// thread's queue and returns what the queue returns.
struct TripleReleasingEventSource : EmptyTag, EventTag
{
	void*                  m_unk08;   // 08
	NiPointer<NiRefObject> m_first;   // 10
	NiPointer<NiRefObject> m_second;  // 18
	NiPointer<NiRefObject> m_third;   // 20

	void* FUN_140863820();
};

void* TripleReleasingEventSource::FUN_140863820()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	TripleReleasingEventSource* source = static_cast<TripleReleasingEventSource*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a594e8, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_140863820

// @f4 0x1408638f0
namespace f4m_1408638f0 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_1408638f0 : BSTArrayHeapAllocator {
    BSTArrayBase items;   

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct RefObject_1408638f0 {
    virtual void unk00(int flags) = 0;

    long refCount;   
};

struct Object_1408638f0 {
    uint8_t unk00[0x170];         
    RefObject_1408638f0* member;  
    ItemArray_1408638f0 array1;   
    ItemArray_1408638f0 array2;   
    ItemArray_1408638f0 array3;   
};

void FUN_1408613a0(Object_1408638f0* object);

void FUN_1408638f0(Object_1408638f0* object)
{
    object->array3.Destroy();
    object->array2.Destroy();
    object->array1.Destroy();

    RefObject_1408638f0* member = object->member;
    if (member != 0 && _InterlockedDecrement(&member->refCount) == 0)
        member->unk00(1);

    return FUN_1408613a0(object);
}
}   // namespace f4m_1408638f0

// @f4 0x1408639f0
namespace f4m_1408639f0 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1408639f0(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1408639f0

// @f4 0x140863a10
namespace f4m_140863a10 {
extern "C" {
void FUN_140863bd0(void* obj);
void FUN_1424891c0(void* obj);
void FUN_1411e36f0(void* self);
}

// FUN_140863a10: destroy two sub-objects and the member, then the base.
void FUN_140863a10(void* self)
{
    char* p = (char*)self + 0x1d0;
    for (int i = 1; i >= 0; --i) {
        p -= 0x88;
        FUN_140863bd0(p);
    }
    FUN_1424891c0((char*)self + 0x80);
    FUN_1411e36f0(self);
}
}   // namespace f4m_140863a10

// @f4 0x140863a70
namespace f4m_140863a70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +0x28 and +0x30; FUN_140863a70 releases them last to first.
struct PointersAt28
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_first;   // 28
	NiPointer<NiRefObject> m_second;  // 30

	void FUN_140863a70();
};

void PointersAt28::FUN_140863a70()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140863a70

// @f4 0x140863ae0
namespace f4m_140863ae0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct SecondMemberAndPointers
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_140863ae0();
};

void SecondMemberAndPointers::FUN_140863ae0()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140863ae0

// @f4 0x140863b30
namespace f4m_140863b30 {
struct OwnedObject;
struct Request_14086af10;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};
void FUN_14249c4f0(Request_14086af10*);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_140863b30(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_14249c4f0((Request_14086af10*)object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140863b30

// @f4 0x140863b90
namespace f4m_140863b90 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140863b90(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140863b90

// @f4 0x140863bd0
namespace f4m_140863bd0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

void FUN_1424cae30(void* element) throw();
void FUN_1424891c0(void* member) throw();

struct Element_140863bd0
{
    ~Element_140863bd0() throw() { FUN_1424cae30(this); }

    char pad[0x48];
};

template <class T>
class BSTArray_140863bd0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140863bd0() throw()
    {
        T* items = (T*)data;
        if (items)
        {
            uint32_t count = size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~T();
                    ++items;
                    --n;
                } while (n != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class RefObj_140863bd0
{
public:
    virtual ~RefObj_140863bd0() throw();
    int refCount;
};

struct RefPtr_140863bd0
{
    ~RefPtr_140863bd0() throw()
    {
        RefObj_140863bd0* p = ptr;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            delete p;
    }

    RefObj_140863bd0* ptr;
};

struct Member_140863bd0
{
    ~Member_140863bd0() throw() { FUN_1424891c0(this); }

    char pad[0x30];
};

class Owner_FUN_140863bd0
{
public:
    ~Owner_FUN_140863bd0() throw();

    RefPtr_140863bd0 ref;                    // 0x00
    Member_140863bd0 first;                  // 0x08
    Member_140863bd0 second;                 // 0x38
    char pad68[8];
    BSTArray_140863bd0<Element_140863bd0> items;   // 0x70
};

Owner_FUN_140863bd0::~Owner_FUN_140863bd0() throw()
{
}
}   // namespace f4m_140863bd0

// @f4 0x140863cb0
namespace f4m_140863cb0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140863cb0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140863cb0

// @f4 0x140863d30
namespace f4m_140863d30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140863d30(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140863d30

// @f4 0x140863d90
namespace f4m_140863d90 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. A held reference: the counted pointer and the plain copy of it.
struct HeldReferencePair {
    HandleTargetReference* counted;  // 00
    HandleTargetReference* plain;    // 08
};

// src: reasoned name (one instance of a setter template). Stores the reference both plainly and as a counted pointer
// (taking a reference to the new one and dropping the old one's); returns it.
HandleTargetReference* FUN_140863d90(HeldReferencePair* pair, HandleTargetReference* object)
{
    pair->plain = object;
    HandleTargetReference* old = pair->counted;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        pair->counted = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
        return pair->plain;
    }
    return object;
}
}   // namespace f4m_140863d90

// @f4 0x140863df0
namespace f4m_140863df0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863df0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863df0

// @f4 0x140863e30
namespace f4m_140863e30 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140863e30(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140863e30

// @f4 0x140863e70
namespace f4m_140863e70 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863e70(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863e70

// @f4 0x140863eb0
namespace f4m_140863eb0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863eb0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863eb0

// @f4 0x140863ef0
namespace f4m_140863ef0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863ef0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863ef0

// @f4 0x140863f30
namespace f4m_140863f30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863f30(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863f30

// @f4 0x140863f70
namespace f4m_140863f70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140863f70(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140863f70

// @f4 0x140863fb0
namespace f4m_140863fb0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863fb0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863fb0

// @f4 0x140863ff0
namespace f4m_140863ff0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140863ff0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863ff0
