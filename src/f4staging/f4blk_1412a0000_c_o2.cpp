// src/f4staging/f4blk_1412a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <atomic>

// @f4 0x1412ac050
namespace f4m_1412ac050 {
// FUN_1412ac050: under the object's spin lock, copies an optional byte into the object's own and marks the object
// changed. The shared BSSpinLock (scoped lock and unlock after CommonLibF4's BSAutoLock); the object and the optional
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct OptionalByte
{
    OptionalByte& operator=(const OptionalByte& other)
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                if (hasValue)
                    value = other.value;
                else
                    Emplace(other.value);
            }
            else if (hasValue)
            {
                Reset();
            }
        }
        return *this;
    }

    void Emplace(uint8_t newValue)
    {
        value = newValue;
        hasValue = true;
    }

    void Reset() { hasValue = false; }

    uint8_t value;
    bool hasValue;
};

struct LockedSetting
{
    void FUN_1412ac050(const OptionalByte& newValue);

    uint8_t unknown000[8];
    OptionalByte value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::FUN_1412ac050(const OptionalByte& newValue)
{
    AutoLock guard(lock);
    value = newValue;
    changed = true;
}
}   // namespace f4m_1412ac050

// @f4 0x1412ac0f0
namespace f4m_1412ac0f0 {
void FUN_1412ac050();

int FUN_1412ac0f0()
{
    FUN_1412ac050();
    return 0;
}
}   // namespace f4m_1412ac0f0

// @f4 0x1412ac100
namespace f4m_1412ac100 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145adc2e0;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_1412ac100(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145adc2e0) {
        DAT_145adc2e0->Destroy(false);
        DAT_145adc2e0 = nullptr;
    }
    return 0;
}
}   // namespace f4m_1412ac100

// @f4 0x1412ac150
namespace f4m_1412ac150 {
extern int DAT_145adc238;
extern unsigned char DAT_145adc230[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf4fe0();

void* FUN_1412ac150()
{
    if ((DAT_145adc238 & 1) == 0)
    {
        DAT_145adc238 = DAT_145adc238 | 1;
        FUN_141b41d40(DAT_145adc230, "CameraPath");
        FUN_142936bcc(FUN_142bf4fe0);
    }
    return DAT_145adc230;
}
}   // namespace f4m_1412ac150

// @f4 0x1412ac1d0
namespace f4m_1412ac1d0 {
extern int DAT_145adc248;
extern unsigned char DAT_145adc240[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf4ff0();

void* FUN_1412ac1d0()
{
    if ((DAT_145adc248 & 1) == 0)
    {
        DAT_145adc248 = DAT_145adc248 | 1;
        FUN_141b41d40(DAT_145adc240, "Console");
        FUN_142936bcc(FUN_142bf4ff0);
    }
    return DAT_145adc240;
}
}   // namespace f4m_1412ac1d0

// @f4 0x1412ac230
namespace f4m_1412ac230 {
extern int DAT_145adc258;
extern unsigned char DAT_145adc250[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5000();

void* FUN_1412ac230()
{
    if ((DAT_145adc258 & 1) == 0)
    {
        DAT_145adc258 = DAT_145adc258 | 1;
        FUN_141b41d40(DAT_145adc250, "ConsoleToggles");
        FUN_142936bcc(FUN_142bf5000);
    }
    return DAT_145adc250;
}
}   // namespace f4m_1412ac230

// @f4 0x1412ac300
namespace f4m_1412ac300 {
extern int DAT_145adc268;
extern unsigned char DAT_145adc260[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5010();

void* FUN_1412ac300()
{
    if ((DAT_145adc268 & 1) == 0)
    {
        DAT_145adc268 = DAT_145adc268 | 1;
        FUN_141b41d40(DAT_145adc260, "Land");
        FUN_142936bcc(FUN_142bf5010);
    }
    return DAT_145adc260;
}
}   // namespace f4m_1412ac300

// @f4 0x1412ac370
namespace f4m_1412ac370 {
extern int DAT_145adc278;
extern unsigned char DAT_145adc270[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5020();

void* FUN_1412ac370()
{
    if ((DAT_145adc278 & 1) == 0)
    {
        DAT_145adc278 = DAT_145adc278 | 1;
        FUN_141b41d40(DAT_145adc270, "PageDown");
        FUN_142936bcc(FUN_142bf5020);
    }
    return DAT_145adc270;
}
}   // namespace f4m_1412ac370

// @f4 0x1412ac3d0
namespace f4m_1412ac3d0 {
extern int DAT_145adc288;
extern unsigned char DAT_145adc280[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5030();

void* FUN_1412ac3d0()
{
    if ((DAT_145adc288 & 1) == 0)
    {
        DAT_145adc288 = DAT_145adc288 | 1;
        FUN_141b41d40(DAT_145adc280, "PageUp");
        FUN_142936bcc(FUN_142bf5030);
    }
    return DAT_145adc280;
}
}   // namespace f4m_1412ac3d0

// @f4 0x1412ac430
namespace f4m_1412ac430 {
extern int DAT_145adc298;
extern unsigned char DAT_145adc290[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5040();

void* FUN_1412ac430()
{
    if ((DAT_145adc298 & 1) == 0)
    {
        DAT_145adc298 = DAT_145adc298 | 1;
        FUN_141b41d40(DAT_145adc290, "Pause");
        FUN_142936bcc(FUN_142bf5040);
    }
    return DAT_145adc290;
}
}   // namespace f4m_1412ac430

// @f4 0x1412ac4a0
namespace f4m_1412ac4a0 {
extern int DAT_145adc2a8;
extern unsigned char DAT_145adc2a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5050();

void* FUN_1412ac4a0()
{
    if ((DAT_145adc2a8 & 1) == 0)
    {
        DAT_145adc2a8 = DAT_145adc2a8 | 1;
        FUN_141b41d40(DAT_145adc2a0, "Quickload");
        FUN_142936bcc(FUN_142bf5050);
    }
    return DAT_145adc2a0;
}
}   // namespace f4m_1412ac4a0

// @f4 0x1412ac500
namespace f4m_1412ac500 {
extern int DAT_145adc2b8;
extern unsigned char DAT_145adc2b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5060();

void* FUN_1412ac500()
{
    if ((DAT_145adc2b8 & 1) == 0)
    {
        DAT_145adc2b8 = DAT_145adc2b8 | 1;
        FUN_141b41d40(DAT_145adc2b0, "Quicksave");
        FUN_142936bcc(FUN_142bf5060);
    }
    return DAT_145adc2b0;
}
}   // namespace f4m_1412ac500

// @f4 0x1412ac560
namespace f4m_1412ac560 {
extern int DAT_145adc2c8;
extern unsigned char DAT_145adc2c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf5070();

void* FUN_1412ac560()
{
    if ((DAT_145adc2c8 & 1) == 0)
    {
        DAT_145adc2c8 = DAT_145adc2c8 | 1;
        FUN_141b41d40(DAT_145adc2c0, "Screenshot");
        FUN_142936bcc(FUN_142bf5070);
    }
    return DAT_145adc2c0;
}
}   // namespace f4m_1412ac560

// @f4 0x1412ac5d0
namespace f4m_1412ac5d0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1412ac5d0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_1412ac5d0

// @f4 0x1412ac780
namespace f4m_1412ac780 {
void FUN_1412ac780(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1412ac780

// @f4 0x1412ac7e0
namespace f4m_1412ac7e0 {
void FUN_1412ac7e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1412ac7e0

// @f4 0x1412ac850
namespace f4m_1412ac850 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_145a673a8;
extern int DAT_145a673b8;
extern void* DAT_145a673a0;
extern void* DAT_145a673b0;
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bcc7f0();
void FUN_142bcc800();

bool FUN_1412ac850(void* apArg1, Object* apArg2)
{
    if ((DAT_145a673a8 & 1) == 0)
    {
        DAT_145a673a8 = DAT_145a673a8 | 1;
        FUN_141b41d40(&DAT_145a673a0, "ZoomIn");
        FUN_142936bcc(FUN_142bcc7f0);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a673a0)
    {
        if ((DAT_145a673b8 & 1) == 0)
        {
            DAT_145a673b8 = DAT_145a673b8 | 1;
            FUN_141b41d40(&DAT_145a673b0, "ZoomOut");
            FUN_142936bcc(FUN_142bcc800);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a673b0)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1412ac850

// @f4 0x1412ac900
namespace f4m_1412ac900 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
extern char DAT_142bd12d0[];
extern char* DAT_145a69000;
extern uint32_t DAT_145a69008;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1412ac900(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a69008;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a69008 = value2;
        FUN_141b41d40(&DAT_145a69000, "Click");
        FUN_142936bcc(DAT_142bd12d0);
    }
    char* value6 = *reinterpret_cast<char**>(arg1);
    char* result7 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
    char* value8 = DAT_145a69000;
    char* value9 = *reinterpret_cast<char**>(result7);
    bool value10 = value9 == value8;
    return value10;
}
}   // namespace f4m_1412ac900

// @f4 0x1412ac960
namespace f4m_1412ac960 {
struct Other_1412ac960
{
    uint8_t unk00[0x10];
    uint32_t state; // 0x10
};

struct Object_1412ac960
{
    bool FUN_1412ac960(const Other_1412ac960* other) const;
};

// Whether the other object is in state 5.
bool Object_1412ac960::FUN_1412ac960(const Other_1412ac960* other) const
{
    return other->state == 5;
}
}   // namespace f4m_1412ac960

// @f4 0x1412ac970
namespace f4m_1412ac970 {
struct Arg1;
struct Type_1459da210;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type_1459da210
{
	char pad00[0x140];
	unsigned char u140;
};

extern Type_1459da210* DAT_1459da210;

unsigned char FUN_1412ac970(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u10;
	Type_1459da210* v1 = DAT_1459da210;
	if (v0 != 3 || DAT_1459da210->u140 <= 0)
	{
	if ((v0 & 0xfffffffb))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_1412ac970

// @f4 0x1412ac9a0
namespace f4m_1412ac9a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int DAT_145adc238;
extern int DAT_145adc298;
extern void* DAT_145adc230;
extern void* DAT_145adc290;
Object5* FUN_14129bd70(void*);
Object3* FUN_1412ac1d0(void*);
Object4* FUN_1412ac230(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bf4fe0();
void FUN_142bf5040();

bool FUN_1412ac9a0(void* apArg1, Object* apArg2)
{
    if ((DAT_145adc238 & 1) == 0)
    {
        DAT_145adc238 = DAT_145adc238 | 1;
        FUN_141b41d40(&DAT_145adc230, "CameraPath");
        FUN_142936bcc(FUN_142bf4fe0);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145adc230)
    {
        if ((DAT_145adc298 & 1) == 0)
        {
            DAT_145adc298 = DAT_145adc298 | 1;
            FUN_141b41d40(&DAT_145adc290, "Pause");
            FUN_142936bcc(FUN_142bf5040);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145adc290)
        {
            Object3* result7 = (Object3*)FUN_1412ac1d0(DAT_145adc290);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object5* value14 = (Object5*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)FUN_1412ac230(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object5* value13 = (Object5*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)FUN_14129bd70(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace f4m_1412ac9a0

// @f4 0x1412acab0
namespace f4m_1412acab0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};

extern unsigned char DAT_1458ceb28[];
extern unsigned char DAT_1458d0898[];
extern unsigned char DAT_1459d9dd0[];
extern unsigned char DAT_145aa4388[];
bool FUN_140c1ffd0(__int64);
unsigned char FUN_14124e7f0(__int64, int);
unsigned char FUN_1412ab8c0(__int64, __int64);
bool FUN_142042160(__int64, __int64);
__int64 FUN_14204c870();

bool FUN_1412acab0(__int64 a0, __int64 a1)
{
    struct { __int64 rz_v; } v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned char v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    unsigned char v1036;
    __int64 v1045;
    unsigned char v1050;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    unsigned char v1079;
    __int64 v1088;
    __int64 v1089;
    unsigned int v1090;
    unsigned char v1095;
    unsigned char v1104;
    unsigned char v1106;
    unsigned int t4;
    v1002.rz_v = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0));
    if (v1002.rz_v != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 304));
        v1006 = (unsigned int)(v1005 >> (unsigned char)17);
        v1007 = (unsigned int)(v1006 & (unsigned int)15);
        v1008 = (unsigned int)(v1007 - (unsigned int)1);
        if (v1008 <= (unsigned int)1) {
            v1009 = (unsigned char)((unsigned char)1);
            goto L1412acae6;
        }
    }
    v1009 = (unsigned char)((unsigned char)0);
    L1412acae6:;
    if (v1002.rz_v != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 308));
        v1011 = (unsigned int)(v1010 >> (unsigned char)14);
        v1012 = (unsigned int)(v1011 & (unsigned int)15);
        v1013 = (unsigned int)(v1012 - (unsigned int)6);
        t4 = (unsigned int)(v1013 & (unsigned int)(-3));
        if (t4 == (unsigned int)0) {
            v1014 = (unsigned char)((unsigned char)1);
            goto L1412acb08;
        }
    }
    v1014 = (unsigned char)((unsigned char)0);
    L1412acb08:;
    if (v1009 == (unsigned char)0) {
        if (v1014 == (unsigned char)0) {
            v1015 = (__int64)(*(__int64*)((char*)(v1003)));
            v1016 = (__int64)(v1003);
            v1021 = (__int64)((vc0*)(v1016))->s2();
            v1030 = (__int64)(v1004);
            v1031 = (__int64)(v1021);
            v1036 = (unsigned char)FUN_1412ab8c0((__int64)(v1030), (__int64)(v1031));
            if (v1036 != (unsigned char)0) {
                v1045 = (__int64)((__int64)(*(__int64*)DAT_1459d9dd0));
                if ((unsigned char)*(unsigned char*)((char*)(v1045) + 454) == (unsigned char)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(v1045) + 455) == (unsigned char)0) {
                        if ((int)*(int*)((char*)(v1045) + 424) == (int)0) {
                            v1050 = (unsigned char)FUN_140c1ffd0((__int64)(v1045));
                            if (v1050 == (unsigned char)0) {
                                v1059 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
                                v1064 = (__int64)FUN_14204c870();
                                v1073 = (__int64)(v1059);
                                v1074 = (__int64)(v1064);
                                v1079 = (unsigned char)FUN_142042160((__int64)(v1073), (__int64)(v1074));
                                if (v1079 == (unsigned char)0) {
                                    v1088 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
                                    if ((unsigned int)*(int*)((char*)(v1088) + 480) <= (unsigned int)0) {
                                        v1089 = (__int64)((__int64)(*(__int64*)DAT_1458ceb28));
                                        v1090 = (unsigned int)((int)12);
                                        v1095 = (unsigned char)FUN_14124e7f0((__int64)(v1089), (int)((int)(v1090)));
                                        if (v1095 == (unsigned char)0) {
                                            v1104 = (unsigned char)((unsigned char)1);
                                            return ((unsigned char)(v1104)) != 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v1106 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1106)) != 0;
}
}   // namespace f4m_1412acab0

// @f4 0x1412acbb0
namespace f4m_1412acbb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x1e0];
    unsigned int m1e0; // +0x1e0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual Object3* vf2();
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

extern Object* DAT_1458d0898;
extern int DAT_145adc2b8;
extern void* DAT_145adc2b0;
Object4* FUN_1412ac4a0(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bf5060();

bool FUN_1412acbb0(void* apArg1, Object2* apArg2)
{
    if (DAT_1458d0898->m1e0 <= 0)
    {
        if ((DAT_145adc2b8 & 1) == 0)
        {
            DAT_145adc2b8 = DAT_145adc2b8 | 1;
            FUN_141b41d40(&DAT_145adc2b0, "Quicksave");
            FUN_142936bcc(FUN_142bf5060);
        }
        Object3* result3 = (Object3*)apArg2->vf2();
        if ((void*)result3->m0 != (void*)DAT_145adc2b0)
        {
            Object4* result4 = (Object4*)FUN_1412ac4a0(DAT_145adc2b0);
            Object3* result5 = (Object3*)apArg2->vf2();
            if ((void*)result5->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1412acbb0

// @f4 0x1412acc50
namespace f4m_1412acc50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned char vf5();
};

extern int DAT_145adc2c8;
extern void* DAT_145adc2c0;
void* FUN_141b41d40(void*, const char*);
Object3* FUN_14292d0e0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142bf5070();

bool FUN_1412acc50(void* apArg1, Object* apArg2)
{
    if ((DAT_145adc2c8 & 1) == 0)
    {
        DAT_145adc2c8 = DAT_145adc2c8 | 1;
        FUN_141b41d40(&DAT_145adc2c0, "Screenshot");
        FUN_142936bcc(FUN_142bf5070);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 == (void*)DAT_145adc2c0)
    {
        Object3* result4 = (Object3*)FUN_14292d0e0(DAT_145adc2c0);
        unsigned char result5 = result4->vf5();
        if (result5 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412acc50

// @f4 0x1412accd0
namespace f4m_1412accd0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_140aa5940(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_1412accd0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_140aa5940(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_1412accd0
