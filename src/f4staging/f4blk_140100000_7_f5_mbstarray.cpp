// src/f4staging/f4blk_140100000_7_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x140107b20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140107b20 {
#define BSTARRAY_SPECIAL_MEMBERS
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.y * point.y + point.x * point.x;
}
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer { public: T* m_pObject; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
template<class T> struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {};
struct BaseObjectSet {
    void* pUnk;
    TESBoundObject** pData;
    unsigned int uiCapacity, uiPad;
    unsigned int uiSize;
};
namespace {
struct CollectReferences {
    BSScrapArray<NiPointer<TESObjectREFR> >* pArray;
    __forceinline BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        BSScrapArray<NiPointer<TESObjectREFR> >& kArray = *pArray;
        unsigned int uiIndex = kArray.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&kArray), kArray.capacity, sizeof(NiPointer<TESObjectREFR>));
        if (uiIndex != (unsigned int)-1) {
            NiPointer<TESObjectREFR>* pElem = static_cast<NiPointer<TESObjectREFR>*>(kArray.data) + uiIndex;
            if (pElem) {
                TESObjectREFR* pRef = aspRef.m_pObject;
                pElem->m_pObject = pRef;
                if (pRef) pRef->IncRefCount();
                pElem->m_pObject = pRef;
            }
        }
        return BSContainer::kContinue;
    }
};
template<class T> struct FilterReferencesOfAnyBaseObjectOfSet {
    const BaseObjectSet* pSet;
    T& rFunc;
    __forceinline BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (aspRef.m_pObject) {
            const TESBoundObject* pBase = aspRef.m_pObject->data.pObjectReference;
            unsigned int uiIndex = (unsigned int)-1;
            for (unsigned int i = 0; i < pSet->uiSize && uiIndex == (unsigned int)-1; ++i)
                if (pSet->pData[i] == pBase)
                    uiIndex = i;
            if (uiIndex != (unsigned int)-1)
                result = rFunc(aspRef);
        }
        return result;
    }
};
typedef FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};
extern float FUN_140408390(TESObjectREFR*);
// src: PC_PDB_2019 0x140107b20
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();
    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + FUN_140408390(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace f4m_140107b20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
