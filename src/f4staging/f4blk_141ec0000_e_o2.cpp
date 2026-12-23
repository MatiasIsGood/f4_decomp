// src/f4staging/f4blk_141ec0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ece030
namespace f4m_141ece030 {
void FUN_141fca1a0();

void FUN_141ece030(void)
{
    FUN_141fca1a0();
    return;
}
}   // namespace f4m_141ece030

// @f4 0x141ece040
namespace f4m_141ece040 {
// src: PC_PDB_2019 141ece040 hkbCombineTransformsModifier::hkbCombineTransformsModifier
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
class hkbCombineTransformsModifier : public hkbModifier {
public:
  virtual ~hkbCombineTransformsModifier();
  hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f);
};
hkbCombineTransformsModifier::hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x43;
}
}   // namespace f4m_141ece040

// @f4 0x141ece080
namespace f4m_141ece080 {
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

void FUN_141ece080(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ece080

// @f4 0x141ece0b0
namespace f4m_141ece0b0 {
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

void FUN_141ece0b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ece0b0

// @f4 0x141ece100
namespace f4m_141ece100 {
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

hkObj* target_141ece100(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece100

// @f4 0x141ece160
namespace f4m_141ece160 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    void* m80; // +0x80
    void* m88; // +0x88
    unsigned short m90; // +0x90
};


extern __m128 DAT_143828470;
extern unsigned char DAT_142e9de48[];
void FUN_1418bb520(void*, int);

void* FUN_141ece160(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x44);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142e9de48;
    apArg1->m60 = DAT_143828470;
    (&apArg1->m70)[0] = DAT_143828470;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_141ece160

// @f4 0x141ece1c0
namespace f4m_141ece1c0 {
// Stand-in for the Havok object layout (src: PC_PDB_2019 0x141ece1c0).
// Offsets match hkbComputeDirectionModifier: base data, one modifier byte at
// +0x50, then the copy-constructed fields from +0x60 onward.
struct __declspec(align(16)) Ctx {
    char m_base[0x50];
    unsigned char m_modifierFlag;
    char m_pad[0x0f];
    __m128 m_pointIn;
    __m128 m_pointOut;
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    unsigned char m_reverseGroundAngle;
    unsigned char m_reverseUpAngle;
    unsigned char m_projectPoint;
    unsigned char m_normalizePoint;
    unsigned char m_computeOnlyOnce;
    unsigned char m_computedOutput;
};

extern "C" {
    extern char DAT_142def588[];
    extern char DAT_142e9de48[];
    extern const __m128 DAT_143828470;
    void FUN_1418bb5a0(void* self, const void* that);
    void FUN_1416550a0(void* dst, const void* src, int count);
}

extern "C" Ctx* FUN_141ece1c0(Ctx* self, const Ctx* that)
{
    FUN_1418bb5a0(self, that);
    *(char**)self = DAT_142def588;
    self->m_modifierFlag = that->m_modifierFlag;
    *(char**)self = DAT_142e9de48;

    self->m_pointIn = that->m_pointIn;
    _mm_store_ps((float*)&self->m_pointOut, _mm_load_ps((const float*)&DAT_143828470));
    self->m_groundAngleOut = 0.0f;
    self->m_upAngleOut = 0.0f;
    self->m_computedOutput = 0;
    FUN_1416550a0(&self->m_verticalOffset, &that->m_verticalOffset, 9);
    return self;
}
}   // namespace f4m_141ece1c0

// @f4 0x141ece240
namespace f4m_141ece240 {
struct hkbContext;

struct hkVector4f
{
    __m128 v;
};

typedef uint8_t hkBool;

struct hkbModifier
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
    uint64_t g;
    uint64_t h;
    uint64_t i;
    uint64_t j;
    uint64_t k;
    uint64_t l;
};

struct hkbComputeDirectionModifier : hkbModifier
{
    hkVector4f m_pointIn;
    hkVector4f m_pointOut;
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    hkBool m_reverseGroundAngle;
    hkBool m_reverseUpAngle;
    hkBool m_projectPoint;
    hkBool m_normalizePoint;
    hkBool m_computeOnlyOnce;
    hkBool m_computedOutput;

    void FUN_141ece240(const hkbContext& context);
};

void hkbComputeDirectionModifier::FUN_141ece240(const hkbContext& context)
{
    m_groundAngleOut = 0.0f;
    m_upAngleOut = 0.0f;
    m_pointOut.v = _mm_setzero_ps();
    (&m_computedOutput)[0] = false;
}
}   // namespace f4m_141ece240

// @f4 0x141ece260
namespace f4m_141ece260 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ece1c0(uint64_t, uint64_t);

void FUN_141ece260(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  FUN_141ece1c0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ece260

// @f4 0x141ece2b0
namespace f4m_141ece2b0 {
struct Core_141ece2b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Inner_141ece2b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Core_141ece2b0* core;               
};

struct Outer_141ece2b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    Inner_141ece2b0* inner;             
};

void FUN_141fca6c0(void* self, void* first, void* second, void* third, void* fourth);

void FUN_141ece2b0(void* firstArg, Outer_141ece2b0** holder, void* thirdArg)
{
    Outer_141ece2b0* outer = *holder;
    Inner_141ece2b0* inner = outer->inner;
    Core_141ece2b0* core = inner->core;
    FUN_141fca6c0((uint8_t*)core + 0x40, (uint8_t*)core + 0x50, (uint8_t*)core + 0x60, thirdArg, firstArg);
}
}   // namespace f4m_141ece2b0

// @f4 0x141ece2f0
namespace f4m_141ece2f0 {
// src: PC_PDB_2019 141ece2f0 hkbComputeDirectionModifier::hkbComputeDirectionModifier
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
class hkbComputeDirectionModifier : public hkbModifier {
public:
  virtual ~hkbComputeDirectionModifier();
  hkbComputeDirectionModifier(hkFinishLoadedObjectFlag f);
};
hkbComputeDirectionModifier::hkbComputeDirectionModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x44;
}
}   // namespace f4m_141ece2f0

// @f4 0x141ece330
namespace f4m_141ece330 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbComputeDirectionModifier : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ece330 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbComputeDirectionModifier::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ece330

// @f4 0x141ece360
namespace f4m_141ece360 {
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

void FUN_141ece360(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ece360

// @f4 0x141ece3b0
namespace f4m_141ece3b0 {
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

hkObj* target_141ece3b0(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece3b0

// @f4 0x141ece440
namespace f4m_141ece440 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0xf];
    __m128 m60;
    __m128 m70;
    int m80;
};

extern __m128 DAT_142c68f30;
extern __m128 DAT_143828650;
extern unsigned char DAT_142e9df28[];
void FUN_1418bb520(void*, int);

void* FUN_141ece440(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x45);
    apArg1->m50 = 1;
    __m128 axis = DAT_142c68f30;
    apArg1->m0 = DAT_142e9df28;
    apArg1->m60 = DAT_143828650;
    (&apArg1->m70)[0] = axis;
    (&apArg1->m80)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ece440

// @f4 0x141ece490
namespace f4m_141ece490 {
struct ModifierObject_141ece490;

void FUN_1418bb5a0(ModifierObject_141ece490* self, const ModifierObject_141ece490* source);

extern char DAT_142def588;
extern char DAT_142e9df28;

struct ModifierObject_141ece490
{
    void* vtable;                       
    uint8_t unk08[0x50 - 0x08];         
    uint8_t unk50;                      
    uint8_t unk51[0x60 - 0x51];         
    __m128 unk60;                       
    __m128 unk70;                       
    uint32_t unk80;                     
};

ModifierObject_141ece490* FUN_141ece490(ModifierObject_141ece490* self, const ModifierObject_141ece490* source)
{
    FUN_1418bb5a0(self, source);
    self->vtable = &DAT_142def588;
    self->unk50 = source->unk50;
    self->vtable = &DAT_142e9df28;
    self->unk60 = source->unk60;
    self->unk70 = source->unk70;
    self->unk80 = source->unk80;
    return self;
}
}   // namespace f4m_141ece490

// @f4 0x141ece4f0
namespace f4m_141ece4f0 {
extern __m128 DAT_143828650;

struct Object_141ece4f0
{
    uint8_t unk00[0x60];   
    __m128 field60;        
};

void FUN_141ece4f0(Object_141ece4f0* object)
{
    object->field60 = DAT_143828650;
}
}   // namespace f4m_141ece4f0

// @f4 0x141ece510
namespace f4m_141ece510 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ece490(uint64_t, uint64_t);

void FUN_141ece510(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  FUN_141ece490((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ece510

// @f4 0x141ece560
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ece560 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0


struct AxisAngleModifier141ece560 {
    void modify_impl();
    char pad[0x60];
    hkQuaternionf m_rotationOut;
    hkVector4f m_axis;
    float m_angleDegrees;
};

// src: PC_PDB_2019 0x141ece560
void AxisAngleModifier141ece560::modify_impl()
{
    m_axis.normalize<3>();
    m_rotationOut.setAxisAngle(m_axis, m_angleDegrees * 0.017453292f);
}
}   // namespace f4m_141ece560
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ece5e0
namespace f4m_141ece5e0 {
struct hkFinishLoadedObjectFlag {
  int m_finishing;
};

struct hkbNode {
  void* __ptr64 __pvtbl;
};

struct hkbModifier : hkbNode {
  char pad_0x08[0x38];
  struct {
    char pad_0x00[3];
    uint8_t m_storage;
  } m_type;
};

struct __declspec(align(16)) hkbComputeRotationFromAxisAngleModifier : hkbModifier {
  char pad_0x48[0x50];
  hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);
};

extern void __fastcall FUN_1418bb890(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char DAT_142e9df28[];

__fastcall hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier(
    hkFinishLoadedObjectFlag flag)  // src: PC_PDB_2019 0x141ece5e0
{
  FUN_1418bb890(this, flag);
  __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(DAT_142e9df28));
  if (flag.m_finishing != 0) {
    m_type.m_storage = 69;
  }
}
}   // namespace f4m_141ece5e0

// @f4 0x141ece620
namespace f4m_141ece620 {
// src: PC_PDB_2019 0x141ece620
// Havok's memory router keeps its heap allocator in a thread-local router; allocating an
// object goes straight to the allocator's block allocation entry point.

extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkbComputeRotationFromAxisAngleModifier::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().m_heap->blockAlloc((unsigned int)nbytes);
}
}   // namespace f4m_141ece620

// @f4 0x141ece650
namespace f4m_141ece650 {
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

void FUN_141ece650(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ece650

// @f4 0x141ece6a0
namespace f4m_141ece6a0 {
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

hkObj* target_141ece6a0(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece6a0

// @f4 0x141ece700
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ece700 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_COMPUTE_ROTATION_TO_TARGET_MODIFIER = 0x46
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f DAT_143828470;
// Entry of Havok's vector constant table: the identity rotation (0, 0, 0, 1).  src: reasoned (value read from the
// game's data; the symbol map has no name for it)
extern const hkVector4f DAT_143828650;
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    HK_FORCE_INLINE hkQuaternionf(const hkVector4f& v) : m_vec(v) {}
    hkVector4f m_vec;
};

// Computes the rotation that turns a facing direction toward a target.
// src: PC_PDB_2019 (class name, field names and types of 0x141ece700)
class hkbComputeRotationToTargetModifier : public hkbModifier {
public:
    hkbComputeRotationToTargetModifier();

    hkQuaternionf m_rotationOut;            // +60
    hkVector4f m_targetPosition;            // +70
    hkVector4f m_currentPosition;           // +80
    hkQuaternionf m_currentRotation;        // +90
    hkVector4f m_localAxisOfRotation;       // +A0
    hkVector4f m_localFacingDirection;      // +B0
    hkBool m_resultIsDelta;                 // +C0
};

// Sets no rotation, positions at the origin, turning about +Z and facing +X.
// src: PC_PDB_2019 0x141ece700
hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier() :
    hkbModifier(HKB_NODE_TYPE_COMPUTE_ROTATION_TO_TARGET_MODIFIER), m_rotationOut(DAT_143828650),
    m_targetPosition(DAT_143828470), m_currentPosition(DAT_143828470), m_currentRotation(DAT_143828650),
    m_resultIsDelta(false)
{
    m_localAxisOfRotation.m_quad = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    m_localFacingDirection.m_quad = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141ece700
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ece790
namespace f4m_141ece790 {
struct hkbComputeRotationToTargetModifier;
struct Object2;

struct hkbComputeRotationToTargetModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
};


extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9e008[];
void FUN_1418bb5a0(void*, void*);

void* FUN_141ece790(hkbComputeRotationToTargetModifier* apThis, Object2* mod)
{
    FUN_1418bb5a0(apThis, mod);
    apThis->m0 = DAT_142def588;
    apThis->m50 = mod->m50;
    apThis->m0 = DAT_142e9e008;
    apThis->m60 = mod->m60;
    apThis->m70 = mod->m70;
    apThis->m80 = mod->m80;
    apThis->m90 = mod->m90;
    apThis->ma0 = mod->ma0;
    apThis->mb0 = mod->mb0;
    apThis->mc0 = mod->mc0;
    return apThis;
}
}   // namespace f4m_141ece790

// @f4 0x141ece830
namespace f4m_141ece830 {
extern __m128 DAT_143828650;

struct Object_141ece830
{
    uint8_t unk00[0x60];   
    __m128 field60;        
};

void FUN_141ece830(Object_141ece830* object)
{
    object->field60 = DAT_143828650;
}
}   // namespace f4m_141ece830

// @f4 0x141ece850
namespace f4m_141ece850 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ece790(uint64_t, uint64_t);

void FUN_141ece850(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  FUN_141ece790((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ece850

// @f4 0x141ece8a0
namespace f4m_141ece8a0 {
void FUN_141fcac40();

void FUN_141ece8a0(void)
{
    FUN_141fcac40();
    return;
}
}   // namespace f4m_141ece8a0

// @f4 0x141ece8b0
namespace f4m_141ece8b0 {
// src: PC_PDB_2019 141ece8b0 hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier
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
class hkbComputeRotationToTargetModifier : public hkbModifier {
public:
  virtual ~hkbComputeRotationToTargetModifier();
  hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag f);
};
hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x46;
}
}   // namespace f4m_141ece8b0

// @f4 0x141ece8f0
namespace f4m_141ece8f0 {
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

void FUN_141ece8f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ece8f0

// @f4 0x141ece920
namespace f4m_141ece920 {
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

void FUN_141ece920(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ece920

// @f4 0x141ece970
namespace f4m_141ece970 {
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

hkObj* target_141ece970(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece970

// @f4 0x141ece9d0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ece9d0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_DAMPING_MODIFIER = 0x47
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f DAT_143828470;

// Smooths a value or a vector with a PID controller.  src: PC_PDB_2019 (class name, field names and types of 0x141ece9d0)
class hkbDampingModifier : public hkbModifier {
public:
    hkbDampingModifier();

    float m_kP;                       // +58
    float m_kI;                       // +5C
    float m_kD;                       // +60
    hkBool m_enableScalarDamping;     // +64
    hkBool m_enableVectorDamping;     // +65
    float m_rawValue;                 // +68
    float m_dampedValue;              // +6C
    hkVector4f m_rawVector;           // +70
    hkVector4f m_dampedVector;        // +80
    hkVector4f m_vecErrorSum;         // +90
    hkVector4f m_vecPreviousError;    // +A0
    float m_errorSum;                 // +B0
    float m_previousError;            // +B4
};

// Sets the default gains for scalar damping; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ece9d0
hkbDampingModifier::hkbDampingModifier() :
    hkbModifier(HKB_NODE_TYPE_DAMPING_MODIFIER), m_kP(0.2f), m_kI(0.015f), m_kD(-0.1f), m_enableScalarDamping(true),
    m_enableVectorDamping(false), m_rawValue(0.0f), m_dampedValue(0.0f), m_rawVector(DAT_143828470),
    m_dampedVector(DAT_143828470), m_vecErrorSum(DAT_143828470), m_vecPreviousError(DAT_143828470), m_errorSum(0.0f),
    m_previousError(0.0f)
{
    m_userData |= 1;
}
}   // namespace f4m_141ece9d0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecea70
namespace f4m_141ecea70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x13];
    int m6c; // +0x6c
    uint8_t pad70[0x10];
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    void* mb0; // +0xb0
};


extern __m128 DAT_143828470;
extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9e0e8[];
void FUN_1416550a0(void*, void*, int);
void FUN_1418bb5a0(void*, void*);

void* FUN_141ecea70(Object2* apArg1, Object* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9e0e8;
    apArg1->m90 = DAT_143828470;
    (&apArg1->ma0)[0] = DAT_143828470;
    apArg1->m30 |= 1;
    apArg1->mb0 = 0;
    FUN_1416550a0(&apArg1->m58, &apArg2->m58, 0x28);
    apArg1->m80 = _mm_setzero_ps();
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace f4m_141ecea70

// @f4 0x141eceb10
namespace f4m_141eceb10 {
struct Object_141eceb10
{
    uint8_t unk00[0x6c];
    uint32_t unk6c;                 
    uint8_t unk70[0x10];
    __m128 unk80;                   
    __m128 unk90;                   
    __m128 unka0;                   
    uint64_t unkb0;                 
};

void FUN_141eceb10(Object_141eceb10* object)
{
    object->unk6c = 0;
    object->unkb0 = 0;
    object->unk80 = _mm_setzero_ps();
    object->unk90 = _mm_setzero_ps();
    object->unka0 = _mm_setzero_ps();
}
}   // namespace f4m_141eceb10

// @f4 0x141eceb40
namespace f4m_141eceb40 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ecea70(uint64_t, uint64_t);

void FUN_141eceb40(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xc0));
  if (value1 == 0) {
    return;
  }
  FUN_141ecea70((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eceb40

// @f4 0x141eceb90
namespace f4m_141eceb90 {
void FUN_141fcb1d0();

void FUN_141eceb90(void)
{
    FUN_141fcb1d0();
    return;
}
}   // namespace f4m_141eceb90

// @f4 0x141eceba0
namespace f4m_141eceba0 {
// addr: 0x141eceba0
// src: RTTI (hkbDampingModifier constructor)

struct hkFinishLoadedObjectFlag_141eceba0
{
    int flag;
};

extern "C" {
    void FUN_1418bb890(void* self, hkFinishLoadedObjectFlag_141eceba0 flag);
    extern const void* const DAT_142e9e0e8[];
}

struct DampingModifier_141eceba0
{
    const void* vtable;           
    char unk08[0x3b];             
    uint8_t unk43;                
    uint64_t unk48;               
};

DampingModifier_141eceba0* FUN_141eceba0(DampingModifier_141eceba0* self, hkFinishLoadedObjectFlag_141eceba0 flag)
{
    FUN_1418bb890(self, flag);
    self->vtable = DAT_142e9e0e8;
    if (flag.flag != 0)
        self->unk43 = 0x47;
    *(uint64_t*)((char*)self + 0x30) |= 1;
    return self;
}
}   // namespace f4m_141eceba0

// @f4 0x141ecebf0
namespace f4m_141ecebf0 {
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

void FUN_141ecebf0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecebf0

// @f4 0x141ecec20
namespace f4m_141ecec20 {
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

void FUN_141ecec20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecec20

// @f4 0x141ecec70
namespace f4m_141ecec70 {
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

hkObj* target_141ecec70(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecec70

// @f4 0x141ececd0
namespace f4m_141ececd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

extern unsigned char DAT_142e9e1c8[];
void FUN_141ef0f80(void*, int);

void* FUN_141ececd0(Object* apArg1)
{
    FUN_141ef0f80(apArg1, 0x48);
    apArg1->m0 = DAT_142e9e1c8;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace f4m_141ececd0

// @f4 0x141eced10
namespace f4m_141eced10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

struct Object2
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
};

extern unsigned char DAT_142e9e1c8[];
void FUN_141ef0fc0(void*, void*);

void* FUN_141eced10(Object* apArg1, Object2* apArg2)
{
    FUN_141ef0fc0(apArg1, apArg2);
    apArg1->m0 = DAT_142e9e1c8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = 0;
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace f4m_141eced10

// @f4 0x141eced60
namespace f4m_141eced60 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

unsigned char FUN_141ecf050(Object*);

void FUN_141eced60(Object* apArg1)
{
    apArg1->m68 = 0;
    apArg1->m6c = FUN_141ecf050(apArg1);
}
}   // namespace f4m_141eced60

// @f4 0x141eced90
namespace f4m_141eced90 {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
	operator bool() const { return m_bool != 0; }

	char m_bool;
};

typedef float hkReal;

class hkbNode;
class hkbBehaviorGraph;

class hkbCharacter
{
public:
	unsigned char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
	hkbBehaviorGraph* m_behavior;
};

class hkbBehaviorGraph
{
public:
	void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool forceUpdate);
};

class __declspec(novtable) hkbNode
{
public:
	virtual ~hkbNode();
	virtual void update(const hkbContext& context, hkReal timestep);

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class __declspec(novtable) hkbModifierWrapper : public hkbModifier
{
public:
	hkbModifier* m_modifier;
};

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
	virtual void update(const hkbContext& context, hkReal timestep);

protected:
	bool isChildActive() const;

public:
	hkReal m_delaySeconds;
	hkReal m_durationSeconds;
	hkReal m_secondsElapsed;
	hkBool m_isActive;
};

// src: PC_PDB_2019 0x141eced90
void hkbDelayedModifier::update(const hkbContext& context, hkReal timestep)
{
	m_secondsElapsed += timestep;
	const bool wasActive = m_isActive;
	m_isActive = isChildActive();
	context.getRootBehavior()->requestUpdateActiveNodes(context, this, wasActive != m_isActive);
}
}   // namespace f4m_141eced90

// @f4 0x141ecee10
namespace f4m_141ecee10 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141ecee10 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141ecee10() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141ecee10(ChildInfo_141ecee10* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141ecee10();
    }
}

struct ChildInfoArray_141ecee10 {
    ChildInfo_141ecee10* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_141ecee10));
        }
        construct_141ecee10(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141ecee10 {
    ChildInfoArray_141ecee10* m_childInfos;
};

struct Node_141ecee10 {
    uint8_t pad00[0x50];
    uint8_t m_enable;
    uint8_t pad51[7];
    void* m_modifier;
    uint8_t pad60[0xc];
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo_141ecee10& childrenInfo);
};

// Populates the child info list with the delayed modifier's wrapped modifier when active.
// src: PC_PDB_2019 0x141ecee10
void Node_141ecee10::getChildren(int flags, ChildrenInfo_141ecee10& childrenInfo) {
    if ((flags & 4) == 0) {
        if ((flags & 1) != 0) {
            if (m_isActive == 0 || m_enable == 0) {
                return;
            }
        }
        if (m_modifier != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141ecee10

// @f4 0x141ecef00
namespace f4m_141ecef00 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eced10(uint64_t, uint64_t);

void FUN_141ecef00(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  FUN_141eced10((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecef00

// @f4 0x141ecef50
namespace f4m_141ecef50 {
// src: PC_PDB_2019 0x141ecef50

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbDelayedModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x6c - 0x60];
    bool          m_bEnabled;                         // +0x6c
};

void hkbDelayedModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141ecef50

// @f4 0x141ecef70
namespace f4m_141ecef70 {
extern void FUN_1418e0990(uint64_t, uint64_t);

void FUN_141ecef70(int64_t argument1,uint64_t argument2)
{
  if (*(char *)(argument1 + 0x6c) == '\0') {
    return;
  }
  FUN_1418e0990((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x58)));
  return;
}
}   // namespace f4m_141ecef70

// @f4 0x141ecef90
namespace f4m_141ecef90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    bool pad0[0x58];
    Object2* m58;
    uint8_t pad60[0xc];
    unsigned char m6c;
};

struct Object2
{
    bool pad0[0x50];
    unsigned char m50;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object5
{
    bool pad0[0x1ae];
    unsigned char m1ae;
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
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf18();
    virtual void vf17();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf23();
    virtual void vf22();
    virtual void vf24();
    virtual void* vf25(void*, void*);
};

void* FUN_1414b0100(void*);
void* FUN_1414b01c0(void*);
Object6* FUN_14173d880(void*, void*, void*);

void FUN_141ecef90(Object* apArg1, Object3* __restrict apArg2, void* apArg3)
{
    __int64 tmp;
    void* result2;
    Object6* result;
    Object5* value4;
    unsigned char result3;
    void* __restrict result4;
    void* result5;
    if (apArg1->m6c != 0 && apArg1->m58->m50 != 0)
    {
        auto t2 = apArg1->m58;
        result = (Object6*)(FUN_14173d880(0 != apArg2->m8 ? (apArg2->m8) : (apArg2->m0->m80), t2, apArg3));
        result2 = FUN_1414b0100(&tmp);
        auto t3 = (Object5*)apArg2->m0->m80;
        value4 = apArg2->m8 != 0 ? apArg2->m8 : t3;
        if (value4->m1ae != 0)
        {
            auto t1 = apArg2->m0;
            result3 = result->vf13(t1, &tmp);
            if (result3 == 0)
            {
                result5 = FUN_1414b01c0(&tmp);
                return;
            }
        }
        result4 = result->vf25(apArg2, apArg3);
        result5 = FUN_1414b01c0(&tmp);
    }
}
}   // namespace f4m_141ecef90
