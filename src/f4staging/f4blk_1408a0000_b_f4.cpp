// src/f4staging/f4blk_1408a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1408ab830
namespace f4m_1408ab830 {
// Private declarations: the shared headers do not define these types yet.
struct PathPoint {
    float x, y, z;
    float tangent[3];
    float extra[12];
};

struct CurvePath {
    char reserved[0x90];
    PathPoint* points;
};

struct BSPathingLocation {
    float x, y, z;
    float rest[9];
    BSPathingLocation();
    ~BSPathingLocation();

};

float MeasurePathLength(const CurvePath& path, unsigned int from, unsigned int to) throw();

struct PathFollower {
    char reserved[0x170];
    CurvePath* curve;
    char reserved2[0x10];
    unsigned int index;
};

struct CombatPath {
    virtual void Slot0() throw();
    virtual void Slot1() throw();
    virtual void Slot2() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void Slot5() throw();
    virtual void Slot6() throw();
    virtual void Slot7() throw();
    virtual void Slot8() throw();
    virtual bool GetDestination(BSPathingLocation& destination) const throw();
    virtual bool GetPathDistance(float& arfPathDistance) const throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual PathFollower* GetFollower() const throw();
    void* fields[7];
    unsigned int eInternalState;
};

struct CombatCoveredPath : CombatPath {
    CombatPath* spCoveredPath;
    bool GetPathDistance(float& arfPathDistance) const;
};

// src: PC_PDB_2019 0x1408ab830
bool CombatCoveredPath::GetPathDistance(float& arfPathDistance) const
{
    bool result = false;
    if (!spCoveredPath) {
        if (eInternalState == 2)
            return CombatPath::GetPathDistance(arfPathDistance);
        return false;
    }
    {
        float fcoveredPathDistance = 0.0f;
        BSPathingLocation coveredPathDestination;
        if (spCoveredPath->GetPathDistance(fcoveredPathDistance) &&
            spCoveredPath->GetDestination(coveredPathDestination)) {
            PathFollower* follower = spCoveredPath->GetFollower();
            float length = MeasurePathLength(*follower->curve, follower->index, 0xFFFFFFFF);
            const PathPoint& p = follower->curve->points[follower->index];
            __m128 dx = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.x), _mm_load_ss(&p.x));
            __m128 dz = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.z), _mm_load_ss(&p.z));
            __m128 dy = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.y), _mm_load_ss(&p.y));
            float total = length + fcoveredPathDistance;
            __m128 sq = _mm_add_ss(_mm_add_ss(_mm_mul_ss(dx, dx), _mm_mul_ss(dy, dy)), _mm_mul_ss(dz, dz));
            arfPathDistance = _mm_cvtss_f32(_mm_sqrt_ps(sq)) + total;
            result = true;
        }
        return result;
    }
}
}   // namespace f4m_1408ab830
