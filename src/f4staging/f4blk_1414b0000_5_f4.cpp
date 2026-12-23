// src/f4staging/f4blk_1414b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414b5ca0
namespace f4m_1414b5ca0 {
struct hknpBodyId
{
    int m_value;
};

struct hknpCollisionFlags
{
    unsigned int m_value;

    unsigned int get() { m_value &= 0xfffffff0u; return m_value; }
};

struct hknpBody
{
    unsigned char m_padding00_40[0x40];
    unsigned int m_collisionFlags;
    unsigned char m_padding44_90[0x90 - 0x44];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class SignalBase
{
public:
    virtual ~SignalBase();
    virtual void op1();
    virtual void op2();
    virtual void fire(hknpBodyId* bodyId, int value);
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x178 - 0x10 - sizeof(hknpBodyManager)];
    SignalBase* m_signal;
    unsigned char m_mid2[0x538 - 0x178 - sizeof(SignalBase*)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid3[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5ca0
void hknpWorld::enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    unsigned int enabled = enabledFlags.get();
    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned int oldFlags = body.m_collisionFlags;
    if ((oldFlags & enabled) != enabled)
    {
        body.m_collisionFlags = oldFlags | enabled;
        m_signal->fire(&bodyId, 1);
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace f4m_1414b5ca0

// @f4 0x1414b5d60
namespace f4m_1414b5d60 {
struct hknpBodyId
{
    int m_value;
};

struct hknpCollisionFlags
{
    unsigned int m_value;

    unsigned int get() { m_value &= 0xfffffff0u; return m_value; }
};

struct hknpBody
{
    unsigned char m_padding00_40[0x40];
    unsigned int m_collisionFlags;
    unsigned char m_padding44_90[0x90 - 0x44];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class SignalBase
{
public:
    virtual ~SignalBase();
    virtual void op1();
    virtual void op2();
    virtual void fire(hknpBodyId* bodyId, int value);
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x178 - 0x10 - sizeof(hknpBodyManager)];
    SignalBase* m_signal;
    unsigned char m_mid2[0x538 - 0x178 - sizeof(SignalBase*)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid3[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5d60
void hknpWorld::disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    unsigned int disabled = disabledFlags.get();
    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned int oldFlags = body.m_collisionFlags;
    if (oldFlags & disabled)
    {
        body.m_collisionFlags = oldFlags & ~disabled;
        m_signal->fire(&bodyId, 1);
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace f4m_1414b5d60

// @f4 0x1414b5e20
namespace f4m_1414b5e20 {
struct hknpBodyId
{
    int m_value;
};

struct hknpBody
{
    enum SpuFlagsEnum
    {
    };

    unsigned char m_padding00_7E[0x7e];
    unsigned char m_spuFlags;
    unsigned char m_padding7F_90[0x90 - 0x7f];
};

template <typename ENUM, typename STORAGE>
struct hkFlags
{
    STORAGE m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

enum hknpWorld_RebuildCachesMode
{
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x538 - 0x10 - sizeof(hknpBodyManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid2[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void enableBodySpuFlags(hknpBodyId bodyId,
                            hkFlags<hknpBody::SpuFlagsEnum, unsigned char> enabledFlags,
                            RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5e20
void hknpWorld::enableBodySpuFlags(hknpBodyId bodyId,
                                   hkFlags<hknpBody::SpuFlagsEnum, unsigned char> enabledFlags,
                                   RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);

    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned char oldFlags = body.m_spuFlags;
    unsigned char enabled = enabledFlags.m_value;
    if ((oldFlags & enabled) != enabled)
    {
        body.m_spuFlags = oldFlags | enabled;
        if (cacheBehavior == REBUILD_CACHES)
        {
            rebuildBodyCollisionCaches(bodyId);
        }
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace f4m_1414b5e20

// @f4 0x1414b5ec0
namespace f4m_1414b5ec0 {
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

struct hknpBody
{
    enum SpuFlagsEnum { SPU_DUMMY = 0 };
    char pad00[0x7e];
    unsigned char m_spuFlags;       // 0x7e
    char pad7f[0x90 - 0x7f];
};

template <class E, class S>
struct hkFlags
{
    S m_storage;
    bool anyIsSet(hkFlags o) const { return (m_storage & o.m_storage) != 0; }
};

class hknpWorld;

template <class A, class B>
class hkSignal2
{
public:
    void fire(A a, B b);
};

class hknpBodyManager
{
public:
    char pad00[0x10];
    hknpBody* m_bodies;             // 0x10
    char pad18[0xd8 - 0x18];
};

class hknpWorld
{
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES, DONT_REBUILD_COLLISION_CACHES };
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void disableBodySpuFlags(hknpBodyId bodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char> disabledFlags, RebuildCachesMode cacheBehavior);

    char pad00[0x10];
    hknpBodyManager m_bodyManager;  // 0x10
    char padE8[0x4b0 - 0xe8];
    char padSig[0x538 - 0x4b0];
    hkSignal2<hknpWorld*, hknpBodyId> m_sig;    // 0x538
    char pad539[0x690 - 0x539];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414b5ec0
void hknpWorld::disableBodySpuFlags(hknpBodyId bodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char> disabledFlags, RebuildCachesMode cacheBehavior)
{
    WriteAccessGuard guard(m_threadSafetyCheck);
    hknpBody& body = m_bodyManager.m_bodies[(int)bodyId.m_value];
    if (body.m_spuFlags & disabledFlags.m_storage)
    {
        body.m_spuFlags = body.m_spuFlags & ~disabledFlags.m_storage;
        if (cacheBehavior == REBUILD_COLLISION_CACHES)
        {
            rebuildBodyCollisionCaches(bodyId);
        }
        m_sig.fire(this, bodyId);
    }
}
}   // namespace f4m_1414b5ec0
