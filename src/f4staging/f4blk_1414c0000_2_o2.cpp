// src/f4staging/f4blk_1414c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <stdint.h>

// @f4 0x1414c2060
namespace f4m_1414c2060 {
struct Object;

struct Object
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
};

void FUN_1414b2a10(void*);

void FUN_1414c2060(Object* apArg1)
{
    FUN_1414b2a10(&apArg1->m690);
}
}   // namespace f4m_1414c2060

// @f4 0x1414c2080
namespace f4m_1414c2080 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// Callees of the target, declared by the names the pack gives them.
int FUN_141655100(const void* a, const void* b, int n);  // hkString::memCmp
void FUN_141751150(void* body, const void* motion, const void* quality,
                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                   void* intSpaceUtil);                 // hknpMotionUtil::calcSweptBodyAabb

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414c2080
struct hknpMotionId
{
	int m_value;
};

class hknpMotion;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual float calcMinAngleBetweenFaces() const;        // +0x80

    unsigned char m_unknown008[8];
    unsigned char m_flags;                                 // 0x10
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                        // 0x00
    unsigned int m_supportedFlags;                         // 0x04
    unsigned int m_requestedFlags;                         // 0x08
    float m_contactCachingRelativeMovementThreshold;        // 0x0c
};

struct hknpBodyQualityLibrary
{
    hknpBodyQuality m_qualities[1];                         // two reserved entries precede the first real quality
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* q);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    hkTransformf m_transform;                              // 0x00
    unsigned int m_flags;                                  // 0x40
    unsigned int m_collisionFilterInfo;                     // 0x44
    const hknpShape* m_shape;                               // 0x48
    hkAabb16 m_aabb;                                       // 0x50
    unsigned int m_id;                                     // 0x60
    hknpBodyId m_nextAttachedBodyId;                        // 0x64
    hknpMotionId m_motionId;                                // 0x68
    int m_broadPhaseId;                                    // 0x6c
    unsigned short m_materialId;                            // 0x70
    unsigned char m_qualityId;                              // 0x72
    unsigned char m_timAngle;                               // 0x73
    unsigned short m_maxTimDistance;                        // 0x74
    unsigned short m_maxContactDistance;                    // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;     // 0x7c
    unsigned char m_spuFlags;                              // 0x7e
    unsigned char m_shapeSizeDiv16;                         // 0x7f
    unsigned long long m_motionToBodyRotation;              // 0x80
    unsigned long long m_userData;                         // 0x88
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                 // 0x00
    hkQuaternionf m_orientation;                            // 0x10
    hkHalf m_inverseInertia[4];                             // 0x20
    hknpBodyId m_firstAttachedBodyId;                       // 0x28
    unsigned int m_solverId;                                // 0x2c
    unsigned char m_unknown030[0x0a];
    hkHalf m_maxLinearAccelerationDistancePerStep;          // 0x3a
    hkHalf m_maxRotationToPreventTunneling;                 // 0x3c
    unsigned char m_unknown03e[2];
    hkVector4f m_linearVelocity;                            // 0x40
    unsigned char m_unknown050[0x30];
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;                              // 0x00
    hkVector4f m_bitOffsetHigh;                             // 0x10
    hkVector4f m_bitScale;                                  // 0x20
    hkVector4f m_bitScaleInv;                               // 0x30
    hkAabb m_aabb;                                         // 0x40
    hkIntSpaceUtil(const hkIntSpaceUtil& rhs_) : m_bitOffsetLow(rhs_.m_bitOffsetLow), m_bitOffsetHigh(rhs_.m_bitOffsetHigh), m_bitScale(rhs_.m_bitScale), m_bitScaleInv(rhs_.m_bitScaleInv), m_aabb(rhs_.m_aabb) {  }
    hkIntSpaceUtil() {}
};

// src: PC_PDB_2019 0x1414c2080
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyManager
{
    unsigned char m_unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
    unsigned char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpMotionManager
{
    unsigned char m_unknown000[8];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions; // 0x08
    unsigned char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpWorldSignals
{
    unsigned char m_unknown000[0x88];
    unsigned char m_bodyChanged[0x60];
};

// src: PDB 1.10.155
class hknpWorld
{
protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* __restrict worldQbody);

public:
    unsigned char m_unknown000[0x10];
    hknpBodyManager m_bodyManager;                         // 0x10
    hknpMotionManager m_motionManager;                     // 0xd8
    unsigned char m_unknown120[0x60];
    hkIntSpaceUtil m_intSpaceUtil;                         // 0x180
    hkSimdFloat32 m_collisionTolerance;                     // 0x1e0
    unsigned char m_unknown1f0[0x140];
    hknpSolverInfo m_solverInfo;                            // 0x330
    unsigned char m_unknown470[0x40];
    hknpWorldSignals m_signals;                             // 0x4b0
    unsigned char m_unknown598[0x40];
    hknpBodyQualityLibrary* m_qualityLibrary;               // 0x5d8
    unsigned char m_unknown5e0[0xb0];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690
};

struct CheckSlot { hknpThreadSafetyCheck* p; };

struct QualitySlot { hknpBodyQualityLibrary* p; };

// src: PC_PDB_2019 0x1414c2080
void hknpWorld::addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody)
{
    CheckSlot checkSlot = { &m_threadSafetyCheck };

    checkSlot.p->acquireReadAccess();
    checkSlot.p->releaseReadAccess();

    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    const int motionIndex = motionId.m_value;

    checkSlot.p->acquireWriteAccess();
    hknpMotion& motion = m_motionManager.m_motions[motionIndex];
    checkSlot.p->releaseWriteAccess();

    const int firstIdx = motion.m_firstAttachedBodyId.m_value;
    int finalMotionId = motionId.m_value;
    body.m_motionId.m_value = finalMotionId;
    if (firstIdx == 0x7fffffff)
    {
        hknpBodyId nextBodyId = bodyId;
        motion.m_firstAttachedBodyId = nextBodyId;
        body.m_nextAttachedBodyId = nextBodyId;
    }
    else
    {
        hknpBody& firstBody = m_bodyManager.m_bodies[firstIdx];
        body.m_nextAttachedBodyId = firstBody.m_nextAttachedBodyId;
        firstBody.m_nextAttachedBodyId = bodyId;
        finalMotionId = motionId.m_value;
    }
    body.m_motionId.m_value = finalMotionId;

    int inertiaCmp;
    {
        hkUint32 zeroInertia[2] = { 0, 0 };
        inertiaCmp = FUN_141655100(motion.m_inverseInertia, zeroInertia, 8);
    }
    if (inertiaCmp != 0 || motion.m_solverId == 0)
    {
        body.m_flags &= ~4u;
    }
    else
    {
        body.m_flags |= 4u;
    }

    checkSlot.p->acquireReadAccess();
    QualitySlot qualitySlot = { m_qualityLibrary };
    checkSlot.p->releaseReadAccess();

    hknpBodyQuality& quality = qualitySlot.p->m_qualities[(unsigned __int64)body.m_qualityId + 2];
    if ((quality.m_requestedFlags & 0x10000) != 0)
    {
        const hknpShape* shape = body.m_shape;
        if ((shape->m_flags & 1) != 0)
        {
            float maxAng = motion.m_maxRotationToPreventTunneling;
            float current = motion.m_maxRotationToPreventTunneling;
            float minAngle = shape->calcMinAngleBetweenFaces();
            current = hkMath::min2(current, hkMath::min2(maxAng, hkMath::max2(minAngle * 0.5f, 0.05f)));
            motion.m_maxRotationToPreventTunneling = current;
        }
    }

    const float zero = 0.0f;
    if (!(body.m_transform.getTranslation()(3) <= zero))
    {
        hkSimdFloat32 maxLinearAcceleration;
        maxLinearAcceleration.load<1>(&motion.m_maxLinearAccelerationDistancePerStep);
        hkSimdFloat32 limit;
        limit.setFromFloat(body.m_transform.getTranslation()(3));
        maxLinearAcceleration.setMin(maxLinearAcceleration, limit);
        maxLinearAcceleration.store<1>(&motion.m_maxLinearAccelerationDistancePerStep);
    }

    hkQuaternionf q;
    if (worldQbody != nullptr)
        q = *worldQbody;
    else
        q.set(body.m_transform.getRotation());

    body.updateMotionToBodyTransform(motion, &q);

    if (body.m_broadPhaseId + 1 != 0)
        FUN_141751150(&body, &motion, &quality, m_collisionTolerance, m_solverInfo, &m_intSpaceUtil);

    body.updateComCenteredBoundingRadius(motion);

    hkSimdFloat32 speed = motion.m_linearVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 timDistance;
    timDistance.setMul(m_solverInfo.m_distanceToLinearTim, m_solverInfo.m_deltaTime);
    timDistance.mul(speed);
    timDistance.storeSaturateUint16(&body.m_maxTimDistance);
}
}   // namespace f4m_1414c2080

// @f4 0x1414c2440
namespace f4m_1414c2440 {
// The number of a body.
struct BodyId {
    int value() const { return m_value; }

    int m_value;
};

// The number of a setting a body is given.
struct SettingId {
    uint32_t value() const { return m_value; }

    uint32_t m_value;
};

// A body of the world; 128 bytes.
struct Body {
    enum { InvalidId = 0x7FFFFFFF };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The bodies of the world.
struct BodyManager {
    void FUN_14175fd10(Body* body, BodyId id);

    uint64_t unk00;
    Body* m_bodies;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
};

// What is kept for each body beside the body itself.
struct BodyRecord {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t setting;
    uint8_t state;
    uint32_t unk0C;
};

// The table of the records.
struct BodyRecordTable {
    uint64_t unk00;
    BodyRecord* m_records;
};

// The part of the world that is told about a changed setting.
struct SettingListener {
    void FUN_1416e4f10(SettingId setting);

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
};

// A guard entered and left around the change.
struct ChangeGuard {
    void FUN_1414b2700();
    void FUN_1414b28c0();
};

// The simulation world.
struct World {
    void FUN_1414c2440(SettingId setting, BodyId id);

    uint64_t unk00;
    uint64_t unk08;
    SettingListener m_listener;
    BodyManager m_bodyManager;
    BodyRecordTable* m_recordTable;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    ChangeGuard m_guard;
};

// Gives a body a new setting: stores it in the body's record, resets the record's state unless it is unset, and
// tells the body manager and the listener.
void World::FUN_1414c2440(SettingId setting, BodyId id)
{
    BodyRecord& record = m_recordTable->m_records[id.value()];
    record.setting = static_cast<uint8_t>(setting.value() & 3);
    if (record.state != 0xFF) {
        record.state = 0;
    }

    int index = id.value();
    m_guard.FUN_1414b2700();
    Body* body = &m_bodyManager.m_bodies[index];
    m_guard.FUN_1414b28c0();
    if (body->unk2C == Body::InvalidId) {
        m_bodyManager.FUN_14175fd10(body, id);
    }
    m_listener.FUN_1416e4f10(setting);
}
}   // namespace f4m_1414c2440

// @f4 0x1414c24f0
namespace f4m_1414c24f0 {
uint64_t FUN_1414b2500(uint64_t);
uint64_t FUN_1414b2640(uint64_t);
uint64_t FUN_1416e5010(uint64_t, uint32_t);
uint64_t FUN_1416e4e80(uint64_t, uint32_t);

void FUN_1414c24f0(uint64_t arg1, uint64_t arg2)
{
    FUN_1414b2500((arg1 + 0x690));
    FUN_1414b2640(arg1 + 0x690);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x40);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(arg2 + 0x60);
    if (!((value3 & 8) == 0)) {
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x64);
        if (!(value5 != static_cast<uint32_t>(static_cast<int64_t>(value4)))) {
            FUN_1416e4e80(arg1 + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
            return;
        }
        FUN_1416e5010(arg1 + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        *reinterpret_cast<uint32_t*>(value7 + ((static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8)) * 8) + 0x78) = 0x7fffffff;
        return;
    }
    return;
}
}   // namespace f4m_1414c24f0

// @f4 0x1414c2590
namespace f4m_1414c2590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1414c2590()
{
}
}   // namespace f4m_1414c2590

// @f4 0x1414c25a0
namespace f4m_1414c25a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1414c25a0()
{
}
}   // namespace f4m_1414c25a0

// @f4 0x1414c25b0
namespace f4m_1414c25b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1414c25b0()
{
}
}   // namespace f4m_1414c25b0

// @f4 0x1414c25c0
namespace f4m_1414c25c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1414c25c0()
{
}
}   // namespace f4m_1414c25c0

// @f4 0x1414c25d0
namespace f4m_1414c25d0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1414c25d0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1414c25d0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1414c25d0
}   // namespace f4m_1414c25d0

// @f4 0x1414c2f30
namespace f4m_1414c2f30 {
void FUN_1415807a0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2f30(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_1415807a0(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f30

// @f4 0x1414c2f50
namespace f4m_1414c2f50 {
void FUN_141602d80(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2f50(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141602d80(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f50

// @f4 0x1414c2f70
namespace f4m_1414c2f70 {
void FUN_1414e7050(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2f70(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_1414e7050(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f70

// @f4 0x1414c2f90
namespace f4m_1414c2f90 {
void FUN_141543450(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2f90(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141543450(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f90

// @f4 0x1414c2fb0
namespace f4m_1414c2fb0 {
void FUN_141523020(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2fb0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141523020(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2fb0

// @f4 0x1414c2fd0
namespace f4m_1414c2fd0 {
void FUN_141580170(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2fd0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141580170(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2fd0

// @f4 0x1414c2ff0
namespace f4m_1414c2ff0 {
void FUN_141580ca0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1414c2ff0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141580ca0(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2ff0
