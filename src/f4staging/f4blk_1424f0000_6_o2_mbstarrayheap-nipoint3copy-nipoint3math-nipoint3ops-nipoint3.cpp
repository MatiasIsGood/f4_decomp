// src/f4staging/f4blk_1424f0000_6_o2_mbstarrayheap-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1424f6e80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424f6e80 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The engine's DirectXMath pieces this unit uses (Windows SDK names and layouts).
namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMVECTORF32
    {
        union
        {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    __declspec(align(16)) struct XMMATRIX
    {
        XMVECTOR r[4];
    };

    extern const XMVECTORF32 g_XMIdentityR3;

    const float XM_PI = 3.141592654f;
    const float XM_2PI = 6.283185307f;
    const float XM_1DIV2PI = 0.159154943f;
    const float XM_PIDIV2 = 1.570796327f;

    // DirectXMath's body (kept out of line by the compiler, as in the game)
    inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
    {
        // Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
        float quotient = XM_1DIV2PI * Value;
        if (Value >= 0.0f)
        {
            quotient = (float)((int)(quotient + 0.5f));
        }
        else
        {
            quotient = (float)((int)(quotient - 0.5f));
        }
        float y = Value - XM_2PI * quotient;

        // Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
        float sign;
        if (y > XM_PIDIV2)
        {
            y = XM_PI - y;
            sign = -1.0f;
        }
        else if (y < -XM_PIDIV2)
        {
            y = -XM_PI - y;
            sign = -1.0f;
        }
        else
        {
            sign = +1.0f;
        }

        float y2 = y * y;

        // 11-degree minimax approximation
        *pSin = ( ( ( ( (-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f ) * y2 + 0.0083333310f ) * y2 - 0.16666667f ) * y2 + 1.0f ) * y;

        // 10-degree minimax approximation
        float p = ( ( ( ( -2.6051615e-07f * y2 + 2.4760495e-05f ) * y2 - 0.0013888378f ) * y2 + 0.041666638f ) * y2 - 0.5f ) * y2 + 1.0f;
        *pCos = sign * p;
    }

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        // Q14: the two halves' shuffles in this order give the game's register choice
        XMVECTOR vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        XMVECTOR vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        XMVECTOR vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        XMVECTOR vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }
}

extern const DirectX::XMVECTORF32 DAT_142c5aed0;
extern const DirectX::XMVECTORF32 DAT_142c5af30;

// src: PC_PDB_2019 (layout); the rotation helpers are the engine's DirectXMath forms
class NiMatrix3
{
public:
    void SetRows(const DirectX::XMMATRIX& kMatrix)
    {
        Row(0) = kMatrix.r[0];
        Row(1) = kMatrix.r[1];
        Row(2) = kMatrix.r[2];
    }

    DirectX::XMVECTOR& Row(int i) { return *reinterpret_cast<DirectX::XMVECTOR*>(&m_pEntry[i]); }
    const DirectX::XMVECTOR& Row(int i) const { return *reinterpret_cast<const DirectX::XMVECTOR*>(&m_pEntry[i]); }

    DirectX::XMMATRIX GetRows() const
    {
        DirectX::XMMATRIX kMatrix;
        kMatrix.r[0] = Row(0);
        kMatrix.r[1] = Row(1);
        kMatrix.r[2] = Row(2);
        kMatrix.r[3] = DirectX::g_XMIdentityR3;
        return kMatrix;
    }

    static DirectX::XMMATRIX ZRotationMatrix(float fAngle)
    {
        float fSin;
        float fCos;
        DirectX::XMScalarSinCos(&fSin, &fCos, fAngle);
        DirectX::XMVECTOR vSin = _mm_set_ss(fSin);
        DirectX::XMVECTOR vCos = _mm_set_ss(fCos);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        DirectX::XMMATRIX kMatrix;
        kMatrix.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DAT_142c5af30);
        kMatrix.r[1] = vCos;
        kMatrix.r[2] = DAT_142c5aed0;
        kMatrix.r[3] = DirectX::g_XMIdentityR3;
        return kMatrix;
    }

    void MakeZRotation(float fAngle)
    {
        DirectX::XMMATRIX kMatrix = ZRotationMatrix(-fAngle);
        _mm_store_ps(m_pEntry[0].m_pt, kMatrix.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, kMatrix.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, kMatrix.r[2]);
    }

    NiMatrix3 Transpose() const
    {
        NiMatrix3 kTranspose;
        kTranspose.SetRows(DirectX::XMMatrixTranspose(GetRows()));
        return kTranspose;
    }

    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct MovementData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct MovementHandlerOutputDataSmallDelta : public MovementData
{
    float fTimeDelta;
    uint32_t unk34;
    uint64_t unk38;
};

struct MovementTweenerOutputData
{
    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
};

struct MovementTweenerAgentOutputData
{
    MovementTweenerAgentOutputData() : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {}

    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void DoGetEulerAngles(NiPoint3& rkEuler) const = 0;

    void GetEulerAngles(NiPoint3& rkEuler) const { DoGetEulerAngles(rkEuler); }
    void GetCCTransform(NiTransform& rkTransform) const;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();

    uint64_t unknown008;
    const IMovementState* pMovementState;
};

class IMovementSetTweener
{
public:
    virtual ~IMovementSetTweener();
};

class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
};

class IMovementControllerRegisterInterface;

class MovementCorrection
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::QBuffer())[index]; }
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    virtual void unknown008();
    virtual void ProcessUpdate(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerAgentOutputData& arOutputData);
};

template <class Agent, class OutputData>
class IMovementAgentDataTracker
{
public:
    virtual ~IMovementAgentDataTracker();
    virtual void TrackData(Agent* apAgent, OutputData& arOutputData);
};

class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    struct StateData
    {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;

private:
    void Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerOutputData& arRetData);
};

// src: PC_PDB_2019 0x1424f6e80
void MovementTweenerArbiter::Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerOutputData& arRetData)
{
    NiPoint3 linearAccum = NiPoint3::ZERO;
    NiPoint3 angularAccum = NiPoint3::ZERO;

    if (pAgentsA.GetSize() != 0)
    {
        NiPoint3 currentEuler;
        pMovementState->GetEulerAngles(currentEuler);
        NiTransform currentCCXForm;
        currentCCXForm.m_fScale = 1.0f;
        pMovementState->GetCCTransform(currentCCXForm);

        for (uint32_t i = 0; i < pAgentsA.GetSize(); ++i)
        {
            IMovementTweenerAgent* pAgent = pAgentsA[i];
            if (pAgent)
            {
                MovementTweenerAgentOutputData agentOutputData;
                pAgent->ProcessUpdate(arUpdateData, agentOutputData);
                pDataTracker->TrackData(pAgent, agentOutputData);
                linearAccum += agentOutputData.Velocity;
                angularAccum += agentOutputData.RotationSpeed;
            }
        }

        NiMatrix3 ccRot;
        ccRot.MakeZRotation(currentEuler.z);   // Q14: kept, the game stores this first rotation
        ccRot.MakeZRotation(currentEuler.z + angularAccum.z);
        NiPoint3 speed = ccRot.Transpose() * linearAccum;
        State.LastFrameSpeedVector = speed * (1.0f / arUpdateData.fTimeDelta);
        State.fLastFrameRotationSpeed = angularAccum.z / arUpdateData.fTimeDelta;
        float fInvTimeDelta = 1.0f / arUpdateData.fTimeDelta;
        arRetData.Velocity = speed * fInvTimeDelta;
        arRetData.RotationSpeed = angularAccum * fInvTimeDelta;

        State.AccumTranslation += linearAccum;
        State.AccumRotation += angularAccum;
    }
    else
    {
        arRetData.Velocity = NiPoint3::ZERO;
        arRetData.RotationSpeed = NiPoint3::ZERO;
    }
}
}   // namespace f4m_1424f6e80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
