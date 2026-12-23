// src/f4staging/f4blk_1401c0000_5_f4_mnipoint3copy-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiRefObject.h"

// @f4 0x1401c5350
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1401c5350 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace DirectX {
struct XMVECTORI32 {
    union { int i[4]; __m128 v; };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
}

struct RotationRows {
    __m128 x, y, z;

    __forceinline __m128 rotate(__m128 point) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }

    // Read a packed translation while the independent row products are in flight.
    __forceinline __m128 rotateAndLoad(__m128 point, const float* translation, __m128& offset) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        offset = _mm_load_ps(translation);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }
};

// The member receives the result address between the two operands and returns it.
// @f4-second-body 0x1401a0d00
NiTransform* FUN_1401a0d00(const NiTransform* self, NiTransform* result, const NiTransform& arxform) {
    RotationRows rotation;
    __m128 origin;
    RotationRows rhs;
    __m128 offsetPoint;
    rotation.x = _mm_load_ps(self->m_Rotate.m_pEntry[0].m_pt);
    rotation.z = _mm_load_ps(self->m_Rotate.m_pEntry[2].m_pt);
    rotation.y = _mm_load_ps(self->m_Rotate.m_pEntry[1].m_pt);
    rhs.x = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    rhs.y = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    RotationRows out;
    out.x = rotation.rotateAndLoad(rhs.x, &self->m_Translate.x, origin);
    out.y = rotation.rotate(rhs.y);
    rhs.z = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    out.z = rotation.rotateAndLoad(rhs.z, &arxform.m_Translate.x, offsetPoint);
    __m128 dx = _mm_mul_ps(rotation.x, _mm_shuffle_ps(offsetPoint, offsetPoint, 0));
    __m128 dy = _mm_mul_ps(rotation.y, _mm_shuffle_ps(offsetPoint, offsetPoint, 0x55));
    __m128 dz = _mm_mul_ps(rotation.z, _mm_shuffle_ps(offsetPoint, offsetPoint, 0xaa));
    __m128 shifted = _mm_add_ps(_mm_add_ps(dy, dx), dz);
    __m128 xyz = _mm_and_ps(shifted, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(DirectX::g_XMMaskW, offsetPoint);
    __m128 scale = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(DirectX::g_XMMask3, origin);
    __m128 composed = _mm_add_ps(_mm_mul_ps(_mm_or_ps(xyz, w), scale), translation);
    _mm_store_ps(result->m_Rotate.m_pEntry[0].m_pt, out.x);
    _mm_store_ps(result->m_Rotate.m_pEntry[1].m_pt, out.y);
    _mm_store_ps(result->m_Rotate.m_pEntry[2].m_pt, out.z);
    result->m_fScale = 1.0f;
    _mm_store_ps(&result->m_Translate.x, composed);
    return result;
}

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

struct TransposePairs {
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
};

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DAT_142c48f50);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    // The fourth lane of the translation holds the uniform scale.
    __m128 translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal =
      _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(translation, translation, 0xff));
    __m128 offset = Rotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

class NiObjectNET : public NiRefObject {
public:
    BSFixedString name;
    char controllerAndExtraData[0x30 - 0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiTransform local;
    NiTransform world;
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned);
};

extern void FUN_141b97810(NiObjectNET* self, BSFixedString&& amName);

class BSFlattenedBoneRef {
public:
    NiAVObject* bone;
    int index;
    BSFlattenedBoneRef() : bone(0), index(-1) {}
    ~BSFlattenedBoneRef()
    {
        NiAVObject* p = bone;
        if (p) {
            p->DecRefCount();
        }
    }
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
};

struct Closure {
    NiAVObject** root;
    NiAVObject** otherRoot;
    int* count;
};

// The unnamed callback receives its captures first and a reference to the bone pointer second.
// src: PC_PDB_2019 0x1401c5350
int FUN_1401c5350(Closure* self, NiAVObject*& apBone)
{
    if (apBone) {
        BSFlattenedBoneRef foundBone;
        if (!BSFlattenedBoneTree::GetBoneByName(*self->root, apBone->name, foundBone) &&
            BSFlattenedBoneTree::GetBoneByName(*self->otherRoot, apBone->name, foundBone)) {
            NiTransform colObjTransfInv;
            colObjTransfInv.m_fScale = 1.0f;
            InvertTransform(colObjTransfInv, (*self->root)->world);
            NiTransform limbTransfLS;
            FUN_1401a0d00(&colObjTransfInv, &limbTransfLS, foundBone.bone->world);
            void* mem = MemoryManager::Instance().Allocate(0x140, 16, true);
            NiNode* node = mem ? new (mem) NiNode(0) : 0;
            node->local = limbTransfLS;
            FUN_141b97810(node, static_cast<BSFixedString&&>(apBone->name));
            void** vt = *reinterpret_cast<void***>(*self->root);
            reinterpret_cast<void (*)(NiAVObject*, NiNode*, bool)>(vt[0x3a])(*self->root, node, true);
        }
    }
    ++*self->count;
    return true;
}
}   // namespace f4m_1401c5350
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
