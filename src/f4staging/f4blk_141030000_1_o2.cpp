// src/f4staging/f4blk_141030000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x141031540
namespace f4m_141031540 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141031540(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141031540

// @f4 0x141031570
namespace f4m_141031570 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141031570(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141031570

// @f4 0x1410315b0
namespace f4m_1410315b0 {
// src: PC_PDB_2019 0x1410315b0
// <lambda_670f92901049c0ce28db5d4e4e716452>::operator()
// Game/AI/Combat/CombatGroup.cpp

class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: float w; };

class Actor {
public:
    bool HasLookAtTarget() const;
    float GetAimHeading() const;
    char m_pad00[0xd0];
    NiPoint3A m_aimPoint;   // +0xd0
};

class CombatUtilities {
public:
    static NiPoint3& CalculateHeadingVector(float heading, NiPoint3& out);
};

class BSScrapArrayAllocator {};
template <class T, class Alloc> class BSTArray {
public:
    template <class U> unsigned int Add(U item);
};

extern "C" { extern float DAT_14371d240; extern float DAT_142c48d60; }

struct Ctx {
    NiPoint3* m_accum;     // +0x00
    NiPoint3* m_hevec;     // +0x08
    void*     m_arr;       // +0x10
    float*    m_floatOut;  // +0x18
};

int lambda(Ctx* ctx, const Actor* actor) {
    float scale = actor->HasLookAtTarget() ? DAT_14371d240 : DAT_142c48d60;
    float heading = actor->GetAimHeading();
    NiPoint3& hp = CombatUtilities::CalculateHeadingVector(heading, *ctx->m_hevec);
    NiPoint3 scaled;
    scaled.x = scale * hp.x;
    scaled.y = scale * hp.y;
    scaled.z = scale * hp.z;
    NiPoint3* acc = ctx->m_accum;
    acc->x += scaled.x; acc->y += scaled.y; acc->z += scaled.z;
    __m128 aimv = _mm_load_ps((const float*)&actor->m_aimPoint);
    ((BSTArray<NiPoint3, BSScrapArrayAllocator>*)ctx->m_arr)->Add(*(NiPoint3A*)&aimv);
    *ctx->m_floatOut += scale;
    return 1;
}
}   // namespace f4m_1410315b0

// @f4 0x141031730
namespace f4m_141031730 {
class NegatedCheckSubject;
bool FUN_1403f4d70(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when FUN_1403f4d70 fails for the second argument, else 0.
uint32_t FUN_141031730(void* owner, NegatedCheckSubject* subject)
{
    return FUN_1403f4d70(subject) ? 0 : 1;
}
}   // namespace f4m_141031730

// @f4 0x141031750
namespace f4m_141031750 {
class NegatedCheckSubject;
bool FUN_1403f4d70(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when FUN_1403f4d70 fails for the argument, else 0.
uint32_t FUN_141031750(NegatedCheckSubject* subject)
{
    return FUN_1403f4d70(subject) ? 0 : 1;
}
}   // namespace f4m_141031750

// @f4 0x141031790
namespace f4m_141031790 {
struct Object_141031790 {
    void* unk00;            
    long refCount;          
};

struct Pointer_141031790 {
    Object_141031790* object;   

    explicit Pointer_141031790(Object_141031790* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->refCount);
    }
};

struct ArrayHolder_141031790 {
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase base;                 
};

struct BigObject_141031790 {
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    ArrayHolder_141031790 arrayHolder;  
};

struct Intermediate_141031790 {
    BigObject_141031790* big;   
};

struct Container_141031790 {
    Intermediate_141031790* intermediate;   
};

int FUN_141031790(Container_141031790* container, Object_141031790* object)
{
    ArrayHolder_141031790* holder = &container->intermediate->big->arrayHolder;
    uint32_t capacity = holder->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&holder->allocator);
    uint32_t index = holder->base.AddUninitialized(allocator, capacity, sizeof(Pointer_141031790));
    if (index != uint32_t(-1))
        new (static_cast<Pointer_141031790*>(holder->allocator.data) + index) Pointer_141031790(object);
    return 1;
}
}   // namespace f4m_141031790

// @f4 0x141031830
namespace f4m_141031830 {
namespace BSContainer {
enum ForEachResult {
    kForEachResult_Stop = 0,
    kForEachResult_Continue = 1
};
}

class CombatCluster {
public:
    CombatCluster* Clone() const;
};

class CombatMember {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint16_t unk0C;
    uint8_t cFlags;
    uint8_t unk0F;
    CombatCluster* pCluster;

    void SetCluster(CombatCluster* apCluster, bool abFlag);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class CombatGroupArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    typedef const T* const_iterator;

    T* QBuffer() { return static_cast<T*>(data); }
    const T* QBuffer() const { return static_cast<const T*>(data); }

    iterator begin() { return !size ? 0 : static_cast<T*>(data); }
    iterator end() { return !size ? 0 : static_cast<T*>(data) + size; }
    const_iterator begin() const { return !size ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return !size ? 0 : static_cast<const T*>(data) + size; }

    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAlloc(this);
        uint32_t uiIndex = AddUninitialized(kAlloc, capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1)) {
            T* pSlot = &QBuffer()[uiIndex];
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc) {
        BSContainer::ForEachResult eResult = BSContainer::kForEachResult_Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arFunc(*it);
            if (eResult != BSContainer::kForEachResult_Continue) {
                break;
            }
        }
        return eResult;
    }
};

class CombatGroup {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatGroupArray<CombatMember> kMembers;
    uint64_t unk38;
    CombatGroupArray<CombatCluster*> kClusters;

    template <class Func>
    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const Func& arFunc) {
        return kMembers.ForEach([&](CombatMember& arMember) -> BSContainer::ForEachResult {
            if (arMember.pCluster == &arCluster) {
                return arFunc(arMember);
            }
            return BSContainer::kForEachResult_Continue;
        });
    }
};

struct lambda_80bedc4142502cd45a70591b3b570531;

BSContainer::ForEachResult FUN_141031910(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember);

struct lambda_80bedc4142502cd45a70591b3b570531 {
    uint32_t& ruinewClusterIndex;
    CombatGroup*& rpNewGroup;
    const CombatCluster& rCluster;

    lambda_80bedc4142502cd45a70591b3b570531(uint32_t& aruinewClusterIndex, CombatGroup*& arpNewGroup, const CombatCluster& arCluster)
        : ruinewClusterIndex(aruinewClusterIndex), rpNewGroup(arpNewGroup), rCluster(arCluster) {}

    BSContainer::ForEachResult operator()(CombatMember& arMember) const {
        return FUN_141031910(this, arMember);
    }
};

// Inner lambda body (0x141031910): clones the cluster on first use and assigns the member to it.
BSContainer::ForEachResult FUN_141031910(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember) {
    if (apClosure->ruinewClusterIndex == static_cast<uint32_t>(-1)) {
        apClosure->ruinewClusterIndex = apClosure->rpNewGroup->kClusters.Add(apClosure->rCluster.Clone());
    }
    arMember.SetCluster(apClosure->rpNewGroup->kClusters.QBuffer()[apClosure->ruinewClusterIndex], (arMember.cFlags & 1) != 0);
    return BSContainer::kForEachResult_Continue;
}

// src: PC_PDB_2019 0x141031830
struct lambda_4fa3c3ebb54ded6793b2d8c893a22543 {
    CombatGroup*& rpNewGroup;

    BSContainer::ForEachResult operator()(const CombatCluster& arCluster) const;
};

// src: PC_PDB_2019 0x141031830
BSContainer::ForEachResult lambda_4fa3c3ebb54ded6793b2d8c893a22543::operator()(const CombatCluster& arCluster) const {
    uint32_t uinewClusterIndex = static_cast<uint32_t>(-1);
    rpNewGroup->ForEachCombatMemberInCluster(arCluster, lambda_80bedc4142502cd45a70591b3b570531(uinewClusterIndex, rpNewGroup, arCluster));
    return BSContainer::kForEachResult_Continue;
}
}   // namespace f4m_141031830

// @f4 0x1410318d0
namespace f4m_1410318d0 {
void FUN_141025e60(void* object);

// Visitor step: passes the object the entry points to on, and asks to keep going.
uint32_t FUN_1410318d0(void*** entry)
{
    FUN_141025e60(**entry);
    return 1;
}
}   // namespace f4m_1410318d0

// @f4 0x141031910
namespace f4m_141031910 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141031910Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A group of combat members close to each other; reference counted at 0x08.  src: PC_PDB_2019 CombatCluster
class CombatCluster {
public:
    virtual ~CombatCluster();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    // src: f4decomp_symbols.json (CombatCluster::Clone)
    CombatCluster* Clone() const;

    uint32_t uiRefCount;
};

// A counted reference to a cluster.  src: PC_PDB_2019 NiPointer<CombatCluster>
class Unknown141031910ClusterPtr {
public:
    Unknown141031910ClusterPtr(CombatCluster* apObject)
    {
        m_pObject = apObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    operator CombatCluster*() const { return m_pObject; }

    CombatCluster* m_pObject;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 CombatGroup (field types)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

};

// A BSTArray<NiPointer<CombatCluster> > on the heap allocator.  src: PC_PDB_2019 CombatGroup::ClusterArray
class Unknown141031910ClusterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141031910ClusterPtr& operator[](uint32_t index) { return static_cast<Unknown141031910ClusterPtr*>(data)[index]; }

    uint32_t Add(CombatCluster* const& apCluster)
    {
        Unknown141031910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown141031910ClusterPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown141031910ClusterPtr*>(data) + index) Unknown141031910ClusterPtr(apCluster);
        }
        return index;
    }
};

// src: PC_PDB_2019 CombatActor
class CombatActor {
public:
    uint32_t hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
};

// src: PC_PDB_2019 CombatMember
class CombatMember : public CombatActor {
public:
    // src: f4decomp_symbols.json (CombatMember::SetCluster)
    void SetCluster(CombatCluster* apCluster, bool abFlag);

    CombatCluster* spCluster;
};

class CombatTarget;
class CombatGroupDetectionListener;

// src: PC_PDB_2019 CombatGroup
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget*> TargetArray;
    BSTArray<CombatMember> MemberArray;
    CombatGroupDetectionListener* spDetectionListener;
    Unknown141031910ClusterArray ClusterArray;
};

// A lambda of CombatGroup that puts members into a clone of a cluster, added on first use.  src: PC_PDB_2019 0x141031910
struct Unknown141031910Lambda {
    BSContainer::ForEachResult FUN_141031910(CombatMember& arMember) const;

    uint32_t* puiClusterIndex;
    CombatGroup** ppGroup;
    const CombatCluster* pCluster;
};

BSContainer::ForEachResult Unknown141031910Lambda::FUN_141031910(CombatMember& arMember) const
{
    uint32_t uiIndex = *puiClusterIndex;
    *puiClusterIndex = uiIndex == 0xffffffff ? (*ppGroup)->ClusterArray.Add(pCluster->Clone()) : uiIndex;
    arMember.SetCluster((*ppGroup)->ClusterArray[*puiClusterIndex], ((arMember.Flags >> 16) & 1) != 0);
    return BSContainer::kContinue;
}
}   // namespace f4m_141031910

// @f4 0x141031a00
namespace f4m_141031a00 {
extern __m128 DAT_142c4a520;
extern __m128 DAT_142c49380;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct BasisDirection {
  union {
    __m128 v;
    float xyz[4];
  };

  static BasisDirection fromXYZ(float x, float y, float z) {
    BasisDirection p;
    p.xyz[0] = x;
    p.xyz[1] = y;
    p.xyz[2] = z;
    return p;
  }
  __m128 get() const { return _mm_load_ps(xyz); }
  void put(__m128 value) { v = value; }
  BasisDirection &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    unit = _mm_and_ps(unit, nonzero);
    v = _mm_and_ps(unit, finite);
    return *this;
  }
  BasisDirection crossFrom(const BasisDirection &other) const {
    PackedFloat4 azxy = permute<0xd2>(v);
    PackedFloat4 byzx = permute<0xc9>(other.v);
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    BasisDirection result;
    result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DAT_142c49380);
    return result;
  }
};

struct Location {
  float x, y, z;
  Location() {}
  Location(float x, float y, float z) : x(x), y(y), z(z) {}
  Location(const Location &p) : x(p.x), y(p.y), z(p.z) {}
  Location operator+(const Location &p) const {
    return Location(x + p.x, y + p.y, z + p.z);
  }
  BasisDirection packed() const { return BasisDirection::fromXYZ(x, y, z); }
};
extern const Location DAT_1438487c0, DAT_145c08da0;
extern float DAT_143723930, DAT_143723948, DAT_143723960, DAT_143723978,
    DAT_143723990, DAT_1437239a8;
extern float FUN_141b12e50(float, float);
extern unsigned FUN_141b12cf0();
struct DetectionState {
  unsigned state[3], flags;
  bool exact() const { return ((flags >> 16) & 1) != 0; }
  bool confirmed() const { return ((flags >> 21) & 1) != 0; }
};
struct Observer {
  unsigned char referenceData[0xd0];
  Location position;
};
static float detectionOffsetRadius(const DetectionState &state, bool visual) {
  if (state.exact())
    return 0.0f;
  if (state.confirmed()) {
    if (visual)
      return FUN_141b12e50(DAT_143723930, DAT_143723948);
  } else {
    if (visual)
      return FUN_141b12e50(DAT_143723960, DAT_143723978);
  }
  return FUN_141b12e50(DAT_143723990, DAT_1437239a8);
}
// src: CombatDetectionAttackLocation confirmed, visual, and sound offset
// settings
Location GetCombatDetectionAttackLocation(const Observer &observer,
                                          const DetectionState &state,
                                          const Location &location,
                                          bool visual) {
  float distance = detectionOffsetRadius(state, visual);
  Location calculated;
  bool hasOffset = false;
  if (distance > 0.0f) {
    if (FUN_141b12cf0() >= 0x7fffffffU)
      distance = -distance;
    BasisDirection up = DAT_1438487c0.packed();
    BasisDirection dir = BasisDirection::fromXYZ(
        location.x - observer.position.x, location.y - observer.position.y,
        location.z - observer.position.z);
    BasisDirection side = up.crossFrom(dir);
    side.normalize();
    side.put(_mm_mul_ps(side.get(), _mm_set1_ps(distance)));

    calculated = Location(side.xyz[0], side.xyz[1], side.xyz[2]);
    hasOffset = true;
  }
  return location + (hasOffset ? Location(calculated) : DAT_145c08da0);
}
}   // namespace f4m_141031a00

// @f4 0x141031c40
namespace f4m_141031c40 {
struct TESObjectREFR;

struct Radius
{
    float radius;
};

struct Array
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase entries;
};

struct Entry
{
    TESObjectREFR* refr;
    float distance;
};

struct WorldLocation
{
    uint8_t data[0x20];
};

struct Functor
{
    void* vtable;
    BSScrapArrayAllocator* allocator;
};

extern "C" unsigned char DAT_142c49db8[];
extern "C" void* FUN_14040bcb0(void*, void*);
extern "C" float FUN_140390da0(void*, void*);
extern "C" bool FUN_141b10e10(BSTArrayBase*, const Functor*, void*, uint32_t, uint32_t, uint32_t);

class Lambda
{
public:
    int FUN_141031c40(TESObjectREFR* refr);

private:
    void* mLocation;
    Radius* mRadius;
    Array* mArray;
};

int Lambda::FUN_141031c40(TESObjectREFR* refr)
{
    union
    {
        WorldLocation location;
        Functor functor;
    } scratch;

    void* worldResult = FUN_14040bcb0(refr, &scratch.location);
    float distance = FUN_140390da0(mLocation, worldResult);
    float radius = mRadius->radius;
    if (!(distance >= radius * radius))
    {
        Array* array = mArray;
        int low = 0;
        int index = -1;
        uint32_t count = array->entries.size;
        if (count == 0)
        {
            index = low;
        }
        else
        {
            int high = (int)(count - 1);
            if (high >= 0)
            {
                while (low <= high && index == -1)
                {
                    int mid = low + ((high - low) >> 1);
                    Entry* entry = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)mid << 4));
                    if (!(distance > entry->distance))
                    {
                        if (entry->distance > distance)
                            high = mid - 1;
                        else
                            index = mid;
                    }
                    else
                    {
                        low = mid + 1;
                    }
                }
            }
            if (index == -1)
            {
                index = low;
                if (index == -1)
                    return 1;
            }
        }

        uint32_t capacity = array->allocator.capacity;
        void* items = array->allocator.data;
        (&scratch.functor.vtable)[0] = DAT_142c49db8;
        scratch.functor.allocator = &array->allocator;
        if (FUN_141b10e10(&array->entries, &scratch.functor, items, capacity, (uint32_t)index, sizeof(Entry)))
        {
            Entry* inserted = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)index << 4));
            if (inserted != 0)
            {
                inserted->distance = distance;
                inserted->refr = refr;
            }
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_141031c40

// @f4 0x141031d90
namespace f4m_141031d90 {
struct Object
{
    void** unknown000;
    void** unknown008;
};

bool FUN_1410b20d0(void* target, void* source);

bool FUN_141031d90(Object* object, void* target)
{
    if (FUN_1410b20d0(target, *object->unknown000))
        *object->unknown008 = target;
    return *object->unknown008 == 0;
}
}   // namespace f4m_141031d90

// @f4 0x141031e00
namespace f4m_141031e00 {
struct Object
{
    void** unknown000;
    void** unknown008;
};

bool FUN_1410b21b0(void* target, void* source);

bool FUN_141031e00(Object* object, void* target)
{
    if (FUN_1410b21b0(target, *object->unknown000))
        *object->unknown008 = target;
    return *object->unknown008 == 0;
}
}   // namespace f4m_141031e00

// @f4 0x141031e60
namespace f4m_141031e60 {
// Tests whether the object behind the handle is ready.  src: reasoned name
extern "C" bool FUN_140dff960(void* object, void* arg2);

// Returns true when the readiness test fails.  src: reasoned name
int FUN_141031e60(void** self, void* arg2)
{
    return !FUN_140dff960(*self, arg2);
}
}   // namespace f4m_141031e60

// @f4 0x141031ea0
namespace f4m_141031ea0 {
struct Object
{
    void* unknown000;
    const float* value;
};

bool FUN_140dab700(void* other, void* field, float value);

int FUN_141031ea0(Object* object, void* other)
{
    return !FUN_140dab700(other, object->unknown000, *object->value);
}
}   // namespace f4m_141031ea0

// @f4 0x141031ef0
namespace f4m_141031ef0 {
extern "C" bool FUN_140dab4a0(void* actor, void* position, float radius);

struct CheckContext {
    void* position;
    float* radius;
};

int FUN_141031ef0(CheckContext* context, void* actor)
{
    return !FUN_140dab4a0(actor, context->position, *context->radius);
}
}   // namespace f4m_141031ef0

// @f4 0x141031f40
namespace f4m_141031f40 {
// Actor::IsPointInHeadingCone (FUN_140dab9c0)  // src: PDB 1.10.155
char FUN_140dab9c0(void* aActor, void* aPoint, float aAngle);

// Capture state of the CombatGroup heading-cone test lambda  // src: PDB 1.10.155
struct HeadingConeCapture
{
    void* origin;
    const float* angle;
};

// src: PDB 1.10.155 <lambda_6fa026e45f74ffd9857b89c68f14fa73>::operator()
int FUN_141031f40(HeadingConeCapture* aState, void* aActor)
{
    return !FUN_140dab9c0(aActor, aState->origin, *aState->angle);
}
}   // namespace f4m_141031f40

// @f4 0x141031f70
namespace f4m_141031f70 {
struct VisitedObject;

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void FUN_140dfe540(VisitedObject* object, uint32_t count);

// Visitor that applies a count of one to every object it is shown.
struct SetFlagVisitor
{
    VisitControl FUN_141031f70(VisitedObject* object);
};

// Applies a count of one to the object and keeps visiting.
VisitControl SetFlagVisitor::FUN_141031f70(VisitedObject* object)
{
    FUN_140dfe540(object, 1);
    return kVisitContinue;
}
}   // namespace f4m_141031f70

// @f4 0x141031fa0
namespace f4m_141031fa0 {
void FUN_140dfe540(void*, int);

int FUN_141031fa0(void* apArg1)
{
    FUN_140dfe540(apArg1, 1);
    return 1;
}
}   // namespace f4m_141031fa0

// @f4 0x141031fd0
namespace f4m_141031fd0 {
void FUN_140dfe540(void*, int);

int FUN_141031fd0(void* apArg1, void* apArg2)
{
    FUN_140dfe540(apArg2, 2);
    return 1;
}
}   // namespace f4m_141031fd0
