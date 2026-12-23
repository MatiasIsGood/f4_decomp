// src/f4staging/f4blk_1402b0000_1_f5_mbstarrayheap-bstarray-nipoint3a-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <math.h>
#include <float.h>

// @f4 0x1402b1020
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1402b1020 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiNode : public NiRefObject {
public:
    BSFixedString m_kName;
};
class BSGeometrySegmentData;
class BSSubIndexTriShape : public NiRefObject {
public:
    const BSGeometrySegmentData* GetSegmentData() {
        struct GeometryMethods {
            void* inherited[59];
            const BSGeometrySegmentData* (*GetSegmentData)(BSSubIndexTriShape*);
        };
        return (*reinterpret_cast<const GeometryMethods**>(this))->GetSegmentData(this);
    }
};
typedef NiPointer<BSSubIndexTriShape> Shape;
typedef BSTArray<Shape, BSTArrayHeapAllocator> ShapeArray;
struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };
struct ShapeIterator : BSTArrayIteratorBase {
    Shape* current;
    explicit ShapeIterator(Shape* ptr) : current(ptr) {}
    Shape& operator*() const { return *current; }
    ShapeIterator& operator++() { ++current; return *this; }
    bool operator!=(const ShapeIterator& rhs) const { return current != rhs.current; }
};
class CutShapes : public ShapeArray {
public:
    Shape* buffer() { return static_cast<Shape*>(QBuffer()); }
    ShapeIterator begin() { return ShapeIterator(!size ? 0 : buffer()); }
    ShapeIterator end() { return ShapeIterator(!size ? 0 : buffer() + size); }
    ~CutShapes() {
        Shape* item = buffer();
        if (item) {
            if (size) {
                size_t remaining = size;
                do {
                    item->~Shape();
                    ++item;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }
};

class Actor;
struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hActor;
    NiPointer<NiNode> spModelRoot;
    NiPointer<NiNode> spDismemberBone;
    unsigned char texturesAndLocation[0x28];
    float fCutOffset;
    float fCutRadius;
    float fTessellationFactor;
    int eLimb;
    int eDismemberCause;
    unsigned uiSeg;
    bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
    bool bBloodyMess, bModelSwapDismemberment, bNoBodyStump, bFindFirstValidChildBone;
};

class BGSDismembermentManager {
public:
    class DismemberState {
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<void*, BSTArrayHeapAllocator> PostProcessShapeDataArray;
        ShapeArray PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };
private:
    bool DoCut(DismemberState& arInput, NiPointer<NiNode>& aspPrevLimb);
    unsigned char stateAndFinalizeMap[0x8440];
    __declspec(align(16)) NiPoint3A RefPoseBinormal;
    NiPoint3A RefPoseTangent;
    float fFinalCutOffset;
};

typedef BGSDismembermentManager::DismemberState CutState;
struct CollectShapes {
    NiNode*** root;
    CutState* input;
    ShapeArray* decals;
    CutShapes* shapes;
};
struct FindOffset {
    bool* found;
    BGSDismembermentManager* manager;
    CutState* input;
    CutShapes* shapes;
    float* offset;
};
struct FindBone {
    CutState* input;
    NiTransform* transform;
    bool* found;
};
struct CutShape {
    __m128* position;
    __m128* normal;
    NiTransform* transform;
    CutState* input;
    BGSDismembermentManager* manager;
};

extern int FUN_1402ba7f0(NiNode*, CollectShapes&);
extern int FUN_1402bb5a0(NiNode*, FindOffset&);
extern float FUN_141b9dc40(const BSGeometrySegmentData*, unsigned, const BSFixedString&, float);
extern int FUN_1402b3d10(const FindBone&, Shape&);
extern int FUN_1402b4200(const CutShape&, Shape&);
extern const __m128 DAT_1436e00e0;
extern const NiTransform DAT_145c08db0;

static inline __m128 Rotate(const NiMatrix3& rotation, __m128 pt) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0), _mm_load_ps(rotation.m_pEntry[0].m_pt));
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x55), _mm_load_ps(rotation.m_pEntry[1].m_pt));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0xaa), _mm_load_ps(rotation.m_pEntry[2].m_pt));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
static inline __m128 TransformPoint(const NiTransform& pose, const __m128& pt) {
    __m128 rotated = Rotate(pose.m_Rotate, pt);
    __m128 translation = _mm_load_ps(&pose.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translation, translation, 0xff);
    return _mm_add_ps(_mm_mul_ps(rotated, scale), translation);
}

// src: PC_PDB_2019 0x1402b1020
bool BGSDismembermentManager::DoCut(DismemberState& arInput, NiPointer<NiNode>& aspPrevLimb)
{
    CutShapes shapeA;
    arInput.pLimbRoot = 0;
    NiNode* pRootNode = 0;
    arInput.spPrevLimb = aspPrevLimb;
    DISMEMBERMENT_CREATION_DATA& data = arInput.CreationData;
    NiNode** root = &pRootNode;
    CollectShapes collect = { &root, &arInput, &arInput.PostProcessDecalArray, &shapeA };
    FUN_1402ba7f0(data.spModelRoot, collect);
    if (!shapeA.size)
        return false;

    bool bfoundValidOffset = false;
    float fcurrOffset;
    if (data.bFindFirstValidChildBone) {
        fcurrOffset = 0.0f;
        FindOffset find = { &bfoundValidOffset, this, &arInput, &shapeA, &fcurrOffset };
        FUN_1402bb5a0(data.spDismemberBone, find);
    } else {
        fcurrOffset = data.fCutOffset;
        NiNode* bone = data.spDismemberBone;
        bool found = false;
        auto testOffset = [&](Shape& entry) {
            const BSGeometrySegmentData* segments = entry->GetSegmentData();
            float offset = FUN_141b9dc40(segments, data.uiSeg, bone->m_kName, data.fCutOffset);
            if (offset != FLT_MAX && fabsf(offset - fcurrOffset) < FLT_MAX) {
                found = true;
                fcurrOffset = offset;
            }
        };
        Shape* first = shapeA.buffer();
        Shape* last = first + shapeA.size;
        for (Shape* shape = first; shape != last; ++shape)
            testOffset(*shape);
        bfoundValidOffset = found;
    }
    arInput.pLimbRoot = pRootNode;
    if (!bfoundValidOffset)
        return false;

    fFinalCutOffset = fcurrOffset;
    const NiTransform& pose = data.ReferencePose;
    __declspec(align(16)) NiPoint3A displacement(NiPoint3(fcurrOffset > 0.0f ? fcurrOffset : 0.0f, 0.0f, 0.0f));
    __m128 cutPos(TransformPoint(pose, _mm_load_ps(&displacement.x)));
    __m128 cutNormal(Rotate(pose.m_Rotate, DAT_1436e00e0));
    const NiPoint4* rows = pose.m_Rotate.m_pEntry;
    RefPoseBinormal.x = rows[0].v.y;
    RefPoseBinormal.y = rows[1].v.y;
    RefPoseBinormal.z = rows[2].v.y;
    RefPoseTangent.x = rows[0].v.z;
    RefPoseTangent.y = rows[1].v.z;
    RefPoseTangent.z = rows[2].v.z;

    NiTransform bonedataxform;
    bonedataxform.m_Rotate = DAT_145c08db0.m_Rotate;
    // Q14: Initialize unit scale before copying the packed translation and scale.
    bonedataxform.m_fScale = 1.0f;
    _mm_store_ps(&bonedataxform.m_Translate.x, _mm_load_ps(&DAT_145c08db0.m_Translate.x));

    bool foundBone = false;
    FindBone findBone = { &arInput, &bonedataxform, &foundBone };
    Shape* it = shapeA.begin().current;
    Shape* last = shapeA.end().current;
    for (; it != last; ++it) {
        if (FUN_1402b3d10(findBone, *it) != 1)
            break;
    }

    if (foundBone) {
        CutShape cut = { &cutPos, &cutNormal, &bonedataxform, &arInput, this };
        for (Shape& shape : shapeA) {
            if (FUN_1402b4200(cut, shape) != 1)
                break;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1402b1020
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
