// src/f4staging/f4blk_142560000_4_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

// @f4 0x1425643b0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1425643b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned (adds one item at the end, as the inlined adds show)
    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (static_cast<T*>(Allocator::data) + index) T(arItem);
        return index;
    }
    // src: reasoned (adds one item at the end without the failure check, as the first three inlined adds show)
    void PushBack(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        new (static_cast<T*>(Allocator::data) + index) T(arItem);
    }
};

// src: PC_PDB_2019 BSScrapArray<T> (decorated name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 AngleSinCos (bspathfinding/anglesincos.h)
struct AngleSinCos {
    AngleSinCos() {}   // src: reasoned
    AngleSinCos(float afAngle) { fCos = cosf(afAngle); fSin = sinf(afAngle); }   // src: reasoned (cosf then sinf, as the calls show)
    AngleSinCos(float afCos, float afSin) { fCos = afCos; fSin = afSin; }        // src: reasoned
    // src: reasoned (angle sum)
    AngleSinCos operator+(const AngleSinCos& arOther) const {
        AngleSinCos result;   // src: reasoned
        result.fSin = fSin * arOther.fCos + fCos * arOther.fSin;
        result.fCos = fCos * arOther.fCos - fSin * arOther.fSin;
        return result;
    }
    // src: reasoned (angle difference)
    AngleSinCos operator-(const AngleSinCos& arOther) const {
        AngleSinCos result;   // src: reasoned
        result.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        result.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return result;
    }
    // src: reasoned (quadrant 0..3 counter-clockwise)
    int GetQuadrant() const {
        int q = 0;
        if (!(fSin >= 0.0f))
            q = 3;
        if (fCos >= 0.0f)
            return q;
        return q ^ 1;
    }
    // src: reasoned (compares by quadrant, then by sine)
    bool operator>(const AngleSinCos& arOther) const {
        int q = GetQuadrant();
        int qOther = arOther.GetQuadrant();
        if (q < qOther)
            return false;
        if (q == qOther) {
            if ((q == 0 || q == 3) && !(fSin > arOther.fSin))
                return false;
            if ((q == 1 || q == 2) && fSin >= arOther.fSin)
                return false;
        }
        return true;
    }
    void DivideBy2();   // src: PC_PDB_2019 (map 0x1424d52a0)

    float fCos;
    float fSin;
};

extern float DAT_146595114;   // src: reasoned placeholder (45 degrees in radians, set by a startup initializer)

extern float DAT_143036304;   // src: reasoned placeholder (the smallest length the halving accepts, squared at use)

// src: reasoned (fast inverse square root, one Newton step)
inline float InvSqrtFast(float afValue)
{
    float fHalf = afValue * 0.5f;   // src: reasoned
    int iBits = *(int*)&afValue;    // src: reasoned
    iBits = 0x5f3759df - (iBits >> 1);
    afValue = *(float*)&iBits;
    afValue = afValue * (1.5f - fHalf * afValue * afValue);
    return afValue;
}

// src: PC_PDB_2019 AngleSinCos::DivideBy2 (map name of 0x1424d52a0), body from its disassembly
// @f4-second-body 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    float fHalfCos = fCos + 1.0f;   // src: reasoned (cosine plus one: the half angle's unscaled cosine)
    float fHalfSin = fSin;          // src: reasoned (the half angle's unscaled sine)
    float fLenSq = fHalfSin * fHalfSin + fHalfCos * fHalfCos;   // src: reasoned (squared length to normalize)
    float fInv = InvSqrtFast(fLenSq);   // src: reasoned
    if (fInv >= DAT_143036304 * DAT_143036304) {
        fCos = fInv * fHalfCos;
        fSin = fInv * fHalfSin;
    } else {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}

namespace VelocityObstacle {
namespace Utilities {

// src: PC_PDB_2019 VelocityObstacle::Utilities::EdgeData
struct EdgeData {
    NiPoint3 Edge;
    float fLength;
    float finvLength;
    bool bZeroLength;
};

// src: PC_PDB_2019 0x1425643b0
void AddVerticesForCorner(const EdgeData& arPrevEdge, const NiPoint3& arCurrentvertLoc, const EdgeData& arNextEdge, float afOffset, BSScrapArray<NiPoint3>& arOutOffsetVerts)
{
    AngleSinCos prevAngle;   // src: reasoned (heading of the previous edge's outward side)
    AngleSinCos nextAngle;   // src: reasoned (heading of the next edge's outward side)
    if (!arPrevEdge.bZeroLength) {
        prevAngle.fSin = arPrevEdge.finvLength * arPrevEdge.Edge.y;   // Q14: sine first, as the register order shows
        prevAngle.fCos = -(arPrevEdge.finvLength * arPrevEdge.Edge.x);
        if (!arNextEdge.bZeroLength) {
            nextAngle.fSin = -(arNextEdge.finvLength * arNextEdge.Edge.y);   // Q14: sine first, as the register order shows
            nextAngle.fCos = arNextEdge.finvLength * arNextEdge.Edge.x;
        } else {
            nextAngle.fCos = -prevAngle.fSin;
            nextAngle.fSin = prevAngle.fCos;
        }
    } else {
        if (arNextEdge.bZeroLength)
            return;
        nextAngle.fSin = -(arNextEdge.finvLength * arNextEdge.Edge.y);   // Q14: sine first, as the register order shows
        nextAngle.fCos = arNextEdge.finvLength * arNextEdge.Edge.x;
        prevAngle.fCos = nextAngle.fSin;
        prevAngle.fSin = -nextAngle.fCos;
    }

    NiPoint3 prevOffset(prevAngle.fSin * afOffset, prevAngle.fCos * afOffset, 0.0f);   // src: reasoned
    NiPoint3 nextOffset(nextAngle.fSin * afOffset, nextAngle.fCos * afOffset, 0.0f);   // src: reasoned

    AngleSinCos prev45 = prevAngle + AngleSinCos(DAT_146595114);           // src: reasoned
    AngleSinCos anglePI(3.14159265f);   // src: reasoned
    AngleSinCos prevBack;    // src: reasoned
    prevBack.fSin = prevAngle.fSin * anglePI.fCos - prevAngle.fCos * anglePI.fSin;
    prevBack.fCos = prevAngle.fCos * anglePI.fCos + prevAngle.fSin * anglePI.fSin;
    AngleSinCos toBack;   // src: reasoned
    toBack.fCos = prev45.fCos * prevBack.fCos + prev45.fSin * prevBack.fSin;
    toBack.fSin = prev45.fSin * prevBack.fCos - prev45.fCos * prevBack.fSin;
    AngleSinCos toNext = prev45 - nextAngle;   // src: reasoned
    if (toNext > toBack) {
        AngleSinCos deltaAngle = nextAngle - prevAngle;   // src: PC_PDB_2019 local deltaAngle
        deltaAngle.DivideBy2();
        AngleSinCos midAngle;   // src: reasoned
        midAngle.fSin = nextAngle.fSin * deltaAngle.fCos - nextAngle.fCos * deltaAngle.fSin;
        midAngle.fCos = nextAngle.fSin * deltaAngle.fSin + nextAngle.fCos * deltaAngle.fCos;
        arOutOffsetVerts.PushBack(arCurrentvertLoc + prevOffset);
        arOutOffsetVerts.PushBack(arCurrentvertLoc + NiPoint3(midAngle.fSin * afOffset, midAngle.fCos * afOffset, 0.0f));
        arOutOffsetVerts.PushBack(arCurrentvertLoc + nextOffset);
    } else {
        float fDet = nextAngle.fSin * prevAngle.fCos - nextAngle.fCos * prevAngle.fSin;   // src: reasoned
        if (fabsf(fDet) > 0.1f) {
            float fScale = afOffset / fDet;   // src: reasoned
            prevOffset = NiPoint3(prevAngle.fCos - nextAngle.fCos, nextAngle.fSin - prevAngle.fSin, prevOffset.z) * fScale;
        }
        arOutOffsetVerts.Add(arCurrentvertLoc + prevOffset);
    }
}

}
}
}   // namespace f4m_1425643b0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
