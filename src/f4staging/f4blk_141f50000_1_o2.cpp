// src/f4staging/f4blk_141f50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f51130
namespace f4m_141f51130 {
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

void FUN_141f51130(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f51130

// @f4 0x141f51160
namespace f4m_141f51160 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    void* m140; // +0x140
    int m148; // +0x148
    uint8_t pad14c[0x34];
    void* m180; // +0x180
};

extern unsigned char DAT_142e6e688[];
void FUN_141ecc500(void*);

void* FUN_141f51160(Object* apArg1)
{
    FUN_141ecc500(apArg1);
    apArg1->m0 = DAT_142e6e688;
    apArg1->m140 = 0;
    apArg1->m148 = 0;
    apArg1->m180 = 0;
    return apArg1;
}
}   // namespace f4m_141f51160

// @f4 0x141f511a0
namespace f4m_141f511a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    void* m140; // +0x140
    int m148; // +0x148
    uint8_t pad14c[0x34];
    void* m180; // +0x180
};

extern unsigned char DAT_142e6e688[];
void FUN_141ecc580(void*);

void* FUN_141f511a0(Object* apArg1)
{
    FUN_141ecc580(apArg1);
    apArg1->m0 = DAT_142e6e688;
    apArg1->m140 = 0;
    apArg1->m148 = 0;
    apArg1->m180 = 0;
    return apArg1;
}
}   // namespace f4m_141f511a0

// @f4 0x141f511e0
namespace f4m_141f511e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x180];
    void* m180; // +0x180
};

void FUN_141ecc6e0(void*);

void FUN_141f511e0(Object* apArg1)
{
    FUN_141ecc6e0(apArg1);
    apArg1->m180 = 0;
}
}   // namespace f4m_141f511e0

// @f4 0x141f51210
namespace f4m_141f51210 {
void FUN_141ecc760();

void FUN_141f51210(void)
{
    FUN_141ecc760();
    return;
}
}   // namespace f4m_141f51210

// @f4 0x141f51220
namespace f4m_141f51220 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414aea50(uint64_t, uint64_t);

void FUN_141f51220(int64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x140);
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414aea50((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x140) = 0;
  *(uint32_t *)(argument1 + 0x148) = 0;
  return;
}
}   // namespace f4m_141f51220

// @f4 0x141f51270
namespace f4m_141f51270 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
struct ChildrenInfo {
  hkArray<hkbNodeChildInfo> &m_childInfos;
};
class hkbTransitionEffect;
extern int FUN_1419be0a0(hkbTransitionEffect *self);
struct BlendingEffect {
  char m_pad0[0x98];
  hkbNode *m_fromGenerator;
  hkbNode *m_toGenerator;
  char m_pad1[0xb0 - 0xa8];
  hkUint16 m_flags;
  char m_pad2[0x138 - 0xb2];
  hkInt8 m_endMode;
};
// src: PC_PDB_2019 0x141f51270
void FUN_141f51270(BlendingEffect *self, int flags, ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = self->m_toGenerator;
    childrenInfo.m_childInfos[0].m_reset = self->m_endMode == 2;
  }
  if (self->m_fromGenerator != self->m_toGenerator && (self->m_flags & 2)) {
    childrenInfo.m_childInfos[0].m_syncToParent = true;
  }
  bool ignoreEvents = FUN_1419be0a0((hkbTransitionEffect *)self) == 3;
  if (ignoreEvents) {
    if (self->m_fromGenerator == self->m_toGenerator) {
      childrenInfo.m_childInfos[0].m_ignoreEvents = false;
    } else {
      childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreEvents;
    }
  }
}
}   // namespace f4m_141f51270

// @f4 0x141f513b0
namespace f4m_141f513b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141f511a0(uint64_t, uint64_t);

void FUN_141f513b0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(400));
  if (value1 == 0) {
    return;
  }
  FUN_141f511a0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f513b0

// @f4 0x141f51780
namespace f4m_141f51780 {
// src: PC_PDB_2019 0x141f51780

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
};

struct hkThreadMemory {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

struct hkbGeneratorSyncInfo {
    uint8_t pad00[0x8e];
    bool m_isCyclic;
    uint8_t pad8f[0x19];
};

struct hkbNode {
    uint8_t pad00[0x43];
    uint8_t m_type;
    uint8_t pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

struct hkbBehaviorGraph {
    uint8_t pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext {
    hkbBehaviorGraph* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

extern hkbGeneratorSyncInfo* FUN_1418bba60(hkbGeneratorSyncInfo* info);
extern hkbNode* FUN_14173d880(const hkbBehaviorGraph* behavior, hkbNode* node);
extern void FUN_1416550a0(void* dst, const void* src, int32_t size);

class hkbBlendingTransitionEffect {
public:
    virtual void updateSync(const hkbContext& context);
    uint8_t pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t pad80[0x20];
    hkbNode* m_toGenerator;
    float m_timeRemaining;
};

extern void FUN_141ecd6b0(hkbBlendingTransitionEffect* self, float timeRemaining, const hkbGeneratorSyncInfo& syncInfo);

class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    virtual void updateSync(const hkbContext& context);
};

void hkbHoldFromBlendingTransitionEffect::updateSync(const hkbContext& context) {
    hkbBehaviorGraph* behavior = context.m_rootBehavior;
    if (!behavior) {
        behavior = context.m_character->m_behaviorGraph;
    }

    if (!m_syncInfo) {
        hkThreadMemory* tls = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
        void* mem = tls->m_heapAllocator->blockAlloc(sizeof(hkbGeneratorSyncInfo));
        m_syncInfo = mem ? FUN_1418bba60(static_cast<hkbGeneratorSyncInfo*>(mem)) : nullptr;
    }

    hkbNode* toGen = m_toGenerator;
    hkbGeneratorSyncInfo* dst = m_syncInfo;
    hkbGeneratorSyncInfo* src;
    if (static_cast<uint8_t>(toGen->m_type - 0x30) <= 0x0f) {
        src = toGen->m_syncInfo;
    } else {
        src = FUN_14173d880(behavior, toGen)->m_syncInfo;
    }

    FUN_1416550a0(dst, src, sizeof(hkbGeneratorSyncInfo));
    dst->m_isCyclic = false;
    FUN_141ecd6b0(this, m_timeRemaining, *dst);
}
}   // namespace f4m_141f51780

// @f4 0x141f51840
namespace f4m_141f51840 {
struct StackObj20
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

struct Object;

struct Object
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

void FUN_141872490(void*);

int FUN_141f51840(Object* apArg1)
{
    StackObj20 tmp;
    FUN_141872490(&tmp);
    apArg1->m50 = tmp.m0;
    apArg1->m54 = tmp.m4;
    apArg1->m58 = tmp.m8;
    apArg1->m5c = tmp.mc;
    apArg1->m60 = tmp.m10;
    apArg1->m64 = tmp.m14;
    apArg1->m68 = tmp.m18;
    apArg1->m6c = tmp.m1c;
    apArg1->m70 = tmp.m20;
    apArg1->m74 = tmp.m24;
    return tmp.m24;
}
}   // namespace f4m_141f51840

// @f4 0x141f518a0
namespace f4m_141f518a0 {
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

void FUN_141f518a0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f518a0

// @f4 0x141f518d0
namespace f4m_141f518d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f518d0();
};

int BGSActionData::FUN_141f518d0() {
    return 0;
}
}   // namespace f4m_141f518d0

// @f4 0x141f518e0
namespace f4m_141f518e0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f518e0();
};

int BGSActionData::FUN_141f518e0() {
    return 0;
}
}   // namespace f4m_141f518e0

// @f4 0x141f518f0
namespace f4m_141f518f0 {
// returns 0 (shared stub, caller unknown)
int FUN_141f518f0() {
    return 0;
}
}   // namespace f4m_141f518f0

// @f4 0x141f51900
namespace f4m_141f51900 {
unsigned char* FUN_141f51900(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51900

// @f4 0x141f51910
namespace f4m_141f51910 {
unsigned char* FUN_141f51910(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51910

// @f4 0x141f51920
namespace f4m_141f51920 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51920() {
}
}   // namespace f4m_141f51920

// @f4 0x141f51930
namespace f4m_141f51930 {
unsigned char* FUN_141f51930(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51930

// @f4 0x141f51940
namespace f4m_141f51940 {
unsigned char* FUN_141f51940(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51940

// @f4 0x141f51950
namespace f4m_141f51950 {
class hkVector4f { public: __m128 quad; };
class hkbNullPhysicsInterface { public: virtual void getGravity(hkVector4f& gravityOut) const; };
// src: PC_PDB_2019 0x141f51950
void hkbNullPhysicsInterface::getGravity(hkVector4f& gravityOut) const { gravityOut.quad = _mm_setzero_ps(); }
}   // namespace f4m_141f51950

// @f4 0x141f51960
namespace f4m_141f51960 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51960() {
}
}   // namespace f4m_141f51960

// @f4 0x141f51970
namespace f4m_141f51970 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const;
};

// The null physics interface has no bodies: every center of mass is the origin.
// src: PC_PDB_2019 0x141f51970
void hkbNullPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f& comOut) const
{
    comOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51970

// @f4 0x141f51980
namespace f4m_141f51980 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51980() {
}
}   // namespace f4m_141f51980

// @f4 0x141f51990
namespace f4m_141f51990 {
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

void FUN_141f51990(void* unused, void* unused2, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141f51990

// @f4 0x141f519c0
namespace f4m_141f519c0 {
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

void FUN_141f519c0(void* unused1, void* unused2, void* unused3, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141f519c0

// @f4 0x141f519f0
namespace f4m_141f519f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f519f0();
};

int BGSActionData::FUN_141f519f0() {
    return 0;
}
}   // namespace f4m_141f519f0

// @f4 0x141f51a00
namespace f4m_141f51a00 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51a00() {
}
}   // namespace f4m_141f51a00

// @f4 0x141f51a10
namespace f4m_141f51a10 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const;
};

// The null physics interface has no bodies: every linear velocity is zero.
// src: PC_PDB_2019 0x141f51a10
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51a10

// @f4 0x141f51a20
namespace f4m_141f51a20 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51a20() {
}
}   // namespace f4m_141f51a20

// @f4 0x141f51a30
namespace f4m_141f51a30 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void FUN_141f51a30(hkReferencedObject* rigidBody, hkVector4f& vectorOut) const;
};

// Another zero-vector getter of the null physics interface. The 2019 symbols give this address the same name and
// declaration as 0x141f51a10 (getRigidBodyLinearVelocityImpl), so it keeps its address name here.
void hkbNullPhysicsInterface::FUN_141f51a30(hkReferencedObject*, hkVector4f& vectorOut) const
{
    vectorOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51a30

// @f4 0x141f51a40
namespace f4m_141f51a40 {
int FUN_141f51a40()
{
    return -1;
}
}   // namespace f4m_141f51a40

// @f4 0x141f51a50
namespace f4m_141f51a50 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51a50() {
}
}   // namespace f4m_141f51a50

// @f4 0x141f51a60
namespace f4m_141f51a60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f51a60();
};

int BGSActionData::FUN_141f51a60() {
    return 0;
}
}   // namespace f4m_141f51a60

// @f4 0x141f51a70
namespace f4m_141f51a70 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51a70() {
}
}   // namespace f4m_141f51a70

// @f4 0x141f51a80
namespace f4m_141f51a80 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51a80() {
}
}   // namespace f4m_141f51a80

// @f4 0x141f51a90
namespace f4m_141f51a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_141f51a90(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f51a90

// @f4 0x141f51ab0
namespace f4m_141f51ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51ab0() {
}
}   // namespace f4m_141f51ab0

// @f4 0x141f51ac0
namespace f4m_141f51ac0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f51ac0();
};

int BGSActionData::FUN_141f51ac0() {
    return 0;
}
}   // namespace f4m_141f51ac0

// @f4 0x141f51ad0
namespace f4m_141f51ad0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51ad0() {
}
}   // namespace f4m_141f51ad0

// @f4 0x141f51ae0
namespace f4m_141f51ae0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51ae0() {
}
}   // namespace f4m_141f51ae0

// @f4 0x141f51af0
namespace f4m_141f51af0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f51af0() {
}
}   // namespace f4m_141f51af0

// @f4 0x141f51b00
namespace f4m_141f51b00 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141f51b00(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141f51b00

// @f4 0x141f51b20
namespace f4m_141f51b20 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141f51b20(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f51b20

// @f4 0x141f51b50
namespace f4m_141f51b50 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_FUN_141872490 {
public:
    GeneratorState_FUN_141872490() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb520 {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_FUN_1418bb520(nodeType), output(0) {}
private:
    GeneratorState_FUN_141872490 generatorState;
    void* output;
    unsigned char generatorPadding[8];
};

struct PinBonesFields_141f51b50 {
    PinBonesFields_141f51b50() throw() : m_referenceFrameGenerator(0), m_pinnedGenerator(0), m_boneIndices(0) {}
    void* m_referenceFrameGenerator;    // 0x88
    void* m_pinnedGenerator;            // 0x90
    void* m_boneIndices;                // 0x98
};

struct Fraction_141f51b50 {
    Fraction_141f51b50() throw() : value(1.0f) {}
    float value;                        // 0xa0
};

// src: RTTI.
class hkbPinBonesGenerator : public hkbGenerator {
public:
    hkbPinBonesGenerator();
private:
    PinBonesFields_141f51b50 m_fields;
    float m_fraction;
};

// src: PC_PDB_2019 0x141f51b50
hkbPinBonesGenerator::hkbPinBonesGenerator()
    : hkbGenerator(0xd)
{
    m_fraction = 1.0f;
}
}   // namespace f4m_141f51b50

// @f4 0x141f51de0
namespace f4m_141f51de0 {
// src: PC_PDB_2019 0x141f51de0 hkbPinBonesGenerator::~hkbPinBonesGenerator
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThis();
    long m_refDword;
    void removeReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThis();
        }
    }
};

template <class T> class hkRefPtr {
public:
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) m_pntr->removeReference();
        m_pntr = 0;
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    char pad[0x88 - 0x10];
};
class hkbBoneIndexArray : public hkReferencedObject {};

class hkbPinBonesGenerator : public hkbGenerator {
public:
    virtual ~hkbPinBonesGenerator() throw();
    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;
    hkRefPtr<hkbGenerator> m_pinnedGenerator;
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;
    float m_fraction;
};

hkbPinBonesGenerator::~hkbPinBonesGenerator() throw()
{
}
}   // namespace f4m_141f51de0

// @f4 0x141f51f00
namespace f4m_141f51f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void FUN_141f51f00(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m98 != 0)
    {
        apArg1->m98->vf4(apArg2);
    }
}
}   // namespace f4m_141f51f00

// @f4 0x141f51f50
namespace f4m_141f51f50 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141f51f50 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141f51f50() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141f51f50(ChildInfo_141f51f50* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141f51f50();
    }
}

struct ChildInfoArray_141f51f50 {
    ChildInfo_141f51f50* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_141f51f50));
        }
        construct_141f51f50(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141f51f50 {
    ChildInfoArray_141f51f50* m_childInfos;
};

struct Node_141f51f50 {
    uint8_t pad00[0x88];
    void* m_childB;
    void* m_childA;

    void getChildren(int flags, ChildrenInfo_141f51f50& childrenInfo);
};

// Populates the child info list with the pin-bones generator's two child nodes.
// src: PC_PDB_2019 0x141f51f50
void Node_141f51f50::getChildren(int flags, ChildrenInfo_141f51f50& childrenInfo) {
    if (m_childA != 0 && m_childB != 0) {
        childrenInfo.m_childInfos->setSize(2);
        childrenInfo.m_childInfos->m_data[0].m_node = m_childA;
        childrenInfo.m_childInfos->m_data[1].m_node = m_childB;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace f4m_141f51f50
