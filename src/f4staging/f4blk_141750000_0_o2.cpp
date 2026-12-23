// src/f4staging/f4blk_141750000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141750190
namespace f4m_141750190 {
uint64_t * FUN_141750190(uint64_t *argument1,uint64_t argument2)
{
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  argument1[1] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  *argument1 = argument2;
  return argument1;
}
}   // namespace f4m_141750190

// @f4 0x1417501c0
namespace f4m_1417501c0 {
struct Owner_141750290;

class Allocator_1417501c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

struct ValueBufferOwner_1417501c0 {
    void* unk00;                 
    void* unk08;                 
    void* data;                  
    uint32_t unk18;              
    int32_t count;               
};
void FUN_141750290(Owner_141750290*);

void FUN_1417501c0(ValueBufferOwner_1417501c0* buffer)
{
    if (buffer->unk08 != 0)
        FUN_141750290(reinterpret_cast<Owner_141750290*>(buffer));

    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_1417501c0* allocator = reinterpret_cast<Allocator_1417501c0*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417501c0

// @f4 0x141750220
namespace f4m_141750220 {
struct Object;
struct Object2;
struct Object3;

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
    virtual Object3* vf7(Object2*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141750300();
void FUN_141750320();
void FUN_141750400(Object3*, Object*, void (*)(), const char*);
void FUN_141750490(void*, Object*, void (*)(), const char*);

void FUN_141750220(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m20 = 0;
    Object3* result = (Object3*)apArg2->vf7(apArg2);
    FUN_141750400(result, apArg1, FUN_141750300, "hknpShapeManager");
    FUN_141750490(&result->m8, apArg1, FUN_141750320, "hknpShapeManager");
}
}   // namespace f4m_141750220

// @f4 0x141750290
namespace f4m_141750290 {
struct Owner_141750290
{
    uint64_t unk00;
    void* unk08;
};

struct Target_141750290
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
};

extern uint8_t DAT_141750300;
extern uint8_t FUN_141750320;

void FUN_141750520(void* target, void* out, void* owner, void* callback);
void FUN_141750550(void* target, void* out, void* owner, void* callback);

void FUN_141750290(Owner_141750290* owner)
{
    Target_141750290* target = (Target_141750290*)owner->unk08;
    void* result = target->unk38();
    uint8_t local[8];
    FUN_141750520(result, local, owner, &DAT_141750300);
    FUN_141750550((uint8_t*)result + 8, local, owner, &FUN_141750320);
    owner->unk08 = 0;
}
}   // namespace f4m_141750290

// @f4 0x141750300
namespace f4m_141750300 {
class hknpShapeManager
{
public:
    enum ChangeFlags { SHAPE_CHANGED = 1 };
    struct MutableShapeInfo
    {
        void FUN_141750300(unsigned char changedFlags);

        hknpShapeManager* m_manager;        // 0x00
        uint64_t unk08, unk10, unk18;
        hkFlags<ChangeFlags, hkUint8> m_changedFlags;       // 0x20
    };

    uint64_t unk00, unk08, unk10, unk18;
    bool m_shapesChanged;                 // 0x20
};

// Subscribed to the change signal of the shape by init: collects the changes and tells the manager.
void hknpShapeManager::MutableShapeInfo::FUN_141750300(unsigned char changedFlags)
{
    m_changedFlags.orWith(changedFlags);
    m_manager->m_shapesChanged = true;
}
}   // namespace f4m_141750300

// @f4 0x141750320
namespace f4m_141750320 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141750290(void*);

void* FUN_141750320(Object* apArg1)
{
    FUN_141750290(apArg1);
    void* value = apArg1->m0;
    apArg1->m0->m20 = 1;
    return value;
}
}   // namespace f4m_141750320

// @f4 0x141750400
namespace f4m_141750400 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dc40e0[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_141750400(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dc40e0);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141750400

// @f4 0x141750490
namespace f4m_141750490 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dc4100[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_141750490(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dc4100);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141750490

// @f4 0x141750520
namespace f4m_141750520 {
class Signal_141750520 {
};

class Info_141750520 {
};

struct BoolResult_141750520 {
    unsigned char value;
};

extern "C" void FUN_1416a52e0(Signal_141750520* self, Info_141750520* object,
                              void* method, BoolResult_141750520* out, int flags);

// src: PC_PDB_2019 0x141750520 (hkSignal0::unsubscribe; name template-bound)
Info_141750520* FUN_141750520(Signal_141750520* self, Info_141750520* object,
                              void* method, unsigned __int64 extra)
{
    FUN_1416a52e0(self, object, method, (BoolResult_141750520*)&extra, 8);
    return object;
}
}   // namespace f4m_141750520

// @f4 0x141750550
namespace f4m_141750550 {
class Signal_141750550 {
};

class Info_141750550 {
};

struct BoolResult_141750550 {
    unsigned char value;
};

extern "C" void FUN_1416a52e0(Signal_141750550* self, Info_141750550* object,
                              void* method, BoolResult_141750550* out, int flags);

// src: PC_PDB_2019 0x141750550 (hkSignal0::unsubscribe; name template-bound)
Info_141750550* FUN_141750550(Signal_141750550* self, Info_141750550* object,
                              void* method, unsigned __int64 extra)
{
    FUN_1416a52e0(self, object, method, (BoolResult_141750550*)&extra, 8);
    return object;
}
}   // namespace f4m_141750550

// @f4 0x141750670
namespace f4m_141750670 {
// src: PC_PDB_2019 0x140060630 (twin 0x141750670)

struct hkMemoryAllocator_141750670 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141750670 {
    uint64_t f;
};

template <typename T>
struct hkArray_141750670 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141750670*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141750670<Elem_141750670>;
}   // namespace f4m_141750670

// @f4 0x141750700
namespace f4m_141750700 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141750700(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141750700

// @f4 0x141750730
namespace f4m_141750730 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141750730(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141750730

// @f4 0x141750760
namespace f4m_141750760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141750760(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_141750760

// @f4 0x141750790
namespace f4m_141750790 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141750790(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141750790

// @f4 0x1417507d0
namespace f4m_1417507d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417507d0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1417507d0

// @f4 0x141750810
namespace f4m_141750810 {
extern int DAT_145b02960;

struct ThreadData_141750810
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141750810
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141750810(void* object)
{
    if (object != 0)
    {
        ThreadData_141750810* threadData = (ThreadData_141750810*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141750810*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141750810

// @f4 0x141750850
namespace f4m_141750850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141750850(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141750850

// @f4 0x141750890
namespace f4m_141750890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141750890(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141750890

// @f4 0x1417508e0
namespace f4m_1417508e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1417508e0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_1417508e0

// @f4 0x141750920
namespace f4m_141750920 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141750920(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_141750920

// @f4 0x141750960
namespace f4m_141750960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1417501c0(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141750960(void* p, uint32_t flags) {
    FUN_1417501c0(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141750960

// @f4 0x1417509b0
namespace f4m_1417509b0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1UnsignedCharSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1UnsignedCharSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1417509b0

// @f4 0x1417509f0
namespace f4m_1417509f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1417509f0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1417509f0

// @f4 0x141750a30
namespace f4m_141750a30 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141750a30(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141750a30

// @f4 0x141750a90
namespace f4m_141750a90 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hknpShapeManager { struct MutableShapeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141750a90
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::_pushBack(hkMemoryAllocator& alloc, hknpShapeManager::MutableShapeInfo* const& t);
}   // namespace f4m_141750a90

// @f4 0x141750b00
namespace f4m_141750b00 {
// src: PC_PDB_2019 0x141750b00

namespace hknpShapeManager
{

// One entry of the shape manager's mutable-shape table; only its method pointer type matters here.
class MutableShapeInfo
{
public:
    void Update();
};

}  // namespace hknpShapeManager

// A signal slot that binds an object and one of its methods.
class hkSignal0
{
public:
    template <typename T, typename Method>
    class MemberSlot
    {
    public:
        virtual void FUN_141750b00();

        unsigned char m_unk008[0x8];  // 0x08
        T* m_object;                  // 0x10
        Method m_method;              // 0x18
    };
};

template <typename T, typename Method>
void hkSignal0::MemberSlot<T, Method>::FUN_141750b00()
{
    (m_object->*m_method)();
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)()>;
}   // namespace f4m_141750b00

// @f4 0x141750b10
namespace f4m_141750b10 {
namespace hknpShapeManager {

class MutableShapeInfo;

}

namespace hkSignal0 {

template <class Obj, class MemFn>
class MemberSlot {
public:
    virtual void call();
};

}

// src: PC_PDB_2019 0x141750b10
template <class Obj, class MemFn>
void hkSignal0::MemberSlot<Obj, MemFn>::call()
{
    typedef void (*Thunk)(void*);
    char* self = reinterpret_cast<char*>(this);
    void* object = *reinterpret_cast<void**>(self + 0x10);
    Thunk fn = *reinterpret_cast<Thunk*>(self + 0x18);
    return fn(object);
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)(void)>;
}   // namespace f4m_141750b10

// @f4 0x141750b20
namespace f4m_141750b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141750b20(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141750b20

// @f4 0x141750b30
namespace f4m_141750b30 {
// src: PC_PDB_2019 0x141750b30  hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char>::clear
struct hkFlags
{
    uint8_t flags;            // 0x00
    void clear();
};

void hkFlags::clear()
{
    flags = 0;
}
}   // namespace f4m_141750b30

// @f4 0x141750b40
namespace f4m_141750b40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141750b40)

struct hkMemoryAllocator_141750b40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141750b40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141750b40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141750b40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141750b40<Elem_141750b40>;
}   // namespace f4m_141750b40

// @f4 0x141750bd0
namespace f4m_141750bd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int FUN_141750bd0(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141750bd0

// @f4 0x141750bf0
namespace f4m_141750bf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int FUN_141750bf0(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141750bf0

// @f4 0x141750c10
namespace f4m_141750c10 {
// src: PC_PDB_2019 0x141750c10  void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::FUN_141750c10(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_141750c10(int numToRemove);
};

void hkArrayBase::FUN_141750c10(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141750c10

// @f4 0x141750c20
namespace f4m_141750c20 {
// FUN_141750c20: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141750c20(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141750c20(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141750c20(const uint64_t& t);
}   // namespace f4m_141750c20
