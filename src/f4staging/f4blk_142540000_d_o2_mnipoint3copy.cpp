// src/f4staging/f4blk_142540000_d_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14254d950
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14254d950 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;
extern const unsigned char DAT_146594740;
// GetCCRotation takes the state as its receiver and writes the matrix by reference.
extern void FUN_1424cb650(IMovementState const *self, NiMatrix3 &arRetRotation);

struct ReferenceFrame {
    virtual ~ReferenceFrame();
    virtual void UnknownSlot1() = 0;
    virtual void GetTransform(NiTransform &) const = 0;
};
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void UnknownSlot1() = 0;
    virtual void UnknownSlot2() = 0;
    virtual ReferenceFrame *Query(const void *) = 0;
};
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();
    const IMovementState *pMovementState;
};
struct MovementStateTransformOverride : IMovementState {
    virtual void DoGetLocation(NiPoint3 &) const = 0;
};
class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface *pRegisterInterface;
    virtual void DoGetLocation(NiPoint3 &) const;
};

// Slot three receives both the state and an output reference. The shared declaration omits the output.
static __forceinline void GetPosition(const IMovementState *state, NiPoint3 &position) {
    typedef void (*Getter)(const IMovementState *, NiPoint3 &);
    (*reinterpret_cast<Getter const *const *>(state))[3](state, position);
}

static inline __m128 RotatePosition(const __m128 *axes, __m128 v) {
    __m128 x = _mm_mul_ps(axes[0], _mm_shuffle_ps(v, v, 0));
    __m128 y = _mm_mul_ps(axes[1], _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(axes[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static __forceinline void Invert(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = _mm_load_ps(DAT_142c48f50);
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    __m128 inv = _mm_mul_ps(translation, scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

struct PackedRotation {
    __m128 row[3];

    __m128 rotateRow(__m128 v) const {
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
};

static inline AffineMatrix loadTransform(const NiTransform &src) {
    AffineMatrix value;
    value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    value.origin = _mm_load_ps(&src.m_Translate.x);
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
    AffineMatrix product;
    PackedRotation basis = loadTransform(left).rotation;
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotateRow(input.row[0]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[1] = basis.rotateRow(input.row[1]);
    product.rotation.row[2] = basis.rotateRow(input.row[2]);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = RotatePosition(basis.row, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DAT_142c49380);
    __m128 w = _mm_and_ps(position, DAT_142c49390);
    __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
    __m128 composed = _mm_or_ps(w, xyz);
    product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
    NiTransform result;
    storeTransform(result, product);
    return result;
}

// src: PC_PDB_2019 0x14254d950
void MovementStateTweener::DoGetLocation(NiPoint3 &arRetLocation) const {
    ReferenceFrame *frame = pRegisterInterface ? pRegisterInterface->Query(&DAT_146594740) : 0;
    if (frame) {
        NiTransform actorXForm;
        actorXForm.m_fScale = 1.0f;
        GetPosition(pMovementState, actorXForm.m_Translate);
        FUN_1424cb650(pMovementState, actorXForm.m_Rotate);
        actorXForm.m_fScale = 1.0f;
        NiTransform tweenerXForm;
        tweenerXForm.m_fScale = 1.0f;
        frame->GetTransform(tweenerXForm);
        NiTransform invTweenerXForm;
        invTweenerXForm.m_fScale = 1.0f;
        Invert(tweenerXForm, invTweenerXForm);

        NiTransform untweenedXForm = compose(invTweenerXForm, actorXForm);
        arRetLocation = untweenedXForm.m_Translate;
    } else {
        GetPosition(pMovementState, arRetLocation);
    }
}
}   // namespace f4m_14254d950
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
