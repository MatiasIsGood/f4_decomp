// src/f4staging/f4blk_141e10000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e1bb90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e1bb90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern __declspec(thread) unsigned int DAT_146a8c9c0;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyID;
        unsigned short materialID;
        unsigned shapeKey, filterInfo;
        unsigned __int64 userData;
    };
    hkVector4f position, normal;
    float fraction;
    BodyInfo queryBody, hitBody;
    unsigned queryType, hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject {
protected:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
protected:
    hkInplaceArray<hknpCollisionResult,10> m_hits;
};
class bhkWorld;
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    unsigned CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    void filterOutEdgeHits();
};

// src: PC_PDB_2019 0x141e1bb90
void bhkCharacterPointCollector::filterOutEdgeHits() {
    MemoryContextScope context(0x39);
    if (!m_hits.getSize()) return;
    for (int hit = m_hits.getSize() - 1; hit > 0; --hit) {
        for (int face = hit - 1; face--;) {
            const hknpCollisionResult& edge = m_hits[hit];
            const hknpCollisionResult& faceHit = m_hits[face];
            bool occluded = false;
            if (faceHit.queryBody.userData == 1 && edge.queryBody.userData != 1) {
                hkVector4f delta;
                delta.setSub(faceHit.position, edge.position);
                occluded = delta.dot<3>(faceHit.normal).getReal() > 0.0f;
            }
            if (occluded) {
                m_hits.removeAt(hit);
                break;
            }
        }
    }
    if (pStartCollector) {
        for (int face = pStartCollector->getNumHits(); face--;) {
            for (int hit = m_hits.getSize(); hit--;) {
                const hknpCollisionResult& edge = m_hits[hit];
                const hknpCollisionResult& faceHit = pStartCollector->getHits()[face];
                bool occluded = false;
                if (faceHit.queryBody.userData == 1 && edge.queryBody.userData != 1) {
                    hkVector4f delta;
                    delta.setSub(faceHit.position, edge.position);
                    occluded = delta.dot<3>(faceHit.normal).getReal() > 0.0f;
                }
                if (occluded)
                    m_hits.removeAt(hit);
            }
        }
    }
}
}   // namespace f4m_141e1bb90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
