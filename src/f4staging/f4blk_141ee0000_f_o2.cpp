// src/f4staging/f4blk_141ee0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eef010
namespace f4m_141eef010 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141eef010(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eef010

// @f4 0x141eef060
namespace f4m_141eef060 {
struct hkMemoryAllocator_141eef060 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141eef060 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141eef060& operator=(const hkArray_141eef060& a);
};

// src: PC_PDB_2019 0x141eef060
hkArray_141eef060& hkArray_141eef060::operator=(const hkArray_141eef060& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141eef060*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141eef060*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141eef060

// @f4 0x141eef130
namespace f4m_141eef130 {
// Destructor and deletion of one manual-selector transition effect: the
// effect is released and its block returned to the thread's scrap memory.

// Windows thread-local storage, and the slot the engine's thread state lives in.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long DAT_145b02960;

// Memory router the engine allocates and frees through.
class hkMemoryRouter
{
public:
    virtual ~hkMemoryRouter();
    virtual void* Allocate(int numBytes);
    virtual void Deallocate(void* p, int numBytes);
};

// Header every reference-counted Havok object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

class hkbManualSelectorTransitionEffect : public hkReferencedObject
{
public:
    virtual ~hkbManualSelectorTransitionEffect();

    // Block size the allocator reserves for one effect.
    static const unsigned int kBlockSize = 232;
};

// src: PC_PDB_2019 0x141eef130
void* FUN_141eef130(hkbManualSelectorTransitionEffect* pThis, unsigned int flags)
{
    pThis->hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect();

    if (flags & 1)
    {
        unsigned int size = hkbManualSelectorTransitionEffect::kBlockSize;
        if (pThis->m_memSizeAndFlags != 0xffff)
            size = pThis->m_memSizeAndFlags;

        void* pThreadState = TlsGetValue(DAT_145b02960);
        hkMemoryRouter* pRouter = *(hkMemoryRouter**)((char*)pThreadState + 0x58);
        pRouter->Deallocate(pThis, size);
    }
    return pThis;
}
}   // namespace f4m_141eef130

// @f4 0x141eef190
namespace f4m_141eef190 {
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

void FUN_141eef190(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141eef190

// @f4 0x141eef1f0
namespace f4m_141eef1f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141eef1f0()
{
    return true;
}
}   // namespace f4m_141eef1f0

// @f4 0x141eef200
namespace f4m_141eef200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141eef200(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141eef200

// @f4 0x141eef210
namespace f4m_141eef210 {
// src: PC_PDB_2019 0x140060630 (twin 0x141eef210)

struct hkMemoryAllocator_141eef210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141eef210 {
    uint64_t f;
};

template <typename T>
struct hkArray_141eef210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141eef210*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141eef210<Elem_141eef210>;
}   // namespace f4m_141eef210

// @f4 0x141eef2a0
namespace f4m_141eef2a0 {
// src: PC_PDB_2019 0x141eef2a0

struct hkMemoryAllocator_141eef2a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141eef2a0 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141eef2a0* target_141eef2a0(hkArrayBase_141eef2a0* self, hkMemoryAllocator_141eef2a0& alloc, const hkArrayBase_141eef2a0& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141eef2a0

// @f4 0x141eef380
namespace f4m_141eef380 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142e9fe38[];
void FUN_1418bb520(void*, int);

void* FUN_141eef380(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x51);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142e9fe38;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_141eef380

// @f4 0x141eef3c0
namespace f4m_141eef3c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9fe38[];
void FUN_1418bb5a0(void*, void*);

void* FUN_141eef3c0(Object* apArg1, Object2* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9fe38;
    apArg1->m58 = apArg2->m58;
    return apArg1;
}
}   // namespace f4m_141eef3c0

// @f4 0x141eef410
namespace f4m_141eef410 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eef3c0(uint64_t, uint64_t);

void FUN_141eef410(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  FUN_141eef3c0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eef410

// @f4 0x141eef460
namespace f4m_141eef460 {
// src: PC_PDB_2019 0x141eef460 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141879390(uint8_t*);
void FUN_141fd2c40(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);

void FUN_141eef460(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x78);
    r2 = FUN_141879390((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        FUN_141fd2c40(self, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x20), r2, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x20) + 0x38), (uint8_t*)((uint64_t)(int64_t)*(int16_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x30)) + 0x14) + *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x30))), (uint8_t*)a2);
    }
}
}   // namespace f4m_141eef460

// @f4 0x141eef4e0
namespace f4m_141eef4e0 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void FUN_141eef4e0(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141eef4e0

// @f4 0x141eef4f0
namespace f4m_141eef4f0 {
void FUN_1418bbb10(void*, void*, void*);

void FUN_141eef4f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1418bbb10(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141eef4f0

// @f4 0x141eef500
namespace f4m_141eef500 {
extern void FUN_141872770(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141879390(void);

void FUN_141eef500(uint64_t argument1,int64_t *argument2,uint64_t argument3)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(*(int64_t *)(*argument2 + 0x78) + 0x20);
  value2 = FUN_141879390();
  FUN_141872770((uint64_t)(argument3), (uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_141eef500

// @f4 0x141eef540
namespace f4m_141eef540 {
// src: PC_PDB_2019 141eef540 hkbMirrorModifier::hkbMirrorModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbMirrorModifier : public hkbModifier {
public:
  virtual ~hkbMirrorModifier();
  hkbMirrorModifier(hkFinishLoadedObjectFlag f);
};
hkbMirrorModifier::hkbMirrorModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x51;
}
}   // namespace f4m_141eef540

// @f4 0x141eef580
namespace f4m_141eef580 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141eef580(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eef580

// @f4 0x141eef5b0
namespace f4m_141eef5b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141eef5b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eef5b0

// @f4 0x141eef600
namespace f4m_141eef600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141eef600(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141eef600

// @f4 0x141eef6c0
namespace f4m_141eef6c0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0x27];
    void* m78;
    uint8_t pad80[0x8];
    void* m88;
    void* m90;
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142e9ff28[];
void FUN_141872490(void*);
void FUN_1418bb520(void*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_141eef6c0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1418bb520(apArg1, 6);
    apArg1->m0 = DAT_142dc2218;
    FUN_141872490(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = DAT_142e9ff28;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m88 = apArg2;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    (&apArg1->m90)[0] = apArg3;
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace f4m_141eef6c0

// @f4 0x141eef790
namespace f4m_141eef790 {
class hkReferencedObject_1418a9a40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }
};

class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    uint64_t m_flags;               // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb5a0
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_FUN_1418bb5a0(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

template <class T>
struct hkRefPtr
{
    hkRefPtr(const hkRefPtr& o) throw()
    {
        if (o.m_pntr)
            o.m_pntr->addReference();
        m_pntr = o.m_pntr;
    }
    T* m_pntr;
};

// src: RTTI.
class hkbModifierGenerator : public hkbGenerator
{
public:
    hkbModifierGenerator(const hkbModifierGenerator& modGen) throw();
    virtual void Update();

    hkRefPtr<hkReferencedObject_1418a9a40> m_modifier;   // 0x88
    hkRefPtr<hkReferencedObject_1418a9a40> m_generator;  // 0x90
};

// src: PC_PDB_2019 0x141eef790
hkbModifierGenerator::hkbModifierGenerator(const hkbModifierGenerator& modGen) throw()
    : hkbGenerator(modGen), m_modifier(modGen.m_modifier), m_generator(modGen.m_generator)
{
    m_flags |= 1;
}
}   // namespace f4m_141eef790

// @f4 0x141eef870
namespace f4m_141eef870 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x80];
    void* m88;
    void* m90;
};

extern unsigned char DAT_142e9ff28[];
void FUN_1418a4df0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141eef870(Object* apArg1)
{
    apArg1->m0 = DAT_142e9ff28;
    if ((&apArg1->m90)[0] != 0)
    {
        HkRemoveReference((&apArg1->m90)[0]);
    }
    apArg1->m90 = 0;
    if ((&apArg1->m88)[0] != 0)
    {
        HkRemoveReference((&apArg1->m88)[0]);
    }
    apArg1->m88 = 0;
    FUN_1418a4df0(apArg1);
}
}   // namespace f4m_141eef870

// @f4 0x141eef940
namespace f4m_141eef940 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbModifier : public hkbNode {
  char m_modifierState[0x38];
};
class hkbModifierGenerator : public hkbGenerator {
public:
  hkbGenerator *m_generator;
  hkbModifier *m_modifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eef940
void hkbModifierGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_modifier) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_modifier;
    if (flags & 1)
      childrenInfo.m_childInfos[0].m_syncToParent = true;
  }
  if (!(flags & 4) && m_generator) {
    int index = childrenInfo.m_childInfos.getSize();
    childrenInfo.m_childInfos.setSize(index + 1);
    childrenInfo.m_childInfos[index].m_node = m_generator;
    if (flags & 1)
      childrenInfo.m_childInfos[index].m_syncToParent = false;
  }
}
}   // namespace f4m_141eef940

// @f4 0x141eefb00
namespace f4m_141eefb00 {
extern void FUN_1414b01e0(uint64_t, uint64_t);

uint8_t FUN_141eefb00(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x90) == 0) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("You must specify a child generator."));
    return 0;
  }
  if (*(int64_t *)(argument1 + 0x88) == 0) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("You must specify a child modifier."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_141eefb00

// @f4 0x141eefb60
namespace f4m_141eefb60 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eef790(uint64_t, uint64_t);

void FUN_141eefb60(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  FUN_141eef790((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eefb60

// @f4 0x141eefbb0
namespace f4m_141eefbb0 {
extern "C" unsigned int DAT_145b02f18;
extern "C" char DAT_142c630d0[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void FUN_14188b200(const void* source, void* destination);
extern "C" void FUN_1418e0990(const void* context, void* modifier, void* output, float delta);

struct TraceEntry
{
    const char* name;
    int cycles;
    uint8_t padc[0x4];
    uint8_t next;
};

struct TraceOwner
{
    uint8_t pad0[0x8];
    TraceEntry* current;
    uint8_t pad10[0x8];
    TraceEntry* end;
};

class hkbContext
{
};

class hkbGeneratorOutput
{
};

class hkbModifier
{
};

class hkbModifierGenerator
{
public:
    virtual void FUN_141eefbb0(const hkbContext& context, const hkbGeneratorOutput** outputs,
        hkbGeneratorOutput& output, float delta) const;

private:
    uint8_t pad8[0x80];
    hkbModifier* modifier;
};

void hkbModifierGenerator::FUN_141eefbb0(const hkbContext& context, const hkbGeneratorOutput** outputs,
    hkbGeneratorOutput& output, float delta) const
{
    TraceOwner* owner1 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
    TraceEntry* entry1 = owner1->current;
    if (entry1 < owner1->end)
    {
        entry1->name = "TthkbModifierGenerator::generate";
        entry1->cycles = (int)__rdtsc();
        owner1->current = (TraceEntry*)&entry1->next;
    }

    if (static_cast<const hkbGeneratorOutput*>(&output) != *outputs)
    {
        TraceOwner* owner2 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
        TraceEntry* entry2 = owner2->current;
        if (entry2 < owner2->end)
        {
            entry2->name = "Ttcopy output";
            entry2->cycles = (int)__rdtsc();
            owner2->current = (TraceEntry*)&entry2->next;
        }

        FUN_14188b200(*outputs, &output);

        TraceOwner* owner3 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
        TraceEntry* entry3 = owner3->current;
        if (entry3 < owner3->end)
        {
            entry3->name = DAT_142c630d0;
            entry3->cycles = (int)__rdtsc();
            owner3->current = (TraceEntry*)&entry3->next;
        }
    }

    if (modifier != nullptr)
    {
        TraceOwner* owner4 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
        TraceEntry* entry4 = owner4->current;
        if (entry4 < owner4->end)
        {
            entry4->name = "Ttcall modify";
            entry4->cycles = (int)__rdtsc();
            owner4->current = (TraceEntry*)&entry4->next;
        }

        FUN_1418e0990(&context, modifier, &output, delta);

        TraceOwner* owner5 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
        TraceEntry* entry5 = owner5->current;
        if (entry5 < owner5->end)
        {
            entry5->name = DAT_142c630d0;
            entry5->cycles = (int)__rdtsc();
            owner5->current = (TraceEntry*)&entry5->next;
        }
    }

    TraceOwner* owner6 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
    TraceEntry* entry6 = owner6->current;
    if (entry6 < owner6->end)
    {
        entry6->name = DAT_142c630d0;
        entry6->cycles = (int)__rdtsc();
        owner6->current = (TraceEntry*)&entry6->next;
    }
}
}   // namespace f4m_141eefbb0

// @f4 0x141eefd70
namespace f4m_141eefd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object8* m8;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78;
    uint8_t pad80[0x8];
    void* m88;
    void* m90;
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(int);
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(Object*, void*);
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x27];
    void* m78;
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e;
};

struct Object8
{
    uint8_t pad0[0x1ae];
    unsigned char m1ae;
};

extern int DAT_145b02960;
extern void* (*DAT_142c175d0)(int);
void* FUN_1414b0100(void*);
void* FUN_1414b01c0(void*);
void* FUN_1416550a0(void*, void*, int);
Object6* FUN_14173d880(void*, void*);
void* FUN_1418bba60(void*);

void FUN_141eefd70(Object3* apArg1, Object* apArg2)
{
    __int64 tmp;
    void* value;
    Object4* result;
    void* result2;
    void* value5;
    void* result3;
    Object7* value6;
    Object6* result4;
    void* result5;
    void* value16;
    void* value9;
    Object6* result6;
    void* result7;
    Object8* value12;
    unsigned char result8;
    void* result9;
    void* result10;

    value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    if (apArg1->m78 == 0)
    {
        result = (Object4*)DAT_142c175d0(DAT_145b02960);
        result2 = result->m58->vf1(0xa8);
        value5 = result2;
        if (result2 != 0)
        {
            result3 = FUN_1418bba60(result2);
            value5 = result3;
        }
        apArg1->m78 = (Object7*)value5;
    }
    value6 = apArg1->m78;
    result4 = (Object6*)(FUN_14173d880(value, apArg1->m90));
    result5 = FUN_1416550a0(value6, result4->m78, 0xa8);
    value6->m8e = 0;
    value16 = apArg1;
    if (apArg1->m88 != 0)
    {
        value9 = apArg2->m8;
        if (apArg2->m8 == 0)
        {
            value9 = apArg2->m0->m80;
        }
        result6 = (Object6*)(FUN_14173d880(value9, apArg1->m88));
        if (result6->m50 != 0)
        {
            result7 = FUN_1414b0100(&tmp);
            value12 = apArg2->m8 ? apArg2->m8 : (Object8*)apArg2->m0->m80;
            if (value12->m1ae != 0)
            {
                result8 = result6->vf13(apArg2->m0, &tmp);
                if (result8 == 0)
                {
                    goto L_106;
                }
            }
            result9 = result6->vf25(apArg2, value6);
            L_106: ;
            result10 = FUN_1414b01c0(&tmp);
        }
        value16 = result6;
    }
}
}   // namespace f4m_141eefd70

// @f4 0x141eefea0
namespace f4m_141eefea0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    void* m88; // +0x88
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Object6* m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x50];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
};

struct Object5
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26(void*, Object5*);
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

struct Object7
{
    Object8* m0; // +0x0
    Object9* m8; // +0x8
};

struct Object8
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object9
{
    uint8_t pad0[0x1ae];
    unsigned char m1ae; // +0x1ae
};

void* FUN_1414b0100(void*, Object*, void*, void*);
void* FUN_1414b01c0(void*);

void FUN_141eefea0(Object2* apArg1, Object* apArg2, Object7* apArg3)
{
    __int64 tmp;
    Object5* sub;
    Object4* value2;
    void* value9;
    Object6* value3;
    void* result;
    Object9* value5;
    unsigned char result2;
    void* result3;
    void* result4;
    sub = (Object5*)&apArg1->m50;
    value2 = apArg2->m0->m8;
    sub->m0 = apArg2->m0->m8->m50;
    sub->m4 = value2->m54;
    sub->m8 = value2->m58;
    sub->mc = value2->m5c;
    sub->m10 = value2->m60;
    sub->m14 = value2->m64;
    sub->m18 = value2->m68;
    sub->m1c = value2->m6c;
    sub->m20 = value2->m70;
    sub->m24 = value2->m74;
    if (apArg1->m88 != 0)
    {
        value9 = apArg2->m0->m20;
        if (apArg2->m0->m20->m50 != 0)
        {
            value3 = apArg2->m0->m20;
            result = FUN_1414b0100(&tmp, apArg2, apArg3, value2);
            value5 = apArg3->m8;
            if (apArg3->m8 == 0)
            {
                value5 = (Object9*)apArg3->m0->m80;
            }
            if (value5->m1ae != 0)
            {
                result2 = value3->vf13(apArg3->m0, &tmp);
                if (result2 == 0)
                {
                    goto L_c6;
                }
            }
            result3 = value3->vf26(apArg3, sub);
            L_c6: ;
            result4 = FUN_1414b01c0(&tmp);
            value9 = value3;
        }
    }
}
}   // namespace f4m_141eefea0

// @f4 0x141eeff90
namespace f4m_141eeff90 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141eeff90()
{
    return true;
}
}   // namespace f4m_141eeff90

// @f4 0x141eeffa0
namespace f4m_141eeffa0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbModifier : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* mod);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141eeffa0
void hkbModifierGenerator::setModifier(hkbModifier* mod)
{
    m_modifier = mod;
}
}   // namespace f4m_141eeffa0
