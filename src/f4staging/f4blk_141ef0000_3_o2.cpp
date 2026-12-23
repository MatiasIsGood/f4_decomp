// src/f4staging/f4blk_141ef0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef3030
namespace f4m_141ef3030 {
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

void FUN_141ef3030(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef3030

// @f4 0x141ef3060
namespace f4m_141ef3060 {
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

void FUN_141ef3060(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef3060

// @f4 0x141ef30b0
namespace f4m_141ef30b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef2f90(void* self);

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

hkObj* target_141ef30b0(hkObj* self, uint32_t flags) {
    FUN_141ef2f90(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef30b0

// @f4 0x141ef3700
namespace f4m_141ef3700 {
class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    __forceinline void clear()
    {
        m_frame = 0;
        m_rigidBody = static_cast<hkReferencedObject*>(0);
        m_character = 0;
        m_animationBoneIndex = -1;
    }
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
};

class hkbSenseHandleModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    char m_pad0[0x50];
    hkbHandle m_handle;
    char m_pad1[0xd8 - 0x88];
    float m_distanceOut;
    char m_pad2[0xe7 - 0xdc];
    hkBool m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef3700
void hkbSenseHandleModifier::activate(const hkbContext& context)
{
    m_distanceOut = 0.0f;
    m_foundHandleOut = false;
    m_timeSinceLastModify = 0.0f;
    m_rangeIndexForEventToSendNextUpdate = -1;
    m_handle.clear();
}
}   // namespace f4m_141ef3700

// @f4 0x141ef37a0
namespace f4m_141ef37a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x40];
    float me8;
    int mec;
};

struct Object2
{
    Object4* m0;
    void* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0xf0];
    Object5* mf0;
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80;
    uint8_t pad88[0x30];
    void* mb8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

extern "C" Object* FUN_14173dbe0(Object*, Object*);
extern "C" void FUN_14164a090(void*, void*);

void FUN_141ef37a0(Object* apArg1, Object2* apArg2, float apArg3)
{
    StackObj20 tmp;
    int rangeIndex = apArg1->mec;
    apArg1->me8 = apArg3 + apArg1->me8;
    if (rangeIndex != -1)
    {
        void* ranges = apArg1->ma0;
        __int64 byteOffset = ((__int64)rangeIndex) << 5;
        if ((*(int*)((uint8_t*)ranges + byteOffset)) != -1)
        {
            Object3* value3 = apArg2->m10;
            Object5* value5 = value3->mf0;
            void* value2 = apArg2->m8;
            if (value2 == 0)
            {
                value2 = apArg2->m0->m80;
            }
            void* value4 = apArg2->m20;
            if (value4 == 0)
            {
                value4 = apArg2->m0->mb8;
            }
            Object* result = FUN_14173dbe0((Object*)value2, apArg1);
            int eventId = (*(int*)((uint8_t*)ranges + byteOffset));
            void* eventData = (*(void**)((uint8_t*)ranges + byteOffset + 0x8));
            tmp.m0 = eventId;
            tmp.m8 = eventData;
            tmp.m10 = result;
            if (value5 != 0)
            {
                tmp.m0 = value5->vf4(eventId, eventData);
            }
            FUN_14164a090(value4, &tmp);
        }
        apArg1->mec = 0xffffffff;
    }
}
}   // namespace f4m_141ef37a0

// @f4 0x141ef3890
namespace f4m_141ef3890 {
// src: PC_PDB_2019 0x141ef3890

struct hkRefObj_141ef3890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141ef3890 {
    hkRefObj_141ef3890* m_pntr;
    void operator=(hkRefObj_141ef3890* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};

struct hkbSenseHandleModifier_141ef3890 {
    uint8_t unk00[0x68];
    void* u68;
    hkRefPtr_141ef3890 p70;
    void* u78;
    int16_t u80;
    uint8_t unk82[0x2E];
    hkRefPtr_141ef3890 pB0;
    hkRefPtr_141ef3890 pB8;
};

void target_141ef3890(hkbSenseHandleModifier_141ef3890* self, void* ctx) {
    self->u68 = nullptr;
    self->p70 = nullptr;
    self->u78 = nullptr;
    self->u80 = -1;
    self->pB8 = nullptr;
    self->pB0 = nullptr;
}
}   // namespace f4m_141ef3890

// @f4 0x141ef3ad0
namespace f4m_141ef3ad0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef3270(uint64_t, uint64_t);

void FUN_141ef3ad0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef3270((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef3ad0

// @f4 0x141ef3c70
namespace f4m_141ef3c70 {
struct hkaSkeleton_s {
  uint8_t pad00[0x30];
  int32_t numBones;
};

struct hkbCharacterSetup_s {
  uint8_t pad00[0x20];
  hkaSkeleton_s *animationSkeleton;
};

struct hkbGeneratorOutputHeader_s {
  uint8_t pad00[0x14];
  int16_t worldFromModelOffset;
};

struct hkbGeneratorOutput_s {
  hkbGeneratorOutputHeader_s *tracks;
};

struct hkbRagdollInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void *getRigidBodyOfBone(int boneIndex);
  virtual void v40();
  virtual void v48();
  virtual hkaSkeleton_s *getSkeleton();
};

struct hkLocalFrame_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void getNearbyFrames(const __m128 *target, float maxDist, void *collector);
};

struct hkbPhysicsInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void v38();
  virtual void v40();
  virtual void v48();
  virtual void v50();
  virtual void v58();
  virtual void v60();
  virtual void v68();
  virtual void getRigidBodyTransform(void *rb, void *transformOut);
  virtual void v78();
  virtual hkLocalFrame_s *getLocalFrame(void *rb);
  virtual void v88();
  virtual void getRigidBodyLinearVelocity(void *rb, __m128 *velOut);
};

struct hkbCharacter_s {
  uint8_t pad00[0x30];
  hkbGeneratorOutput_s *worldFromModel;
  uint8_t pad38[0x10];
  hkbRagdollInterface_s *ragdollInterface;
  uint8_t pad50[0x28];
  hkbCharacterSetup_s *setup;
};

struct hkbContext_s {
  hkbCharacter_s *character;
  inline hkbRagdollInterface_s *getRagdollInterface() const {
    return character ? character->ragdollInterface : 0;
  }
};

struct hkbSenseHandleModifier_s {
  uint8_t pad00[0x90];
  __m128 sensorLocalOffset;
  uint8_t padA0[0x28];
  uint64_t sensorLocalFrameName;
  uint8_t padD0[0x10];
  int16_t sensorRagdollBoneIndex;
  int16_t sensorAnimationBoneIndex;
  uint8_t padE4;
  uint8_t extrapolateSensorPosition;
  uint8_t padE6[2];
  float timeSinceLastModify;
};

struct __declspec(align(16)) hkQsTransform_s {
  __m128 m[3];
};

struct __declspec(align(16)) hkTransform_s {
  __m128 m[4];
};

struct __declspec(align(16)) hkbClosestLocalFrameCollector_s {
  uint8_t pad00[0x20];
  void *closestLocalFrame;
  uint8_t pad28[0x68];
};

extern float DAT_142cbf224;
extern void FUN_141654140(__m128 *, const hkTransform_s *, const __m128 *);
extern void FUN_1416542e0(__m128 *, const void *, const __m128 *);
extern hkbPhysicsInterface_s *FUN_141720620(const hkbContext_s *);
extern void FUN_1418a6c20(int, const hkbGeneratorOutput_s *, const hkaSkeleton_s *, hkQsTransform_s *);
extern void FUN_14198b590(void *, hkTransform_s *);
extern void FUN_14198beb0(hkbClosestLocalFrameCollector_s *);
extern void FUN_1419f7220(hkbClosestLocalFrameCollector_s *, const char *);
extern void FUN_1419f7500(hkbClosestLocalFrameCollector_s *, void *);

void FUN_141ef3c70(hkbSenseHandleModifier_s *self, const hkbContext_s *context, const hkbGeneratorOutput_s *genOutput, __m128 *sensorPosWSOut)
{
  hkaSkeleton_s *skeleton = context->character->setup->animationSkeleton;
  int16_t animBoneIndex = self->sensorAnimationBoneIndex;
  hkQsTransform_s transform;
  if ((animBoneIndex >= 0) && ((int)animBoneIndex < skeleton->numBones)) {
    FUN_1418a6c20((int)animBoneIndex, genOutput, skeleton, &transform);
    FUN_1416542e0(sensorPosWSOut, &transform, &self->sensorLocalOffset);
    hkbGeneratorOutputHeader_s *hdr = genOutput->tracks;
    FUN_1416542e0(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, sensorPosWSOut);
  }
  else {
    if (self->sensorRagdollBoneIndex >= 0) {
      hkbRagdollInterface_s *ragdoll = context->getRagdollInterface();
      hkbPhysicsInterface_s *physics = FUN_141720620(context);
      if (physics && ragdoll) {
        hkaSkeleton_s *ragdollSkel = ragdoll->getSkeleton();
        if ((self->sensorRagdollBoneIndex < (int16_t)ragdollSkel->numBones) &&
            (ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex) != 0)) {
          void *rb = ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex);
          physics->getRigidBodyTransform(rb, &transform);
          FUN_1416542e0(sensorPosWSOut, &transform, &self->sensorLocalOffset);
          if ((self->sensorLocalFrameName & 0xfffffffffffffffeULL) != 0) {
            hkLocalFrame_s *localFrame = physics->getLocalFrame(rb);
            if (localFrame != 0) {
              hkbClosestLocalFrameCollector_s collector;
              FUN_1419f7220(&collector, (const char *)(self->sensorLocalFrameName & 0xfffffffffffffffeULL));
              FUN_1419f7500(&collector, rb);
              localFrame->getNearbyFrames(&self->sensorLocalOffset, DAT_142cbf224, &collector);
              if (collector.closestLocalFrame != 0) {
                hkTransform_s frameTransform;
                FUN_14198b590(collector.closestLocalFrame, &frameTransform);
                FUN_141654140(sensorPosWSOut, &frameTransform, &self->sensorLocalOffset);
                FUN_1416542e0(sensorPosWSOut, &transform, sensorPosWSOut);
              }
              FUN_14198beb0(&collector);
            }
          }
          if (self->extrapolateSensorPosition != 0) {
            __m128 linVel;
            physics->getRigidBodyLinearVelocity(rb, &linVel);
            *sensorPosWSOut = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(self->timeSinceLastModify), linVel), *sensorPosWSOut);
          }
          return;
        }
      }
    }
    hkbGeneratorOutputHeader_s *hdr = context->character->worldFromModel->tracks;
    FUN_1416542e0(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, &self->sensorLocalOffset);
  }
}
}   // namespace f4m_141ef3c70
