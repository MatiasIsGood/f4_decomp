// src/f4staging/f4blk_141d70000_e_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141d7e3e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141d7e3e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs
{
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
    __m128 translation;
    static TransposePairs Load(const NiTransform &world)
    {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DAT_142c48f50);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        return pairs;
    }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs)
{
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = Rotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

class NiNode;
class NiAVObject
{
  public:
    char objectNet[0x28];
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};
class NiNode : public NiAVObject
{
};
class NiCollisionObject
{
  public:
    char object[16];
    NiAVObject *m_pkSceneObject;
};
class bhkNPCollisionObjectBase : public NiCollisionObject
{
  protected:
    // The two flag tests read bits in the low byte of the 16-bit flag field.
    unsigned short m_uFlags;
    bool GetFlagBit(unsigned bit) const
    {
        return ((m_uFlags >> bit) & 1) != 0;
    }
    void SetSceneGraphTransformAndNotify(const NiTransform &arTransf);
};

extern void (*DAT_146543d00)(bhkNPCollisionObjectBase *, unsigned);
extern bool DAT_146543d08;

static inline void SetRow(NiPoint4 &row, float x, float y, float z, float w)
{
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static inline void CopyRow(NiPoint4 &row, const NiPoint4 &src)
{
    SetRow(row, src.v.x, src.v.y, src.v.z, src.v.w);
}
// Copy the pose one row at a time, preserving the destination scale.
static __forceinline void SetPose(NiTransform &dest, const NiTransform &src)
{
    for (int i = 0; i < 3; ++i)
        CopyRow(dest.m_Rotate.m_pEntry[i], src.m_Rotate.m_pEntry[i]);
    dest.m_Translate = src.m_Translate;
}

// src: PC_PDB_2019 0x141d7e3e0
void bhkNPCollisionObjectBase::SetSceneGraphTransformAndNotify(const NiTransform &arTransf)
{
    NiAVObject *object = m_pkSceneObject;
    if (!object)
        return;
    if (GetFlagBit(3))
    {
        NiTransform local;
        // Q14: Capture the parent once before initializing its inverse.
        if (const NiAVObject *parent = object->m_pkParent)
        {
            NiTransform parentInvTransf;
            parentInvTransf.m_fScale = 1.0f;
            InvertTransform(parentInvTransf, TransposePairs::Load(parent->m_kWorld));
            SetPose(local, parentInvTransf * arTransf);
        }
        else
        {
            SetPose(local, arTransf);
        }
        SetPose(object->m_kLocal, local);
    }
    unsigned changes = 0;
    // Report translation and rotation independently unless every change is requested.
    if (DAT_146543d08)
    {
        changes = 3;
    }
    else
    {
        const float epsilon = 0.01f;
        if (!object->m_kWorld.m_Rotate.CloseEnough(arTransf.m_Rotate, epsilon))
            changes |= 2;
        const NiPoint3 &current = object->m_kWorld.m_Translate;
        const NiPoint3 &next = arTransf.m_Translate;
        if (fabsf(current.x - next.x) >= epsilon || fabsf(current.y - next.y) >= epsilon ||
            fabsf(current.z - next.z) >= epsilon)
            changes |= 1;
    }
    if (changes)
    {
        SetPose(object->m_kWorld, arTransf);
        if (GetFlagBit(2) && DAT_146543d00)
            DAT_146543d00(this, changes);
    }
}
}   // namespace f4m_141d7e3e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
