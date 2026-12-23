// src/f4staging/f4blk_141ed0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141ede000
namespace f4m_141ede000 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141edd980(uint64_t, uint64_t);

void FUN_141ede000(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  FUN_141edd980((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ede000

// @f4 0x141ede090
namespace f4m_141ede090 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int32_t a_numBytes);
};

struct hkMemoryRouter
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
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkbGetHandleOnBoneModifier
{
public:
	static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141ede090
void* hkbGetHandleOnBoneModifier::operator new(size_t nbytes)
{
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
	return router->heap->blockAlloc(static_cast<int32_t>(nbytes));
}
}   // namespace f4m_141ede090

// @f4 0x141ede0c0
namespace f4m_141ede0c0 {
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

void FUN_141ede0c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ede0c0

// @f4 0x141ede110
namespace f4m_141ede110 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141edd9f0(void* self);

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

hkObj* target_141ede110(hkObj* self, uint32_t flags) {
    FUN_141edd9f0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ede110

// @f4 0x141ede200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ede200 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkbBindable:public hkReferencedObject {public:hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;hkArray<hkbBindable*> m_cachedBindables;hkBool m_areBindablesCached,m_hasEnableChanged;};
enum hkbNodeType {GET_UP=95};
class hkbNode:public hkbBindable {public:hkUint64 m_userData;hkStringPtr m_name;hkUint16 m_id;hkInt8 m_cloneState;hkUint8 m_type;class hkbNodeInfo* m_nodeInfo;hkbNode(hkbNodeType);virtual ~hkbNode();};
class hkbModifier:public hkbNode {public:hkBool m_enable;hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true){}};
class hkbGetUpModifier:public hkbModifier {public:hkVector4f m_groundNormal;float m_duration,m_alignWithGroundDuration;short m_rootBoneIndex,m_otherBoneIndex,m_anotherBoneIndex;float m_timeSinceBegin,m_timeStep;hkBool m_initNextModify;hkbGetUpModifier();virtual ~hkbGetUpModifier();};
// src: PC_PDB_2019 0x141ede200
hkbGetUpModifier::hkbGetUpModifier():hkbModifier(GET_UP),m_groundNormal(0,0,0,0),m_duration(1),m_alignWithGroundDuration(0),m_rootBoneIndex(-1),m_otherBoneIndex(-1),m_anotherBoneIndex(-1),m_timeSinceBegin(0),m_timeStep(0),m_initNextModify(false){}
}   // namespace f4m_141ede200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ede260
namespace f4m_141ede260 {
class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual ~hkbNode_FUN_1418bb5a0();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_FUN_1418bb5a0(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

void FUN_1416550a0(void* dst, const void* src, int n) throw();

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbGetUpModifier : public hkbModifier
{
public:
    hkbGetUpModifier(const hkbGetUpModifier& mod);
    virtual ~hkbGetUpModifier();

    char pad58[0x60 - 0x58];
    char data60[0x7e - 0x60];
    char pad7e[0x80 - 0x7e];
    float m_timeSinceBegin;         // 0x80
    float m_timeStep;               // 0x84
    hkBool m_initNextModify;        // 0x88
    char pad89[0x90 - 0x89];
};

// src: PC_PDB_2019 0x141ede260
hkbGetUpModifier::hkbGetUpModifier(const hkbGetUpModifier& mod)
    : hkbModifier(mod)
{
    m_timeSinceBegin = 0.0f;
    m_timeStep = 0.0f;
    m_initNextModify = false;
    FUN_1416550a0(data60, mod.data60, 0x1e);
}
}   // namespace f4m_141ede260

// @f4 0x141ede2d0
namespace f4m_141ede2d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbContext;

class hkbGetUpModifier
{
public:
    virtual void activate(const hkbContext& context);

    uint8_t unknown008[0x78];
    float unknown080;
    float unknown084;
    uint8_t unknown088;
};

void FUN_141ede2d0(hkbGetUpModifier* object, const hkbContext& context)
{
    object->unknown088 = 1;
    object->unknown080 = 0.0f;
    object->unknown084 = 0.0f;
}
}   // namespace f4m_141ede2d0

// @f4 0x141ede2f0
namespace f4m_141ede2f0 {
// src: PC_PDB_2019 0x141ede2f0

class hkbContext;

class hkbGetUpModifier
{
public:
    virtual void update(const hkbContext& context, float deltaTime);

    unsigned char m_reserved00[0x78];
    float         m_startTime;     // +0x80
    float         m_elapsedTime;   // +0x84
};

void hkbGetUpModifier::update(const hkbContext& context, float deltaTime)
{
    m_startTime += deltaTime;
    m_elapsedTime += deltaTime;
}
}   // namespace f4m_141ede2f0

// @f4 0x141ede4e0
namespace f4m_141ede4e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ede260(uint64_t, uint64_t);

void FUN_141ede4e0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  FUN_141ede260((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ede4e0

// @f4 0x141eded50
namespace f4m_141eded50 {
// src: PC_PDB_2019 0x141eded50

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbGetUpModifier : public hkbNode
{
public:
    hkbGetUpModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x48];
};

hkbGetUpModifier::hkbGetUpModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = 0x5f;
    }
}
}   // namespace f4m_141eded50

// @f4 0x141eded90
namespace f4m_141eded90 {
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

void FUN_141eded90(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eded90

// @f4 0x141ededc0
namespace f4m_141ededc0 {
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

void FUN_141ededc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ededc0

// @f4 0x141edee10
namespace f4m_141edee10 {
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

hkObj* target_141edee10(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141edee10

// @f4 0x141edee70
namespace f4m_141edee70 {
// src: PC_PDB_2019 0x141edee70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142e9f1c8[];

extern __m128 DAT_143828470;
extern __m128 DAT_143828650;
void* FUN_1418bb520(void* self, hkbNodeType);

class hkbGetWorldFromModelModifier
{
public:
    hkbGetWorldFromModelModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0xf];
    struct { __m128 unk00; } m_translationOut;   // 60 hkVector4f
    struct { __m128 unk00; } m_rotationOut;   // 70 hkQuaternionf
};

hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier()
{
    FUN_1418bb520(this, (hkbNodeType)0x4d);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)DAT_142e9f1c8;
    m_translationOut.unk00 = DAT_143828470;
    m_rotationOut.unk00 = DAT_143828650;
}
}   // namespace f4m_141edee70

// @f4 0x141edeec0
namespace f4m_141edeec0 {
struct Object_141edeec0;
struct Object2_141edeec0;

struct Object_141edeec0
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};

struct Object2_141edeec0
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};


extern __m128 DAT_143828470;
extern __m128 DAT_143828650;
extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9f1c8[];
void FUN_1418bb5a0(void*, void*);

void* FUN_141edeec0(Object_141edeec0* apArg1, Object2_141edeec0* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9f1c8;
    apArg1->m60 = DAT_143828470;
    apArg1->m70 = DAT_143828650;
    return apArg1;
}
}   // namespace f4m_141edeec0

// @f4 0x141edef20
namespace f4m_141edef20 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141edeec0(uint64_t, uint64_t);

void FUN_141edef20(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  FUN_141edeec0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141edef20

// @f4 0x141edef70
namespace f4m_141edef70 {
// src: PC_PDB_2019 0x141edef70

class hkbContext;

// A block of four floats the pose carries.
__declspec(align(16)) struct PoseBlock
{
    float m_values[4]; // 0x00
};

// The pose header: the byte offset of the block this modifier reads.
struct PoseHeader
{
    unsigned char unknown_00[0x14]; // 0x00
    short m_blockOffset;            // 0x14
};

class hkbGeneratorOutput
{
public:
    PoseHeader* m_pPose; // 0x00
};

class hkbGetWorldFromModelModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

private:
    unsigned char unknown_08[0x58]; // 0x00: state after the vfptr
    PoseBlock m_world;              // 0x60
    PoseBlock m_model;              // 0x70
};

// Takes the world and model blocks the pose points at.
void hkbGetWorldFromModelModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    _mm_store_ps(m_world.m_values,
                 _mm_load_ps(reinterpret_cast<float const*>(reinterpret_cast<char const*>(output.m_pPose) + output.m_pPose->m_blockOffset)));
    _mm_store_ps(m_model.m_values,
                 _mm_load_ps(reinterpret_cast<float const*>(reinterpret_cast<char const*>(output.m_pPose) + output.m_pPose->m_blockOffset + 0x10)));
}
}   // namespace f4m_141edef70

// @f4 0x141edefa0
namespace f4m_141edefa0 {
// src: PC_PDB_2019 141edefa0 hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier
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
class hkbGetWorldFromModelModifier : public hkbModifier {
public:
  virtual ~hkbGetWorldFromModelModifier();
  hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag f);
};
hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4d;
}
}   // namespace f4m_141edefa0

// @f4 0x141edefe0
namespace f4m_141edefe0 {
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

void FUN_141edefe0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141edefe0
