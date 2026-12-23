// src/f4staging/f4blk_140100000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x140107450
namespace f4m_140107450 {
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
    return point.x * point.x + point.y * point.y;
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
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const; };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
// The engine array: the count lives in the base, the elements are read through the allocator buffer.
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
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
template<class T> class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
    NiPointer& operator=(const NiPointer& rhs) {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct FindClosestReference {
    NiPoint3 Center;
    float fClosestDistSqr;
    NiPointer<TESObjectREFR>* pClosest;
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        float distance = (aspRef.m_pObject->data.Location - Center).SqrLength();
        if (distance < fClosestDistSqr) {
            const_cast<FindClosestReference*>(this)->fClosestDistSqr = distance;
            *pClosest = aspRef;
        }
        return BSContainer::kContinue;
    }
};
template<class T> struct FilterReferencesForAllKeywordsOfSet {
    // every keyword of this set must be on a reference before the wrapped functor sees it
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>& rKeywords;
    T& rFunc;
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef) const;
};
}
// src: PC_PDB_2019 0x140107450
template<> BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet<FindClosestReference>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (aspRef.m_pObject)
    {
        bool hasAll = true;
        for (unsigned int i = 0; i < rKeywords.QSize() && hasAll; ++i)
            hasAll = aspRef->HasKeyword(rKeywords[i], 0);
        if (hasAll)
            eResult = rFunc(aspRef);
    }
    return eResult;
}
}   // namespace f4m_140107450

// @f4 0x1401077c0
namespace f4m_1401077c0 {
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
    return point.x * point.x + point.y * point.y;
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
namespace {
struct CollectReferences;
template<class T> struct FilterReferencesForAllKeywordsOfSet;
typedef FilterReferencesForAllKeywordsOfSet<CollectReferences> KeywordFilter;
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
extern BSContainer::ForEachResult FUN_140107360(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x1401077c0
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
            result = FUN_140107360(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + FUN_140408390(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = FUN_140107360(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace f4m_1401077c0

// @f4 0x140107970
namespace f4m_140107970 {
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

    return point.x * point.x + point.y * point.y;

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

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesForAllKeywordsOfSet;

typedef FilterReferencesForAllKeywordsOfSet<FindClosestReference> KeywordFilter;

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

extern BSContainer::ForEachResult FUN_140107450(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107970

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

            result = FUN_140107450(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + FUN_140408390(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FUN_140107450(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107970

// @f4 0x140107da0
namespace f4m_140107da0 {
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

    return point.x * point.x + point.y * point.y;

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

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesOfAnyBaseObjectOfSet;

typedef FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> KeywordFilter;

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

extern BSContainer::ForEachResult FUN_1401075f0(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107da0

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

            result = FUN_1401075f0(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + FUN_140408390(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FUN_1401075f0(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107da0

// @f4 0x140107f50
namespace f4m_140107f50 {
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

    return point.x * point.x + point.y * point.y;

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

namespace {

struct CollectReferences;

template<class T> struct FilterReferencesOfBaseObject;

typedef FilterReferencesOfBaseObject<CollectReferences> KeywordFilter;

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

extern BSContainer::ForEachResult FUN_1401076a0(const KeywordFilter*, NiPointer<TESObjectREFR>);

// src: PC_PDB_2019 0x140107f50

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

            result = FUN_1401076a0(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + FUN_140408390(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FUN_1401076a0(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace f4m_140107f50
