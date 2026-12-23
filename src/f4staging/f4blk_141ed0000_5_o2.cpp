// src/f4staging/f4blk_141ed0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ed5090
namespace f4m_141ed5090 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed4eb0(uint64_t, uint64_t);

void FUN_141ed5090(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  FUN_141ed4eb0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed5090

// @f4 0x141ed50e0
namespace f4m_141ed50e0 {
// src: PC_PDB_2019 0x141ed50e0
struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual bool isRagdollActive() const; // slot 4 (+0x20)
};

class hkbContext;
class hkbGeneratorOutput;

class hkbRagdollDriver
{
public:
    char pad[0x70];
    hkbRagdollInterface* m_ragdollInterface; // +0x70
private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float a, float b, bool c, bool d, int e, int f, int g);
    friend class hkbExtractRagdollPoseModifier;
};

class hkbCharacter
{
public:
    char pad[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
};

class hkbContext
{
public:
    hkbCharacter* m_character;
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    char pad08[0x50];
    short m_poseMatchingBone0;              // +0x58
    short m_poseMatchingBone1;              // +0x5a
    short m_poseMatchingBone2;              // +0x5c
    hkBool m_enableComputeWorldFromModel;   // +0x5e
};

void hkbExtractRagdollPoseModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbRagdollDriver* driver = context.m_character->m_ragdollDriver;
    if (driver && driver->m_ragdollInterface && driver->m_ragdollInterface->isRagdollActive())
    {
        driver->extractRagdollPoseInternal(context, inOut, 0.0f, 0.0f, false, m_enableComputeWorldFromModel,
                                           m_poseMatchingBone0, m_poseMatchingBone1, m_poseMatchingBone2);
    }
}
}   // namespace f4m_141ed50e0

// @f4 0x141ed5180
namespace f4m_141ed5180 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint8_t m_data[0x3b];   // 08
    uint8_t m_type;         // 43
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};
class hkbExtractRagdollPoseModifier : public hkbModifier {
public:
    enum { HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67 };
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbExtractRagdollPoseModifier();
};

// src: PC_PDB_2019 0x141ed5180
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER;
}
}   // namespace f4m_141ed5180

// @f4 0x141ed51c0
namespace f4m_141ed51c0 {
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

void FUN_141ed51c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed51c0

// @f4 0x141ed51f0
namespace f4m_141ed51f0 {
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

void FUN_141ed51f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed51f0

// @f4 0x141ed5240
namespace f4m_141ed5240 {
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

hkObj* target_141ed5240(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed5240

// @f4 0x141ed52a0
namespace f4m_141ed52a0 {
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollDriver;

class hkbRagdollDriver
{
public:
    // src: PC_PDB_2019 0x141ed52a0
    void extractRagdollPose(const hkbContext&, hkbGeneratorOutput&, bool, int, int, int);
private:
    // src: PC_PDB_2019 0x141700e70
    void extractRagdollPoseInternal(const hkbContext&, hkbGeneratorOutput&, float, float, bool, bool, int, int, int);
};

// src: PC_PDB_2019 0x141ed52a0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbRagdollDriver::extractRagdollPose(const hkbContext& context, hkbGeneratorOutput& out, bool computeWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2)
{
    extractRagdollPoseInternal(context, out, 0.0, 0.0, false, computeWorldFromModel, poseMatchingBone0, poseMatchingBone1, poseMatchingBone2);
}
}   // namespace f4m_141ed52a0

// @f4 0x141ed55f0
namespace f4m_141ed55f0 {
class hkbContext;

class hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);
    unsigned char m_pad[0x2a0 - 8];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);

    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;
};

// src: PC_PDB_2019 0x141ed55f0
void hkbExtrapolatingTransitionEffect::activate(hkbContext const& context)
{
    hkbBlendingTransitionEffect::activate(context);
    m_toGeneratorDuration = 0.0f;
    m_isFromGeneratorActive = true;
    m_gotPose = false;
    m_gotAdditivePose = false;
}
}   // namespace f4m_141ed55f0

// @f4 0x141ed5630
namespace f4m_141ed5630 {
struct Object_141ed5630
{
    uint8_t unk000[0x130];
    float unk130;
    uint8_t unk134[0x288 - 0x134];
    int unk288;
    uint8_t unk28c[0x2a4 - 0x28c];
    uint8_t unk2a4;
};

struct EventTarget_141ed5630
{
    void* unk00;
    void* unk08;
};

void FUN_141ecc760(Object_141ed5630* source, EventTarget_141ed5630* target);
void FUN_14173e6f0(void* context, EventTarget_141ed5630* target, Object_141ed5630* source, bool flag);

static inline void* GetContext_141ed5630(EventTarget_141ed5630* target)
{
    void* context = target->unk08;
    if (context == 0)
        context = *(void**)(*(uintptr_t*)target + 0x80);
    return context;
}

void FUN_141ed5630(Object_141ed5630* source, EventTarget_141ed5630* target)
{
    FUN_141ecc760(source, target);

    FUN_14173e6f0(GetContext_141ed5630(target), target, source,
                  source->unk2a4 != 0 && (source->unk288 > 0 || 0.0f > source->unk130));
}
}   // namespace f4m_141ed5630

// @f4 0x141ed56a0
namespace f4m_141ed56a0 {
struct Elem {
    uint8_t data[0x30];
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;
extern "C" void FUN_141ecc770(void*, void*);

struct hkArray {
    Elem* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Elem));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x270];
    hkArray arr1;
    hkArray arr2;

    void FUN_141ed56a0(void* ctx);
};

void Object::FUN_141ed56a0(void* ctx)
{
    arr1.clear();
    arr2.clear();
    FUN_141ecc770(this, ctx);
}
}   // namespace f4m_141ed56a0

// @f4 0x141ed5950
namespace f4m_141ed5950 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed5510(uint64_t, uint64_t);

void FUN_141ed5950(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x2b0));
  if (value1 == 0) {
    return;
  }
  FUN_141ed5510((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed5950
