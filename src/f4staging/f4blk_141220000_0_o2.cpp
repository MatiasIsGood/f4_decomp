// src/f4staging/f4blk_141220000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1412202b0
namespace f4m_1412202b0 {
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_1411f2280(void*);

struct Ref
{
    virtual void Release(int);
    long m8;
};

struct Object
{
    Ref* m0;
};

void* FUN_1412202b0(Object* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1a0, 0, 0);
    Ref* req = (Ref*)mem;
    if (mem != 0)
    {
        req = (Ref*)FUN_1411f2280(mem);
    }
    Ref* old = apArg1->m0;
    if (req != old)
    {
        if (req != 0)
        {
            _InterlockedIncrement(&req->m8);
        }
        apArg1->m0 = req;
        if (old != 0)
        {
            if (_InterlockedDecrement(&old->m8) == 0)
            {
                old->Release(1);
            }
            return apArg1->m0;
        }
        return req;
    }
    return old;
}
}   // namespace f4m_1412202b0

// @f4 0x141220340
namespace f4m_141220340 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142d7a338[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, unsigned int, bool) throw();
void FUN_1411ed6e0(void*) throw();

static inline void* AllocMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct CombatPathingRequest {
    virtual ~CombatPathingRequest() {}
    long refCount;
};

struct CombatPathingRequestStandard : CombatPathingRequest {
};

struct SmartPtr {
    CombatPathingRequest* ptr;

    SmartPtr& operator=(CombatPathingRequest* rhs)
    {
        CombatPathingRequest* old = ptr;
        if (rhs != old)
        {
            if (rhs)
            {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct CombatPathRequest {
    SmartPtr spRequest;

    CombatPathingRequestStandard* FUN_141220340();
};

CombatPathingRequestStandard* CombatPathRequest::FUN_141220340()
{
    CombatPathingRequestStandard* req = (CombatPathingRequestStandard*)AllocMemory(0x168);
    if (req)
    {
        FUN_1411ed6e0(req);
        ((void**)req)[0] = DAT_142d7a338;
    }
    else
    {
        req = nullptr;
    }
    spRequest = req;
    return (CombatPathingRequestStandard*)spRequest.ptr;
}
}   // namespace f4m_141220340

// @f4 0x141220400
namespace f4m_141220400 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Reference-counted object; the last reference deletes it.
struct NiRefObject
{
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    long refCount;  // 0x08
};

struct InnerObject;
struct OuterObject : NiRefObject
{
};

InnerObject* FUN_140792510(void* memory);
OuterObject* FUN_14120e210(void* memory, InnerObject* inner);

// Creates an inner object on the game heap.
inline InnerObject* CreateInner()
{
    void* memory = GameHeapAlloc(0x160);
    return memory ? FUN_140792510(memory) : 0;
}

// Smart pointer to an outer object.
struct OuterObjectPtr
{
    OuterObject* object;

    OuterObjectPtr& operator=(OuterObject* other)
    {
        OuterObject* old = object;
        if (other != old)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    OuterObject* FUN_141220400();
};

// Creates a new outer object around a new inner object, stores it here and returns it.
OuterObject* OuterObjectPtr::FUN_141220400()
{
    void* memory = GameHeapAlloc(0x170);
    *this = memory ? FUN_14120e210(memory, CreateInner()) : 0;
    return object;
}
}   // namespace f4m_141220400

// @f4 0x1412204f0
namespace f4m_1412204f0 {
struct Object;
struct Object3;

struct Object
{
    Object3* m0;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140793050(void*);
void* FUN_14120e210(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

static inline void* alloc_fly_action()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* request = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, 0);
    if (request != 0)
    {
        return FUN_140793050(request);
    }
    return request;
}

void* FUN_1412204f0(Object* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* adapter = FUN_141b0efd0(DAT_1438cc980, 0x170, 0, 0);
    void* result;
    if (adapter != 0)
    {
        result = FUN_14120e210(adapter, alloc_fly_action());
    }
    else
    {
        result = adapter;
    }
    Object3* oldPtr = apArg1->m0;
    if (result != oldPtr)
    {
        if (result != 0)
        {
            _InterlockedIncrement((long*)&((Object3*)result)->m8);
        }
        apArg1->m0 = (Object3*)result;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement((long*)&oldPtr->m8) == 0)
            {
                oldPtr->vf0(1);
            }
            return apArg1->m0;
        }
        return result;
    }
    return oldPtr;
}
}   // namespace f4m_1412204f0

// @f4 0x1412205e0
namespace f4m_1412205e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

class Object_1412205e0
{
public:
    virtual ~Object_1412205e0();

    volatile long refCount;     // 0x08
};

struct Inner_1412205e0;

Inner_1412205e0* FUN_140793ca0(void* memory) throw();
Object_1412205e0* FUN_14120e210(void* memory, Inner_1412205e0* inner) throw();

inline Inner_1412205e0* NewInner_1412205e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* innerMemory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x188, 0, false);
    return innerMemory ? FUN_140793ca0(innerMemory) : 0;
}

Object_1412205e0* FUN_1412205e0(Object_1412205e0** slot)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x170, 0, false);
    Object_1412205e0* object = memory ? FUN_14120e210(memory, NewInner_1412205e0()) : 0;
    Object_1412205e0* old = *slot;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *slot;
}
}   // namespace f4m_1412205e0

// @f4 0x1412207c0
namespace f4m_1412207c0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

static inline void* Allocate_1412207c0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class Payload_1412207c0;

class Node_1412207c0
{
public:
    virtual void* Delete(uint32_t flags);   // 0x00
    volatile long refCount;                 // 0x08
};

Payload_1412207c0* FUN_140795a60(void* memory) throw();
Node_1412207c0* FUN_14120e210(void* memory, Payload_1412207c0* payload) throw();

static inline Node_1412207c0* Create_1412207c0(void* memory)
{
    void* payloadMemory = Allocate_1412207c0(0x168);
    Payload_1412207c0* payload = payloadMemory ? FUN_140795a60(payloadMemory) : 0;
    return FUN_14120e210(memory, payload);
}

Node_1412207c0* FUN_1412207c0(Node_1412207c0** slot)
{
    void* memory = Allocate_1412207c0(0x170);
    Node_1412207c0* node = memory ? Create_1412207c0(memory) : 0;
    Node_1412207c0* old = *slot;
    if (node != old)
    {
        if (node)
            _InterlockedIncrement(&node->refCount);
        *slot = node;
        if (!old)
            return node;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
        return *slot;
    }
    return old;
}
}   // namespace f4m_1412207c0

// @f4 0x1412208b0
namespace f4m_1412208b0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _1412208b0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _1412208b0_Ref* __fastcall FUN_14120db90(void* mem, void* a, void* b);

struct _1412208b0_Ptr {
    _1412208b0_Ref* p;
    void operator=(_1412208b0_Ref* rhs) {
        _1412208b0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _1412208b0_Obj {
    _1412208b0_Ptr ptr;
    uint8_t pad8[0x68];
    uint8_t end40[8];

    // src: reasoned name
    _1412208b0_Ref* __fastcall InitPtr();
};

_1412208b0_Ref* __fastcall _1412208b0_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1e8, 0, false);
    _1412208b0_Ref* res = mem ? FUN_14120db90(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_1412208b0

// @f4 0x141220940
namespace f4m_141220940 {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m8; // +0x8
};

void FUN_1412208b0(void*);

void FUN_141220940(Object* apArg1)
{
    FUN_1412208b0(&apArg1->m8);
}
}   // namespace f4m_141220940

// @f4 0x141220950
namespace f4m_141220950 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_141220400(void*);

void FUN_141220950(Object* apArg1)
{
    FUN_141220400(&apArg1->m110);
}
}   // namespace f4m_141220950

// @f4 0x141220960
namespace f4m_141220960 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220400(void*);

void FUN_141220960(Object* apArg1)
{
    FUN_141220400(&apArg1->md0);
}
}   // namespace f4m_141220960

// @f4 0x141220970
namespace f4m_141220970 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void FUN_141220400(void*);

void FUN_141220970(Object* apArg1)
{
    FUN_141220400(&apArg1->m108);
}
}   // namespace f4m_141220970

// @f4 0x141220980
namespace f4m_141220980 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412204f0(void*);

void FUN_141220980(Object* apArg1)
{
    FUN_1412204f0(&apArg1->md0);
}
}   // namespace f4m_141220980

// @f4 0x141220990
namespace f4m_141220990 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412205e0(void*);

void FUN_141220990(Object* apArg1)
{
    FUN_1412205e0(&apArg1->md0);
}
}   // namespace f4m_141220990

// @f4 0x1412209a0
namespace f4m_1412209a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412206d0(void*);

void FUN_1412209a0(Object* apArg1)
{
    FUN_1412206d0(&apArg1->md0);
}
}   // namespace f4m_1412209a0

// @f4 0x1412209b0
namespace f4m_1412209b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412202b0(void*);

void FUN_1412209b0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->md0);
}
}   // namespace f4m_1412209b0

// @f4 0x1412209c0
namespace f4m_1412209c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void FUN_1412202b0(void*);

void FUN_1412209c0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m120);
}
}   // namespace f4m_1412209c0

// @f4 0x1412209d0
namespace f4m_1412209d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412207c0(void*);

void FUN_1412209d0(Object* apArg1)
{
    FUN_1412207c0(&apArg1->md0);
}
}   // namespace f4m_1412209d0

// @f4 0x1412209e0
namespace f4m_1412209e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220340(void*);

void FUN_1412209e0(Object* apArg1)
{
    FUN_141220340(&apArg1->md0);
}
}   // namespace f4m_1412209e0

// @f4 0x1412209f0
namespace f4m_1412209f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_141220340(void*);

void FUN_1412209f0(Object* apArg1)
{
    FUN_141220340(&apArg1->m110);
}
}   // namespace f4m_1412209f0

// @f4 0x141220a00
namespace f4m_141220a00 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220340(void*);

void FUN_141220a00(Object* apArg1)
{
    FUN_141220340(&apArg1->md0);
}
}   // namespace f4m_141220a00

// @f4 0x141220a10
namespace f4m_141220a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void FUN_141220340(void*);

void FUN_141220a10(Object* apArg1)
{
    FUN_141220340(&apArg1->m108);
}
}   // namespace f4m_141220a10

// @f4 0x141220a20
namespace f4m_141220a20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220340(void*);

void FUN_141220a20(Object* apArg1)
{
    FUN_141220340(&apArg1->md0);
}
}   // namespace f4m_141220a20

// @f4 0x141220a30
namespace f4m_141220a30 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1412202b0(void*);

void FUN_141220a30(Object* apArg1)
{
    FUN_1412202b0(&apArg1->md0);
}
}   // namespace f4m_141220a30

// @f4 0x141220a40
namespace f4m_141220a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void FUN_1412202b0(void*);

void FUN_141220a40(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m120);
}
}   // namespace f4m_141220a40

// @f4 0x141220a50
namespace f4m_141220a50 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void FUN_1412208b0(void*);

void FUN_141220a50(Object* apArg1)
{
    FUN_1412208b0(&apArg1->me0);
}
}   // namespace f4m_141220a50

// @f4 0x141220a60
namespace f4m_141220a60 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_141220400(void*);

void FUN_141220a60(Object* apArg1)
{
    FUN_141220400(&apArg1->md8);
}
}   // namespace f4m_141220a60

// @f4 0x141220a70
namespace f4m_141220a70 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141220400(void*);

void FUN_141220a70(Object* apArg1)
{
    FUN_141220400(&apArg1->m98);
}
}   // namespace f4m_141220a70

// @f4 0x141220a80
namespace f4m_141220a80 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220400(void*);

void FUN_141220a80(Object* apArg1)
{
    FUN_141220400(&apArg1->md0);
}
}   // namespace f4m_141220a80

// @f4 0x141220a90
namespace f4m_141220a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412204f0(void*);

void FUN_141220a90(Object* apArg1)
{
    FUN_1412204f0(&apArg1->m98);
}
}   // namespace f4m_141220a90

// @f4 0x141220aa0
namespace f4m_141220aa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412205e0(void*);

void FUN_141220aa0(Object* apArg1)
{
    FUN_1412205e0(&apArg1->m98);
}
}   // namespace f4m_141220aa0

// @f4 0x141220ab0
namespace f4m_141220ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412206d0(void*);

void FUN_141220ab0(Object* apArg1)
{
    FUN_1412206d0(&apArg1->m98);
}
}   // namespace f4m_141220ab0

// @f4 0x141220ac0
namespace f4m_141220ac0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412202b0(void*);

void FUN_141220ac0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m98);
}
}   // namespace f4m_141220ac0

// @f4 0x141220ad0
namespace f4m_141220ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void FUN_1412202b0(void*);

void FUN_141220ad0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->me8);
}
}   // namespace f4m_141220ad0

// @f4 0x141220ae0
namespace f4m_141220ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412207c0(void*);

void FUN_141220ae0(Object* apArg1)
{
    FUN_1412207c0(&apArg1->m98);
}
}   // namespace f4m_141220ae0

// @f4 0x141220af0
namespace f4m_141220af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141220340(void*);

void FUN_141220af0(Object* apArg1)
{
    FUN_141220340(&apArg1->m98);
}
}   // namespace f4m_141220af0

// @f4 0x141220b00
namespace f4m_141220b00 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_141220340(void*);

void FUN_141220b00(Object* apArg1)
{
    FUN_141220340(&apArg1->md8);
}
}   // namespace f4m_141220b00

// @f4 0x141220b10
namespace f4m_141220b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141220340(void*);

void FUN_141220b10(Object* apArg1)
{
    FUN_141220340(&apArg1->m98);
}
}   // namespace f4m_141220b10

// @f4 0x141220b20
namespace f4m_141220b20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141220340(void*);

void FUN_141220b20(Object* apArg1)
{
    FUN_141220340(&apArg1->md0);
}
}   // namespace f4m_141220b20

// @f4 0x141220b30
namespace f4m_141220b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141220340(void*);

void FUN_141220b30(Object* apArg1)
{
    FUN_141220340(&apArg1->m98);
}
}   // namespace f4m_141220b30

// @f4 0x141220b40
namespace f4m_141220b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1412202b0(void*);

void FUN_141220b40(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m98);
}
}   // namespace f4m_141220b40

// @f4 0x141220b50
namespace f4m_141220b50 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void FUN_1412202b0(void*);

void FUN_141220b50(Object* apArg1)
{
    FUN_1412202b0(&apArg1->me8);
}
}   // namespace f4m_141220b50

// @f4 0x141220b60
namespace f4m_141220b60 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void FUN_1412208b0(void*);

void FUN_141220b60(Object* apArg1)
{
    FUN_1412208b0(&apArg1->mc0);
}
}   // namespace f4m_141220b60

// @f4 0x141220b70
namespace f4m_141220b70 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_141220400(void*);

void FUN_141220b70(Object* apArg1)
{
    FUN_141220400(&apArg1->mb8);
}
}   // namespace f4m_141220b70

// @f4 0x141220b80
namespace f4m_141220b80 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220400(void*);

void FUN_141220b80(Object* apArg1)
{
    FUN_141220400(&apArg1->m78);
}
}   // namespace f4m_141220b80

// @f4 0x141220b90
namespace f4m_141220b90 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void FUN_141220400(void*);

void FUN_141220b90(Object* apArg1)
{
    FUN_141220400(&apArg1->mb0);
}
}   // namespace f4m_141220b90

// @f4 0x141220ba0
namespace f4m_141220ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412204f0(void*);

void FUN_141220ba0(Object* apArg1)
{
    FUN_1412204f0(&apArg1->m78);
}
}   // namespace f4m_141220ba0

// @f4 0x141220bb0
namespace f4m_141220bb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412205e0(void*);

void FUN_141220bb0(Object* apArg1)
{
    FUN_1412205e0(&apArg1->m78);
}
}   // namespace f4m_141220bb0

// @f4 0x141220bc0
namespace f4m_141220bc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412206d0(void*);

void FUN_141220bc0(Object* apArg1)
{
    FUN_1412206d0(&apArg1->m78);
}
}   // namespace f4m_141220bc0

// @f4 0x141220bd0
namespace f4m_141220bd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412202b0(void*);

void FUN_141220bd0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m78);
}
}   // namespace f4m_141220bd0

// @f4 0x141220be0
namespace f4m_141220be0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_1412202b0(void*);

void FUN_141220be0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->mc8);
}
}   // namespace f4m_141220be0

// @f4 0x141220bf0
namespace f4m_141220bf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412207c0(void*);

void FUN_141220bf0(Object* apArg1)
{
    FUN_1412207c0(&apArg1->m78);
}
}   // namespace f4m_141220bf0

// @f4 0x141220c00
namespace f4m_141220c00 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220340(void*);

void FUN_141220c00(Object* apArg1)
{
    FUN_141220340(&apArg1->m78);
}
}   // namespace f4m_141220c00

// @f4 0x141220c10
namespace f4m_141220c10 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_141220340(void*);

void FUN_141220c10(Object* apArg1)
{
    FUN_141220340(&apArg1->mb8);
}
}   // namespace f4m_141220c10

// @f4 0x141220c20
namespace f4m_141220c20 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220340(void*);

void FUN_141220c20(Object* apArg1)
{
    FUN_141220340(&apArg1->m78);
}
}   // namespace f4m_141220c20

// @f4 0x141220c30
namespace f4m_141220c30 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void FUN_141220340(void*);

void FUN_141220c30(Object* apArg1)
{
    FUN_141220340(&apArg1->mb0);
}
}   // namespace f4m_141220c30

// @f4 0x141220c40
namespace f4m_141220c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220340(void*);

void FUN_141220c40(Object* apArg1)
{
    FUN_141220340(&apArg1->m78);
}
}   // namespace f4m_141220c40

// @f4 0x141220c50
namespace f4m_141220c50 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1412202b0(void*);

void FUN_141220c50(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m78);
}
}   // namespace f4m_141220c50

// @f4 0x141220c60
namespace f4m_141220c60 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_1412202b0(void*);

void FUN_141220c60(Object* apArg1)
{
    FUN_1412202b0(&apArg1->mc8);
}
}   // namespace f4m_141220c60

// @f4 0x141220c70
namespace f4m_141220c70 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};

void FUN_1412208b0(void*);

void FUN_141220c70(Object* apArg1)
{
    FUN_1412208b0(&apArg1->m88);
}
}   // namespace f4m_141220c70

// @f4 0x141220c80
namespace f4m_141220c80 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_141220400(void*);

void FUN_141220c80(Object* apArg1)
{
    FUN_141220400(&apArg1->m80);
}
}   // namespace f4m_141220c80

// @f4 0x141220c90
namespace f4m_141220c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141220400(void*);

void FUN_141220c90(Object* apArg1)
{
    FUN_141220400(&apArg1->m40);
}
}   // namespace f4m_141220c90

// @f4 0x141220ca0
namespace f4m_141220ca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220400(void*);

void FUN_141220ca0(Object* apArg1)
{
    FUN_141220400(&apArg1->m78);
}
}   // namespace f4m_141220ca0

// @f4 0x141220cb0
namespace f4m_141220cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412204f0(void*);

void FUN_141220cb0(Object* apArg1)
{
    FUN_1412204f0(&apArg1->m40);
}
}   // namespace f4m_141220cb0

// @f4 0x141220cc0
namespace f4m_141220cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412205e0(void*);

void FUN_141220cc0(Object* apArg1)
{
    FUN_1412205e0(&apArg1->m40);
}
}   // namespace f4m_141220cc0

// @f4 0x141220cd0
namespace f4m_141220cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412206d0(void*);

void FUN_141220cd0(Object* apArg1)
{
    FUN_1412206d0(&apArg1->m40);
}
}   // namespace f4m_141220cd0

// @f4 0x141220ce0
namespace f4m_141220ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412202b0(void*);

void FUN_141220ce0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m40);
}
}   // namespace f4m_141220ce0

// @f4 0x141220cf0
namespace f4m_141220cf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_1412202b0(void*);

void FUN_141220cf0(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m90);
}
}   // namespace f4m_141220cf0

// @f4 0x141220d00
namespace f4m_141220d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412207c0(void*);

void FUN_141220d00(Object* apArg1)
{
    FUN_1412207c0(&apArg1->m40);
}
}   // namespace f4m_141220d00

// @f4 0x141220d10
namespace f4m_141220d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141220340(void*);

void FUN_141220d10(Object* apArg1)
{
    FUN_141220340(&apArg1->m40);
}
}   // namespace f4m_141220d10

// @f4 0x141220d20
namespace f4m_141220d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_141220340(void*);

void FUN_141220d20(Object* apArg1)
{
    FUN_141220340(&apArg1->m80);
}
}   // namespace f4m_141220d20

// @f4 0x141220d30
namespace f4m_141220d30 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141220340(void*);

void FUN_141220d30(Object* apArg1)
{
    FUN_141220340(&apArg1->m40);
}
}   // namespace f4m_141220d30

// @f4 0x141220d40
namespace f4m_141220d40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141220340(void*);

void FUN_141220d40(Object* apArg1)
{
    FUN_141220340(&apArg1->m78);
}
}   // namespace f4m_141220d40

// @f4 0x141220d50
namespace f4m_141220d50 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141220340(void*);

void FUN_141220d50(Object* apArg1)
{
    FUN_141220340(&apArg1->m40);
}
}   // namespace f4m_141220d50

// @f4 0x141220d60
namespace f4m_141220d60 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1412202b0(void*);

void FUN_141220d60(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m40);
}
}   // namespace f4m_141220d60

// @f4 0x141220d70
namespace f4m_141220d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_1412202b0(void*);

void FUN_141220d70(Object* apArg1)
{
    FUN_1412202b0(&apArg1->m90);
}
}   // namespace f4m_141220d70

// @f4 0x141220d80
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_141220d80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_141220d80(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_141220d80
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x141220da0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220da0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220da0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220da0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220dc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220dc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220dc0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220dc0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220de0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220de0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220de0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220de0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e00
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220e00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220e00(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220e00
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220e20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220e20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220e20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220e40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220e40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220e40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220e60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220e60(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220e60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220e80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220e80(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220e80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ea0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220ea0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220ea0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220ea0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ec0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220ec0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220ec0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220ec0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ee0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220ee0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220ee0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220ee0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f00
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220f00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220f00(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220f00
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220f20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220f20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220f20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220f40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220f40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220f40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220f60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220f60(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220f60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220f80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220f80(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220f80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fa0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220fa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220fa0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220fa0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220fc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220fc0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220fc0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fe0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141220fe0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141220fe0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141220fe0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
