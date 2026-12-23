// src/f4staging/f4blk_141710000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>

// @f4 0x141713170
namespace f4m_141713170 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_141713170(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_141713170

// @f4 0x1417131b0
namespace f4m_1417131b0 {
extern "C" void __fastcall FUN_141712f60(void* self);

struct _1417131b0_Base {
    _1417131b0_Base() { FUN_141712f60(this); }
    uint8_t pad[0xe00];
};

struct _1417131b0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _1417131b0_Lock() : threadId(0), lockCount(0) {}
};

struct _1417131b0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _1417131b0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _1417131b0_Cls : public _1417131b0_Base {
public:
    // src: reasoned name
    _1417131b0_Cls();
private:
    _1417131b0_Lock lock_;
    _1417131b0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_1417131b0_Cls::_1417131b0_Cls() : _1417131b0_Base(), lock_(), sub_() {}
}   // namespace f4m_1417131b0

// @f4 0x141713390
namespace f4m_141713390 {
extern "C" void FUN_141ca4bd0(void* self, int a, uint8_t b);
extern "C" void* DAT_142dc1fc8;

struct Ref_141713390 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_141713390 {
    void* vtable;
    uint8_t unk08[0x38];
    Ref_141713390* ptr40;
};

extern "C" Cls_141713390* FUN_141713390(Cls_141713390* self, Ref_141713390** src)
{
    FUN_141ca4bd0(self, 2, 1);
    self->vtable = &DAT_142dc1fc8;
    Ref_141713390* p = *src;
    self->ptr40 = p;
    p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->ptr40 = p;
    return self;
}
}   // namespace f4m_141713390

// @f4 0x141713420
namespace f4m_141713420 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x18];
	volatile unsigned char u80;
	char pad81[0x5f];
	volatile unsigned __int64 ue0;
};
extern void* DAT_142dc1e18[];
void FUN_1414a6f20(Object* apThis);
extern void* DAT_142dc1ed0[];

Object* FUN_141713420(Object* apThis)
{
	FUN_1414a6f20(apThis);
	apThis->pVtable = DAT_142dc1e18;
	apThis->pVtable60 = DAT_142dc1ed0;
	apThis->ue0 = 0;
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_141713420

// @f4 0x141713460
namespace f4m_141713460 {
class DispatchInterface141713460_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141ca7d50(uint64_t);

extern unsigned char DAT_142dc2020[];

void FUN_141713460(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc2020);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        FUN_141ca7d50(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface141713460_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace f4m_141713460

// @f4 0x141713530
namespace f4m_141713530 {
struct RefObj_141713530 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_141713530 {
    RefObj_141713530* ptr;
    ~QueueElem_141713530() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141713530 {
    QueueElem_141713530 items[256];
    QueuePage_141713530* next;
};

struct PagedQueue_141713530 {
    QueuePage_141713530* headPage;
    QueuePage_141713530** tailNextPtr;
    QueuePage_141713530* tailPage;
    QueuePage_141713530* freePages;
    QueueElem_141713530* writePtr;
    QueueElem_141713530* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141713530* queue, QueuePage_141713530* page);

inline void PagedQueue_141713530::ReleaseHeadPage(bool freeMem) {
    QueuePage_141713530* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_141713530(PagedQueue_141713530* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141713530();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141713530* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141713530

// @f4 0x141713670
namespace f4m_141713670 {
struct OwnedObject;

struct RefObject_141713670
{
    virtual void unk00(int flags) = 0;
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    long refCount;                   
};

struct MapEntry_141713670
{
    uint64_t unk00;                  
    RefObject_141713670* value;      
    MapEntry_141713670* next;        
};

struct HashMap_141713670
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_141713670* buckets;     
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1417160c0(MapEntry_141713670* entry, RefObject_141713670** value);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

void FUN_141713670(HashMap_141713670* map)
{
    MapEntry_141713670* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1417160c0(entry, &entry->value);
                    RefObject_141713670* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->refCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        FUN_141b0f2e0((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141713670

// @f4 0x141713800
namespace f4m_141713800 {
// FUN_141713800: clears a cached pointer, drops one reference from the attached object's 16-bit
// reference count (deleting it when the count reaches zero) and releases the name string.

struct Ref16Object
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    long refWord;
};

struct NameRefHolder
{
    void FUN_141713800();

    void* name;
    Ref16Object* object;
    void* cached;
};

void FUN_141b41e60(NameRefHolder* a_holder);

void NameRefHolder::FUN_141713800()
{
    cached = 0;
    Ref16Object* obj = object;
    if (obj && reinterpret_cast<unsigned short*>(&obj->refWord)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = obj->refWord;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&obj->refWord, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            obj->DeleteThis();
        }
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_141713800

// @f4 0x141713920
namespace f4m_141713920 {
struct RefCounted {
    virtual void DeleteThis(int);
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142dc1f88[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145b04780[];

__int64 FUN_141713530(__int64) throw();
unsigned char FUN_1417166e0(__int64, __int64);
int FUN_141b66da0(__int64, __int64);

__int64 FUN_141713920(__int64 a0)
{
    __int64 zero;
    union {
    RefCounted* item;
    unsigned char pad_1[4]; };
    long refs;
    
    RefCounted** p;
    int i;
    

    zero = 0;
    *(__int64*)(((char*)a0)) = (__int64)DAT_142dc1f88;

    unsigned char popped;

    do {
        item = (RefCounted*)zero;
        popped = FUN_1417166e0(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        FUN_141b66da0(coll, a0);

    FUN_141713530(a0 + 0xe88);

    p = (RefCounted**)((char*)a0 + 0x280);
    i = 63;
    do {
        RefCounted* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145b04780 = zero;
    *(__int64*)((char*)a0) = vt;
    return vt;
}
}   // namespace f4m_141713920

// @f4 0x141713a50
namespace f4m_141713a50 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; FUN_141713a50 releases them last to first.
struct CountAt30PointerArray13a50
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void FUN_141713a50();
};

void CountAt30PointerArray13a50::FUN_141713a50()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_141713a50

// @f4 0x141713aa0
namespace f4m_141713aa0 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; FUN_141713aa0 releases them last to first.
struct CountAt30PointerArray13aa0
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void FUN_141713aa0();
};

void CountAt30PointerArray13aa0::FUN_141713aa0()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_141713aa0

// @f4 0x141713b50
namespace f4m_141713b50 {
struct BSSubBehaviorGraphSingletonData;
struct Object2;
struct Object3;
struct Object4;

struct BSSubBehaviorGraphSingletonData
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x117];
    Object4* m158; // +0x158
    unsigned char m160; // +0x160
    uint8_t pad161[0x17];
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142dc1ef8[];
void* FUN_141713d30(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);
void FUN_141ca4c30(void*);

void FUN_141713b50(BSSubBehaviorGraphSingletonData* apThis)
{
    apThis->m0 = DAT_142dc1ef8;
    FUN_141b41e60(&apThis->m190);
    Object2* sub = (Object2*)&apThis->m178;
    void* value10 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value8 = sub->m0;
        if (sub->m10 != 0)
        {
            int value3 = sub->m10;
            void* value4 = sub->m0;
            void* cur = value4;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value10 = value8;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    Object3* sub2 = (Object3*)&apThis->m160;
    void* value21 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value19 = sub2->m0;
        if (sub2->m10 != 0)
        {
            void* value14 = sub2->m0;
            int value15 = sub2->m10;
            void* cur3 = value14;
            unsigned __int64 cur4 = (unsigned int)value15;
            do
            {
                FUN_141b41e60(cur3);
                cur3 = (uint8_t*)cur3 + 0x8;
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value19 = cur3;
        }
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        value21 = value19;
    }
    FUN_141b10fc0(&sub2->m10);
    FUN_141b11250(sub2);
    if (apThis->m158 != 0)
    {
        Object4* value24 = apThis->m158;
        long count0 = _InterlockedDecrement((long*)&apThis->m158->m30);
        if (count0 == 0)
        {
            value24->vf0(1);
        }
    }
    FUN_141713d30(&apThis->m40);
    FUN_141ca4c30(apThis);
}
}   // namespace f4m_141713b50

// @f4 0x141713c60
namespace f4m_141713c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142dc1fc8[];
void* FUN_141711380(void*);
void FUN_141ca4c30(void*);

void FUN_141713c60(Object* apArg1)
{
    apArg1->m0 = DAT_142dc1fc8;
    void* value2 = apArg1->m40;
    if (apArg1->m40 != 0)
    {
        void* value = apArg1->m40;
        _InterlockedIncrement((long*)&apArg1->m40->m30);
        value2 = value;
    }
    {
        void* tmp;
        tmp = value2;
        FUN_141711380(&tmp);
    }
    if (apArg1->m40 != 0)
    {
        Object2* value4 = apArg1->m40;
        apArg1->m40 = 0;
        long count0 = _InterlockedDecrement((long*)&value4->m30);
        if (count0 == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m40 != 0)
    {
        Object2* value6 = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m30) == 0)
        {
            value6->vf0(1);
        }
    }
    FUN_141ca4c30(apArg1);
}
}   // namespace f4m_141713c60

// @f4 0x141713cf0
namespace f4m_141713cf0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// An object holding a counted pointer at +0xe0.  src: reasoned name
struct Holder {
    char unknown000[0xe0];
    RefObject* object;

    void FUN_141713cf0();
};

void FUN_1414a6fa0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_141713cf0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1414a6fa0(this);
}
}   // namespace f4m_141713cf0

// @f4 0x141713df0
namespace f4m_141713df0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_141713df0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_141713df0(RefObject* other)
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
}   // namespace f4m_141713df0

// @f4 0x141713e30
namespace f4m_141713e30 {
class hkReferencedObject_141713e30 {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Destroy();
    union {
        volatile long referenceState;
        struct { unsigned short count; unsigned short memSizeAndFlags; };
    };
    void AddReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected + 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
        }
    }
    void RemoveReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
            if (static_cast<unsigned short>(updated) == 0)
                Destroy();
        }
    }
};

struct Reference_141713e30 {
    hkReferencedObject_141713e30* object;
    Reference_141713e30* FUN_141713e30(hkReferencedObject_141713e30* incoming);
};

Reference_141713e30* Reference_141713e30::FUN_141713e30(hkReferencedObject_141713e30* incoming)
{
    hkReferencedObject_141713e30* old = object;
    if (incoming != old)
    {
        if (incoming)
            incoming->AddReference();
        object = incoming;
        if (old)
            old->RemoveReference();
    }
    return this;
}
}   // namespace f4m_141713e30

// @f4 0x141713ec0
namespace f4m_141713ec0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_141713ec0(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141713ec0

// @f4 0x141713f00
namespace f4m_141713f00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_141713f00(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141713f00

// @f4 0x141713f40
namespace f4m_141713f40 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_141713f40(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141713f40
