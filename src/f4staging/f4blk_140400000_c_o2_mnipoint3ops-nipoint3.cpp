// src/f4staging/f4blk_140400000_c_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include "NiPoint3.h"

// @f4 0x14040c5f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14040c5f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    explicit NiPoint3A(DirectX::FXMVECTOR value) { _mm_store_ps(&x, value); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    void SetAngleOnReferenceZ(float);
    void SetLocationOnReference(const NiPoint3&);
    virtual void ApplyMovementDelta(float, const NiPoint3A&, const NiPoint3&);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// src: DirectXMath (XMMatrixRotationZ, the SSE form of the Windows 8.0 SDK; g_XMNegateX and g_XMIdentityR2
// are spelled out as literals so this file defines them nowhere)
inline DirectX::XMMATRIX RotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX::XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    DirectX::XMVECTOR vSin = _mm_set_ss(SinAngle);
    DirectX::XMVECTOR vCos = _mm_set_ss(CosAngle);
    // x = cos,y = sin,z = 0, w = 0
    vCos = _mm_unpacklo_ps(vCos, vSin);
    DirectX::XMMATRIX M;
    M.r[0] = vCos;
    // x = sin,y = cos,z = 0, w = 0
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3, 2, 0, 1));
    // x = cos,y = -sin,z = 0, w = 0
    vCos = _mm_mul_ps(vCos, _mm_set_ps(1.0f, 1.0f, 1.0f, -1.0f));
    M.r[1] = vCos;
    M.r[2] = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
    return M;
}

// src: PC_PDB_2019 0x14040c5f0
void TESObjectREFR::ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta)
{
    using namespace DirectX;
    const float angle = data.Angle.z + arAngleDelta.z;
    SetAngleOnReferenceZ(angle);
    const XMMATRIX rotation = RotationZ(-angle);
    const XMVECTOR x = XMVectorSplatX(arDelta) * rotation.r[0];
    const XMVECTOR y = XMVectorSplatY(arDelta) * rotation.r[1];
    const XMVECTOR z = XMVectorSplatZ(arDelta) * rotation.r[2];
    const NiPoint3A rotated((x + y) + z);
    const NiPoint3A newPos(XMVectorAdd(data.Location, rotated));
    SetLocationOnReference(newPos);
}
}   // namespace f4m_14040c5f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
