// src/f4staging/f4blk_140760000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14076cb60
namespace f4m_14076cb60 {
// src: PC_PDB_2019 0x14076cb60
//
// One step of "add the avoid nodes of every nearby actor": resolve the handle, skip the actor the
// search is for, and when another actor is close enough, append the avoid node for its position
// to the caller's array.

class Actor;

class __declspec(align(16)) NiPoint3
{
public:
    NiPoint3 operator-(const NiPoint3& arOther) const
    {
        NiPoint3 kResult;
        kResult.x = x - arOther.x;
        kResult.y = y - arOther.y;
        kResult.z = z - arOther.z;
        return kResult;
    }

    float SqrLength() const
    {
        __m128 kSquares = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&x));
        __m128 kLanes = _mm_shuffle_ps(kSquares, kSquares, _MM_SHUFFLE(2, 1, 2, 1));
        kSquares = _mm_add_ss(kSquares, kLanes);
        kLanes = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(1, 1, 1, 1));
        kSquares = _mm_add_ss(kSquares, kLanes);
        return _mm_cvtss_f32(kSquares);
    }

    float x;
    float y;
    float z;
};

// The handle type: a bare index into the handle manager's table.
template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

// The engine's reference-counted base object: the count follows the vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;      // 0x08
};

// The counted pointer the handle manager hands out.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;       // 0x00
};

// The base form: a form's vtable and its data.
class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk10[0x18];     // 0x10
};

// The polymorphic sub-object of an actor that reports the radius used for avoid nodes.  Only the
// slot this function calls is modelled; the preceding slots keep it at 0x58.
class BSActorRadiusSource
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual float GetRadius();
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint8_t aucUnk30[0xa0];             // 0x30
    NiPoint3 kLocation;                 // 0xd0
    uint8_t aucUnkDC[0x48];             // 0xe0
    BSActorRadiusSource kRadiusSource;  // 0x128
};

// The handle manager of actors and the way to turn a handle into a pointer.
class HandleManager
{
public:
    typedef BSUntypedPointerHandle<21, 5> HandleType;
};

template <class T, class H>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, typename H::HandleType>& arHandle,
                                NiPointer<T>& arSmartPointer);
};

class BSPathingAvoidNode
{
public:
    NiPoint3 kLocation;     // 0x00
    float fRadius;          // 0x0c
};

// The engine's dynamic array, kept as the allocator followed by the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B, class C>
    uint32_t Add(A aItem, B aArg1, C aArg2);
};

typedef BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> BSPathingAvoidNodeArray;

namespace Pathing
{
    struct AddAvoidNodesForActorFunctor
    {
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& arOutArray, const Actor& arThisActor, float afRadius);

        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

        NiPoint3 ThisActorLocation;             // 0x00
        BSPathingAvoidNodeArray& rOutArray;     // 0x10
        const Actor& rThisActor;                // 0x18
        float fThisActorRadius;                 // 0x20
        float fMaxDistance;                     // 0x24
    };
}

bool Pathing::AddAvoidNodesForActorFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);

    Actor* pActor = spactor.m_pObject;
    if (pActor)
    {
        if (pActor != &rThisActor)
        {
            NiPoint3 kDelta;
            kDelta.x = ThisActorLocation.x - pActor->kLocation.x;
            kDelta.y = ThisActorLocation.y - pActor->kLocation.y;
            kDelta.z = ThisActorLocation.z - pActor->kLocation.z;
            const float fDistance = kDelta.SqrLength();
            const float fRadius = pActor->kRadiusSource.GetRadius();

            if (fDistance < (fRadius + fMaxDistance) * (fRadius + fMaxDistance))
                rOutArray.Add<const NiPoint3&, float, float>(pActor->kLocation, fRadius + fThisActorRadius, fRadius);
        }

        pActor->DecRefCount();
    }

    return true;
}
}   // namespace f4m_14076cb60
