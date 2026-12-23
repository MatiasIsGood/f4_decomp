// src/f4staging/f4blk_141ef0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x141ef2060
namespace f4m_141ef2060 {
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

void FUN_141ef2060(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef2060

// @f4 0x141ef2090
namespace f4m_141ef2090 {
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

void FUN_141ef2090(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef2090

// @f4 0x141ef20e0
namespace f4m_141ef20e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef1c90(void* self);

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

hkObj* target_141ef20e0(hkObj* self, uint32_t flags) {
    FUN_141ef1c90(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef20e0

// @f4 0x141ef2140
namespace f4m_141ef2140 {
// src: PC_PDB_2019 0x141ef2140 (Havok/Behavior/Behavior/Modifier/Ragdoll/hkbRigidBodyRagdollControlsModifier.cpp)

enum hkbNodeType {
    HKB_NODE_TYPE_RIGID_BODY_RAGDOLL_CONTROLS_MODIFIER = 0x56
};

// src: Havok SDK (hkbNode)
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t m_flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok SDK (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok SDK (hkbKeyFrameControlData; default gains)
struct hkbKeyFrameControlData
{
    hkbKeyFrameControlData()
        : m_hierarchyGain(0.17f),
          m_velocityDamping(0.0f),
          m_accelerationGain(1.0f),
          m_velocityGain(0.6f),
          m_positionGain(0.05f),
          m_positionMaxLinearVelocity(1.4f),
          m_positionMaxAngularVelocity(1.8f),
          m_snapGain(0.1f),
          m_snapMaxLinearVelocity(0.3f),
          m_snapMaxAngularVelocity(0.3f),
          m_snapMaxLinearDistance(0.03f),
          m_snapMaxAngularDistance(0.1f)
    {
    }

    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

// src: Havok SDK (hkbRigidBodyRagdollControlData)
struct __declspec(align(16)) hkbRigidBodyRagdollControlData
{
    hkbRigidBodyRagdollControlData() : m_durationToBlend(0.0f) {}

    hkbKeyFrameControlData m_keyFrameControlData;   // 00
    float m_durationToBlend;                        // 30
};

class hkbBoneIndexArray;

// src: Havok SDK (hkRefPtr)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbRigidBodyRagdollControlsModifier : public hkbModifier
{
public:
    hkbRigidBodyRagdollControlsModifier();
    virtual ~hkbRigidBodyRagdollControlsModifier();

    hkbRigidBodyRagdollControlData m_controlData;   // 60
    hkRefPtr<hkbBoneIndexArray> m_bones;            // a0
    float m_animationBlendFraction;                 // a8
};

hkbRigidBodyRagdollControlsModifier::hkbRigidBodyRagdollControlsModifier()
    : hkbModifier(HKB_NODE_TYPE_RIGID_BODY_RAGDOLL_CONTROLS_MODIFIER),
      m_animationBlendFraction(0.0f)
{
    m_flags |= 1;
}
}   // namespace f4m_141ef2140

// @f4 0x141ef23a0
namespace f4m_141ef23a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x98];
    void* ma0; // +0xa0
};


extern unsigned char DAT_142ea0608[];
void FUN_14171ccb0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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

void FUN_141ef23a0(Object* apArg1)
{
    apArg1->m0 = DAT_142ea0608;
    if (apArg1->ma0 != 0)
    {
        HkRemoveReference(apArg1->ma0);
    }
    apArg1->ma0 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ef23a0

// @f4 0x141ef2420
namespace f4m_141ef2420 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0xa0];
    Object3* ma0; // +0xa0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void FUN_141ef2420(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->ma0 != 0)
    {
        apArg1->ma0->vf4(apArg2);
    }
}
}   // namespace f4m_141ef2420

// @f4 0x141ef2470
namespace f4m_141ef2470 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef21e0(uint64_t, uint64_t);

void FUN_141ef2470(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef21e0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef2470

// @f4 0x141ef24c0
namespace f4m_141ef24c0 {
void FUN_141fccb50(void*, void*, void*);

void FUN_141ef24c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141fccb50(apArg1, apArg3, apArg3);
}
}   // namespace f4m_141ef24c0

// @f4 0x141ef24d0
namespace f4m_141ef24d0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbRigidBodyRagdollControlsModifier : public hkbModifier
{
public:
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141ef24d0
hkbRigidBodyRagdollControlsModifier::hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x56;
    }
    m_flags |= 1;
}
}   // namespace f4m_141ef24d0

// @f4 0x141ef25d0
namespace f4m_141ef25d0 {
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

void FUN_141ef25d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef25d0

// @f4 0x141ef2600
namespace f4m_141ef2600 {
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

void FUN_141ef2600(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef2600

// @f4 0x141ef2650
namespace f4m_141ef2650 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef23a0(void* self);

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

hkObj* target_141ef2650(hkObj* self, uint32_t flags) {
    FUN_141ef23a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef2650

// @f4 0x141ef26b0
namespace f4m_141ef26b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    int m5c; // +0x5c
    __m128 m60; // +0x60
    int m70; // +0x70
};


extern __m128 DAT_142c68f30;
extern unsigned char DAT_142ea06e8[];
void FUN_1418bb520(void*, int);

void* FUN_141ef26b0(Object* __restrict apArg1)
{
    FUN_1418bb520(apArg1, 0x57);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea06e8;
    (&apArg1->m58)[0] = 0x42b40000;
    (&apArg1->m5c)[0] = 0x3f800000;
    apArg1->m60 = DAT_142c68f30;
    (&apArg1->m70)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ef26b0

// @f4 0x141ef2700
namespace f4m_141ef2700 {
// Havok behaviour-graph value types (names and layouts from the 2019-10-20 PC build).
// src: PC_PDB_2019 0x141ef2700
struct hkStringPtr
{
    const char* m_stringAndFlag;
};

struct hkBool
{
    char m_bool;
};

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(hkVector4f const& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

class __declspec(align(8)) hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;   // 0x08
};

class hkbVariableBindingSet;

class __declspec(align(8)) hkbBindable : public hkReferencedObject
{
public:
    struct BindableArray
    {
        hkbBindable** m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    hkbVariableBindingSet* m_variableBindingSet;   // 0x10
    BindableArray m_cachedBindables;               // 0x18
    hkBool m_areBindablesCached;                   // 0x30
    hkBool m_hasEnableChanged;                     // 0x31
};

class hkbNodeInfo;

class hkbNode : public hkbBindable
{
protected:
    hkbNode(hkbNode const& other);
public:
    virtual ~hkbNode();
    unsigned __int64 m_userData;      // 0x30
    hkStringPtr m_name;               // 0x38
    unsigned __int16 m_id;            // 0x40
    signed char m_cloneState;         // 0x42
    unsigned char m_type;             // 0x43
    hkbNodeInfo* m_nodeInfo;          // 0x48
};

class __declspec(align(8)) hkbModifier : public hkbNode
{
protected:
    hkbModifier(hkbModifier const& other)
        : hkbNode(other)
        , m_enable(other.m_enable)
    {
    }
public:
    virtual ~hkbModifier();
    hkBool m_enable;             // 0x50
    hkBool m_padModifier[3];     // 0x51
};

class __declspec(align(16)) hkbRotateCharacterModifier : public hkbModifier
{
public:
    // src: PC_PDB_2019 0x141ef2700
    hkbRotateCharacterModifier(hkbRotateCharacterModifier const& that);
    virtual ~hkbRotateCharacterModifier();
    float m_degreesPerSecond;     // 0x58
    float m_speedMultiplier;      // 0x5C
    hkVector4f m_axisOfRotation;  // 0x60
    float m_angle;                // 0x70
};

// Copies a behaviour-graph modifier: the base node, the enable flag, the rotation
// speed, the axis and a zeroed angle.
hkbRotateCharacterModifier::hkbRotateCharacterModifier(hkbRotateCharacterModifier const& that)
    : hkbModifier(that)
    , m_degreesPerSecond(that.m_degreesPerSecond)
    , m_speedMultiplier(that.m_speedMultiplier)
{
    m_axisOfRotation = that.m_axisOfRotation;
    m_angle = 0.0f;
}
}   // namespace f4m_141ef2700

// @f4 0x141ef2760
namespace f4m_141ef2760 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void FUN_141ef2760(Object* apArg1)
{
    apArg1->m70 = 0;
}
}   // namespace f4m_141ef2760

// @f4 0x141ef2770
#pragma push_macro("HK_FLOAT_DEG_TO_RAD")
namespace f4m_141ef2770 {
#define HK_FLOAT_DEG_TO_RAD 0.01745329251994329576923690768489f

class hkbContext;

class hkbModifier {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void update(const hkbContext& context, float timestep);
    char pad[0x58 - 8];
};

class hkbRotateCharacterModifier : public hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);
    float m_degreesPerSecond;
    float m_speedMultiplier;
    float m_axisOfRotation[4];   // 0x60 hkVector4f
    float m_angle;
};

// src: PC_PDB_2019 0x141ef2770
void hkbRotateCharacterModifier::update(const hkbContext& context, float timestep)
{
    m_angle = m_degreesPerSecond * HK_FLOAT_DEG_TO_RAD * m_speedMultiplier * timestep;
}
}   // namespace f4m_141ef2770
#pragma pop_macro("HK_FLOAT_DEG_TO_RAD")

// @f4 0x141ef27a0
namespace f4m_141ef27a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef2700(uint64_t, uint64_t);

void FUN_141ef27a0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  FUN_141ef2700((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef27a0

// @f4 0x141ef27f0
namespace f4m_141ef27f0 {
class hkVector4f { public: float v[4]; };
class hkQsTransformf { public: float v[12]; };

struct OffsetBlock
{
    char pad00[0x14];
    int16_t offset;                     // 0x14: data lives at (this + offset)
};

struct PoseHolder
{
    char pad00[0x40];
    char* pose;                         // 0x40
};

struct hkbCharacter
{
    char pad00[0x30];
    OffsetBlock** ppRootTransform;      // 0x30
    char pad38[0x78 - 0x38];
    PoseHolder* poseHolder;             // 0x78
};

struct hkbContext
{
    hkbCharacter* m_character;
};

struct hkbGeneratorOutput
{
    OffsetBlock* m_tracks;
};

class hkbRotateCharacterModifier;

class hkbRotateCharacterModifierUtils
{
public:
    static void modifyInternal(hkbRotateCharacterModifier& modifier, const hkQsTransformf& worldFromModel, const hkVector4f& axis, hkQsTransformf& out, float deltaTime);
};

class hkbModifier
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);   // 0xb8
};

class hkbRotateCharacterModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141ef27f0
void hkbRotateCharacterModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbCharacter* character = context.m_character;
    OffsetBlock* tracks = inOut.m_tracks;
    OffsetBlock* root = *character->ppRootTransform;
    hkQsTransformf& out = *(hkQsTransformf*)((char*)tracks + tracks->offset);
    const hkQsTransformf& transform = *(const hkQsTransformf*)((char*)root + root->offset);
    const hkVector4f& axis = *(const hkVector4f*)(character->poseHolder->pose + 0x40);
    hkbRotateCharacterModifierUtils::modifyInternal(*this, transform, axis, out, 0.0f);
}
}   // namespace f4m_141ef27f0

// @f4 0x141ef2840
namespace f4m_141ef2840 {
extern "C" void FUN_141fd36d0(void*, void*, void*, void*, float);

struct Ctx { void* character; };
struct Out { void* data; };
struct Helper { char pad[0x14]; short off; };
struct Char { char pad[0x30]; void* p30; char pad2[0x40]; void* p78; };
struct Mod { char pad[0x60]; float axis[4]; void predictiveModify(const Ctx&, Out&, float); };

// src: PC_PDB_2019 0x141ef2840
void Mod::predictiveModify(const Ctx& ctx, Out& out, float t)
{
    Char* ch = (Char*)ctx.character;
    Helper* h1 = (Helper*)out.data;
    float tsave = t;
    short o1 = h1->off;
    void** pp = *(void***)((char*)ch + 0x30);
    Helper* h2 = (Helper*)*pp;
    void* p78 = *(void**)((char*)ch + 0x78);
    void* p9 = (char*)h1 + o1;
    void* p8base = *(void**)((char*)p78 + 0x40);
    short o2 = h2->off;
    void* p8 = (char*)p8base + 0x40;
    void* pdx = (char*)h2 + o2;
    FUN_141fd36d0(this, pdx, p8, p9, tsave);
}
}   // namespace f4m_141ef2840

// @f4 0x141ef2890
namespace f4m_141ef2890 {
// src: PC_PDB_2019 141ef2890 hkbRotateCharacterModifier::hkbRotateCharacterModifier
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
class hkbRotateCharacterModifier : public hkbModifier {
public:
  virtual ~hkbRotateCharacterModifier();
  hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f);
};
hkbRotateCharacterModifier::hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x57;
}
}   // namespace f4m_141ef2890

// @f4 0x141ef28d0
namespace f4m_141ef28d0 {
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

void FUN_141ef28d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef28d0

// @f4 0x141ef2900
namespace f4m_141ef2900 {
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

void FUN_141ef2900(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef2900

// @f4 0x141ef2950
namespace f4m_141ef2950 {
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

hkObj* target_141ef2950(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef2950

// @f4 0x141ef29b0
namespace f4m_141ef29b0 {
extern "C" DWORD DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_low;
    unsigned int m_pad;
};

struct TimerBuf
{
    char pad0[8];
    TimerEntry* m_cur;
    char pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuf* tls, const char* name)
{
    TimerEntry* cur = tls->m_cur;
    if (cur < tls->m_end)
    {
        cur->m_name = name;
        unsigned long long stamp = __rdtsc();
        cur->m_low = (unsigned int)stamp;
        tls->m_cur = cur + 1;
    }
}

class hkbContext;

class hkbLuaBase
{
public:
    class LuaOptions
    {
    public:
        LuaOptions(hkbContext const*);
        const char* m_script;
        const char* m_rootPath;
        hkbContext const* m_context;
        void* m_output;
        const void* m_event;
        void* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static int callLua(LuaOptions const*, bool, bool*);
};

class hkbScriptCondition
{
public:
    virtual bool isTrue(hkbContext const& context) const;

private:
    char base_data[8];

public:
    void* m_conditionScript;
};

// src: PC_PDB_2019 0x141ef29b0
bool hkbScriptCondition::isTrue(hkbContext const& context) const
{
    TimerBuf* tls = (TimerBuf*)TlsGetValue(DAT_145b02f18);
    timer_begin(tls, "TthkbScriptCondition::isTrue");

    bool returnValue = true;
    hkbLuaBase::LuaOptions options(&context);
    options.m_script = (const char*)((uintptr_t)m_conditionScript & ~1ull);
    options.m_output = 0;
    options.m_event = 0;
    options.m_timestep = -1.0f;
    options.m_internalData = 0x7344ee80;
    options.m_callerName = "Script Conditional";
    hkbLuaBase::callLua(&options, false, &returnValue);

    tls = (TimerBuf*)TlsGetValue(DAT_145b02f18);
    timer_begin(tls, DAT_142c630d0);
    return returnValue;
}
}   // namespace f4m_141ef29b0

// @f4 0x141ef2ab0
namespace f4m_141ef2ab0 {
struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    uint8_t m50;
    uint8_t pad51[0x27];
    void* volatile m78;
    uint8_t pad80[0x8];
    void* volatile m88;
    uint8_t m90;
    uint8_t pad91[0x7];
    uint8_t m98;
    uint8_t pad99[0x7];
    uint8_t ma0;
    uint8_t pada1[0x7];
    uint8_t ma8;
    uint8_t pada9[0x7];
    uint8_t mb0;
    uint8_t padb1[0x7];
    int64_t mb8;
    int64_t mc0;
    uint32_t mc8;
    int32_t mcc;
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142ea0948[];
void FUN_1414b0100(void*);
void FUN_141872490(void*);
void FUN_1418bb520(void*, int);

void* FUN_141ef2ab0(Object* obj)
{
    FUN_1418bb520(obj, 9);
    obj->m0 = DAT_142dc2218;
    FUN_141872490(&obj->m50);
    obj->m0 = DAT_142ea0948;
    obj->m78 = 0;
    obj->m88 = 0;
    FUN_1414b0100(&obj->m90);
    FUN_1414b0100(&obj->m98);
    FUN_1414b0100(&obj->ma0);
    FUN_1414b0100(&obj->ma8);
    FUN_1414b0100(&obj->mb0);
    obj->mb8 = -1;
    obj->mc0 = -1;
    obj->mc8 = 0xffffffff;
    obj->mcc = 0;
    return obj;
}
}   // namespace f4m_141ef2ab0

// @f4 0x141ef2d70
namespace f4m_141ef2d70 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141ef2d70 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141ef2d70() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141ef2d70(ChildInfo_141ef2d70* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141ef2d70();
    }
}

struct ChildInfoArray_141ef2d70 {
    ChildInfo_141ef2d70* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_141ef2d70));
        }
        construct_141ef2d70(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141ef2d70 {
    ChildInfoArray_141ef2d70* m_childInfos;
};

struct Node_141ef2d70 {
    uint8_t pad00[0x88];
    void* m_child;

    void getChildren(int flags, ChildrenInfo_141ef2d70& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ef2d70
void Node_141ef2d70::getChildren(int flags, ChildrenInfo_141ef2d70& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace f4m_141ef2d70

// @f4 0x141ef2e60
namespace f4m_141ef2e60 {
extern void FUN_1414b01e0(uint64_t, uint64_t);

uint8_t FUN_141ef2e60(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x88) == 0) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("You must specify a child generator."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_141ef2e60

// @f4 0x141ef2ea0
namespace f4m_141ef2ea0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef2b70(uint64_t, uint64_t);

void FUN_141ef2ea0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef2b70((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef2ea0

// @f4 0x141ef2ef0
namespace f4m_141ef2ef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58; // +0x58
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int DAT_145b02960;
void* FUN_1416550a0(void*, void*, int);
Object4* FUN_14173d880(void*, void*);
void* FUN_1418bba60(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void FUN_141ef2ef0(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    Object4* result = (Object4*)(FUN_14173d880(value, apArg1->m88));
    void* value8 = result->m78;
    if (apArg1->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = (Object5*)TlsGetValue(DAT_145b02960);
        void* result3 = result2->m58->vf1(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = FUN_1418bba60(result3);
            value7 = result4;
        }
        apArg1->m78 = (Object7*)value7;
        value8 = value3;
    }
    Object7* value9 = apArg1->m78;
    FUN_1416550a0(apArg1->m78, value8, 0xa8);
    value9->m8e = 0;
}
}   // namespace f4m_141ef2ef0

// @f4 0x141ef2f80
namespace f4m_141ef2f80 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141ef2f80()
{
    return true;
}
}   // namespace f4m_141ef2f80
