// src/f4staging/f4blk_142490000_4_o2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <intrin.h>

// @f4 0x142494e10
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142494e10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8, BSPathingSolution and nested types
class MovementMessage;
template<> class BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> {
public:
    MovementMessage* pPtr;
};
struct BSVirtualPathingNode {
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};
struct BSPathingNode {
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode,BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath, bRequestGoalUnused;

    BSPathingNode& node(unsigned i) { return static_cast<BSPathingNode*>(CurrentPathingNodes.data)[i]; }
};
struct __declspec(align(16)) SegmentData {
    NiPoint3A Position, PrevNodeDir, NextNodeDir;
    float fPrevNodeDist, fNextNodeDist;
};
struct __declspec(align(16)) TangentData {
    NiPoint3A UnitTangent;
    float fTangentLength;
};
class BSTAlignedScrapArrayAllocatorBase {
public:
    class ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned iAllocSize;
};
// The 16-byte-aligned scrap allocator adds no fields to its base.
typedef BSTArray<SegmentData,BSTAlignedScrapArrayAllocatorBase> SegmentArray;
typedef BSTArray<TangentData,BSTAlignedScrapArrayAllocatorBase> TangentArray;
static_assert(sizeof(BSPathingSolution)==176 && sizeof(BSPathingNode)==72,"path");
static_assert(sizeof(SegmentData)==64 && sizeof(TangentData)==32,"scratch");
// SetSize for the two anonymous namespace arrays
bool FUN_14249bf10(SegmentArray*,unsigned);
bool FUN_14249bfb0(TangentArray*,unsigned);

extern const __m128 DAT_142c4a520;
extern const __m128 DAT_142c48f60;
static __forceinline float length3(__m128 v) {
    __m128 sq = _mm_mul_ps(v,v);
    __m128 zy = _mm_shuffle_ps(sq,sq,0x66);
    sq = _mm_add_ss(sq,zy);
    zy = _mm_shuffle_ps(zy,zy,0x55);
    sq = _mm_add_ss(sq,zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq,sq,0));
    const __m128 infinity = DAT_142c4a520;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len,infinity),len));
}
static __forceinline __m128 normalized(__m128 v,const float& len) {
    __m128 scale = _mm_set1_ps(len);
    return _mm_mul_ps(_mm_div_ps(DAT_142c48f60,_mm_shuffle_ps(scale,scale,0)),v);
}
static __forceinline bool direction(__m128 v, NiPoint3A& unit, float& distance) {
    float len = length3(v);
    if (!(len >= 0.001f)) return false;
    _mm_store_ps(&unit.x,normalized(v,len));
    distance = len;
    return true;
}
static __forceinline NiPoint3 xyz(__m128 v) {
    return NiPoint3(v.m128_f32[0],v.m128_f32[1],v.m128_f32[2]);
}

// src: PC_PDB_2019 0x142494e10 GatherTangentSmoothingData
void FUN_142494e10(BSPathingSolution& arPath, bool abLockStartTangent, bool abLockGoalTangent,
                   SegmentArray& arOutSegmentsA, TangentArray& arOutTangentsA)
{
    unsigned count = arPath.CurrentPathingNodes.size;
    FUN_14249bf10(&arOutSegmentsA,count);
    FUN_14249bfb0(&arOutTangentsA,count);
    unsigned i=0;
    for (__int64 k=0; k<count; ++k, ++i) {
        bool locked = abLockGoalTangent;
        BSPathingNode& node = static_cast<BSPathingNode*>(arPath.CurrentPathingNodes.data)[k];
        SegmentData& segment = static_cast<SegmentData*>(arOutSegmentsA.pBuffer)[k];
        segment.Position = node.Location.Location;
        segment.PrevNodeDir = NiPoint3::ZERO;
        segment.fPrevNodeDist = 0;
        segment.NextNodeDir = NiPoint3::ZERO;
        segment.fNextNodeDist = 0;
        __declspec(align(16)) NiPoint3A tangentDir(NiPoint3::UNIT_Z);
        float scale = 1.0f;

        if (k==0) {
            locked = abLockStartTangent;
            __declspec(align(16)) NiPoint3A nextPosition(arPath.node(i+1).Location.Location);
            if (direction(_mm_sub_ps(_mm_load_ps(&nextPosition.x),_mm_load_ps(&segment.Position.x)),segment.NextNodeDir,segment.fNextNodeDist)) {
                _mm_store_ps(&tangentDir.x,_mm_load_ps(&segment.NextNodeDir.x));
                scale = !(segment.fNextNodeDist >= 1.0f) ? 1.0f : segment.fNextNodeDist;
            }
        } else if (i==count-1) {
            __declspec(align(16)) NiPoint3A prevPosition(arPath.node(i-1).Location.Location);
            if (direction(_mm_sub_ps(segment.Position,prevPosition),segment.PrevNodeDir,segment.fPrevNodeDist)) {
                _mm_store_ps(&tangentDir.x,_mm_load_ps(&segment.PrevNodeDir.x));
                scale = !(segment.fPrevNodeDist >= 1.0f) ? 1.0f : segment.fPrevNodeDist;
            }
        } else {
            locked = false;
            __declspec(align(16)) NiPoint3A prevPosition(arPath.node(i-1).Location.Location);
            direction(_mm_sub_ps(segment.Position,prevPosition),segment.PrevNodeDir,segment.fPrevNodeDist);
            __declspec(align(16)) NiPoint3A nextPosition(arPath.node(i+1).Location.Location);
            direction(_mm_sub_ps(_mm_load_ps(&nextPosition.x),_mm_load_ps(&segment.Position.x)),segment.NextNodeDir,segment.fNextNodeDist);

            const float& prev = segment.fPrevNodeDist;
            const float& next = segment.fNextNodeDist;
            float total = prev + next;
            if (total >= 0.001f) {
                float a = prev > 0.001f ? 1.0f - prev / total : 0.0f;
                float b = 1.0f - a;
                __m128 blend = _mm_add_ps(_mm_mul_ps(_mm_load_ps(&segment.NextNodeDir.x),_mm_set1_ps(b)),
                                          _mm_mul_ps(_mm_load_ps(&segment.PrevNodeDir.x),_mm_set1_ps(a)));
                float len = length3(blend);
                tangentDir = len > 0.001f ? xyz(normalized(blend,len)) : NiPoint3(NiPoint3::UNIT_Z);
                scale = prev * a + next * b;
                if (scale > next) scale = next;
                else if (!(scale >= 1.0f)) scale = 1.0f;
            }
        }
        TangentData& tangent = static_cast<TangentData*>(arOutTangentsA.pBuffer)[k];
        if (!locked) {
            _mm_store_ps(&tangent.UnitTangent.x,_mm_load_ps(&tangentDir.x));
            tangent.fTangentLength = scale;
            const __m128 dir = _mm_load_ps(&tangent.UnitTangent.x);
            __m128 weight = _mm_set1_ps(tangent.fTangentLength);
            const __m128 result = _mm_mul_ps(dir, weight);
            node.Tangent = xyz(result);
        } else {
            __declspec(align(16)) NiPoint3A currentTangent(node.Tangent);
            float size = length3(currentTangent);
            if (size >= 0.001f) {
                __m128 len = _mm_set1_ps(size);
                _mm_store_ps(&tangent.UnitTangent.x,_mm_mul_ps(_mm_div_ps(DAT_142c48f60,_mm_shuffle_ps(len,len,0)),_mm_load_ps(&currentTangent.x)));
                tangent.fTangentLength = size;
            } else {
                tangent.UnitTangent = NiPoint3::UNIT_Z;
                tangent.fTangentLength = 1.0f;
            }
        }
    }
}
}   // namespace f4m_142494e10
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
