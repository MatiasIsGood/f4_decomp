// src/f4staging/f4blk_1407b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <string.h>

// @f4 0x1407bd010
namespace f4m_1407bd010 {
struct Object;
struct Object2;
struct Object3;
struct AttachWaterFunctor;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    Object7* m0;
    uint8_t pad8[0x8];
    Object5* m10;
    uint8_t pad18[0x9];
    unsigned char m21;
    unsigned char m22;
};

struct AttachWaterFunctor
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    unsigned short m134;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern void* DAT_1458d0ab0;
extern void* DAT_145a544c0;
void* FUN_1407dfff0(void*, void*, void*, void*, void*, unsigned char);
void* FUN_1407e0160(void*, void*, void*, void*);
void* FUN_141ba3be0(void*, void*);

int FUN_1407bd010(AttachWaterFunctor* apThis, void* __formal, Object* aHandle)
{
    Object3* value11 = aHandle->m0->m20;
    if (value11 != 0)
    {
        Object5* value3 = value11->m10;
        if (((value3 != 0 && value11->m22 != apThis->m0) && value11->m21 != 0) && value3->m134 != 0)
        {
            StackObj30 upd;
            for (unsigned int cur = 0; cur < (unsigned int)value3->m134; cur++)
            {
                Object6* sub = (Object6*)(((void**)value3->m128)[cur]);
                void* result = sub->vf10();
                if (apThis->m0 != 0)
                {
                    FUN_1407dfff0(DAT_1458d0ab0, result, value11->m0->m0->m8, DAT_145a544c0, value3, 1);
                    upd.m0 = 0;
                    upd.m8 = 0;
                    upd.m10 = 0;
                    upd.m18 = 0;
                    FUN_141ba3be0(DAT_145a544c0, &upd);
                }
                else
                {
                    FUN_1407e0160(DAT_1458d0ab0, result, DAT_145a544c0, value3);
                }
            }
            (&value11->m22)[0] = apThis->m0;
        }
    }
    return 1;
}
}   // namespace f4m_1407bd010

// @f4 0x1407bd190
namespace f4m_1407bd190 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

extern const char DAT_142d01958[];

struct Node_1407bd190
{
    virtual void Dummy00();
    virtual void Release();             // slot 1
    uint32_t refCount;                      // 0x08
    char pad0c[4];
    char name[0x5c];                    // 0x10
    float value;                        // 0x6c
};

struct Inner_1407bd190
{
    char pad00[0x18];
    Node_1407bd190* node;               // 0x18
};

struct Outer_1407bd190
{
    char pad00[0x20];
    Inner_1407bd190* inner;             // 0x20
};

struct Sink_1407bd190
{
    char pad00[0x20];
};

const char* FUN_141b41fe0(const void* name);
void FUN_141b3f290(void* target, void* text);


struct Logger2_1407bd190
{
    void* target;                       // 0x00
    char text[0x184];                   // 0x08
    uint32_t threshold;                 // 0x18c

    int FUN_1407bd190(void* unused, Outer_1407bd190** pOuter);
};

int Logger2_1407bd190::FUN_1407bd190(void* unused, Outer_1407bd190** pOuter)
{
    Node_1407bd190* node = (*pOuter)->inner->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if ((uint32_t)node->refCount > threshold)
    {
        const char* name = FUN_141b41fe0(node->name);
        FormatTextBuffer(text, 0x184, DAT_142d01958, node->refCount, name ? name : "unnamed node", (double)node->value);
        if (target)
            FUN_141b3f290(target, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->Release();
    return 1;
}
}   // namespace f4m_1407bd190

// @f4 0x1407bd250
namespace f4m_1407bd250 {
// A position in the world.
struct GeometryRefreshPoint {
    GeometryRefreshPoint(const GeometryRefreshPoint& other) : x(other.x), y(other.y), z(other.z) {}

    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// What the refresh visitor captures: the shader data and the object whose position (+0xA0) is used.
struct GeometryRefreshCapture {
    void* shader;    // 00
    char* object;    // 08
};

// A node with two geometry pieces (+0x10 and +0x18) and the object that decides whether they show (+0x00).
struct GeometryRefreshNode {
    void* owner;      // 00
    char unk08[0x08]; // 08
    char* second;     // 10
    char* first;      // 18
};

// The item being visited: its node at +0x20.
struct GeometryRefreshItem {
    char unk00[0x20];             // 00
    GeometryRefreshNode* node;    // 20
};

extern void* DAT_146721b70;  // the shader manager

bool FUN_1407c6f30(void* owner);                                                       // whether the pieces show
void FUN_142812a10(void* manager, char* geometry, GeometryRefreshPoint* position, void* shader);  // refreshes a piece

// Sets the draw state of a geometry piece (+0x140 -> +0x18 -> +0x10).
inline void GeometryRefreshSetState(char* geometry, uint32_t state)
{
    char* properties = *reinterpret_cast<char**>(geometry + 0x140);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(properties + 0x18) + 0x10) = state;
}

// src: reasoned name (a capturing visitor; the real name is not known yet).
// For an item's node: when its owner says the pieces show, resets each piece's draw state and refreshes it at the
// captured object's position; otherwise marks each piece hidden (state 2). Keeps visiting.
uint32_t FUN_1407bd250(GeometryRefreshCapture* capture, void* unused, GeometryRefreshItem** item)
{
    GeometryRefreshPoint position(*reinterpret_cast<GeometryRefreshPoint*>(capture->object + 0xA0));
    GeometryRefreshNode* node = (*item)->node;
    if (node) {
        char* first = node->first;
        char* second = node->second;
        if (FUN_1407c6f30(node->owner)) {
            if (first) {
                GeometryRefreshSetState(first, 0);
                FUN_142812a10(DAT_146721b70, first, &position, capture->shader);
            }
            if (second) {
                GeometryRefreshSetState(second, 0);
                FUN_142812a10(DAT_146721b70, second, &position, capture->shader);
            }
        } else {
            if (first) {
                GeometryRefreshSetState(first, 2);
            }
            if (second) {
                GeometryRefreshSetState(second, 2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1407bd250

// @f4 0x1407bd360
namespace f4m_1407bd360 {
struct MemoryManager;
struct BtrResourceEntryDatabase
{
    BtrResourceEntryDatabase* FUN_1407bd360(uint32_t deleteFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_1407bca30(BtrResourceEntryDatabase* database);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline void FreeEntryDatabase(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

BtrResourceEntryDatabase* BtrResourceEntryDatabase::FUN_1407bd360(uint32_t deleteFlags)
{
    FUN_1407bca30(this);
    if (deleteFlags & 1)
        FreeEntryDatabase(this);
    return this;
}
}   // namespace f4m_1407bd360

// @f4 0x1407bd3c0
namespace f4m_1407bd3c0 {
// Deleting destructor: runs the destructor, then returns the block to the heap when bit 0 of the flags is set.
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

struct Object
{
    void FUN_1407b9370();
    Object* FUN_1407bd3c0(uint32_t flags);
};

Object* Object::FUN_1407bd3c0(uint32_t flags)
{
    FUN_1407b9370();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407bd3c0

// @f4 0x1407bd420
namespace f4m_1407bd420 {
// Releases a tracked allocation after tearing down its two owned references.
// FUN_141b41e60 releases the tracked form at offset 0x20; FUN_1407bcc70 drops
// the two remaining references held by the object.  // src: reasoned name
void FUN_141b41e60(void* form);
void FUN_1407bcc70(void* object);
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* ReleaseTrackedAllocation(void* object, uint32_t flags)
{
    char* base = static_cast<char*>(object);
    FUN_141b41e60(base + 0x20);
    FUN_1407bcc70(base);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, base, false);
    }
    return object;
}
}   // namespace f4m_1407bd420

// @f4 0x1407bd4c0
namespace f4m_1407bd4c0 {
struct Resource;
struct Owner;
struct Request;
struct ResourceHandle { Resource* resource; };
struct OwnerHandle { Owner* owner; };

struct RequestSlot
{
    uint64_t sequence;
    uint64_t state;
    void* source;
    void* destination;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
    Request* request;
};

struct RequestDetails
{
    uint64_t key;
    uint32_t offset;
    uint32_t length;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
};

struct RequestPool
{
    const RequestSlot* Slots() const
    {
        const size_t slotOffset = 0x2000;
        return reinterpret_cast<const RequestSlot*>(reinterpret_cast<const char*>(this) + slotOffset);
    }

    RequestDetails* Details()
    {
        const size_t detailOffset = 0xe400;
        return reinterpret_cast<RequestDetails*>(reinterpret_cast<char*>(this) + detailOffset);
    }
};
ResourceHandle& FUN_1407ab2b0(ResourceHandle& destination, ResourceHandle& source);
OwnerHandle& FUN_141b41ed0(OwnerHandle& destination, const OwnerHandle& source);

Request* FUN_1407bd4c0(RequestPool* pool, RequestSlot* slot, RequestDetails* details)
{
    Request* request = slot->request;
    const uint32_t index = static_cast<uint32_t>(slot - pool->Slots());
    RequestDetails& record = pool->Details()[index];
    details->key = record.key;
    details->offset = record.offset;
    details->length = record.length;
    FUN_1407ab2b0(details->primary, record.primary);
    FUN_1407ab2b0(details->secondary, record.secondary);
    FUN_141b41ed0(details->owner, record.owner);
    slot->request = 0;
    return request;
}
}   // namespace f4m_1407bd4c0

// @f4 0x1407bd560
namespace f4m_1407bd560 {
struct _1407bd560_VolInt {
    volatile long v;
    _1407bd560_VolInt() {}
    explicit _1407bd560_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bd560_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bd560_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bd610(_1407bd560_Lock* self, void* arg);
}


struct _1407bd560_Lock {
    _1407bd560_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bd560(void* arg);
};


void _1407bd560_Lock::WithReadLock_1407bd560(void* arg) {
    LockRead();
    FUN_1407bd610(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bd560

// @f4 0x1407bd610
namespace f4m_1407bd610 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4fc4;

Entry** FUN_1407c08d0(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1407bd610(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1407c08d0(a_map, a_key, &DAT_1436d4fc4);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4fc4 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407bd610

// @f4 0x1407bd690
namespace f4m_1407bd690 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1407bd690(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1407bd690

// @f4 0x1407bd720
namespace f4m_1407bd720 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1407bd720(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1407bd720

// @f4 0x1407bd7a0
namespace f4m_1407bd7a0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1407c05c0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1407bd7a0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1407c05c0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1407bd7a0

// @f4 0x1407bd7d0
namespace f4m_1407bd7d0 {
struct LockFreeQueue_1407bd7d0 {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_1407bd7d0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1407bd7d0::FUN_1407bd7d0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3ff] = item;
    long tail = writeTail;
    if (items[tail & 0x3ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3ff]);
    }
}
}   // namespace f4m_1407bd7d0

// @f4 0x1407bd8f0
namespace f4m_1407bd8f0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1407bd8f0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407bd8f0

// @f4 0x1407bd960
namespace f4m_1407bd960 {
// The record whose member at +0x20 is handed on.
struct Recordbd960
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextbd960
{
	void* m_value;  // 00

	~Contextbd960() {}
};

void FUN_1407b89e0(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void FUN_1407bd960(Contextbd960 a_context, void* a_first, void* a_second, void* a_third, Recordbd960* a_record)
{
	FUN_1407b89e0(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1407bd960

// @f4 0x1407bd9a0
namespace f4m_1407bd9a0 {
// An 8-byte record passed by value.
struct Extra_1407bd9a0
{
	void* m_ptr;  // 00
};

void FUN_141b6e600(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra);

// A handler that forwards to FUN_141b6e600; it keeps no state used here.
struct Handler_1407bd9a0
{
	void FUN_1407bd9a0(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra);
};

// Forwards the target, flag, value and the by-value record to FUN_141b6e600.
void Handler_1407bd9a0::FUN_1407bd9a0(void* a_target, bool a_flag, unsigned int a_value, Extra_1407bd9a0 a_extra)
{
	FUN_141b6e600(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_1407bd9a0

// @f4 0x1407bd9d0
namespace f4m_1407bd9d0 {
struct EntryNode_1407bd9d0 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1407bd9d0* apEntry);
extern "C" void FUN_14010b510(void* apQueue, EntryNode_1407bd9d0* apEntry);

struct QueueSlot_1407bd9d0 {
    EntryNode_1407bd9d0* pHead;
    EntryNode_1407bd9d0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407bd9d0* apEntry) {
        FUN_14010b510(this, apEntry);
    }
};

struct BucketQueue_1407bd9d0 {
    QueueSlot_1407bd9d0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407bd9d0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407bd9d0 {
    uint64_t aHeader[9920];
    BucketQueue_1407bd9d0 CancelQueue;

    void CancelEntry(EntryNode_1407bd9d0* apEntry);
};

// src: PC_PDB_2019 0x1407bd9d0
void EntryDBBase_1407bd9d0::CancelEntry(EntryNode_1407bd9d0* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407bd9d0

// @f4 0x1407bda20
namespace f4m_1407bda20 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1407be240(void*);

void FUN_1407bda20(Object* apArg1)
{
    FUN_1407be240(&apArg1->m100);
}
}   // namespace f4m_1407bda20

// @f4 0x1407bda30
namespace f4m_1407bda30 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1407bda30(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1407bda30

// @f4 0x1407bdb80
namespace f4m_1407bdb80 {
// FUN_1407bdb80: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1407bdb80 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1407bdb80 {
    void FUN_1407bdb80();

    uint64_t       table[0x400];  // 0
    Bucket_1407bdb80 buckets[4];    // 2000
};

void Object_1407bdb80::FUN_1407bdb80()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1407bdb80

// @f4 0x1407bdbc0
namespace f4m_1407bdbc0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1407bdbc0(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1407bdbc0

// @f4 0x1407bdc80
namespace f4m_1407bdc80 {
// FUN_1407bdc80: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1407bdc80(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1407bdc80(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1407bdc80

// @f4 0x1407bdea0
namespace f4m_1407bdea0 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_1407bdea0(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1407bdea0

// @f4 0x1407bdf20
namespace f4m_1407bdf20 {
extern "C" void* FUN_141b6f0e0(void* p0);
extern "C" void* FUN_1407bdf90(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407bdf20(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407bdf20[2];
    return FUN_1407bdf90(static_cast<char*>(a0) + 0x100, a1,
                 FUN_141b6f0e0(&resolved_1407bdf20[0]), a2, a3, a4);
}
}   // namespace f4m_1407bdf20

// @f4 0x1407bdf90
namespace f4m_1407bdf90 {
struct Entry;
struct EntryKey;

void FUN_1407beb20(Entry* entry);

// The per-thread context a lookup holds while it may create an entry.
struct ThreadContext {
    bool FUN_141b72000(const EntryKey* key);
    void FUN_141b715e0();
};

// Holds the calling thread's context for the duration of a lookup.
struct ThreadContextScope {
    ThreadContextScope* FUN_141b71700();
    void Release() { context->FUN_141b715e0(); }

    ThreadContext* context;
};

// Creates a missing entry inside the scope of a held thread context.
struct CreateEntryFunctor {
    ThreadContextScope* scope;
};

// The keyed entry table.
struct EntryTable {
    Entry* FUN_1407ba780(const EntryKey* key, void (*created)(Entry*));
    Entry* FUN_1407bd560(const EntryKey* key);
    Entry* FUN_1407bab10(const EntryKey* key, const CreateEntryFunctor& create);
};

// A counted reference to an entry.
struct EntryPointer {
    EntryPointer& FUN_1407bcdb0(Entry* entry);

    Entry* entry;
};

struct EntryManager {
    uint32_t FUN_1407be100(const char* name, Entry* entry, EntryPointer& result, void* context, bool create);
    uint32_t FUN_1407bdf90(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context);

    uint8_t unk00[0x80];
    EntryTable table;
};

// Looks up (or creates) the entry for a key and hands it to the request.
uint32_t EntryManager::FUN_1407bdf90(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context)
{
    Entry* entry;
    if (create) {
        entry = table.FUN_1407ba780(key, FUN_1407beb20);
    } else {
        entry = table.FUN_1407bd560(key);
        if (!entry) {
            ThreadContextScope scope;
            scope.FUN_141b71700();
            if (scope.context->FUN_141b72000(key)) {
                CreateEntryFunctor functor = { &scope };
                entry = table.FUN_1407bab10(key, functor);
            }
            scope.Release();
        }
    }
    if (!entry)
        return 1;
    if (result.entry == entry)
        result.FUN_1407bcdb0(0);
    return FUN_1407be100(name, entry, result, context, create);
}
}   // namespace f4m_1407bdf90
