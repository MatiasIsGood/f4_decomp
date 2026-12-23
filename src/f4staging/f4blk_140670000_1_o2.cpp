// src/f4staging/f4blk_140670000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1406712b0
namespace f4m_1406712b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400431d0(void*, int, const char*, int, void*);
void* FUN_140670900(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3f290(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b41fe0(void*, void*, Object*);

int FUN_1406712b0(Object4* apArg1, void* apArg2, Object* apArg3)
{
    Object3* value3 = apArg3->m0->m20;
    if (apArg3->m0->m20 != 0)
    {
        void* value2 = apArg3->m0->m20;
        _InterlockedIncrement((long*)&apArg3->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = FUN_141b41fe0(&value3->m8, apArg2, apArg3);
    FUN_1400431d0(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    FUN_141b3f290(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        FUN_140670900(&value3->m10);
        FUN_141b41e60(&value3->m8);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 0);
    }
    return 1;
}
}   // namespace f4m_1406712b0

// @f4 0x140671370
namespace f4m_140671370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400431d0(void*, int, const char*, int, void*);
void* FUN_14066bc00(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3f290(void*, void*);
void* FUN_141b41fe0(void*, void*, Object*);

int FUN_140671370(Object4* apArg1, void* apArg2, Object* apArg3)
{
    Object3* value3 = apArg3->m0->m20;
    if (apArg3->m0->m20 != 0)
    {
        void* value2 = apArg3->m0->m20;
        _InterlockedIncrement((long*)&apArg3->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = FUN_141b41fe0(&value3->m8, apArg2, apArg3);
    FUN_1400431d0(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    FUN_141b3f290(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        FUN_14066bc00(value3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 0);
    }
    return 1;
}
}   // namespace f4m_140671370

// @f4 0x140671410
namespace f4m_140671410 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406703a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140671410(void* object, uint32_t flags)
{
    FUN_1406703a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671410

// @f4 0x140671470
namespace f4m_140671470 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140670460(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140671470(void* object, uint32_t flags)
{
    FUN_140670460(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671470

// @f4 0x1406714d0
namespace f4m_1406714d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1406714d0(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406714d0

// @f4 0x140671530
namespace f4m_140671530 {
struct MemoryManager;
struct RenderResource;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);
void FUN_1406709f0(RenderResource* resource);

struct RenderResource
{
    RenderResource* FUN_140671530(uint32_t deletionFlags);
};

RenderResource* RenderResource::FUN_140671530(uint32_t deletionFlags)
{
    FUN_1406709f0(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140671530

// @f4 0x140671590
namespace f4m_140671590 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);
void* FUN_141b41e60(Object*);

Object* FUN_140671590(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_141b111f0(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    FUN_141b41e60(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140671590

// @f4 0x140671620
namespace f4m_140671620 {
struct FUN_140671620_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct FUN_140671620_Object {
    void* name;
    uint8_t base[0x10];
    FUN_140671620_Array array;
};

void FUN_141b111f0(FUN_140671620_Array* array);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(FUN_140671620_Array* array);
void FUN_141b41e60(void* name);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: frees the array storage, tears down its members and the name, and releases the object on request.
FUN_140671620_Object* FUN_140671620(FUN_140671620_Object* object, uint32_t flags)
{
    if (object->array.data) {
        FUN_141b111f0(&object->array);
        object->array.size = 0;
    }
    FUN_141b10fc0(&object->array.size);
    FUN_141b11250(&object->array);
    FUN_141b41e60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671620

// @f4 0x140671710
namespace f4m_140671710 {
void FUN_141b41ed0(uint64_t, uint64_t);

uint64_t FUN_140671710(int64_t argument1,int64_t argument2,uint8_t *argument3)

{
  uint64_t value1;
  int64_t value2;
  
  value1 = *(uint64_t *)(argument2 + 0x38);
  value2 = (((((argument2 - argument1) + -0x2000) >> 6) & 0xffffffffU) + 0xe40) * 0x10;
  *argument3 = *(uint8_t *)(value2 + argument1);
  FUN_141b41ed0((uint64_t)(argument3 + 8),(uint64_t)(value2 + argument1 + 8));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace f4m_140671710

// @f4 0x140671770
namespace f4m_140671770 {
struct _140671770_VolInt {
    volatile long v;
    _140671770_VolInt() {}
    explicit _140671770_VolInt(long x) : v(x) {}
};

static __forceinline long _140671770_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671770_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140671820(_140671770_Lock* self, void* arg);
}


struct _140671770_Lock {
    _140671770_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671770_Cas(&lock.v, cur + 1, cur);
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
            prev = _140671770_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671770(void* arg);
};


void _140671770_Lock::WithReadLock_140671770(void* arg) {
    LockRead();
    FUN_140671820(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671770

// @f4 0x140671820
namespace f4m_140671820 {
struct _140671820_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140671820_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4350[];
_140671820_Key** FUN_140677870(void* self, const _140671820_Key* key, void* sentinel);
uint32_t FUN_1406762d0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140671820(void* self, const _140671820_Key* key) {
    _140671820_Key** p = FUN_140677870(self, key, DAT_1436d4350);
    if (p && *p && *p != (_140671820_Key*)DAT_1436d4350) {
        if (*key == **p) {
            return FUN_1406762d0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140671820

// @f4 0x1406718a0
namespace f4m_1406718a0 {
struct _1406718a0_VolInt {
    volatile long v;
    _1406718a0_VolInt() {}
    explicit _1406718a0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406718a0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406718a0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140671950(_1406718a0_Lock* self, void* arg);
}


struct _1406718a0_Lock {
    _1406718a0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406718a0(void* arg);
};


void _1406718a0_Lock::WithReadLock_1406718a0(void* arg) {
    LockRead();
    FUN_140671950(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406718a0

// @f4 0x140671950
namespace f4m_140671950 {
struct _140671950_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140671950_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4350[];
_140671950_Key** FUN_140677870(void* self, const _140671950_Key* key, void* sentinel);
uint32_t FUN_140676370(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140671950(void* self, const _140671950_Key* key) {
    _140671950_Key** p = FUN_140677870(self, key, DAT_1436d4350);
    if (p && *p && *p != (_140671950_Key*)DAT_1436d4350) {
        if (*key == **p) {
            return FUN_140676370(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140671950

// @f4 0x1406719d0
namespace f4m_1406719d0 {
struct _1406719d0_VolInt {
    volatile long v;
    _1406719d0_VolInt() {}
    explicit _1406719d0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406719d0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406719d0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140671b30(_1406719d0_Lock* self, void* arg);
}


struct _1406719d0_Lock {
    _1406719d0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406719d0(void* arg);
};


void _1406719d0_Lock::WithReadLock_1406719d0(void* arg) {
    LockRead();
    FUN_140671b30(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406719d0

// @f4 0x140671a80
namespace f4m_140671a80 {
struct _140671a80_VolInt {
    volatile long v;
    _140671a80_VolInt() {}
    explicit _140671a80_VolInt(long x) : v(x) {}
};

static __forceinline long _140671a80_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671a80_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140671bb0(_140671a80_Lock* self, void* arg);
}


struct _140671a80_Lock {
    _140671a80_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671a80_Cas(&lock.v, cur + 1, cur);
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
            prev = _140671a80_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671a80(void* arg);
};


void _140671a80_Lock::WithReadLock_140671a80(void* arg) {
    LockRead();
    FUN_140671bb0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671a80

// @f4 0x140671b30
namespace f4m_140671b30 {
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

extern Entry DAT_1436d4350;

Entry** FUN_140677870(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_140671b30(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_140677870(a_map, a_key, &DAT_1436d4350);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4350 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140671b30

// @f4 0x140671bb0
namespace f4m_140671bb0 {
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

extern Entry DAT_1436d434c;

Entry** FUN_140677930(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_140671bb0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_140677930(a_map, a_key, &DAT_1436d434c);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d434c && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140671bb0

// @f4 0x140671c30
namespace f4m_140671c30 {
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

void FUN_140671c30(Ctrl* apCtrl, BSSafeSleep& arSleep)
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
}   // namespace f4m_140671c30

// @f4 0x140671cc0
namespace f4m_140671cc0 {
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

void FUN_140671cc0(Ctrl* apCtrl, BSSafeSleep& arSleep)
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
}   // namespace f4m_140671cc0

// @f4 0x140671d50
namespace f4m_140671d50 {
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

void FUN_140671d50(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671d50

// @f4 0x140671dd0
namespace f4m_140671dd0 {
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

void FUN_140671dd0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671dd0

// @f4 0x140671f50
namespace f4m_140671f50 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown140671f50Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown140671f50Functor {
    const void* const* vtable;
    Unknown140671f50Allocator* allocator;
};

struct Unknown140671f50Field {
    void* unk00;
};

void FUN_141b41e40(Unknown140671f50Field* field, Unknown140671f50Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown140671f50Item {
    Unknown140671f50Item(Unknown140671f50Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown140671f50Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown140671f50 {
public:
    Unknown140671f50Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown140671f50Item*>(items);
    }

    uint32_t FUN_140671f50(Unknown140671f50Item& item);

    Unknown140671f50Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown140671f50::FUN_140671f50(Unknown140671f50Item& item)
{
    Unknown140671f50Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown140671f50Item(static_cast<Unknown140671f50Item&&>(item));
    return index;
}
}   // namespace f4m_140671f50
