// src/f4staging/f4blk_141750000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141752740
namespace f4m_141752740 {
// src: PC_PDB_2019 0x141752740
// Havok/Physics/Internal/Dynamics/Motion/hknpMotionUtil.cpp: moves a motion to the space-splitter cell its
// center of mass is now in, re-registering it as active in the new cell and updating all attached bodies.

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    float m_quad[4];
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
    unsigned int value() const { return m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
};

// src: PC_PDB_2019 (hknpMotionId)
struct hknpMotionId
{
    unsigned int m_value;
};

typedef unsigned char hknpCellIndex;

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkFlags<FlagsEnum, hkUint32>)
struct hkFlags
{
    unsigned int get(unsigned int mask) const { return m_storage & mask; }
    void orWith(unsigned int mask) { m_storage |= mask; }

    unsigned int m_storage;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    enum FlagsEnum
    {
        IS_ACTIVE = 0x8,
        TEMP_REBUILD_COLLISION_CACHES = 0x1000
    };

    char m_pad[0x40];
    hkFlags m_flags;                        // 0x40
    char m_pad2[0x20];
    hknpBodyId m_nextAttachedBodyId;        // 0x64
    char m_pad3[0x28];
};

// src: PC_PDB_2019 (hknpMotion, reduced)
class hknpMotion
{
public:
    const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    bool isActive() const { return m_solverId != 0 && m_solverId != 0x7fffffff; }

    hkVector4f m_centerOfMassAndMassFactor;     // 0x00
    char m_pad[0x18];
    hknpBodyId m_firstAttachedBodyId;           // 0x28
    unsigned int m_solverId;                    // 0x2c
    char m_pad2[0xe];
    hknpCellIndex m_cellIndex;                  // 0x3e
    unsigned char m_spaceSplitterWeight;        // 0x3f
    hkVector4f m_linearVelocity;                // 0x40
    hkVector4f m_angularVelocity;               // 0x50
    hkVector4f m_previousStepLinearVelocity;    // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};

// src: PC_PDB_2019 (hknpBodyManager, reduced)
class hknpBodyManager
{
public:
    char m_pad[0x10];
    hkArray<hknpBody> m_bodies;                         // 0x10
    char m_pad2[0x58];
    hkArray<hknpCellIndex> m_bodyIdToCellIndexMap;      // 0x78
};

// src: PC_PDB_2019 (hknpMotionManager, reduced)
class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    __forceinline void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hknpCellIndex newCellIndex)
    {
        if (newCellIndex != motion.m_cellIndex)
        {
            if (motion.isActive())
            {
                removeActiveMotion(motion, motionId);
                motion.m_cellIndex = newCellIndex;
                addActiveMotion(motion, motionId);
            }
            else
            {
                motion.m_cellIndex = newCellIndex;
            }

            const hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
            hknpBodyId bodyId = firstBodyId;
            hknpBodyManager* bodyManager = m_bodyManager;
            do
            {
                hknpBody& body = bodyManager->m_bodies[bodyId.value()];
                if (body.m_flags.get(hknpBody::IS_ACTIVE))
                {
                    bodyManager->m_bodyIdToCellIndexMap[bodyId.value()] = newCellIndex;
                }
                body.m_flags.orWith(hknpBody::TEMP_REBUILD_COLLISION_CACHES);
                bodyId = body.m_nextAttachedBodyId;
            } while (bodyId != firstBodyId);
        }
    }

    hknpBodyManager* m_bodyManager;     // 0x00
};

// src: PC_PDB_2019 (hknpDynamicSpaceSplitter)
class hknpDynamicSpaceSplitter;
// src: PC_PDB_2019 (hknpGridSpaceSplitter)
class hknpGridSpaceSplitter;

// src: PC_PDB_2019 (hknpSpaceSplitter, reduced)
class hknpSpaceSplitter
{
public:
    enum SpaceSplitterType
    {
        TYPE_SINGLE = 0,
        TYPE_DYNAMIC = 1,
        TYPE_GRID = 2
    };

    int getCellIdx(const hkVector4f& pos) const;

    char m_pad[0x18];
    SpaceSplitterType m_type;           // 0x18
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

__forceinline int hknpSpaceSplitter::getCellIdx(const hkVector4f& pos) const
{
    int cellIdx = 0;
    if (m_type != TYPE_SINGLE)
    {
        if (m_type == TYPE_DYNAMIC)
        {
            static_cast<const hknpDynamicSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
        else if (m_type == TYPE_GRID)
        {
            static_cast<const hknpGridSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
    }
    return cellIdx;
}

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    char m_pad[0xd8];
    hknpMotionManager m_motionManager;      // 0x0d8
    char m_pad2[0x90];
    hknpSpaceSplitter* m_spaceSplitter;     // 0x170
};

// src: PC_PDB_2019 (hknpMotionUtil)
class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
};

void hknpMotionUtil::updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId)
{
    int cellIdx = world->m_spaceSplitter->getCellIdx(motion->getCenterOfMassInWorld());
    if (cellIdx != motion->m_cellIndex)
    {
        world->m_motionManager.updateCellIdx(*motion, motionId, hknpCellIndex(cellIdx));
    }
}
}   // namespace f4m_141752740

// @f4 0x141752d60
namespace f4m_141752d60 {
struct SolverVelocity_141752d60
{
    __m128 unk00; 
    __m128 unk10; 
};

// src: PC_PDB_2019 0x141752d60
void FUN_141752d60(SolverVelocity_141752d60* solverVelsOut, SolverVelocity_141752d60* solverSumVelsOut, int numPadding)
{
    SolverVelocity_141752d60* vel = solverVelsOut;
    SolverVelocity_141752d60* sum = solverSumVelsOut;
    for (int i = 0; i < numPadding; ++i)
    {
        (&vel->unk10)[-1] = _mm_setzero_ps();
        (&vel->unk10)[0] = _mm_setzero_ps();
        (&sum->unk10)[-1] = _mm_setzero_ps();
        (&sum->unk10)[0] = _mm_setzero_ps();
        ++vel;
        ++sum;
    }
}
}   // namespace f4m_141752d60

// @f4 0x141752eb0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141752eb0 {
extern "C" {
extern const __m128 DAT_143828450[];
}
#define g_vectorfConstants DAT_143828450

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    uint8_t _pad20[96];
};

class hknpInternalMotionUtil {
public:
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linVel,
        hkMxVector<N>& angVel,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& massCenterOut,
        hknpMotion* __restrict* motionsInOut);
};

// src: PC_PDB_2019 0x141752eb0
template <>
void hknpInternalMotionUtil::_integrateMotionTransform<1>(
    hkMxVector<1>& linVel,
    hkMxVector<1>& angVel,
    const hkSimdFloat32& deltaTime,
    hkMxVector<1>& massCenterOut,
    hknpMotion* __restrict* motionsInOut) {
    enum {
        kMassCenterOffset = 0,
        kOrientationOffset = 16
    };

    hkSimdFloat32 halfDeltaTime = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkMxQuaternion<1> dq;
    dq.setMul(angVel, hkMxSinglef<1>(halfDeltaTime));

    hkMxSinglef<1> h;
    h.setConstant<HK_QUADREAL_1>();
    dq.setW(h);

    hkMxQuaternion<1> orientation;
    orientation.gatherWithOffset<kOrientationOffset>((const void**)motionsInOut);
    orientation.setMulQ(orientation, dq);
    orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    massCenterOut.gatherWithOffset<kMassCenterOffset>((const void**)motionsInOut);
    massCenterOut.addMul(linVel, hkMxSinglef<1>(deltaTime));

    orientation.scatterWithOffset<kOrientationOffset>((void**)motionsInOut);
    massCenterOut.scatterWithOffset<kMassCenterOffset>((void**)motionsInOut);
}
}   // namespace f4m_141752eb0
#pragma pop_macro("g_vectorfConstants")
