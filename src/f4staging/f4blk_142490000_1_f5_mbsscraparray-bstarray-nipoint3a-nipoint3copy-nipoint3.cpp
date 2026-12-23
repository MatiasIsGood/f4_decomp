// src/f4staging/f4blk_142490000_1_f5_mbsscraparray-bstarray-nipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <intrin.h>

// @f4 0x142491a00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142491a00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSPathingSolution and nested types
class MovementMessage;
template <> class BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>
{
  public:
    MovementMessage *pPtr;
};
struct BSVirtualPathingNode
{
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};
struct BSPathingNode
{
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath, bRequestGoalUnused;

    BSPathingNode &node(unsigned i) { return static_cast<BSPathingNode *>(CurrentPathingNodes.data)[i]; }
};
// Q14: private layouts of the smoothing arrays' elements (16-byte aligned NiPoint3A members).
struct __declspec(align(16)) SegmentData
{
    NiPoint3A Position, PrevNodeDir, NextNodeDir;
    float fPrevNodeDist, fNextNodeDist;
};
struct __declspec(align(16)) TangentData
{
    NiPoint3A UnitTangent;
    float fTangentLength;
};
class BSTAlignedScrapArrayAllocatorBase
{
  public:
    BSTAlignedScrapArrayAllocatorBase();
    void Deallocate();
    ScrapHeap *pScrapHeap;
    void *pBuffer;
    unsigned iAllocSize;

  protected:
    ~BSTAlignedScrapArrayAllocatorBase();
};

template <int Alignment> class BSTAlignedScrapArrayAllocator
{
  public:
    typedef BSTAlignedScrapArrayAllocatorBase Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
      public:
        explicit AllocatorFunctor(BSTAlignedScrapArrayAllocatorBase *p) : pAllocator(p) {}
        virtual bool Allocate(unsigned, unsigned) const;
        virtual bool Reallocate(unsigned, unsigned, unsigned, unsigned, unsigned) const;
        virtual void Deallocate() const;
        BSTAlignedScrapArrayAllocatorBase *pAllocator;
    };
};

template <class T> class SmoothingArray : public BSTArray<T, BSTAlignedScrapArrayAllocator<16>::Allocator>
{
  public:
    explicit SmoothingArray(unsigned count)
    {
        InitialReserve(BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor(this), count, sizeof(T));
    }

    ~SmoothingArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
    }
    T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
};
typedef SmoothingArray<SegmentData> SegmentArray;
typedef SmoothingArray<TangentData> TangentArray;

class BSNavmesh : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSNavmesh();
};
template <> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
  public:
    BSNavmesh *pPtr;
    ~BSTSmartPointer()
    {
        BSNavmesh *ptr = pPtr;
        if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->uiRefCount)))
            delete ptr;
    }
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
class MeshArray : public BSTArray<MeshPtr, BSScrapArrayAllocator>
{
  public:
    ~MeshArray()
    {
        MeshPtr *mesh = static_cast<MeshPtr *>(data);
        if (mesh)
        {
            const unsigned n = size;
            for (unsigned i = 0; i < n; ++i)
                mesh[i].~MeshPtr();
            Deallocate();
            size = 0;
        }
    }
};
class FindMatchingEdgeFunctorKeepSmartPointers
{
  public:
    explicit FindMatchingEdgeFunctorKeepSmartPointers(MeshArray &meshes) : rKeepMeshes(meshes) {}
    MeshArray &rKeepMeshes;
};
struct BSFastNavmeshTriHandle
{
    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

static_assert(sizeof(BSPathingSolution) == 176 && sizeof(BSPathingNode) == 72, "path");
static_assert(sizeof(SegmentArray) == 32 && sizeof(TangentArray) == 32 && sizeof(MeshArray) == 32, "arrays");
static_assert(sizeof(SegmentData) == 64 && sizeof(TangentData) == 32 && sizeof(BSFastNavmeshTriLocation) == 32, "data");

// GatherTangentSmoothingData is internal to the pathfinding translation unit.
void FUN_142494e10(BSPathingSolution &, bool, bool, SegmentArray &, TangentArray &);
// BSPathingLocation::GetFastNavMeshTriLocation
bool FUN_142489990(const BSPathingLocation *, BSFastNavmeshTriLocation &);

class BSPathing
{
  public:
    bool ComputePathTangents(BSPathingSolution &, bool, bool) const;

  private:
    template <class EdgeFunctor>
    void CheckTangents(float, EdgeFunctor &, const BSFastNavmeshTriLocation &, const NiPoint3 &, float,
                       const BSFastNavmeshTriLocation &, const NiPoint3 &, float, float &, float &) const;
};

extern const float DAT_142c4b194;
extern const __m128 DAT_142c68f70;
extern const __m128 DAT_142c4a520;
extern const __m128 DAT_142c48f60;
// Q14: Keep the vector arithmetic in the aligned point operations.
static inline float length3(const NiPoint3A &v)
{
    __m128 p = _mm_load_ps(&v.x);
    __m128 sq = _mm_mul_ps(p, p);
    __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    sq = _mm_add_ss(sq, zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    const __m128 infinity = DAT_142c4a520;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len, infinity), len));
}
static inline __m128 normalized(const NiPoint3A &v, const float &len)
{
    __m128 scale = _mm_set1_ps(len);
    return _mm_mul_ps(_mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(scale, scale, 0)), v);
}
static inline NiPoint3 xyz(__m128 v)
{
    return NiPoint3(v.m128_f32[0], v.m128_f32[1], v.m128_f32[2]);
}

// The tangent blend operates on 16-byte aligned points.
struct __declspec(align(16)) AlignedPoint : public NiPoint3A
{
    AlignedPoint() {}
    AlignedPoint(const __m128 &p) : NiPoint3A(p) {}
    AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}

    using NiPoint3A::operator=;
    AlignedPoint operator*(float s) const { return AlignedPoint(_mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(s))); }
    AlignedPoint operator+(const AlignedPoint &p) const
    {
        return AlignedPoint(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    }
};
static inline AlignedPoint normalizedResult(const NiPoint3A &v, const float &len)
{
    AlignedPoint result;
    result = normalized(v, len);
    return result;
}
static inline AlignedPoint scaled(const NiPoint3A &v, const float &s)
{
    AlignedPoint result;
    result = _mm_mul_ps(_mm_load_ps(&v.x), _mm_set1_ps(s));
    return result;
}
static inline AlignedPoint halfStep(const TangentData &t, const float &distance)
{
    float scale = distance < t.fTangentLength ? distance : t.fTangentLength;
    return scaled(scaled(t.UnitTangent, scale), 0.5f);
}

static inline AlignedPoint sum(const NiPoint3A &a, const NiPoint3A &b)
{
    AlignedPoint result;
    result = _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return result;
}
static inline AlignedPoint difference(const NiPoint3A &a, const NiPoint3A &b)
{
    AlignedPoint result;
    result = _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return result;
}
static inline AlignedPoint subtractFrom(const NiPoint3A &b, const NiPoint3A &a)
{
    return difference(a, b);
}
// src: PC_PDB_2019 0x142491a00
bool BSPathing::ComputePathTangents(BSPathingSolution &arPath, bool abLockStartTangent, bool abLockGoalTangent) const
{
    int count = arPath.CurrentPathingNodes.size;
    if (count >= 2)
    {
        SegmentArray segmentsA(count);
        TangentArray tangentsA(count);
        FUN_142494e10(arPath, abLockStartTangent, abLockGoalTangent, segmentsA, tangentsA);

        int first = abLockStartTangent ? 1 : 0;
        int end = abLockGoalTangent ? count - 1 : count;
        if (end > first)
        {
            for (int pass = 0; pass < 8; ++pass)
            {
                for (int i = first; i < end; ++i)
                {
                    SegmentData &segment = segmentsA[i];
                    TangentData &tangent = tangentsA[i];
                    if (i == 0)
                    {
                        AlignedPoint nextTestPos =
                            subtractFrom(halfStep(tangentsA[i + 1], segment.fNextNodeDist), segmentsA[i + 1].Position);
                        AlignedPoint nextTestDelta = difference(nextTestPos, segment.Position);
                        float len = length3(nextTestDelta);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(nextTestDelta, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            tangent.fTangentLength = len > 1.0f ? len : 1.0f;
                        }
                    }
                    else if (i == count - 1)
                    {
                        AlignedPoint prevTestPos(
                            sum(halfStep(tangentsA[i - 1], segment.fPrevNodeDist), segmentsA[i - 1].Position));
                        AlignedPoint prevTestDelta = difference(segment.Position, prevTestPos);
                        float len = length3(prevTestDelta);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(prevTestDelta, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            tangent.fTangentLength = len > 1.0f ? len : 1.0f;
                        }
                    }
                    else
                    {
                        AlignedPoint prevTestPos(
                            sum(halfStep(tangentsA[i - 1], segment.fPrevNodeDist), segmentsA[i - 1].Position));
                        AlignedPoint prevTestDelta = difference(segment.Position, prevTestPos);
                        float prevLen = length3(prevTestDelta);
                        AlignedPoint nextTestPos =
                            subtractFrom(halfStep(tangentsA[i + 1], segment.fNextNodeDist), segmentsA[i + 1].Position);
                        AlignedPoint nextTestDelta = difference(nextTestPos, segment.Position);
                        float nextLen = length3(nextTestDelta);
                        float total = nextLen + prevLen;
                        if (!(total >= 0.001f))
                            continue;
                        float prevWeight = prevLen >= 0.001f ? 1.0f - prevLen / total : 0.0f;
                        float nextWeight = 1.0f - prevWeight;
                        AlignedPoint prevTangent(prevLen >= 0.001f ? xyz(normalized(prevTestDelta, prevLen))
                                                                   : NiPoint3::ZERO);
                        AlignedPoint nextTangent(nextLen >= 0.001f ? xyz(normalized(nextTestDelta, nextLen))
                                                                   : NiPoint3::ZERO);
                        // Q14: the blend written with the point operators, previous term first.
                        AlignedPoint newTangent(prevTangent * prevWeight + nextTangent * nextWeight);
                        float len = length3(newTangent);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(newTangent, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            float amount = (nextWeight * nextLen + prevWeight * prevLen) * len;
                            tangent.fTangentLength = amount > segment.fNextNodeDist ? segment.fNextNodeDist
                                                                                    : (amount < 1.0f ? 1.0f : amount);
                        }
                    }
                }
            }
        }

        MeshArray keepMeshesAroundA;
        FindMatchingEdgeFunctorKeepSmartPointers keepSmartPtrMatchingEdgeFunctor(keepMeshesAroundA);
        for (int i = first; i < end; ++i)
        {
            BSPathingNode *nodes = static_cast<BSPathingNode *>(arPath.CurrentPathingNodes.data);
            TangentData &current = tangentsA[i];
            if (i < end - 1)
            {
                TangentData &next = tangentsA[i + 1];
                BSFastNavmeshTriLocation currentLoc, nextLoc;
                // Q14: Widen the first success flag across the second lookup and test its low byte.
                const unsigned currentOk = FUN_142489990(&nodes[unsigned(i)].Location, currentLoc);
                bool nextOk = FUN_142489990(&nodes[unsigned(i + 1)].Location, nextLoc);
                if (!static_cast<unsigned char>(currentOk) || !nextOk)
                    return false;
                CheckTangents(1.0f, keepSmartPtrMatchingEdgeFunctor, currentLoc, current.UnitTangent,
                              current.fTangentLength, nextLoc,
                              AlignedPoint(_mm_sub_ps(_mm_setzero_ps(), next.UnitTangent)), next.fTangentLength,
                              current.fTangentLength, next.fTangentLength);
            }
        }
        for (int i = first; i < end; ++i)
        {
            TangentData &t = tangentsA[i];
            arPath.node(i).Tangent = xyz(scaled(t.UnitTangent, t.fTangentLength));
        }
        return true;
    }
    return true;
}
}   // namespace f4m_142491a00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
