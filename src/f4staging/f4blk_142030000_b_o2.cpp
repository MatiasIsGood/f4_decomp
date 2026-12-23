// src/f4staging/f4blk_142030000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14203b010
namespace f4m_14203b010 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14203d280(Object*, void*, void*);

void* FUN_14203b010(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_14203d280(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203b010

// @f4 0x14203b120
namespace f4m_14203b120 {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
	};

	extern MemoryHeap* DAT_146577eb0;

	class AcquireInterface;

	class Waitable
	{
	public:
		virtual ~Waitable();
		virtual bool IsSignaled() const;
		virtual AcquireInterface* GetAcquireInterface();
	};

	class AcquireInterface_AcquireList
	{
	public:
		AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount);

		AcquireInterface** pList;
		AcquireInterface* StaticList[32];
	};

	// src: PC_PDB_2019 0x14203b120
	AcquireInterface_AcquireList::AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount)
	{
		pList = (waitCount > 32) ? (AcquireInterface**)DAT_146577eb0->Alloc(sizeof(AcquireInterface*) * waitCount) : StaticList;
		for (unsigned i = 0; i < waitCount; i++)
			pList[i] = pwaitList[i]->GetAcquireInterface();
	}
}
}   // namespace f4m_14203b120

// @f4 0x14203b1e0
namespace f4m_14203b1e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x6];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142eae530[];
extern unsigned char DAT_142eae548[];
void FUN_14203b420(void*, int, unsigned char);
void FUN_14203e9b0(void*, unsigned char, int);
void FUN_14203ed20(void*);

void* FUN_14203b1e0(Object* apArg1, unsigned char apArg2, unsigned char apArg3)
{
    FUN_14203b420(apArg1, apArg3, apArg3);
    apArg1->m0 = DAT_142eae530;
    apArg1->m18 = DAT_142eae548;
    FUN_14203e9b0(&apArg1->m28, 1, 0);
    FUN_14203ed20(&apArg1->m50);
    apArg1->m20 = apArg2;
    apArg1->m21 = 0;
    return apArg1;
}
}   // namespace f4m_14203b1e0

// @f4 0x14203b250
namespace f4m_14203b250 {
// addr: 0x14203b250
// src: reasoned lock initialization

struct Object_14203b250 {
    volatile unsigned int state;           
    unsigned int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
};

extern "C" void FUN_14211e2e0(void *data, unsigned int value);

Object_14203b250* FUN_14203b250(Object_14203b250 *object) {
    object->state;
    object->state;
    object->unk08 = 0;
    object->unk10 = 0;
    (object ? object : object)->unk18 = 0;
    FUN_14211e2e0(&object->unk20, 0);
    object->state = 1;
    return object;
}
}   // namespace f4m_14203b250

// @f4 0x14203b2d0
namespace f4m_14203b2d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14203f5b0(void*, void*);

void* FUN_14203b2d0(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    FUN_14203f5b0(apArg2, apArg2);
    return apArg1;
}
}   // namespace f4m_14203b2d0

// @f4 0x14203b2f0
namespace f4m_14203b2f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142eae570[];
extern unsigned char DAT_142eae588[];
void FUN_14203b420(void*, int, unsigned char);
void FUN_14203e9b0(void*, unsigned char, int);
void FUN_14203ed20(void*);

void* FUN_14203b2f0(Object* apArg1, int apArg2, unsigned char apArg3)
{
    FUN_14203b420(apArg1, apArg3, apArg3);
    apArg1->m0 = DAT_142eae570;
    apArg1->m18 = DAT_142eae588;
    FUN_14203e9b0(&apArg1->m28, 1, 0);
    FUN_14203ed20(&apArg1->m50);
    apArg1->m20 = apArg2;
    apArg1->m24 = 0;
    return apArg1;
}
}   // namespace f4m_14203b2f0

// @f4 0x14203b350
namespace f4m_14203b350 {
struct Semaphore;

struct WaitBlock {
    volatile int refCount;
    void* p8;
    void* p10;
    void* p18;
    unsigned char lockbody[0x20];
};

struct Dispatcher {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* alloc(int size, int flags);
};

struct SemaphoreWaitableIncrement {
    volatile void* vfptr;
    volatile int refCount;
    WaitBlock* pLock;
    void* acquireVtbl;
    Semaphore* pSemaphore;
    int Count;
};

extern unsigned char DAT_14203dfe0[];
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eae518[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
extern Dispatcher* DAT_146577eb0;

void FUN_14203d170(void*, void*, void*);
void FUN_14211e2e0(void*, int);

SemaphoreWaitableIncrement* FUN_14203b350(SemaphoreWaitableIncrement* self, Semaphore* psemaphore, int count)
{
    self->vfptr = (void*)DAT_142d274a0;
    self->refCount = 1;
    self->vfptr = (void*)DAT_142eae518;

    Dispatcher* heap = DAT_146577eb0;
    void* raw = heap->alloc(0x48, 0);
    WaitBlock* lk = (WaitBlock*)raw;
    if (raw != 0) {
        (void)lk->refCount;
        (void)lk->refCount;
        lk->p8 = 0;
        (&lk->p10)[0] = 0;
        lk->p18 = 0;
        FUN_14211e2e0((void*)lk->lockbody, 0);
        lk->refCount = 1;
    } else {
        lk = (WaitBlock*)raw;
    }

    self->vfptr = (void*)DAT_142eae5b0;
    self->pLock = lk;
    self->pSemaphore = psemaphore;
    self->Count = count;
    self->acquireVtbl = (void*)DAT_142eae5d8;
    FUN_14203d170((void*)psemaphore, (void*)DAT_14203dfe0, (void*)self);
    return self;
}
}   // namespace f4m_14203b350

// @f4 0x14203b420
namespace f4m_14203b420 {
struct Object;
struct Object2;
struct HandlerArray;

struct Object2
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
    virtual HandlerArray* vf10(int size, int param);
};

struct HandlerArray
{
    volatile uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    unsigned char m20;
};

struct Waitable
{
    void* volatile vtable;
    uint32_t volatile refCount;
    uint8_t padc[0x4];
    HandlerArray* pHandlers;
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eae518[];
extern "C" void FUN_14211e2e0(void*, int);

extern "C" Waitable* FUN_14203b420(Waitable* p, bool enable);

Waitable* FUN_14203b420(Waitable* p, bool enable)
{
    p->vtable = DAT_142d274a0;
    p->refCount = 1;
    p->vtable = DAT_142eae518;
    if (enable)
    {
        HandlerArray* handlers = DAT_146577eb0->vf10(0x48, 0);
        if (handlers)
        {
            handlers->m0;
            handlers->m0;
            handlers->m8 = 0;
            handlers->m10 = 0;
            handlers->m18 = 0;
            FUN_14211e2e0(&handlers->m20, 0);
            handlers->m0 = 1;
            p->pHandlers = handlers;
            return p;
        }
        p->pHandlers = 0;
        return p;
    }
    p->pHandlers = 0;
    return p;
}
}   // namespace f4m_14203b420

// @f4 0x14203b560
namespace f4m_14203b560 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object3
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern Object3* DAT_146577eb0;
void FUN_14211e360(void*);

void FUN_14203b560(Object* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            FUN_14211e360(&value->m20);
            if (value->m8 != 0)
            {
                DAT_146577eb0->vf12(value->m8);
            }
            DAT_146577eb0->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace f4m_14203b560

// @f4 0x14203b5f0
namespace f4m_14203b5f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object3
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern Object3* DAT_146577eb0;
void FUN_14211e360(void*);

void FUN_14203b5f0(Object* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            FUN_14211e360(&value->m20);
            if (value->m8 != 0)
            {
                DAT_146577eb0->vf12(value->m8);
            }
            DAT_146577eb0->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace f4m_14203b5f0

// @f4 0x14203b650
namespace f4m_14203b650 {
struct Holder_14203f030;

extern uint8_t DAT_142eae530;
extern uint8_t DAT_142eae548;
extern void* DAT_142c54d40;
void FUN_14203f030(Holder_14203f030*);
void FUN_14203ee80(void* p);
void FUN_14203b790(void* p);

struct Object_14203b650 {
    uint8_t unk00[0x18];   
    void* vtable18;        
    uint8_t unk20[0x08];   
    uint8_t unk28[0x28];   
};

void FUN_14203b650(Object_14203b650* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &DAT_142eae530;
    *(void**)(base + 0x18) = &DAT_142eae548;
    FUN_14203f030(reinterpret_cast<Holder_14203f030*>(base + 0x50));
    FUN_14203ee80(base + 0x28);
    *(void**)(base + 0x18) = reinterpret_cast<uint8_t*>(&DAT_142c54d40);
    FUN_14203b790(obj);
}
}   // namespace f4m_14203b650

// @f4 0x14203b6a0
namespace f4m_14203b6a0 {
struct Object_14203b6a0
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Manager_14203b6a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Manager_14203b6a0* DAT_146577eb0;

void FUN_14211e360(void* ptr);

void FUN_14203b6a0(Object_14203b6a0* object)
{
    FUN_14211e360((char*)object + 0x20);

    void* ptr = object->unk08;
    if (ptr != 0)
        DAT_146577eb0->unk60(ptr);
}
}   // namespace f4m_14203b6a0

// @f4 0x14203b6f0
namespace f4m_14203b6f0 {
struct Holder_14203f030;

extern uint8_t DAT_142eae570;
extern uint8_t DAT_142eae588;
extern void* DAT_142c54d40;
void FUN_14203f030(Holder_14203f030*);
void FUN_14203ee80(void* p);
void FUN_14203b790(void* p);

struct Object_14203b6f0 {
    uint8_t unk00[0x18];   
    void* vtable18;        
    uint8_t unk20[0x08];   
    uint8_t unk28[0x28];   
};

void FUN_14203b6f0(Object_14203b6f0* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &DAT_142eae570;
    *(void**)(base + 0x18) = &DAT_142eae588;
    FUN_14203f030(reinterpret_cast<Holder_14203f030*>(base + 0x50));
    FUN_14203ee80(base + 0x28);
    *(void**)(base + 0x18) = reinterpret_cast<uint8_t*>(&DAT_142c54d40);
    FUN_14203b790(obj);
}
}   // namespace f4m_14203b6f0

// @f4 0x14203b740
namespace f4m_14203b740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
void FUN_14203b790(void*);
void FUN_14203dd20(void*, void (*)(), void*);
void FUN_14203dfe0();

void FUN_14203b740(Object* apArg1)
{
    apArg1->m0 = DAT_142eae5b0;
    apArg1->m18 = DAT_142eae5d8;
    FUN_14203dd20(apArg1->m20, FUN_14203dfe0, apArg1);
    apArg1->m18 = DAT_142c54d40;
    FUN_14203b790(apArg1);
}
}   // namespace f4m_14203b740

// @f4 0x14203b790
namespace f4m_14203b790 {
extern "C" const unsigned char DAT_142eae518[];
extern "C" unsigned __int64 DAT_146577eb0;
extern "C" void FUN_14211e360(void* lock);
extern "C" void FUN_14210ead0(void* obj);

struct HandlerArray
{
    long refCount;
    unsigned int pad04;
    void* handlers;
    unsigned __int64 pad10;
    unsigned __int64 pad18;
    unsigned char lock[0x20];
};

struct MemoryHeap
{
    void** vtable;
};

namespace Scaleform
{
    class Waitable
    {
    public:
        virtual ~Waitable();

    private:
        unsigned __int64 refCountBase; // src: PDB 1.10.155 (RefCountBase<Waitable,2>)
        HandlerArray* handlers; // src: PDB 1.10.155
    };
}

// src: PC_PDB_2019 0x14203b790
Scaleform::Waitable::~Waitable()
{
    HandlerArray* handlersToRelease = handlers;
    *(const void**)this = DAT_142eae518;
    if (handlersToRelease && _InterlockedDecrement(&handlersToRelease->refCount) == 0)
    {
        if ((unsigned __int64)handlersToRelease > 0)
        {
            FUN_14211e360(&handlersToRelease->lock);
            if (handlersToRelease->handlers)
            {
                MemoryHeap* heap = (MemoryHeap*)DAT_146577eb0;
                ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease->handlers);
            }
            MemoryHeap* heap = (MemoryHeap*)DAT_146577eb0;
            ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease);
        }
    }
    FUN_14210ead0(this);
}
}   // namespace f4m_14203b790

// @f4 0x14203bbd0
namespace f4m_14203bbd0 {
struct Object;

struct Object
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14203bbd0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bbd0

// @f4 0x14203bc10
namespace f4m_14203bc10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54d40[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14203bc10(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54d40;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203bc10

// @f4 0x14203bc40
namespace f4m_14203bc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54d40[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14203bc40(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54d40;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203bc40

// @f4 0x14203bc70
namespace f4m_14203bc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae530[];
extern unsigned char DAT_142eae548[];
void* FUN_14203b790(void*);
void* FUN_14203ee80(void*);
void* FUN_14203f030(void*, int);

void* FUN_14203bc70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae530;
    apArg1->m18 = DAT_142eae548;
    FUN_14203f030(&apArg1->m50, apArg2);
    FUN_14203ee80(&apArg1->m28);
    apArg1->m18 = DAT_142c54d40;
    FUN_14203b790(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bc70

// @f4 0x14203bce0
namespace f4m_14203bce0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14211e360(void*, int);

void* FUN_14203bce0(Object* apArg1, int apArg2)
{
    FUN_14211e360(&apArg1->m20, apArg2);
    if (apArg1->m8 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bce0

// @f4 0x14203bd40
namespace f4m_14203bd40 {
void FUN_140003110(void*);
void FUN_14210ead0(void*, int);

void* FUN_14203bd40(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bd40

// @f4 0x14203bd70
namespace f4m_14203bd70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae570[];
extern unsigned char DAT_142eae588[];
void FUN_14203b790(void*);
void FUN_14203ee80(void*);
void FUN_14203f030(void*, int);

void* FUN_14203bd70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae570;
    apArg1->m18 = DAT_142eae588;
    FUN_14203f030(&apArg1->m50, apArg2);
    FUN_14203ee80(&apArg1->m28);
    apArg1->m18 = DAT_142c54d40;
    FUN_14203b790(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bd70

// @f4 0x14203bde0
namespace f4m_14203bde0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
void FUN_14203b790(void*);
void FUN_14203dd20(void*, void (*)(), void*);
void FUN_14203dfe0();

void* FUN_14203bde0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae5b0;
    apArg1->m18 = DAT_142eae5d8;
    FUN_14203dd20(apArg1->m20, FUN_14203dfe0, apArg1);
    apArg1->m18 = DAT_142c54d40;
    FUN_14203b790(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bde0

// @f4 0x14203be50
namespace f4m_14203be50 {
struct Object;

struct Object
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14203b790(void*, int);

void* FUN_14203be50(void* apArg1, int apArg2)
{
    FUN_14203b790(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203be50
