// src/f4staging/f4blk_1418d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418d41a0
namespace f4m_1418d41a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x43];
    unsigned char m43; // +0x43
    uint8_t pad44[0x34];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

Object2* FUN_14173d880(void*, Object*);

void* FUN_1418d41a0(void* apArg1, Object* apArg2)
{
    if (((unsigned char)(apArg2->m43 - 0x30)) <= 0xf)
    {
        return apArg2->m78;
    }
    return (FUN_14173d880(apArg1, apArg2))->m78;
}
}   // namespace f4m_1418d41a0

// @f4 0x1418d41d0
namespace f4m_1418d41d0 {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbTransitionEffect), 168 bytes
class hkbTransitionEffect {
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine);
};

// The base transition effect has no parent state machine to register with.
// src: PC_PDB_2019 0x1418d41d0
void hkbTransitionEffect::setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine)
{
}
}   // namespace f4m_1418d41d0

// @f4 0x1418d41e0
namespace f4m_1418d41e0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1418d41e0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1418d41e0

// @f4 0x1418d4200
namespace f4m_1418d4200 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned int m38; // +0x38
    uint8_t pad3c[0x4];
    unsigned short m40; // +0x40
    uint8_t pad42[0xe];
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char DAT_142dd1928[];
extern unsigned char DAT_142dd1a38[];
void FUN_1418d7bb0(void*, void*, void*, void*, void*);

void* FUN_1418d4200(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dd1928;
    apArg1->m10 = DAT_142dd1a38;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m40)[0] = 0x8000;
    (&apArg1->m38)[0] = 0xfffffff1;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m7c)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    FUN_1418d7bb0(apArg1, apArg2, apArg3, apArg4, apArg5);
    return apArg1;
}
}   // namespace f4m_1418d4200

// @f4 0x1418d48a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418d48a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    int32_t m_serialAndIndex;

    hkBool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

struct hknpBody
{
    uint8_t pad00[0x40];
    uint8_t m_flags;
    uint8_t pad41[0x4f];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck* m_check;
    hknpReadAccessGuard(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    ~hknpReadAccessGuard() { m_check->releaseReadAccess(); }
};

class hknpWorld : public hkReferencedObject
{
public:
    hkBool32 isBodyValid(hknpBodyId bodyId)
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return (bodyId.isValid() &&
            static_cast<uint32_t>(bodyId.m_serialAndIndex) < static_cast<uint32_t>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0);
    }

    uint8_t pad10[0x10];
    hkArray<hknpBody> m_bodies;
    uint8_t pad30[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
struct hkbnpRefCountedId : public hkReferencedObject
{
    hkbnpRefCountedId(T id) : m_id(id) {}
    virtual ~hkbnpRefCountedId();

    T m_id;
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    uint8_t pad10[0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hkbnpRefCountedId<hknpBodyId>* createHandle(hknpBodyId bodyId) const;

    hkRefPtr<hknpWorld> m_world;
    uint8_t pad20[0x30];
    mutable hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
};

// src: PC_PDB_2019 0x1418d48a0
hkbnpRefCountedId<hknpBodyId>* hkbnpPhysicsInterface::createHandle(hknpBodyId bodyId) const
{
    hkReferencedObject::lockAll();
    hknpWorld* world = m_world.val();
    if (world && bodyId.isValid() && world->isBodyValid(bodyId))
    {
        hkbnpRefCountedId<hknpBodyId>* handle = new hkbnpRefCountedId<hknpBodyId>(bodyId);
        m_newRbHandles.pushBack(handle);
        hkReferencedObject::unlockAll();
        return handle;
    }
    hkReferencedObject::unlockAll();
    return 0;
}
}   // namespace f4m_1418d48a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418d4ac0
namespace f4m_1418d4ac0 {
class hknpWorld;
struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_value == other.m_value; }

    unsigned int m_value;       // 0x7fffffff: no body
};
struct BodyUser
{
    uint64_t unk00, unk08;
    hknpBodyId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void FUN_1418d4ac0(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68;
    BodyUser** m_users;           // 0x70
    int m_numUsers;
};

// Subscribed to the signal that a body is destroyed: entries that still use the body forget it.
void hkbnpPhysicsInterface::FUN_1418d4ac0(hknpWorld*, hknpBodyId removedId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        BodyUser* user = m_users[i];
        if (user->m_id == removedId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace f4m_1418d4ac0

// @f4 0x1418d4b00
namespace f4m_1418d4b00 {
class hknpWorld;
struct hknpConstraintId
{
    bool operator==(const hknpConstraintId& other) const { return m_value == other.m_value; }

    unsigned int m_value;       // 0x7fffffff: no constraint
};
struct ConstraintUser
{
    uint64_t unk00, unk08;
    hknpConstraintId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void FUN_1418d4b00(hknpWorld* world, hknpConstraintId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    ConstraintUser** m_users;           // 0x80
    int m_numUsers;
};

// Subscribed to the signal that a constraint is destroyed: entries that still use the constraint forget it.
void hkbnpPhysicsInterface::FUN_1418d4b00(hknpWorld*, hknpConstraintId removedId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        ConstraintUser* user = m_users[i];
        if (user->m_id == removedId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace f4m_1418d4b00

// @f4 0x1418d4d80
namespace f4m_1418d4d80 {
typedef uint64_t vfunc_t(...);

class hkClass;
class hkRootLevelContainer;
class hkbCharacterSetup;
class hkbRagdollInterface;
class hkbnpPhysicsInterface;
class hknpPhysicsSystemData;
namespace hknpRagdollUtils { void optimizeInertias(hknpPhysicsSystemData *, float); }
class hkClass {
public:
    char const * getName() const;
};
class hkRootLevelContainer {
public:
    void * findObjectByType(char const *, void const *) const;
};
class hkbnpPhysicsInterface {
public:
    virtual hkbRagdollInterface * createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const;
};

extern uint32_t DAT_145b02960;
extern uint8_t DAT_145b07570;

uint8_t FUN_1416ddfb0(uint64_t, uint8_t *, char *, uint64_t);
uint8_t FUN_1416de070(uint8_t *, uint8_t *, int);
void FUN_1416de130(uint8_t *);
uint64_t FUN_141735f50(uint8_t *, uint8_t *, uint8_t *);

uint8_t * FUN_14174d030(uint8_t *, char *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x1418d4d80
hkbRagdollInterface * hkbnpPhysicsInterface::createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)__formal;
    uint8_t * a2 = (uint8_t *)&rootContainer;
    char *v1;
    uint8_t *v2;
    uint8_t * v3;
    uint8_t *this_00;
    uint8_t *v4;

    v1 = ((char *)(((hkClass *)((uint8_t *)&DAT_145b07570))->getName()));
    v2 = ((uint8_t *)(((hkRootLevelContainer *)(a2))->findObjectByType((char const *)(v1), (void const *)((uint8_t *)0x0))));
    if (v2 != (uint8_t *)0x0) {
        hknpRagdollUtils::optimizeInertias((hknpPhysicsSystemData *)(v2), 1.5f);
        v3 = TlsGetValue(DAT_145b02960);
        this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)((int64_t)v3 + 0x58) + 8)))(*(int64_t **)((int64_t)v3 + 0x58),0x60);
        if (this_00 != (uint8_t *)0x0) {
            v4 = (uint8_t *)FUN_141735f50(this_00,self,(uint8_t *)v2);
            return (hkbRagdollInterface *)(v4);
        }
    }
    else {
        uint8_t s228[32];
        uint8_t s208 [512];
        FUN_1416de070(s228,s208,0x200);
        FUN_14174d030((uint8_t *)s228,"Could not find ragdoll data in root level container.");
        FUN_1416ddfb0(0xabbae4d0,s208,"hkbnpPhysicsInterface.cpp",0x1a9);
        FUN_1416de130(s228);
    }
    return (hkbRagdollInterface *)((uint8_t *)0x0);
}
}   // namespace f4m_1418d4d80
