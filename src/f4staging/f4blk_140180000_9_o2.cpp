// src/f4staging/f4blk_140180000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <dxgiformat.h>
#include <DirectXMath.h>
#include <xmmintrin.h>

// @f4 0x140189170
namespace f4m_140189170 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140189170(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140189170(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140189170

// @f4 0x140189240
namespace f4m_140189240 {
// Does nothing (an empty override or callback).
void FUN_140189240()
{
}
}   // namespace f4m_140189240

// @f4 0x140189250
namespace f4m_140189250 {
void FUN_140189250(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0xe2) = value;
}
}   // namespace f4m_140189250

// @f4 0x140189260
namespace f4m_140189260 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedWordAt38OffsetC4(uint16_t* const* fields, uint16_t value) {
    fields[7][98] = value;
}
}   // namespace f4m_140189260

// @f4 0x140189270
namespace f4m_140189270 {
// Does nothing (an empty override or callback).
void FUN_140189270()
{
}
}   // namespace f4m_140189270

// @f4 0x140189280
namespace f4m_140189280 {
// The part of a reference-counted object's vtable this function uses.
// src: reasoned name
struct RefVtable
{
    void* m_pUnused;                    // +0x00
    void (*m_pRelease)(void* aSelf);    // +0x08
};

// One reference-counted object.  src: reasoned name
struct RefObject
{
    RefVtable* m_pVtable;     // +0x00
    volatile long m_refCount; // +0x08
};

// The record that is released again after the call.  src: reasoned name
struct FoundRecord
{
    RefObject* m_pFirst;   // +0x00
    RefObject* m_pSecond;  // +0x08
};

// The owner that holds the game object.  src: reasoned name
struct RealmOwner
{
    char pad0[0x2080];
    char* m_pField2080;  // +0x2080
};

void* FUN_140188070(void* aContainer);
void FUN_1401863f0(void* aArg, void* aFound);
void FUN_140186f80(void* aContainer, void* aFound);

// Registers the value with the found record and releases the record again.
// src: reasoned name
bool FUN_140189280(RealmOwner* self, void* aArg)
{
    FoundRecord* found;
    if (self->m_pField2080 != NULL)
        found = (FoundRecord*)FUN_140188070(self->m_pField2080 + 0xc00);
    else
        found = NULL;

    bool ok = found != NULL;
    if (ok)
    {
        FUN_1401863f0(aArg, found);

        long delta = -1;
        RefObject* second = found->m_pSecond;
        if (second)
        {
            long old = _InterlockedExchangeAdd(&second->m_refCount, delta);
            if (--old == 0)
                second->m_pVtable->m_pRelease(second);
        }
        RefObject* first = found->m_pFirst;
        if (first)
        {
            long count = _InterlockedDecrement(&first->m_refCount);
            if (count == 0)
                first->m_pVtable->m_pRelease(first);
        }

        FUN_140186f80(self->m_pField2080 + 0x1600, found);
    }
    return ok;
}
}   // namespace f4m_140189280

// @f4 0x140189330
namespace f4m_140189330 {
// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
        m_pObject = object;
    }

    T* m_pObject;
};

class BSTempEffect : public NiRefObject {
};
class BSTriShape : public NiRefObject {
};

namespace BGSDecalManager {
    enum PendingSkinnedDecalState : int;

    // src: PC_PDB_2019
    struct PendingSkinnedDecal {
        NiPointer<BSTempEffect> spTempEffect;
        NiPointer<BSTriShape> spTargetGeom;
        PendingSkinnedDecalState ePendingState;
    };
}

typedef BGSDecalManager::PendingSkinnedDecal PendingSkinnedDecal;

// BSTLocklessQueue::PtrMultiProdCons<PendingSkinnedDecal, 256, 0>::Next / ::Add (bound in the shared symbol map)
PendingSkinnedDecal* FUN_140188070(void* queue);
void FUN_140186f80(void* queue, PendingSkinnedDecal* element);

// BSTLocklessQueue::ObjMultiProdCons<PendingSkinnedDecal, 128, 0>: object pool, a queue of filled objects and a
// queue of free ones.  Reasoned layout.
struct PendingSkinnedDecalPool {
    uint8_t Objects[0xc00];
    uint8_t QueuedA[0x1600 - 0xc00];
    uint8_t FreeA[0x100];
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
};

// src: PC_PDB_2019
template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

    uint8_t pad08[0x80 - 0x08];
    char QueueBuffer[8192];
    PendingSkinnedDecalPool* pLLQueue;
};

// src: PC_PDB_2019 0x140189330
template <>
bool BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128>::TryPush(const PendingSkinnedDecal& aMessage)
{
    PendingSkinnedDecal* slot = FUN_140188070(pLLQueue->FreeA);
    bool pushed = slot != nullptr;
    if (pushed) {
        FUN_140186f80(pLLQueue->QueuedA, new (slot) PendingSkinnedDecal(aMessage));
    }
    return pushed;
}
}   // namespace f4m_140189330

// @f4 0x140189920
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixDeterminant")
namespace f4m_140189920 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#define XMMatrixDeterminant XMMatrixDeterminant_header
#undef XMMatrixDeterminant

// src: PC_PDB_2019 0x140189920
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixDeterminant (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DAT_142c5af60;

namespace DirectX
{

XMVECTOR XMMatrixDeterminant(CXMMATRIX M)
{
    XMVECTOR V0 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);
    XMVECTOR V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V3 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);
    XMVECTOR V4 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    XMVECTOR V5 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);

    XMVECTOR P0 = XMVectorMultiply(V0, V1);
    XMVECTOR P1 = XMVectorMultiply(V2, V3);
    XMVECTOR P2 = XMVectorMultiply(V4, V5);

    V0 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V3 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V4 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V5 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);

    P0 = XMVectorNegativeMultiplySubtract(V0, V1, P0);
    P1 = XMVectorNegativeMultiplySubtract(V2, V3, P1);
    P2 = XMVectorNegativeMultiplySubtract(V4, V5, P2);

    V0 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[1]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[1]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[1]);

    XMVECTOR S = XMVectorMultiply(M.r[0], DAT_142c5af60.v);
    XMVECTOR R = XMVectorMultiply(V0, P0);
    R = XMVectorNegativeMultiplySubtract(V1, P1, R);
    R = XMVectorMultiplyAdd(V2, P2, R);

    return XMVector4Dot(S, R);
}

}
}   // namespace f4m_140189920
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixDeterminant")

// @f4 0x140189a20
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixInverse")
namespace f4m_140189a20 {
#define NDEBUG 1
#define XMMatrixInverse XMMatrixInverse_header
#undef XMMatrixInverse

// src: PC_PDB_2019 0x140189a20
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixInverse (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DAT_142c48f60;

namespace DirectX
{

XMMATRIX XMMatrixInverse(XMVECTOR* pDeterminant, CXMMATRIX M)
{
    XMMATRIX MT = XMMatrixTranspose(M);
    XMVECTOR V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V02 = _mm_shuffle_ps(MT.r[2], MT.r[0],_MM_SHUFFLE(2,0,2,0));
    XMVECTOR V12 = _mm_shuffle_ps(MT.r[3], MT.r[1],_MM_SHUFFLE(3,1,3,1));

    XMVECTOR D0 = _mm_mul_ps(V00,V10);
    XMVECTOR D1 = _mm_mul_ps(V01,V11);
    XMVECTOR D2 = _mm_mul_ps(V02,V12);

    V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(3,2,3,2));
    V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(1,1,0,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(3,2,3,2));
    V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(1,1,0,0));
    V02 = _mm_shuffle_ps(MT.r[2],MT.r[0],_MM_SHUFFLE(3,1,3,1));
    V12 = _mm_shuffle_ps(MT.r[3],MT.r[1],_MM_SHUFFLE(2,0,2,0));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    D0 = _mm_sub_ps(D0,V00);
    D1 = _mm_sub_ps(D1,V01);
    D2 = _mm_sub_ps(D2,V02);
    // V11 = D0Y,D0W,D2Y,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,1,3,1));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(1,0,2,1));
    V10 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(0,3,0,2));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(0,1,0,2));
    V11 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(2,1,2,1));
    // V13 = D1Y,D1W,D2W,D2W
    XMVECTOR V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,3,3,1));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(1,0,2,1));
    V12 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(0,3,0,2));
    XMVECTOR V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(0,1,0,2));
    V13 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(2,1,2,1));

    XMVECTOR C0 = _mm_mul_ps(V00,V10);
    XMVECTOR C2 = _mm_mul_ps(V01,V11);
    XMVECTOR C4 = _mm_mul_ps(V02,V12);
    XMVECTOR C6 = _mm_mul_ps(V03,V13);

    // V11 = D0X,D0Y,D2X,D2X
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(0,0,1,0));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(2,1,3,2));
    V10 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(2,1,0,3));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(1,3,2,3));
    V11 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(0,2,1,2));
    // V13 = D1X,D1Y,D2Z,D2Z
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(2,2,1,0));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(2,1,3,2));
    V12 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(2,1,0,3));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,3,2,3));
    V13 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(0,2,1,2));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    C0 = _mm_sub_ps(C0,V00);
    C2 = _mm_sub_ps(C2,V01);
    C4 = _mm_sub_ps(C4,V02);
    C6 = _mm_sub_ps(C6,V03);

    V00 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(0,3,0,3));
    // V10 = D0Z,D0Z,D2X,D2Y
    V10 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,2,2));
    V10 = XM_PERMUTE_PS(V10,_MM_SHUFFLE(0,2,3,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(2,0,3,1));
    // V11 = D0X,D0W,D2X,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,3,0));
    V11 = XM_PERMUTE_PS(V11,_MM_SHUFFLE(2,1,0,3));
    V02 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(0,3,0,3));
    // V12 = D1Z,D1Z,D2Z,D2W
    V12 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,2,2));
    V12 = XM_PERMUTE_PS(V12,_MM_SHUFFLE(0,2,3,0));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(2,0,3,1));
    // V13 = D1X,D1W,D2Z,D2W
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,3,0));
    V13 = XM_PERMUTE_PS(V13,_MM_SHUFFLE(2,1,0,3));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    XMVECTOR C1 = _mm_sub_ps(C0,V00);
    C0 = _mm_add_ps(C0,V00);
    XMVECTOR C3 = _mm_add_ps(C2,V01);
    C2 = _mm_sub_ps(C2,V01);
    XMVECTOR C5 = _mm_sub_ps(C4,V02);
    C4 = _mm_add_ps(C4,V02);
    XMVECTOR C7 = _mm_add_ps(C6,V03);
    C6 = _mm_sub_ps(C6,V03);

    C0 = _mm_shuffle_ps(C0,C1,_MM_SHUFFLE(3,1,2,0));
    C2 = _mm_shuffle_ps(C2,C3,_MM_SHUFFLE(3,1,2,0));
    C4 = _mm_shuffle_ps(C4,C5,_MM_SHUFFLE(3,1,2,0));
    C6 = _mm_shuffle_ps(C6,C7,_MM_SHUFFLE(3,1,2,0));
    C0 = XM_PERMUTE_PS(C0,_MM_SHUFFLE(3,1,2,0));
    C2 = XM_PERMUTE_PS(C2,_MM_SHUFFLE(3,1,2,0));
    C4 = XM_PERMUTE_PS(C4,_MM_SHUFFLE(3,1,2,0));
    C6 = XM_PERMUTE_PS(C6,_MM_SHUFFLE(3,1,2,0));
    // Get the determinate
    XMVECTOR vTemp = XMVector4Dot(C0,MT.r[0]);
    if (pDeterminant != nullptr)
        *pDeterminant = vTemp;
    vTemp = _mm_div_ps(DAT_142c48f60,vTemp);
    XMMATRIX mResult;
    mResult.r[0] = _mm_mul_ps(C0,vTemp);
    mResult.r[1] = _mm_mul_ps(C2,vTemp);
    mResult.r[2] = _mm_mul_ps(C4,vTemp);
    mResult.r[3] = _mm_mul_ps(C6,vTemp);
    return mResult;
}

}
}   // namespace f4m_140189a20
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixInverse")

// @f4 0x140189d30
namespace f4m_140189d30 {
// src: PC_PDB_2019 0x140189d30

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

__forceinline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
__forceinline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
__forceinline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
__forceinline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }

__forceinline __m128 MulRow(__m128 vW, const XMMATRIX& M2)
{
    const __m128 vX = SplatX(vW);
    const __m128 vY = SplatY(vW);
    const __m128 vZ = SplatZ(vW);
    vW = SplatW(vW);
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(vX, M2.r[0]), _mm_mul_ps(vZ, M2.r[2])),
        _mm_add_ps(_mm_mul_ps(vW, M2.r[3]), _mm_mul_ps(vY, M2.r[1])));
}

XMMATRIX XMMatrixMultiply(XMMATRIX const& M1, XMMATRIX const& M2)
{
    XMMATRIX mResult;
    mResult.r[0] = MulRow(M1.r[0], M2);
    mResult.r[1] = MulRow(M1.r[1], M2);
    mResult.r[2] = MulRow(M1.r[2], M2);
    mResult.r[3] = MulRow(M1.r[3], M2);
    return mResult;
}
}
}   // namespace f4m_140189d30

// @f4 0x140189f00
namespace f4m_140189f00 {
struct RotationMatrix
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
    __m128 translation;
};

void FUN_14018a1b0(float* sine, float* cosine, float angle);

RotationMatrix* FUN_140189f00(RotationMatrix* matrix, float angle)
{
    float sine;
    float cosine;
    FUN_14018a1b0(&sine, &cosine, angle);

    const __m128 xAxis = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    const __m128 yAxis = _mm_mul_ps(_mm_shuffle_ps(xAxis, xAxis, _MM_SHUFFLE(3, 2, 0, 1)),
                                  _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    matrix->xAxis = xAxis;
    matrix->yAxis = yAxis;
    matrix->zAxis = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    matrix->translation = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    return matrix;
}
}   // namespace f4m_140189f00
