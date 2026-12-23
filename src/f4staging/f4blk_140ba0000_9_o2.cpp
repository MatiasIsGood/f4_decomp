// src/f4staging/f4blk_140ba0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140ba9050
namespace f4m_140ba9050 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ba9050(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg1);
        char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x100));
        char* value6 = *reinterpret_cast<char**>((result4 + 0x18));
        if (value6 != value5) {
            if (value6 != 0) {
                long value7 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
            }
            *reinterpret_cast<char**>((arg0 + 0x100)) = value6;
            if (value5 != 0) {
                long value8 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
                if (value8 == 0) {
                    char* value9 = *reinterpret_cast<char**>(value5);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ba9050

// @f4 0x140ba91d0
namespace f4m_140ba91d0 {
void FUN_142110390(void*, const char*, int);

void FUN_140ba91d0(void* apArg1)
{
    FUN_142110390(apArg1, "getButtonFromUserEvent", 0);
}
}   // namespace f4m_140ba91d0

// @f4 0x140ba9300
namespace f4m_140ba9300 {
struct Object;
class Arg1;
struct Type2_f0;

struct Object
{
	char pad00[0x51];
	unsigned char u51;
	char pad52[0x9e];
	Type2_f0* pf0;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned char V1();
	char pad08[0x20];
	unsigned __int64 u28;
};

struct Type2_f0
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned char FUN_140ba9300(Object* apThis, Arg1* apArg1)
{
	if (apThis->u51)
	{
	if (apThis->pf0)
	{
	unsigned char r0 = apArg1->V1();
	if ((unsigned char)r0)
	{
	Type2_f0* v0 = apThis->pf0;
	if (apArg1->u28 == apThis->pf0->u10)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140ba9300

// @f4 0x140ba9500
namespace f4m_140ba9500 {
extern "C" void* FUN_14204bfd0(void* self);
extern "C" void FUN_140ba93f0(void* self);

extern "C" int FUN_140ba9500(void* self, void** other)
{
    void* p = FUN_14204bfd0(self);
    void* value = *reinterpret_cast<void**>(p);
    if (*other != value) {
        FUN_140ba93f0(reinterpret_cast<uint8_t*>(self) - 0xE0);
    }
    return 0;
}
}   // namespace f4m_140ba9500

// @f4 0x140ba9610
namespace f4m_140ba9610 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba9610(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9610

// @f4 0x140ba9690
namespace f4m_140ba9690 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba9690(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9690

// @f4 0x140ba9720
namespace f4m_140ba9720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba9720(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba9720

// @f4 0x140ba9770
namespace f4m_140ba9770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba9770(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba9770

// @f4 0x140ba97f0
namespace f4m_140ba97f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ba97f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba97f0

// @f4 0x140ba9810
namespace f4m_140ba9810 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba9810(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba9810

// @f4 0x140ba9930
namespace f4m_140ba9930 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140ba9930(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140ba9930

// @f4 0x140ba9a10
namespace f4m_140ba9a10 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140ba9db0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PromptMenu creator with the UI, creating the UI on first use.  src: STRING "PromptMenu"
Registration* FUN_140ba9a10(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PromptMenu", FUN_140ba9db0, argument);
    return registration;
}
}   // namespace f4m_140ba9a10

// @f4 0x140ba9aa0
namespace f4m_140ba9aa0 {
extern uint8_t DAT_142d24630[];
void FUN_1420502b0();

uint64_t * FUN_140ba9aa0(uint64_t *argument1,int64_t argument2)

{
  FUN_1420502b0();
  *argument1 = (uint64_t)DAT_142d24630;
  argument1[3] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  return argument1;
}
}   // namespace f4m_140ba9aa0

// @f4 0x140ba9b00
namespace f4m_140ba9b00 {
void FUN_142050260(char*);
extern char DAT_142c9c110[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ba9b00(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c9c110;
    FUN_142050260(arg0);
}
}   // namespace f4m_140ba9b00

// @f4 0x140ba9b40
namespace f4m_140ba9b40 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140ba9b40(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140ba9b40(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140ba9b40

// @f4 0x140ba9bd0
namespace f4m_140ba9bd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d244f0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b427e0(void*, int);

void* FUN_140ba9bd0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d244f0;
    FUN_141b427e0(&apArg1->m18, apArg2);
    FUN_141b41e60(&apArg1->m10);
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
}   // namespace f4m_140ba9bd0

// @f4 0x140ba9c40
namespace f4m_140ba9c40 {
extern "C" void FUN_140ba8de0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140ba9c40(unsigned int flag);
};

void *ObjectStub::FUN_140ba9c40(unsigned int flag)
{
    FUN_140ba8de0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140ba9c40

// @f4 0x140ba9c80
namespace f4m_140ba9c80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142050260(void*);

void* FUN_140ba9c80(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c9c110;
    FUN_142050260(apArg1);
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
}   // namespace f4m_140ba9c80

// @f4 0x140ba9d10
namespace f4m_140ba9d10 {
// src: PDB 1.10.155

extern "C" void FUN_141b42770(void* dst, const void* src);
extern "C" void FUN_141b41d70(void* dst, const void* src);

struct StrA_140ba9d10 {
    uint64_t val;
    void CopyFrom(const StrA_140ba9d10& o) { FUN_141b42770(this, &o); }
};
struct StrB_140ba9d10 {
    uint64_t val;
    void CopyFrom(const StrB_140ba9d10& o) { FUN_141b41d70(this, &o); }
};

struct EvData_140ba9d10 {
    StrA_140ba9d10 a;
    StrB_140ba9d10 b;
    bool bValid;
    uint8_t f11;
    uint16_t f12;
    uint32_t f14;
    uint8_t bFlag;
    uint8_t f19;
    uint16_t f1a;
    uint32_t f1c;

    EvData_140ba9d10() : bValid(false) {}
    EvData_140ba9d10(const EvData_140ba9d10& o) : bValid(false) {
        if (o.bValid) {
            a.CopyFrom(o.a);
            b.CopyFrom(o.b);
            bValid = true;
        }
        bFlag = o.bFlag;
    }
};

struct Sink_140ba9d10 {
    uint64_t vft;
    EvData_140ba9d10 data;
    mutable BSSpinLock lock;

    EvData_140ba9d10 CopyEventData_140ba9d10() const;
};

EvData_140ba9d10 Sink_140ba9d10::CopyEventData_140ba9d10() const {
    BSAutoLock<BSSpinLock> guard(lock);
    return data;
}
}   // namespace f4m_140ba9d10

// @f4 0x140ba9e50
namespace f4m_140ba9e50 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0x20 under its spin lock at +0x28.
struct LockedLatch_28_20 {
    char unk000[0x20];
    bool latch;  // 20
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool FUN_140ba9e50(LockedLatch_28_20* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140ba9e50

// @f4 0x140ba9f90
namespace f4m_140ba9f90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba9f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9f90

// @f4 0x140ba9fe0
namespace f4m_140ba9fe0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba9fe0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba9fe0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba9fe0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ba9fe0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ba9fe0(void* context, Entry140ba9fe0** item)
{
    EntryManager140ba9fe0* manager = DAT_1458cd0a0;
    Entry140ba9fe0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba9fe0
