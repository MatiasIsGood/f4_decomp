// src/f4staging/f4blk_1411f0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1411f0ab0
namespace f4m_1411f0ab0 {
class NiPoint3 {
public:
    float x, y, z;
    bool operator==(const NiPoint3& point) const {
        return x == point.x && y == point.y && z == point.z;
    }
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T> class CombatFlagsT { T value; };
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& entry, const U& value) const {
        if (entry.pNavMesh != value.pNavMesh || entry.usTriangle != value.usTriangle)
            return false;
        return entry.Location == value.Location;
    }
};

template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T, A>&, const U&, unsigned, const F&);

template<>
// src: PC_PDB_2019 0x1411f0ab0
unsigned Find<BSFastNavmeshTriLocation, ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>,
              BSTArrayHeapAllocator, CombatNavmeshSearchNode>(
    const BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>& arArray,
    const CombatNavmeshSearchNode& arValue, unsigned aiStartIndex,
    const ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>& arFunctor) {
    unsigned found = ~0u;
    const unsigned count = arArray.size;
    for (unsigned i = aiStartIndex; i < count && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1411f0ab0

// @f4 0x1411f0f50
namespace f4m_1411f0f50 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct StaticAvoidNode
{
    NiPoint3 Location;      // 0x00
    float fRadius;          // 0x0C
    unsigned int uiFlags;   // 0x10
};

struct CheckLocationBlockedPredicate
{
    bool operator()(const StaticAvoidNode& arNode) const
    {
        float fDeltaX = arLocation->x - arNode.Location.x;
        float fDeltaY = arLocation->y - arNode.Location.y;
        float fDeltaZ = arLocation->z - arNode.Location.z;
        float fDistSq = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
        return fDistSq < arNode.fRadius * arNode.fRadius && sqrtf(fDistSq) + arNode.fRadius > *afRadius;
    }

    const NiPoint3* arLocation;   // 0x00
    float* afRadius;              // 0x08
};

struct lambda_a9339ce2bcea7d1e2378343965cdf82e
{
    BSContainer::ForEachResult operator()(const StaticAvoidNode& arNode) const
    {
        return (*arFunctor)(arNode) ? BSContainer::kStop : BSContainer::kContinue;
    }

    const CheckLocationBlockedPredicate* arFunctor;   // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;
typedef lambda_a9339ce2bcea7d1e2378343965cdf82e Functor;

// src: PC_PDB_2019 0x1411f0f50
template <>
template <>
BSContainer::ForEachResult AvoidNodeArray::ForEach<Functor>(const Functor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (StaticAvoidNode* pIt = begin(), *pEnd = end(); pIt != pEnd; ++pIt)
    {
        if (functor(*pIt) == BSContainer::kStop)
        {
            eResult = BSContainer::kStop;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1411f0f50
