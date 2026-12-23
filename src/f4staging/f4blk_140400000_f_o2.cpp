// src/f4staging/f4blk_140400000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x14040f1d0
namespace f4m_14040f1d0 {
uint64_t FUN_14008b830(uint64_t);

int64_t FUN_14040f1d0(int64_t argument1)



{

  int64_t value1;

  int64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0xb8);

  if (value1 != 0) {

    if (((*(uint8_t *)(value1 + 0x40) & 1) != 0) ||

       (value2 = *(int64_t *)(value1 + 200), *(int64_t *)(value1 + 200) == 0)) {

      value2 = value1;

    }

    return value2;

  }

  value1 = FUN_14008b830((uint64_t)(*(uint64_t *)(argument1 + 0x100)));

  if ((value1 != 0) && ((*(uint8_t *)(value1 + 0x40) & 1) == 0)) {

    return *(int64_t *)(value1 + 200);

  }

  return 0;

}
}   // namespace f4m_14040f1d0

// @f4 0x14040f230
namespace f4m_14040f230 {
struct ReferenceState
{
    uint8_t stateHeader[0x40];
    uint8_t flags;
    uint8_t stateData[0x87];
    void* attachment;
};

struct ObjectReference;

struct ReferenceDispatch
{
    void* earlierMethods[190];
    ReferenceState* (*GetFallbackState)(ObjectReference* reference);
};

struct ObjectReference
{
    ReferenceDispatch* dispatch;
    uint8_t referenceData[0xb0];
    ReferenceState* state;

    uint8_t FUN_14040f230();
};

uint8_t ObjectReference::FUN_14040f230()
{
    uint8_t allowed = 1;
    if (state)
    {
        allowed &= state->flags;
    }
    else
    {
        ReferenceState* fallback = dispatch->GetFallbackState(this);
        if (fallback && !(fallback->flags & 1))
            allowed = fallback->attachment ? 0 : allowed;
    }
    return allowed;
}
}   // namespace f4m_14040f230

// @f4 0x14040f290
namespace f4m_14040f290 {
class TESObjectREFR;
class TESWorldSpace;

// A cell: bit 0 of its flags marks an interior, and an exterior cell knows its worldspace.  src: F4SE 0.6.23 (GameForms.h)
class TESObjectCELL {
public:
    char unk00[0x40];
    uint32_t flags;
    char unk44[0xc8 - 0x44];
    TESWorldSpace* worldSpace;
};

struct TESObjectREFR_vtbl {
    void* unk000[190];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR* self);
};

class TESObjectREFR {
public:
    TESObjectREFR_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    TESObjectCELL* parentCell;

    TESWorldSpace* GetWorldspace();
};

// The worldspace the reference stands in; none in an interior.  src: F4SE 0.6.23 (GameReferences.h)
TESWorldSpace* TESObjectREFR::GetWorldspace()
{
    TESObjectCELL* cell = parentCell;
    if (!cell) {
        cell = vtbl->GetSaveParentCell(this);
        if (!cell)
            return nullptr;
    }
    return (cell->flags & 1) ? nullptr : cell->worldSpace;
}
}   // namespace f4m_14040f290

// @f4 0x14040f2d0
namespace f4m_14040f2d0 {
uint64_t FUN_14008b830(uint64_t, uint32_t, uint32_t, uint64_t);

uint64_t FUN_14040f2d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if ((static_cast<uint8_t>((value1 >> 10)) & 1) != 0) {
        if (value2 == 0) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
            return FUN_14008b830(value3, (value1 >> 10), value1, arg4);
        }
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
        if ((value3 & 1) != 0) {
            return value2;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return FUN_14008b830(value4, (value1 >> 10), value1, arg4);
    }
    if ((static_cast<uint8_t>((value1 >> 14)) & 1) == 0) {
        return value2;
    }
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return FUN_14008b830(value3, (value1 >> 10), (value1 >> 14), arg4);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
    if ((value3 & 1) != 0) {
        return value2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    return FUN_14008b830(value4, (value1 >> 10), (value1 >> 14), arg4);
}
}   // namespace f4m_14040f2d0

// @f4 0x14040f310
namespace f4m_14040f310 {
class NiNode;
class TESObjectREFR;
class TESBoundObject;
class TESFileArray;
class ModelLoader {
public:
    bool IsReferenceQueued(const TESObjectREFR* reference) const;
};
extern const ModelLoader* DAT_1458cee90;
extern const float DAT_142c4b1f4;

class TESForm {
public:
    virtual ~TESForm();

    enum { kVisibleWhenDistant = 0x8000, kActorReference = 0x41 };

    bool IsVisibleWhenDistant() const { return (formFlags >> 15) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* reference);
    void IncQueuedRefCount();
    void IncCriticalQueuedRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR* reference);
    float GetExteriorWaterHeight();
    bool HasWater() const { return (cellFlags >> 1) & 1; }

    char cellComponents[0x20];
    uint16_t cellFlags;
};

class TESBoundObject : public TESForm {};
class Actor;

struct LoadedRefData {
    char precedingData[0x18];
    float waterHeight;
    char waterReferences[6];
    uint16_t waterRefCount;
};

class TESObjectREFR : public TESForm {
public:
    virtual void SetParentCell(TESObjectCELL* cell);

private:
    Actor* AsActor() { return formType == kActorReference ? reinterpret_cast<Actor*>(this) : nullptr; }
    bool UsesDistant3D() const
    {
        return (formFlags & kVisibleWhenDistant) || (baseObject && baseObject->IsVisibleWhenDistant());
    }

    char referenceComponents[0x98];
    TESObjectCELL* parentCell;
    char rotationAndPosition[0x20];
    TESBoundObject* baseObject;
    void* referenceRuntime;
    LoadedRefData* loadedData;
};

// src: PC_PDB_2019 0x14040f310
void TESObjectREFR::SetParentCell(TESObjectCELL* cell)
{
    if (DAT_1458cee90->IsReferenceQueued(this)) {
        if (parentCell && parentCell->Get3D()) {
            parentCell->DecQueuedRefCount();
            if (!AsActor()) {
                parentCell->DecCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                parentCell->DecQueuedDistantRefCount(this);
            }
        }
        if (!cell) {
            goto setParentCell;
        }
        if (cell->Get3D()) {
            cell->IncQueuedRefCount();
            if (!AsActor()) {
                cell->IncCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                cell->IncQueuedDistantRefCount(this);
            }
        }
    }

    if (cell && loadedData && loadedData->waterRefCount == 0) {
        float waterHeight;
        if (cell->HasWater()) {
            waterHeight = cell->GetExteriorWaterHeight();
        } else {
            waterHeight = DAT_142c4b1f4;
        }
        loadedData->waterHeight = waterHeight;
    }
setParentCell:
    parentCell = cell;
}
}   // namespace f4m_14040f310

// @f4 0x14040f470
namespace f4m_14040f470 {
extern "C" void* FUN_140114ad0(void* a, float* pos, void* out, uint32_t flags);
extern "C" void FUN_14000a8a0(void* out, void* self);
extern "C" void FUN_1403e0000(void* self, void* handle, uint32_t flags);
extern "C" void* DAT_1458cf080;
extern "C" uint32_t DAT_1438cce04;

struct Cls_14040f470 {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x10];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void FUN_14040f470(Cls_14040f470* self)
{
    float pos[3];
    pos[0] = self->unk_d0;
    pos[1] = self->unk_d4;
    pos[2] = self->unk_d8;
    uint8_t out = 0;
    void* handle = FUN_140114ad0(DAT_1458cf080, pos, &out, 0);
    if (handle != nullptr && handle != self->unk_b8) {
        uint32_t token;
        if ((self->unk28 & 0x3ff) == 0) {
            token = DAT_1438cce04;
        } else {
            FUN_14000a8a0(&token, self);
        }
        FUN_1403e0000(handle, &token, 0);
    }
}
}   // namespace f4m_14040f470

// @f4 0x14040f520
namespace f4m_14040f520 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    struct {
        uint32_t : 9;
        uint32_t editorDead : 1;
        uint32_t : 13;
        uint32_t destroyed : 1;
    } flags;
    bool IsDestroyed() const { return flags.destroyed != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class TESObjectREFR : public TESForm {
public:
    virtual bool IsDead(bool notEssential) const;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x14040f520
bool TESObjectREFR::IsDead(bool) const
{
    bool dead = false;
    const Actor* actor = formType == 0x41 ? static_cast<const Actor*>(this) : 0;
    if (actor && formID != 7)
        dead = flags.editorDead != 0;
    else if (IsDestroyed())
        dead = true;
    return dead;
}
}   // namespace f4m_14040f520

// @f4 0x14040f5b0
namespace f4m_14040f5b0 {
union Vec4
{
    __m128 m;
    float f[4];
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& aPt) const;

    char pad0[0xd0];
    NiPoint3 kPosition;
};

// src: PC_PDB_2019 0x14040f5b0
float TESObjectREFR::GetDistanceSqFromPoint(const NiPoint3& aPt) const
{
    Vec4 kDiff;
    kDiff.f[0] = aPt.x - kPosition.x;
    kDiff.f[1] = aPt.y - kPosition.y;
    kDiff.f[2] = aPt.z - kPosition.z;
    __m128 sq = _mm_mul_ps(kDiff.m, kDiff.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace f4m_14040f5b0

// @f4 0x14040f6f0
namespace f4m_14040f6f0 {
// addr: 0x14040f6f0
// src: public symbol name, PC_PDB_2019 0x14040f6f0
// TESObjectREFR::GetDistanceSqFromReference(apRef, abDisabled, abSameSpace, abDiffZHeight)

extern const float DAT_142c48d68;

struct TESObjectREFR_14040f6f0
{
    char padFlags[0x10];
    unsigned int formFlags;
    char padPosition[0xd0 - 0x14];
    __m128 position;
    char padTail[272 - 0xe0];
};

// TESObjectREFR_Util::ExistInSameSpace
bool FUN_1403eb220(const TESObjectREFR_14040f6f0* apA, const TESObjectREFR_14040f6f0* apB, bool aCheckSpace);

float FUN_14040f6f0(const TESObjectREFR_14040f6f0* self, const TESObjectREFR_14040f6f0* apRef,
                    bool abDisabled, bool abSameSpace, bool abDiffZHeight)
{
    float result = DAT_142c48d68;

    if (apRef != 0) {
        do {
            unsigned int flags = apRef->formFlags;
            bool bDisabled = (flags >> 11) & 1;
            if (bDisabled && !abDisabled)
                break;
            {
                unsigned int flags2 = apRef->formFlags;
                bool bDeleted = (flags2 >> 5) & 1;
                if (bDeleted)
                    break;
            }
            if (!abSameSpace && !FUN_1403eb220(self, apRef, true))
                break;

            __m128 vDot;
            __m128 vTemp;
            __m128 vDiff;
            __m128 vSq;
            result = abDiffZHeight
                ? (vDot = _mm_sub_ps(apRef->position, self->position),
                   vDot = _mm_mul_ps(vDot, vDot),
                   vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   _mm_cvtss_f32(_mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0))))
                : (vDiff = _mm_sub_ps(apRef->position, self->position),
                   vSq = _mm_mul_ss(vDiff, vDiff),
                   vDiff = _mm_shuffle_ps(vDiff, vDiff, _MM_SHUFFLE(1, 1, 1, 1)),
                   _mm_cvtss_f32(_mm_add_ss(vSq, _mm_mul_ss(vDiff, vDiff))));
        } while (0);
    }
    return result;
}
}   // namespace f4m_14040f6f0

// @f4 0x14040f7e0
namespace f4m_14040f7e0 {
namespace DirectX {
    typedef __m128 XMVECTOR;
    // Left out of line by the game build.
    void XMScalarSinCos(float* pSin, float* pCos, float Value);

    struct XMMATRIX {
        XMVECTOR r[4];
    };

    struct XMVECTORF32 {
        union {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    extern const XMVECTORF32 DAT_142c5af30;     // DAT_142c5af30 (-1, 1, 1, 1)
    extern const XMVECTORF32 DAT_142c5aed0;  // DAT_142c5aed0 (0, 0, 1, 0)
    extern const XMVECTORF32 DAT_142c4a520;    // DAT_142c4a520

    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float fSinAngle;
        float fCosAngle;
        XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(fSinAngle);
        XMVECTOR vCos = _mm_set_ss(fCosAngle);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DAT_142c5af30);
        M.r[1] = vCos;
        M.r[2] = DAT_142c5aed0;
        return M;
    }

    inline XMVECTOR XMVector3TransformNormal(XMVECTOR V, const XMMATRIX& M)
    {
        XMVECTOR vX = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vY = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
        XMVECTOR vZ = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
        XMVECTOR vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vX, M.r[0]), _mm_mul_ps(vY, M.r[1])), _mm_mul_ps(vZ, M.r[2]));
        return vResult;
    }

    inline XMVECTOR XMVector3Normalize(XMVECTOR V)
    {
        XMVECTOR vLengthSq = _mm_mul_ps(V, V);
        XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
        XMVECTOR vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
        XMVECTOR vInfMask = _mm_cmpneq_ps(vResult, DAT_142c4a520);
        vResult = _mm_div_ps(V, vResult);
        vResult = _mm_and_ps(vResult, vZeroMask);
        vResult = _mm_and_ps(vResult, vInfMask);
        return vResult;
    }
}

class NiPoint3A : public NiPoint3 {
public:
    float fPad;
};

struct OBJ_REFR {
    NiPoint3A Angle;       // +0x00
    NiPoint3A Location;    // +0x10
    void* pObjectReference;
};

// DEG_360: 360 degrees (bss, runtime-initialized).
extern const float DAT_1459d7014;

class TESObjectREFR {
public:
    NiPoint3 GetDeltaForAngle(float afAngle);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    OBJ_REFR data;    // +0xc0
};

// src: PC_PDB_2019 0x14040f7e0
NiPoint3 TESObjectREFR::GetDeltaForAngle(float afAngle)
{
    float fAngle = fmodf(afAngle + data.Angle.z, DAT_1459d7014);
    if (!(fAngle >= 0.0f)) {
        fAngle += DAT_1459d7014;
    }
    DirectX::XMVECTORF32 kForward;
    kForward.f[0] = 0.0f;
    kForward.f[1] = 1.0f;
    kForward.f[2] = 0.0f;
    DirectX::XMVECTOR delta = DirectX::XMVector3Normalize(
        DirectX::XMVector3TransformNormal(kForward, DirectX::XMMatrixRotationZ(-fAngle)));
    NiPoint3 kResult;
    kResult.x = delta.m128_f32[0];
    kResult.y = delta.m128_f32[1];
    kResult.z = delta.m128_f32[2];
    return kResult;
}
}   // namespace f4m_14040f7e0

// @f4 0x14040f910
namespace f4m_14040f910 {
extern __declspec(thread) uint64_t DAT_146a8c710;

void FUN_14040f910(uint64_t arg1)
{
    DAT_146a8c710 = arg1;
}
}   // namespace f4m_14040f910

// @f4 0x14040f940
namespace f4m_14040f940 {
struct PendingCall_14040f940
{
    void* object;                   // 0x00
    uint32_t value;                 // 0x08
};

struct PendingList_14040f940
{
    void* unknown00;                // 0x00
    PendingCall_14040f940* data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18

    PendingCall_14040f940* begin() { return size == 0 ? 0 : data; }
    PendingCall_14040f940* end() { return size == 0 ? 0 : data + size; }
};

extern __declspec(thread) PendingList_14040f940* DAT_146a8c710;

void FUN_14040f9c0(void* object, uint32_t value);

// Takes the thread's pending list and runs FUN_14040f9c0 for each entry.
void FUN_14040f940()
{
    PendingList_14040f940* list = DAT_146a8c710;
    DAT_146a8c710 = 0;
    for (PendingCall_14040f940* it = list->begin(), *last = list->end(); it != last; ++it)
        FUN_14040f9c0(it->object, it->value);
}
}   // namespace f4m_14040f940
