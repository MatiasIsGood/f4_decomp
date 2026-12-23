// src/f4staging/f4blk_140d30000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140d3a9c0
namespace f4m_140d3a9c0 {
class Actor;
struct PositionPlayerEvent;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiAVObject {
public:
    char pad00[0x108];
    unsigned __int64 uiFlags;
    bool QAppCulled() const { return ((uiFlags >> 0x27) & 1) != 0; }
};

class Actor {
public:
    virtual ~Actor();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual NiAVObject* Get3D() const; // slot 0x8C (+0x460)

    char pad08[0x18];
    BSHandleRefObject handleRef; // +0x20
    char pad30[0xd0 - 0x30];
    __declspec(align(16)) NiPoint3A location; // +0xd0
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

extern Actor* DAT_145aa4388;
// Out-parameter declared as raw Actor*& so spactor stays enregistered in rbx without cross-TU escape (same-header GetSmartPointer does not retain &spOut).
extern bool FUN_140023740(ActorHandle& aHandle, Actor*& apOut);
extern const NiPoint3& FUN_1404807a0(Actor* self);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryContext {
    unsigned int previous;
public:
    MemoryContext(unsigned int id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern unsigned int FUN_140d43060(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern void FUN_140d43170(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern unsigned int FUN_140d42f40(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>* self,
    float afDistSq,
    ActorHandle aHandle);

class Main;
struct HighActorSortLambda;
extern BSContainer::ForEachResult FUN_140d41ab0(const HighActorSortLambda* self, ActorHandle& ahActor);

struct HighActorSortLambda {
    float* pfSqMaxDist;
    Main* pThis;
    HighActorSortLambda(float& afDist, Main* apThis) : pfSqMaxDist(&afDist), pThis(apThis) {}
    // Forced inline: wrapper forwards operator() to the same-TU lambda body at 0x140d41ab0 with no extra call.
    __forceinline BSContainer::ForEachResult operator()(ActorHandle& ahActor) const {
        return FUN_140d41ab0(this, ahActor);
    }
};

struct ActorHandleIterator {
    ActorHandle* pCur;
    ActorHandle& operator*() const { return *pCur; }
    ActorHandleIterator& operator++() {
        ++pCur;
        return *this;
    }
    bool operator!=(ActorHandle* apEnd) const { return pCur != apEnd; }
};

template <class T>
static __forceinline void ClearArray(BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    // Forced inline: BSTArray::Clear is inlined at +0x0046..+0x0054.
    if (arArray.data) {
        arArray.Deallocate();
        arArray.size = 0;
    }
}

class ProcessLists {
public:
    char pad00[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;

    // Forced inline: BSTArray::begin/end and ProcessLists::ForEachHighActorHandle are inlined at +0x0080..+0x00c1.
    __forceinline ActorHandleIterator GetBeginA() {
        ActorHandleIterator it = { 0 };
        if (HighActorHandleArray.size)
            it.pCur = static_cast<ActorHandle*>(HighActorHandleArray.data);
        return it;
    }
    __forceinline ActorHandle* GetEndA() {
        ActorHandle* p = 0;
        if (HighActorHandleArray.size)
            p = static_cast<ActorHandle*>(HighActorHandleArray.data) + HighActorHandleArray.size;
        return p;
    }

    template <class F>
    __forceinline void ForEachHighActorHandle(const F& aFunctor) {
        ActorHandleIterator it = GetBeginA();
        ActorHandle* pEnd = GetEndA();
        for (; it != pEnd; ++it) {
            ActorHandle hActor = *it;
            if (aFunctor(hActor) != BSContainer::Continue)
                break;
        }
    }
};

extern ProcessLists* DAT_1458cee98;

template <class Functor, class Array>
static __forceinline void ArraySort(Array& arArray) {
    // Forced inline: ArraySort and one level of ArrayQuickSortRecursive are inlined at +0x00c3..+0x0117.
    unsigned int uiCount = arArray.size;
    if (uiCount > 1) {
        unsigned int uiHigh = uiCount - 1;
        if (0 < uiHigh) {
            Functor kFunctor;
            unsigned int uiPivot = FUN_140d43060(arArray, kFunctor, 0, uiHigh);
            if (uiPivot > 0)
                FUN_140d43170(arArray, kFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                FUN_140d43170(arArray, kFunctor, uiPivot + 1, uiHigh);
        }
    }
}

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator> sortedVisibleHighActorsA;
    char pad20[616 - 32];

    void OnIdle_UpdateHighActorsArraySorted(float fMaxDistance);
};

// Free-function form with explicit closure self pointer required by @f4-second-body for lambda_774c312478e3f5808debc6c3e76528a0::operator(); IPA summary eliminates escape on fSqMaxDist so +0x0069 movss precedes +0x006f mov [rsp+0x28],rbx.
// @f4-second-body 0x140d41ab0
BSContainer::ForEachResult FUN_140d41ab0(const HighActorSortLambda* self, ActorHandle& ahActor) {
    Actor* pRawActor = 0;
    FUN_140023740(ahActor, pRawActor);
    NiPointer<Actor> spactor(pRawActor);
    if (spactor && spactor->Get3D() && !spactor->Get3D()->QAppCulled()) {
        __declspec(align(16)) NiPoint3A distVectorC;
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&DAT_145aa4388->location.x), _mm_load_ps(&spactor->location.x));
        _mm_store_ps(&distVectorC.x, vDelta);
        __m128 vSq = _mm_mul_ps(vDelta, vDelta);
        __m128 vTmp = _mm_shuffle_ps(vSq, vSq, 0x99);
        vSq = _mm_add_ss(vSq, vTmp);
        vTmp = _mm_shuffle_ps(vTmp, vTmp, 0x55);
        vSq = _mm_add_ss(vSq, vTmp);
        vSq = _mm_shuffle_ps(vSq, vSq, 0);
        float fDistSq = _mm_cvtss_f32(vSq);

        const NiPoint3& halfExt = FUN_1404807a0(spactor);
        float fHalfY = halfExt.y;
        float fHalf = (halfExt.x > fHalfY) ? halfExt.x : fHalfY;
        fDistSq -= fHalf * fHalf;
        float fClamped = (fDistSq < 1.0f) ? 1.0f : fDistSq;
        if (fClamped < *self->pfSqMaxDist)
            FUN_140d42f40(&self->pThis->sortedVisibleHighActorsA, fClamped, ahActor);
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x140d3a9c0
void Main::OnIdle_UpdateHighActorsArraySorted(float fMaxDistance) {
    MemoryContext kMemContext(0x65);
    ClearArray(sortedVisibleHighActorsA);
    float fSqMaxDist = (fMaxDistance == 3.402823466e+38f) ? fMaxDistance : (fMaxDistance * fMaxDistance);
    DAT_1458cee98->ForEachHighActorHandle(HighActorSortLambda(fSqMaxDist, this));
    ArraySort<TupleUtils::FirstObjectSortingFunctor<float, ActorHandle> >(sortedVisibleHighActorsA);
}
}   // namespace f4m_140d3a9c0
