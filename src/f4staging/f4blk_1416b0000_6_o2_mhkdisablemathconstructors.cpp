// src/f4staging/f4blk_1416b0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416b6920
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416b6920 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpManifoldCollisionCache;
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
extern const unsigned DAT_142dc0c58[];

namespace hkBlockStreamBase {
class Stream;
struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    Stream* m_blockStream;
    hkUint8 m_data[4064];
};
class Reader {
protected:
    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
    const void* advanceToNewBlock();

public:
    void advance(int sizeOf) {
        if (--m_numElementsToReadInThisBlock > 0)
            m_currentByteLocation += sizeOf;
        else
            advanceToNewBlock();
    }
};
class Writer {
protected:
    Stream* m_blockStream;
    Block* m_currentBlock;
    int m_currentByteLocation;
    int m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator* m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
    void* allocateAndAccessNewBlock();

public:
    void* reserve(int sizeOf) {
        if (m_currentByteLocation + sizeOf <= int(sizeof(m_currentBlock->m_data)))
            return m_currentBlock->m_data + m_currentByteLocation;
        return allocateAndAccessNewBlock();
    }
    Block* getCurrentBlock() const { return m_currentBlock; }
    void advance(int sizeOf) {
        m_currentByteLocation += sizeOf;
        ++m_currentBlockNumElems;
    }
};
} // namespace hkBlockStreamBase

class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        void add(int numPoints) {
            totalBytes += 4 * (numPoints + 1);
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    SolveStateInfo m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct JacModHdr {
    unsigned m_bodyFlags;
    hkUint8 m_modTypes;
    hkUint8 m_pad1[11];
    int surfaceVelocityOffset() const { return m_modTypes ? 16 : 0; }
    int inertiaFactorOffset() const {
        return surfaceVelocityOffset() + int((hkUlong(m_modTypes) << 3) & 16);
    }
    int manifoldDataOffset() const { return inertiaFactorOffset() + int((hkUlong(m_modTypes) << 4) & 16); }
    const hkQuadReal* getJacModSurfaceVel() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), surfaceVelocityOffset());
    }
    hkQuadReal* getJacModSurfaceVel() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), surfaceVelocityOffset());
    }
    const hkQuadReal* getJacModInertiaFactor() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), inertiaFactorOffset());
    }
    hkQuadReal* getJacModInertiaFactor() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), inertiaFactorOffset());
    }
    const hkQuadReal* getJacModMfoldData() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), manifoldDataOffset());
    }
    hkQuadReal* getJacModMfoldData() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), manifoldDataOffset());
    }
};
} // namespace hknpStreamContactSolverTypes

struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes;
    hkUint8 m_manifoldType, m_clipImpulseFraction, m_padding0;
    unsigned m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
    typedef hknpStreamContactSolverTypes::JacModHdr JacModHdr;
    static int modifierSize(hkUint8 modTypes) {
        return modTypes ? int(sizeof(JacModHdr) + ((modTypes & 1) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 2) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 28) ? sizeof(hkVector4f) : 0))
                        : 0;
    }
    static int baseSize(int numPoints) { return (numPoints + 2) * 32; }
    static int sizeOf(int numPoints, hkUint8 frictionType, hkUint8 modTypes) {
        hkLong frictionSize = DAT_142dc0c58[frictionType];
        int modSize = modifierSize(modTypes);
        int contactSize = baseSize(numPoints);
        return int(contactSize + frictionSize + modSize);
    }
    const hkQuadReal* getJacAng() const { return reinterpret_cast<const hkQuadReal*>(this + 1); }
    hkQuadReal* getJacAng() { return reinterpret_cast<hkQuadReal*>(this + 1); }
    const hkQuadReal* getJacFriction() const {
        return reinterpret_cast<const hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    hkQuadReal* getJacFriction() {
        return reinterpret_cast<hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    const JacModHdr* getJacModHdr() const {
        return hkAddByteOffset(reinterpret_cast<const JacModHdr*>(this),
                               baseSize(m_numPoints) + int(DAT_142dc0c58[m_frictionType]));
    }
    JacModHdr* getJacModHdr() {
        return hkAddByteOffset<JacModHdr>(reinterpret_cast<JacModHdr*>(this),
                                          baseSize(m_numPoints) + int(DAT_142dc0c58[m_frictionType]));
    }
};

class hknpStreamContactSolver {
public:
    static hknpStreamContactJacobian* copyJacobianIntoStream(const void*, hknpManifoldCollisionCache*, int,
                                                             hkUint8, hkUint8,
                                                             hknpCsUint8Reader* __restrict,
                                                             hknpCsContactJacWriter* __restrict,
                                                             hkBlockStreamBase::Block**);
};

// src: PC_PDB_2019 0x1416b6920
hknpStreamContactJacobian* hknpStreamContactSolver::copyJacobianIntoStream(
    const void* jacobian, hknpManifoldCollisionCache* collisionCacheInMainMemory, int numPoints,
    hkUint8 frictionType, hkUint8 modTypes, hknpCsUint8Reader* __restrict jacReader,
    hknpCsContactJacWriter* __restrict jacWriter, hkBlockStreamBase::Block** startOfBlockOut) {
    const hknpStreamContactJacobian* oldJh = static_cast<const hknpStreamContactJacobian*>(jacobian);
    const int sizeBytesNew = hknpStreamContactJacobian::sizeOf(numPoints, frictionType, modTypes);
    const int sizeBytesOld =
        hknpStreamContactJacobian::sizeOf(oldJh->m_numPoints, oldJh->m_frictionType, oldJh->m_modTypes);
    // The writer reserves a separate record for the new Jacobian.
    hknpStreamContactJacobian* __restrict newJh =
        static_cast<hknpStreamContactJacobian*>(jacWriter->reserve(sizeBytesNew));
    jacWriter->m_solveStateInfo.add(numPoints);

    if (oldJh->m_numPoints == numPoints && oldJh->m_frictionType == frictionType &&
        oldJh->m_modTypes == modTypes) {
        hkString::memCpy16NonEmpty(newJh, oldJh, sizeBytesNew >> 4);
    } else {
        hkString::memCpy16NonEmpty(newJh, oldJh, 4);
        newJh->m_numPoints = static_cast<hkUint8>(numPoints);
        newJh->m_frictionType = frictionType;
        newJh->m_modTypes = modTypes;
        hkString::memCpy16NonEmpty(newJh->getJacAng(), oldJh->getJacAng(),
                                   int(hkUlong(oldJh->m_numPoints) * 32 / sizeof(hkVector4f)));
        if (oldJh->m_frictionType && frictionType) {
            hkString::memCpy16NonEmpty(newJh->getJacFriction(), oldJh->getJacFriction(), 9);
        }

        const hkUint8 oldModTypes = oldJh->m_modTypes;
        if (oldModTypes && modTypes) {
            typedef hknpStreamContactJacobian::JacModHdr Header;
            hkString::memCpy16NonEmpty(newJh->getJacModHdr(), oldJh->getJacModHdr(), 1);

            // Each header describes the offsets of its own modifier blocks.
            const Header* oldJmh = oldJh->getJacModHdr();
            Header* newJmh = newJh->getJacModHdr();
            newJmh->m_modTypes = modTypes;
            const hkUint8 common = oldModTypes & modTypes;
            if (common & 2)
                hkString::memCpy16NonEmpty(newJmh->getJacModSurfaceVel(), oldJmh->getJacModSurfaceVel(), 1);
            if (common & 1)
                hkString::memCpy16NonEmpty(newJmh->getJacModInertiaFactor(),
                                           oldJmh->getJacModInertiaFactor(), 1);
            if (common & 28)
                hkString::memCpy16NonEmpty(newJmh->getJacModMfoldData(), oldJmh->getJacModMfoldData(), 1);
        }
    }

    newJh->m_manifoldCache = collisionCacheInMainMemory;
    if (startOfBlockOut)
        *startOfBlockOut = jacWriter->getCurrentBlock();
    jacWriter->advance(sizeBytesNew);
    if (jacReader)
        jacReader->advance(sizeBytesOld);
    return newJh;
}
}   // namespace f4m_1416b6920
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
