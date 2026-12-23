// src/f4staging/f4blk_141210000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14121d000
namespace f4m_14121d000 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d000(char* rcx)
{
    return FUN_14121c070(rcx + 120, rcx);
}
}   // namespace f4m_14121d000

// @f4 0x14121d010
namespace f4m_14121d010 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d010(char* rcx)
{
    return FUN_14121c070(rcx + 200, rcx);
}
}   // namespace f4m_14121d010

// @f4 0x14121d020
namespace f4m_14121d020 {
// src: reasoned name

void* FUN_14121c9d0(void*, void*);

void* FUN_14121d020(char* rcx)
{
    return FUN_14121c9d0(rcx + 120, rcx);
}
}   // namespace f4m_14121d020

// @f4 0x14121d030
namespace f4m_14121d030 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_14121d030(char* rcx)
{
    return FUN_1411dc9d0(rcx + 120, rcx);
}
}   // namespace f4m_14121d030

// @f4 0x14121d040
namespace f4m_14121d040 {
// src: reasoned name

void* FUN_14121c1e0(void*, void*);

void* FUN_14121d040(char* rcx)
{
    return FUN_14121c1e0(rcx + 184, rcx);
}
}   // namespace f4m_14121d040

// @f4 0x14121d050
namespace f4m_14121d050 {
// src: reasoned name

void* FUN_14121c1e0(void*, void*);

void* FUN_14121d050(char* rcx)
{
    return FUN_14121c1e0(rcx + 120, rcx);
}
}   // namespace f4m_14121d050

// @f4 0x14121d060
namespace f4m_14121d060 {
// src: reasoned name

void* FUN_14121c1e0(void*, void*);

void* FUN_14121d060(char* rcx)
{
    return FUN_14121c1e0(rcx + 176, rcx);
}
}   // namespace f4m_14121d060

// @f4 0x14121d070
namespace f4m_14121d070 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_14121d070(char* rcx)
{
    return FUN_1411dc9d0(rcx + 120, rcx);
}
}   // namespace f4m_14121d070

// @f4 0x14121d080
namespace f4m_14121d080 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d080(char* rcx)
{
    return FUN_14121c070(rcx + 120, rcx);
}
}   // namespace f4m_14121d080

// @f4 0x14121d090
namespace f4m_14121d090 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d090(char* rcx)
{
    return FUN_14121c070(rcx + 200, rcx);
}
}   // namespace f4m_14121d090

// @f4 0x14121d0a0
namespace f4m_14121d0a0 {
// src: reasoned name

void* FUN_14121bf00(void*, void*);

void* FUN_14121d0a0(char* rcx)
{
    return FUN_14121bf00(rcx + 136, rcx);
}
}   // namespace f4m_14121d0a0

// @f4 0x14121d0b0
namespace f4m_14121d0b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_14121d0b0();
};

void FUN_14121c350(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_14121d0b0()
{
    FUN_14121c350(&member, this);
}
}   // namespace f4m_14121d0b0

// @f4 0x14121d0c0
namespace f4m_14121d0c0 {
// src: reasoned name

void* FUN_14121c350(void*, void*);

void* FUN_14121d0c0(char* rcx)
{
    return FUN_14121c350(rcx + 64, rcx);
}
}   // namespace f4m_14121d0c0

// @f4 0x14121d0d0
namespace f4m_14121d0d0 {
// src: reasoned name

void* FUN_14121c350(void*, void*);

void* FUN_14121d0d0(char* rcx)
{
    return FUN_14121c350(rcx + 120, rcx);
}
}   // namespace f4m_14121d0d0

// @f4 0x14121d0e0
namespace f4m_14121d0e0 {
// src: reasoned name

void* FUN_14121c4f0(void*, void*);

void* FUN_14121d0e0(char* rcx)
{
    return FUN_14121c4f0(rcx + 64, rcx);
}
}   // namespace f4m_14121d0e0

// @f4 0x14121d0f0
namespace f4m_14121d0f0 {
// src: reasoned name

void* FUN_14121c690(void*, void*);

void* FUN_14121d0f0(char* rcx)
{
    return FUN_14121c690(rcx + 64, rcx);
}
}   // namespace f4m_14121d0f0

// @f4 0x14121d100
namespace f4m_14121d100 {
// src: reasoned name

void* FUN_14121c830(void*, void*);

void* FUN_14121d100(char* rcx)
{
    return FUN_14121c830(rcx + 64, rcx);
}
}   // namespace f4m_14121d100

// @f4 0x14121d110
namespace f4m_14121d110 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d110(char* rcx)
{
    return FUN_14121c070(rcx + 64, rcx);
}
}   // namespace f4m_14121d110

// @f4 0x14121d120
namespace f4m_14121d120 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d120(char* rcx)
{
    return FUN_14121c070(rcx + 144, rcx);
}
}   // namespace f4m_14121d120

// @f4 0x14121d130
namespace f4m_14121d130 {
// src: reasoned name

void* FUN_14121c9d0(void*, void*);

void* FUN_14121d130(char* rcx)
{
    return FUN_14121c9d0(rcx + 64, rcx);
}
}   // namespace f4m_14121d130

// @f4 0x14121d140
namespace f4m_14121d140 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_14121d140(char* rcx)
{
    return FUN_1411dc9d0(rcx + 64, rcx);
}
}   // namespace f4m_14121d140

// @f4 0x14121d150
namespace f4m_14121d150 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_14121d150();
};

void FUN_14121c1e0(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_14121d150()
{
    FUN_14121c1e0(&member, this);
}
}   // namespace f4m_14121d150

// @f4 0x14121d160
namespace f4m_14121d160 {
// src: reasoned name

void* FUN_14121c1e0(void*, void*);

void* FUN_14121d160(char* rcx)
{
    return FUN_14121c1e0(rcx + 64, rcx);
}
}   // namespace f4m_14121d160

// @f4 0x14121d170
namespace f4m_14121d170 {
// src: reasoned name

void* FUN_14121c1e0(void*, void*);

void* FUN_14121d170(char* rcx)
{
    return FUN_14121c1e0(rcx + 120, rcx);
}
}   // namespace f4m_14121d170

// @f4 0x14121d180
namespace f4m_14121d180 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_14121d180(char* rcx)
{
    return FUN_1411dc9d0(rcx + 64, rcx);
}
}   // namespace f4m_14121d180

// @f4 0x14121d190
namespace f4m_14121d190 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d190(char* rcx)
{
    return FUN_14121c070(rcx + 64, rcx);
}
}   // namespace f4m_14121d190

// @f4 0x14121d1a0
namespace f4m_14121d1a0 {
// src: reasoned name

void* FUN_14121c070(void*, void*);

void* FUN_14121d1a0(char* rcx)
{
    return FUN_14121c070(rcx + 144, rcx);
}
}   // namespace f4m_14121d1a0

// @f4 0x14121d1b0
namespace f4m_14121d1b0 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTuple3UintFloatNiPoint3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14121d1b0

// @f4 0x14121d1e0
namespace f4m_14121d1e0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

struct BSPathingSolution
{
    volatile long refCount;
};

extern "C" void FUN_14249c4f0(BSPathingSolution* obj);
extern "C" void FUN_141b0f450(void* manager, int* initState);
extern "C" void FUN_141b0f2e0(void* manager, void* ptr, bool free);

class CombatPathingSolution
{
public:
    BSPathingSolution* spPath;
    float fPosition;

    void Clear();
};

// src: PC_PDB_2019 0x14121d1e0
void CombatPathingSolution::Clear()
{
    BSPathingSolution* path = spPath;
    int zero = 0;
    CombatPathingSolution* self = this;
    if (path)
    {
        spPath = nullptr;
        if (_InterlockedDecrement(&path->refCount) == 0)
        {
            FUN_14249c4f0(path);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, path, false);
            *reinterpret_cast<int*>(&self->fPosition) = zero;
        }
    }
    *reinterpret_cast<int*>(&self->fPosition) = zero;
}
}   // namespace f4m_14121d1e0

// @f4 0x14121d260
namespace f4m_14121d260 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_14120dc00(void* mem);
}

struct _14121d260_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14121d260_Ref* other);
    long refCount;
};

struct _14121d260_Ptr {
    _14121d260_Ref* ptr;
    _14121d260_Ref* Assign(_14121d260_Ref* rhs) {
        _14121d260_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1e8, attaches it, and updates the pointer.
// src: reasoned name
_14121d260_Ref* AttachNewChild_14121d260(_14121d260_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1e8, 0, false);
    _14121d260_Ref* obj = mem ? (_14121d260_Ref*)FUN_14120dc00(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14121d260

// @f4 0x14121d320
namespace f4m_14121d320 {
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

class CombatPathingRequest;

void FUN_1411ed6e0(CombatPathingRequest* request) throw();

// A combat pathing request (reference counted); slot 2 copies its settings into another request.  src: RTTI
class __declspec(novtable) CombatPathingRequest
{
public:
    CombatPathingRequest() { FUN_1411ed6e0(this); }

    virtual void DeleteThis(uint32_t flags);
    virtual void Function01();
    virtual void CopyTo(CombatPathingRequest* other);

    long refCount;  // 0x08
    uint8_t pad0c[0x168 - 0x0c];
};

// Counted pointer to a pathing request.
struct RequestPointer
{
    RequestPointer() : request(0) {}

    CombatPathingRequest* request;

    RequestPointer& operator=(CombatPathingRequest* newRequest)
    {
        CombatPathingRequest* old = request;
        if (newRequest != old)
        {
            if (newRequest)
                _InterlockedIncrement(&newRequest->refCount);
            request = newRequest;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    CombatPathingRequest* FUN_14121d320();
};

// Request that adapts another pathing request.  src: RTTI
class CombatPathingRequestAdapter : public CombatPathingRequest
{
public:

    virtual void DeleteThis(uint32_t flags);

    RequestPointer adapted;  // 0x168
};

// Replaces the request with an adapter carrying a copy of its settings; returns the new request.
CombatPathingRequest* RequestPointer::FUN_14121d320()
{
    void* memory = GameHeapAlloc(sizeof(CombatPathingRequestAdapter));
    CombatPathingRequestAdapter* adapter = memory ? new (memory) CombatPathingRequestAdapter() : 0;
    request->CopyTo(adapter);
    *this = adapter;
    return request;
}
}   // namespace f4m_14121d320

// @f4 0x14121d3f0
namespace f4m_14121d3f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_1411f2280(void* mem);
}

struct _14121d3f0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14121d3f0_Ref* other);
    long refCount;
};

struct _14121d3f0_Ptr {
    _14121d3f0_Ref* ptr;
    _14121d3f0_Ref* Assign(_14121d3f0_Ref* rhs) {
        _14121d3f0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1a0, attaches it, and updates the pointer.
// src: reasoned name
_14121d3f0_Ref* AttachNewChild_14121d3f0(_14121d3f0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1a0, 0, false);
    _14121d3f0_Ref* obj = mem ? (_14121d3f0_Ref*)FUN_1411f2280(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14121d3f0

// @f4 0x14121d4b0
namespace f4m_14121d4b0 {
// Memory manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];
// Memory-manager shutdown state.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
// Prepares the memory manager for an allocation.  src: reasoned name
extern "C" void FUN_141b0f450(void* heap, void* state);
// Base constructor of the pathing request.  src: reasoned name
extern "C" void FUN_1411ed6e0(void* obj);
// Vtable installed by the derived pathing request.  src: RTTI (class key)
extern "C" char DAT_142d7a338[];

// Pathing request object: refcounted at +8.  src: reasoned name
struct PathRequest {
    void** vtable;          // +0
    volatile long refs;     // +8
    char pad00c[0x160];
};

// Virtual table of the pathing request.  src: reasoned name
struct PathVtbl {
    void (*destroy)(PathRequest* self, int flags);      // +0
    void* pad008;
    void (*notify)(PathRequest* self, PathRequest* other);   // +0x10
};

// Creates a standard pathing request and installs it in the slot.  src: reasoned name
PathRequest* FUN_14121d4b0(PathRequest** slot)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    PathRequest* obj = (PathRequest*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x168, 0, false);
    if (obj) {
        FUN_1411ed6e0(obj);
        obj->vtable = (void**)DAT_142d7a338;
    } else {
        obj = 0;
    }

    PathRequest* old = *slot;
    ((PathVtbl*)old->vtable)->notify(old, obj);

    PathRequest* current = *slot;
    if (obj != current) {
        if (obj)
            _InterlockedIncrement(&obj->refs);
        *slot = obj;
        if (current) {
            if (_InterlockedDecrement(&current->refs) == 0)
                ((PathVtbl*)current->vtable)->destroy(current, 1);
            return *slot;
        }
        return obj;
    }
    return current;
}
}   // namespace f4m_14121d4b0

// @f4 0x14121d570
namespace f4m_14121d570 {
uint64_t FUN_14121d260();
uint64_t FUN_1411fae30(uint64_t, uint64_t);

uint64_t FUN_14121d570()
{
    const uint64_t callResult1 = FUN_14121d260();
    FUN_1411fae30(callResult1 + 0x168, callResult1);
    return callResult1;
}
}   // namespace f4m_14121d570

// @f4 0x14121d5a0
namespace f4m_14121d5a0 {
char* FUN_14121d260(char*);
void FUN_1411fae30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14121d5a0(char* arg0)
{
    char* result1 = FUN_14121d260((arg0 + 0x118));
    FUN_1411fae30((result1 + 0x168), result1);
    return result1;
}
}   // namespace f4m_14121d5a0

// @f4 0x14121d5d0
namespace f4m_14121d5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14121d320(void*);

void FUN_14121d5d0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m110);
}
}   // namespace f4m_14121d5d0

// @f4 0x14121d5e0
namespace f4m_14121d5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d5e0(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d5e0

// @f4 0x14121d5f0
namespace f4m_14121d5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void FUN_14121d320(void*);

void FUN_14121d5f0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m108);
}
}   // namespace f4m_14121d5f0

// @f4 0x14121d600
namespace f4m_14121d600 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d600(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d600

// @f4 0x14121d610
namespace f4m_14121d610 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d610(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d610

// @f4 0x14121d620
namespace f4m_14121d620 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d620(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d620

// @f4 0x14121d630
namespace f4m_14121d630 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d3f0(void*);

void FUN_14121d630(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->md0);
}
}   // namespace f4m_14121d630

// @f4 0x14121d640
namespace f4m_14121d640 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void FUN_14121d3f0(void*);

void FUN_14121d640(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m120);
}
}   // namespace f4m_14121d640

// @f4 0x14121d650
namespace f4m_14121d650 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d650(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d650

// @f4 0x14121d660
namespace f4m_14121d660 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d4b0(void*);

void FUN_14121d660(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->md0);
}
}   // namespace f4m_14121d660

// @f4 0x14121d670
namespace f4m_14121d670 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14121d4b0(void*);

void FUN_14121d670(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m110);
}
}   // namespace f4m_14121d670

// @f4 0x14121d680
namespace f4m_14121d680 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d4b0(void*);

void FUN_14121d680(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->md0);
}
}   // namespace f4m_14121d680

// @f4 0x14121d690
namespace f4m_14121d690 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void FUN_14121d4b0(void*);

void FUN_14121d690(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m108);
}
}   // namespace f4m_14121d690

// @f4 0x14121d6a0
namespace f4m_14121d6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d4b0(void*);

void FUN_14121d6a0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->md0);
}
}   // namespace f4m_14121d6a0

// @f4 0x14121d6b0
namespace f4m_14121d6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d3f0(void*);

void FUN_14121d6b0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->md0);
}
}   // namespace f4m_14121d6b0

// @f4 0x14121d6c0
namespace f4m_14121d6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void FUN_14121d3f0(void*);

void FUN_14121d6c0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m120);
}
}   // namespace f4m_14121d6c0

// @f4 0x14121d6d0
namespace f4m_14121d6d0 {
char* FUN_14121d260(char*);
void FUN_1411fae30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14121d6d0(char* arg0)
{
    char* result1 = FUN_14121d260((arg0 + 0xE0));
    FUN_1411fae30((result1 + 0x168), result1);
    return result1;
}
}   // namespace f4m_14121d6d0

// @f4 0x14121d700
namespace f4m_14121d700 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14121d320(void*);

void FUN_14121d700(Object* apArg1)
{
    FUN_14121d320(&apArg1->md8);
}
}   // namespace f4m_14121d700

// @f4 0x14121d710
namespace f4m_14121d710 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d320(void*);

void FUN_14121d710(Object* apArg1)
{
    FUN_14121d320(&apArg1->m98);
}
}   // namespace f4m_14121d710

// @f4 0x14121d720
namespace f4m_14121d720 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d320(void*);

void FUN_14121d720(Object* apArg1)
{
    FUN_14121d320(&apArg1->md0);
}
}   // namespace f4m_14121d720

// @f4 0x14121d730
namespace f4m_14121d730 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d320(void*);

void FUN_14121d730(Object* apArg1)
{
    FUN_14121d320(&apArg1->m98);
}
}   // namespace f4m_14121d730

// @f4 0x14121d740
namespace f4m_14121d740 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d320(void*);

void FUN_14121d740(Object* apArg1)
{
    FUN_14121d320(&apArg1->m98);
}
}   // namespace f4m_14121d740

// @f4 0x14121d750
namespace f4m_14121d750 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d320(void*);

void FUN_14121d750(Object* apArg1)
{
    FUN_14121d320(&apArg1->m98);
}
}   // namespace f4m_14121d750

// @f4 0x14121d760
namespace f4m_14121d760 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d3f0(void*);

void FUN_14121d760(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m98);
}
}   // namespace f4m_14121d760

// @f4 0x14121d770
namespace f4m_14121d770 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void FUN_14121d3f0(void*);

void FUN_14121d770(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->me8);
}
}   // namespace f4m_14121d770

// @f4 0x14121d780
namespace f4m_14121d780 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d320(void*);

void FUN_14121d780(Object* apArg1)
{
    FUN_14121d320(&apArg1->m98);
}
}   // namespace f4m_14121d780

// @f4 0x14121d790
namespace f4m_14121d790 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d4b0(void*);

void FUN_14121d790(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m98);
}
}   // namespace f4m_14121d790

// @f4 0x14121d7a0
namespace f4m_14121d7a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14121d4b0(void*);

void FUN_14121d7a0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->md8);
}
}   // namespace f4m_14121d7a0

// @f4 0x14121d7b0
namespace f4m_14121d7b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d4b0(void*);

void FUN_14121d7b0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m98);
}
}   // namespace f4m_14121d7b0

// @f4 0x14121d7c0
namespace f4m_14121d7c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14121d4b0(void*);

void FUN_14121d7c0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->md0);
}
}   // namespace f4m_14121d7c0

// @f4 0x14121d7d0
namespace f4m_14121d7d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d4b0(void*);

void FUN_14121d7d0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m98);
}
}   // namespace f4m_14121d7d0

// @f4 0x14121d7e0
namespace f4m_14121d7e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14121d3f0(void*);

void FUN_14121d7e0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m98);
}
}   // namespace f4m_14121d7e0

// @f4 0x14121d7f0
namespace f4m_14121d7f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void FUN_14121d3f0(void*);

void FUN_14121d7f0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->me8);
}
}   // namespace f4m_14121d7f0

// @f4 0x14121d800
namespace f4m_14121d800 {
char* FUN_14121d260(char*);
void FUN_1411fae30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14121d800(char* arg0)
{
    char* result1 = FUN_14121d260((arg0 + 0xC0));
    FUN_1411fae30((result1 + 0x168), result1);
    return result1;
}
}   // namespace f4m_14121d800

// @f4 0x14121d830
namespace f4m_14121d830 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14121d320(void*);

void FUN_14121d830(Object* apArg1)
{
    FUN_14121d320(&apArg1->mb8);
}
}   // namespace f4m_14121d830

// @f4 0x14121d840
namespace f4m_14121d840 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d840(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d840

// @f4 0x14121d850
namespace f4m_14121d850 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void FUN_14121d320(void*);

void FUN_14121d850(Object* apArg1)
{
    FUN_14121d320(&apArg1->mb0);
}
}   // namespace f4m_14121d850

// @f4 0x14121d860
namespace f4m_14121d860 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d860(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d860

// @f4 0x14121d870
namespace f4m_14121d870 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d870(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d870

// @f4 0x14121d880
namespace f4m_14121d880 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d880(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d880

// @f4 0x14121d890
namespace f4m_14121d890 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d3f0(void*);

void FUN_14121d890(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m78);
}
}   // namespace f4m_14121d890

// @f4 0x14121d8a0
namespace f4m_14121d8a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_14121d3f0(void*);

void FUN_14121d8a0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->mc8);
}
}   // namespace f4m_14121d8a0

// @f4 0x14121d8b0
namespace f4m_14121d8b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d8b0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d8b0

// @f4 0x14121d8c0
namespace f4m_14121d8c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d4b0(void*);

void FUN_14121d8c0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m78);
}
}   // namespace f4m_14121d8c0

// @f4 0x14121d8d0
namespace f4m_14121d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14121d4b0(void*);

void FUN_14121d8d0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->mb8);
}
}   // namespace f4m_14121d8d0

// @f4 0x14121d8e0
namespace f4m_14121d8e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d4b0(void*);

void FUN_14121d8e0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m78);
}
}   // namespace f4m_14121d8e0

// @f4 0x14121d8f0
namespace f4m_14121d8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void FUN_14121d4b0(void*);

void FUN_14121d8f0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->mb0);
}
}   // namespace f4m_14121d8f0

// @f4 0x14121d900
namespace f4m_14121d900 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d4b0(void*);

void FUN_14121d900(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m78);
}
}   // namespace f4m_14121d900

// @f4 0x14121d910
namespace f4m_14121d910 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d3f0(void*);

void FUN_14121d910(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m78);
}
}   // namespace f4m_14121d910

// @f4 0x14121d920
namespace f4m_14121d920 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_14121d3f0(void*);

void FUN_14121d920(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->mc8);
}
}   // namespace f4m_14121d920

// @f4 0x14121d930
namespace f4m_14121d930 {
char* FUN_14121d260(char*);
void FUN_1411fae30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14121d930(char* arg0)
{
    char* result1 = FUN_14121d260((arg0 + 0x88));
    FUN_1411fae30((result1 + 0x168), result1);
    return result1;
}
}   // namespace f4m_14121d930

// @f4 0x14121d960
namespace f4m_14121d960 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14121d320(void*);

void FUN_14121d960(Object* apArg1)
{
    FUN_14121d320(&apArg1->m80);
}
}   // namespace f4m_14121d960

// @f4 0x14121d970
namespace f4m_14121d970 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d320(void*);

void FUN_14121d970(Object* apArg1)
{
    FUN_14121d320(&apArg1->m40);
}
}   // namespace f4m_14121d970

// @f4 0x14121d980
namespace f4m_14121d980 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d320(void*);

void FUN_14121d980(Object* apArg1)
{
    FUN_14121d320(&apArg1->m78);
}
}   // namespace f4m_14121d980

// @f4 0x14121d990
namespace f4m_14121d990 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d320(void*);

void FUN_14121d990(Object* apArg1)
{
    FUN_14121d320(&apArg1->m40);
}
}   // namespace f4m_14121d990

// @f4 0x14121d9a0
namespace f4m_14121d9a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d320(void*);

void FUN_14121d9a0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m40);
}
}   // namespace f4m_14121d9a0

// @f4 0x14121d9b0
namespace f4m_14121d9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d320(void*);

void FUN_14121d9b0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m40);
}
}   // namespace f4m_14121d9b0

// @f4 0x14121d9c0
namespace f4m_14121d9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d3f0(void*);

void FUN_14121d9c0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m40);
}
}   // namespace f4m_14121d9c0

// @f4 0x14121d9d0
namespace f4m_14121d9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_14121d3f0(void*);

void FUN_14121d9d0(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m90);
}
}   // namespace f4m_14121d9d0

// @f4 0x14121d9e0
namespace f4m_14121d9e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d320(void*);

void FUN_14121d9e0(Object* apArg1)
{
    FUN_14121d320(&apArg1->m40);
}
}   // namespace f4m_14121d9e0

// @f4 0x14121d9f0
namespace f4m_14121d9f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d4b0(void*);

void FUN_14121d9f0(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m40);
}
}   // namespace f4m_14121d9f0

// @f4 0x14121da00
namespace f4m_14121da00 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14121d4b0(void*);

void FUN_14121da00(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m80);
}
}   // namespace f4m_14121da00

// @f4 0x14121da10
namespace f4m_14121da10 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d4b0(void*);

void FUN_14121da10(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m40);
}
}   // namespace f4m_14121da10

// @f4 0x14121da20
namespace f4m_14121da20 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14121d4b0(void*);

void FUN_14121da20(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m78);
}
}   // namespace f4m_14121da20

// @f4 0x14121da30
namespace f4m_14121da30 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d4b0(void*);

void FUN_14121da30(Object* apArg1)
{
    FUN_14121d4b0(&apArg1->m40);
}
}   // namespace f4m_14121da30

// @f4 0x14121da40
namespace f4m_14121da40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14121d3f0(void*);

void FUN_14121da40(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m40);
}
}   // namespace f4m_14121da40

// @f4 0x14121da50
namespace f4m_14121da50 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_14121d3f0(void*);

void FUN_14121da50(Object* apArg1)
{
    FUN_14121d3f0(&apArg1->m90);
}
}   // namespace f4m_14121da50

// @f4 0x14121da60
namespace f4m_14121da60 {
void FUN_1411edc80(char*);
void FUN_1411fadb0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14121da60(char* p0, char* p1)
{
    FUN_1411edc80(p0);
    FUN_1411fadb0((p1 + 0x168), (p0 + 0x168));
    char* v3 = *reinterpret_cast<char**>((p0 + 0x1D0));
    *reinterpret_cast<char**>((p1 + 0x1D0)) = v3;
    char* v4 = *reinterpret_cast<char**>((p0 + 0x1D8));
    *reinterpret_cast<char**>((p1 + 0x1D8)) = v4;
    char* v5 = *reinterpret_cast<char**>((p0 + 0x1E0));
    *reinterpret_cast<char**>((p1 + 0x1E0)) = v5;
}
}   // namespace f4m_14121da60

// @f4 0x14121dac0
namespace f4m_14121dac0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d79f78[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_14121dac0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d79f78;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_14121dac0

// @f4 0x14121db20
namespace f4m_14121db20 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209520(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1a0, 0, false);
    if (memory) {
        return FUN_141209520(memory);
    }
    return 0;
}
}   // namespace f4m_14121db20

// @f4 0x14121db70
namespace f4m_14121db70 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1412095d0(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_1412095d0(memory);
    }
    return 0;
}
}   // namespace f4m_14121db70

// @f4 0x14121dbc0
namespace f4m_14121dbc0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209720(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_141209720(memory);
    }
    return 0;
}
}   // namespace f4m_14121dbc0

// @f4 0x14121dc10
namespace f4m_14121dc10 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209840(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xf8, 0, false);
    if (memory) {
        return FUN_141209840(memory);
    }
    return 0;
}
}   // namespace f4m_14121dc10

// @f4 0x14121dc60
namespace f4m_14121dc60 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209970(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return FUN_141209970(memory);
    }
    return 0;
}
}   // namespace f4m_14121dc60

// @f4 0x14121dcb0
namespace f4m_14121dcb0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1411dd2f0(void* self) throw();

class CombatObjectBase
{
};

class CombatCoveredPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathRequestFlyingAttack
{
};

class CombatPathDestinationNone
{
};

class CombatPathBase_FUN_1408602c0
{
public:
    CombatPathBase_FUN_1408602c0() throw();
    virtual void Dummy0();

    char pad08[0xd0 - 8];
};

class __declspec(novtable) CombatPathData : public CombatPathBase_FUN_1408602c0
{
public:
    CombatPathData() throw() { FUN_1411dd2f0(member); }

    char member[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestFlyingAttack,
                    CombatPathDestinationNone> FlyingAttackPath_14121dcb0;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_14121dcb0();
};

template <>
CombatObjectBase* BSTDerivedCreator<FlyingAttackPath_14121dcb0, CombatObjectBase>::FUN_14121dcb0()
{
    return (CombatObjectBase*)new FlyingAttackPath_14121dcb0();
}
}   // namespace f4m_14121dcb0

// @f4 0x14121dd20
namespace f4m_14121dd20 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void FUN_1408602c0(char*);
void FUN_1411dd070(char*);
extern char DAT_142d81bd8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14121dd20()
{
    int value1 = DAT_1438cce00;
    if (value1 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    char* result3 = static_cast<char*>(FUN_141b0efd0(&DAT_1438cc980, 0xF0, 0, false));
    if (result3 != 0) {
        FUN_1408602c0(result3);
        FUN_1411dd070((result3 + 0xD0));
        *reinterpret_cast<char**>(result3) = DAT_142d81bd8;
        return result3;
    }
    return result3;
}
}   // namespace f4m_14121dd20

// @f4 0x14121dd90
namespace f4m_14121dd90 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209bd0(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_141209bd0(memory);
    }
    return 0;
}
}   // namespace f4m_14121dd90

// @f4 0x14121dde0
namespace f4m_14121dde0 {
extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

class CombatObjectBase;

// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, virtual slot 1: creates the multi-goal path object (shared
// path base, no goals, empty location list).

class CombatCoveredPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void FUN_1408602c0(CombatSharedPathT<CombatCoveredPath>* path) throw();   // CombatSharedPathT<CombatCoveredPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { FUN_1408602c0(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0xd0 - 0x08];
};

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray14121dde0
{
    HeapArray14121dde0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct NiPoint3;

// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray14121dde0<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                                             CombatPathDestinationLocations>,
                                 CombatObjectBase>;
}   // namespace f4m_14121dde0

// @f4 0x14121de70
namespace f4m_14121de70 {
extern uint8_t DAT_142d7f308[];
extern uint8_t DAT_142d7f400[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1408602c0(uint64_t);
void FUN_14120df40(uint64_t);

uint64_t * FUN_14121de70(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x128),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_1408602c0((uint64_t)(destination1));
    destination1[0x24] = 0;
    FUN_14120df40((uint64_t)(destination1 + 0x1a));
    *destination1 = (uint64_t)DAT_142d7f308;
    destination1[0x1a] = (uint64_t)DAT_142d7f400;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_14121de70

// @f4 0x14121df10
namespace f4m_14121df10 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209e40(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x100, 0, false);
    if (memory) {
        return FUN_141209e40(memory);
    }
    return 0;
}
}   // namespace f4m_14121df10

// @f4 0x14121df60
namespace f4m_14121df60 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141209f30(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xf8, 0, false);
    if (memory) {
        return FUN_141209f30(memory);
    }
    return 0;
}
}   // namespace f4m_14121df60

// @f4 0x14121dfb0
namespace f4m_14121dfb0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120a070(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_14120a070(memory);
    }
    return 0;
}
}   // namespace f4m_14121dfb0
