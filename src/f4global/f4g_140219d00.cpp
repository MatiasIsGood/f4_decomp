#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Actor.h"
#include "Workshop_ContextData.h"
#include "Workshop_PlacementItemData.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include <intrin.h>
#include <math.h>
#include <windows.h>

extern uint8_t DAT_1458df5f2;
extern uint8_t DAT_1458df5f1;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopRefHandle;
extern WorkshopRefHandle DAT_1458df96c;
class BGSKeyword;
class TBO_InstanceData;
extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458dff40;
extern BGSKeyword* DAT_1458dfde8;
extern Workshop::PlacementItemData DAT_1458dfe60;
extern uint32_t DAT_145b02960;
extern float DAT_142c4b1a0;
extern float DAT_142c48d68;

struct ScrapSetNode_140219d00 {
    TESObjectREFR* items[6];
    ScrapSetNode_140219d00* links[7];
    uint32_t count;
};
static_assert(offsetof(ScrapSetNode_140219d00, count) == 0x68, "scrap set node entry count");

struct ScrapArena_140219d00 {
    void* vtable;
    uint32_t entryCount;
    uint32_t nodeCapacity;
    ScrapSetNode_140219d00* root;
    void* reserved;
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> RefArray_140219d00;
static_assert(sizeof(RefArray_140219d00) == 0x20, "scrap array layout");

struct QueryContext_140219d00 {
    void* mem;
    int32_t count;
    uint32_t flags;
    void* memCopy;
    uint32_t batch;
};

struct QueryWrapper_140219d00 {
    void* ptr;
};

struct Collector_140219d00 {
    Collector_140219d00(ScrapArena_140219d00** apSet, int* apCount) : setPtr(apSet), countPtr(apCount) {}
    ScrapArena_140219d00** setPtr;
    int* countPtr;
};

struct TransformObject_140219d00 {
    uint8_t unk00[0x70];
    NiTransform worldTransform;
};

static_assert(offsetof(TransformObject_140219d00, worldTransform) == 0x70, "world transform offset");

// src: PC_PDB_2019 TESObjectREFR::Get3D, GetBoundMin, GetBoundMax and IsDead
struct WorkshopReferenceQueries_140219d00 {
    void* beforeGet3D[0x460 / 8];
    const TransformObject_140219d00* (*get3D)(const TESObjectREFR*);
    void* beforeGetBoundMin[(0x498 - 0x468) / 8];
    const NiPoint3* (*getBoundMin)(const TESObjectREFR*, NiPoint3*);
    const NiPoint3* (*getBoundMax)(const TESObjectREFR*, NiPoint3*);
    void* beforeIsDead[(0x600 - 0x4a8) / 8];
    bool (*isDead)(const TESObjectREFR*, bool);
};

static_assert(offsetof(WorkshopReferenceQueries_140219d00, getBoundMin) == 0x498, "GetBoundMin slot");
static_assert(offsetof(WorkshopReferenceQueries_140219d00, getBoundMax) == 0x4a0, "GetBoundMax slot");
static_assert(offsetof(WorkshopReferenceQueries_140219d00, isDead) == 0x600, "IsDead slot");

static inline const WorkshopReferenceQueries_140219d00* ReferenceQueries_140219d00(const TESObjectREFR* ref)
{
    return *reinterpret_cast<const WorkshopReferenceQueries_140219d00* const*>(ref);
}

struct hknpAabbQuery {
    explicit hknpAabbQuery(const hkAabb& queryBounds)
    {
        collisionFilterInfo = 0;
        userData = 0;
        filter = nullptr;
        modifier = 0;
        material = 0xffff;
        bounds = queryBounds;
    }

    void* filter;
    uint16_t material;
    uint32_t collisionFilterInfo;
    uint64_t userData;
    uint8_t modifier;
    uint8_t padding[7];
    hkAabb bounds;
};

// src: PC_PDB_2019 hknpCollisionResult::m_hitBodyInfo
struct hknpBodyId { uint32_t value; };

struct QueryResult_140219d00 {
    uint8_t unk00[0x40];
    hknpBodyId bodyId;
    uint8_t unk44[0x1c];
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    uint8_t collectorBase[0x18];
};

class __declspec(align(16)) hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();

    QueryResult_140219d00* data;
    int32_t size;
    uint32_t capacityAndFlags;
    QueryResult_140219d00 inlineHits[10];
    void* spLatentWorld;
};
static_assert(sizeof(QueryResult_140219d00) == 0x60, "collision result stride");
static_assert(offsetof(hknpUniqueBodyIdHitCollector, inlineHits) == 0x30, "collector inline capacity");
static_assert(offsetof(hknpUniqueBodyIdHitCollector, spLatentWorld) == 0x3f0, "collector world member");
static_assert(sizeof(hknpUniqueBodyIdHitCollector) == 0x400, "collector object extent");

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: PC_PDB_2019 hknpModifierManager, hknpWorld, bhkWorld
struct WorkshopModifiers_140219d00 {
    uint8_t pad[0x5e8];
    void* m_collisionFilter;
};

class hknpWorld {
public:
    void queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* results) const;
    uint8_t unk00[0x150];
    WorkshopModifiers_140219d00* m_modifierManager;
    uint8_t unk158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "world thread-safety offset");

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
    uint8_t unk00[0x60];
    hknpBSWorld* spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld* GetbhkWorld() const;
};
extern "C" TESObjectREFR* FUN_140481000(const TESObjectREFR*, BGSKeyword*);

namespace Workshop {
    bool IsValidMultiSelectItem(TESObjectREFR* refr);
    bool IsMannequin(const TESObjectREFR* refr);
    void PrepareMovingStackedWires();
    bool WorkshopCanCreateRef(const TESObjectREFR* templateReference, const TESObjectREFR& refr);
    void ProcessExpandActiveEdit(const ContextData& arContext);
}

static_assert(sizeof(Workshop::ContextData) == 0x30, "Workshop context layout");
static_assert(offsetof(Workshop::ContextData, pParentCell) == 0x20, "parent cell offset");

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template <class T, class TManager>
bool BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> WorkshopRefInterface;

template <class TInterface>
class BSPointerHandleSmartPointer
{
public:
    TESObjectREFR* m_pObject;
    static TESObjectREFR* Acquire(TESObjectREFR* p) { if (p) p->IncRefCount(); return p; }
    BSPointerHandleSmartPointer() : m_pObject(nullptr) {}
    BSPointerHandleSmartPointer(const NiPointer<TESObjectREFR>& r) : m_pObject(Acquire(static_cast<TESObjectREFR*>(r))) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& r) : m_pObject(Acquire(r.m_pObject)) {}
};
typedef BSPointerHandleSmartPointer<WorkshopRefInterface> WorkshopRefSmartPointer;
void FUN_141b13830(ScrapArena_140219d00* arena);
void* FUN_141b138a0(ScrapArena_140219d00* arena, uint32_t size);
bool FUN_1400674e0(ScrapArena_140219d00* arena, TESObjectREFR* const& key, TESObjectREFR* const& value);
void FUN_1402261e0(const ExtraDataList* list, const Collector_140219d00& collector, BGSKeyword* keyword);
// Q14: NiTransform::operator* with explicit return storage for each bound.
NiPoint3A* FUN_14000a540(const NiTransform* transform, NiPoint3A* result, const NiPoint3* point);
uint32_t FUN_14021eaa0(RefArray_140219d00* array, WorkshopRefSmartPointer aItem);
void FUN_140229450(ScrapSetNode_140219d00* node, QueryWrapper_140219d00** wrapper);
namespace TESHavokUtilities { TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId bodyId); }
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword, bool flag) const;
};
bool FUN_1403f4070(TESObjectREFR* refr);
bool FUN_140da75a0(const Actor* refr);
void FUN_140065150(ScrapArena_140219d00* arena);
struct PlacementVisit_140219d00 {
    const NiPoint3* location;
    const float* zAngle;
};

struct PlacementVisitShim_140219d00 {
    PlacementVisit_140219d00* functor;
};

uint32_t FUN_1402298f0(ScrapSetNode_140219d00* link, PlacementVisitShim_140219d00* context);
uint32_t FUN_14021a970(PlacementVisit_140219d00* context, TESObjectREFR* item);

struct ExpansionRefSet_140219d00 : ScrapArena_140219d00 {
    ExpansionRefSet_140219d00()
    {
        FUN_141b13830(this);
        entryCount = 0;
        nodeCapacity = 6;
        root = nullptr;
        reserved = nullptr;
        auto* node = static_cast<ScrapSetNode_140219d00*>(FUN_141b138a0(this, 0x80));
        node->count = 0;
        node->links[0] = nullptr;
        root = node;
    }

    ~ExpansionRefSet_140219d00()
    {
        FUN_140065150(this);
    }
};

// src: PC_PDB_2019, the BSTArray iterator shape used by the min-distance sibling.
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template<class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* current) : current(current) {}

    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }

    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }

private:
    T* current;
};

struct ExpansionRefs_140219d00 : RefArray_140219d00 {
    BSTArrayIterator<TESObjectREFR*> begin()
    {
        return BSTArrayIterator<TESObjectREFR*>(size == 0 ? nullptr : static_cast<TESObjectREFR**>(data));
    }

    BSTArrayIterator<TESObjectREFR*> end()
    {
        return BSTArrayIterator<TESObjectREFR*>(size == 0 ? nullptr : static_cast<TESObjectREFR**>(data) + size);
    }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    ~ExpansionRefs_140219d00()
    {
        Clear();
    }
};


// Q14: the inline body of NiTransform::operator*(const NiPoint3&) (kept out of line at 0x14000a540), with its scaled and summed
// temporaries written to a caller scratch block
static inline void TransformBound_140219d00(const NiTransform& transform, const NiPoint3& point,
                                                    float* scaled, float* sum, NiPoint3A& out)
{
    __declspec(align(16)) NiPoint3A translationPoint;
    translationPoint.x = transform.m_Translate.x;
    translationPoint.y = transform.m_Translate.y;
    translationPoint.z = transform.m_Translate.z;
    const __m128 translation = _mm_load_ps(&translationPoint.x);
    const NiMatrix3& matrix = transform.m_Rotate;
    __declspec(align(16)) NiPoint3A rotated;
    rotated.x = (matrix.m_pEntry[1].v.x * point.y + matrix.m_pEntry[0].v.x * point.x) + matrix.m_pEntry[2].v.x * point.z;
    rotated.y = (matrix.m_pEntry[0].v.y * point.x + matrix.m_pEntry[1].v.y * point.y) + matrix.m_pEntry[2].v.y * point.z;
    rotated.z = (matrix.m_pEntry[0].v.z * point.x + matrix.m_pEntry[1].v.z * point.y) + matrix.m_pEntry[2].v.z * point.z;
    const __m128 scaledPoint = _mm_mul_ps(_mm_set1_ps(transform.m_fScale), rotated);
    const __m128 sumPoint = _mm_add_ps(translation, scaledPoint);
    _mm_store_ps(scaled, scaledPoint);
    _mm_store_ps(sum, sumPoint);
    out = sumPoint;
}

// Q14: the inline lookup of the scrap set (binary search per node, then the child link)
static inline bool SetContains_140219d00(ScrapSetNode_140219d00* node, TESObjectREFR* ref)
{
    while (node) {
        uint32_t n = node->count;
        uint32_t low = 0;
        uint32_t high = n;
        while (low < high) {
            uint32_t mid = (low + high) >> 1;
            if ((uintptr_t)ref <= (uintptr_t)node->items[mid])
                high = mid;
            else
                low = mid + 1;
        }
        if (high < n && node->items[high] == ref)
            return true;
        node = node->links[high];
    }
    return false;
}

// src: PC_PDB_2019 0x140219d00
void Workshop::ProcessExpandActiveEdit(const ContextData& arContext)
{
    if (!DAT_1458df5f2)
        return;
    const bool alreadyExpanded = DAT_1458df5f1 != 0;
    DAT_1458df5f2 = 0;
    if (alreadyExpanded)
        return;

    NiPointer<TESObjectREFR> sprefr;
    WorkshopRefInterface::GetSmartPointer(DAT_1458df96c, sprefr);
    if (!sprefr)
        return;
    if (!IsValidMultiSelectItem(sprefr))
        return;

    ExpansionRefSet_140219d00 foundExpansionRefrSet;
    TESObjectREFR* setKey = sprefr;
    FUN_1400674e0(&foundExpansionRefrSet, setKey, setKey);

    ScrapArena_140219d00* expansionSet = &foundExpansionRefrSet;
    int foundCount = 0;
    if (DAT_1458df790) {
        const ExtraDataList* linkedRefList = sprefr->spExtraList.pPtr;  // Q14: the list is read before the collector is built
        FUN_1402261e0(linkedRefList, Collector_140219d00(&expansionSet, &foundCount), DAT_1458df790);
    }

    const TransformObject_140219d00* transform = ReferenceQueries_140219d00(sprefr)->get3D(sprefr);
    __declspec(align(4)) NiPoint3 localMin;
    const NiPoint3* boundMin = ReferenceQueries_140219d00(sprefr)->getBoundMin(sprefr, &localMin);
    __declspec(align(16)) NiPoint3A basisStorage;
    const NiPoint3A& basisResult = *FUN_14000a540(&transform->worldTransform, &basisStorage, boundMin);
    float lowerX = basisResult.x;
    float lowerY = basisResult.y;
    float lowestA = basisResult.z;

    const TransformObject_140219d00* transform2 = ReferenceQueries_140219d00(sprefr)->get3D(sprefr);
    __declspec(align(4)) NiPoint3 localMax;
    const NiPoint3* boundMax = ReferenceQueries_140219d00(sprefr)->getBoundMax(sprefr, &localMax);
    __declspec(align(16)) NiPoint3A secondStorage;
    const NiPoint3A& secondResult = *FUN_14000a540(&transform2->worldTransform, &secondStorage, boundMax);
    float upperX = secondResult.x;
    float upperY = secondResult.y;

    ExpansionRefs_140219d00 refs;
    FUN_14021eaa0(&refs, sprefr);

    const float heightTolerance = 5.0f;
    bool found = false;

    do {
        found = false;
        QueryContext_140219d00 aabbQuery;
        aabbQuery.mem = 0;
        aabbQuery.count = 0;
        aabbQuery.flags = 0x80000000;
        aabbQuery.batch = 10;

        const int32_t byteCount = (aabbQuery.batch * static_cast<int32_t>(sizeof(hkAabb)) + 0x7f) & ~0x7f;
        void* mem = hkMemoryRouter::getInstance().stack().fastBlockAlloc(byteCount);

        aabbQuery.mem = mem;
        aabbQuery.memCopy = mem;
        aabbQuery.flags = 0x8000000a;
        void* querySlot = &aabbQuery;
        QueryWrapper_140219d00 wrapper;
        wrapper.ptr = querySlot;
        QueryWrapper_140219d00* wrapperPtr = &wrapper;
        if (foundExpansionRefrSet.root)
            FUN_140229450(foundExpansionRefrSet.root, &wrapperPtr);

        TESObjectCELL* cell = arContext.pParentCell;
        bhkWorld* wrapperWorld = cell ? cell->GetbhkWorld() : nullptr;
        hknpBSWorld* world = wrapperWorld ? wrapperWorld->spWorldNP : nullptr;
        if (world) {
            const uint8_t actorReferenceForm = 0x41;
            for (int32_t outerIndex = 0; outerIndex < aabbQuery.count; ++outerIndex) {
                hknpAabbQuery query(static_cast<const hkAabb*>(aabbQuery.mem)[outerIndex]);
                struct ReadAccess {
                    hknpThreadSafetyCheck& check;

                    explicit ReadAccess(hknpThreadSafetyCheck& owner) : check(owner)
                    {
                        check.acquireReadAccess();
                    }

                    ~ReadAccess()
                    {
                        check.releaseReadAccess();
                    }
                };
                void* filter;
                {
                    ReadAccess access(world->m_threadSafetyCheck);
                    filter = world->m_modifierManager->m_collisionFilter;
                }
                query.filter = filter;
                hknpUniqueBodyIdHitCollector collector;
                world->queryAabb(query, &collector);

                // Q14: Track the byte position separately from the hit count.
                int32_t i = 0;
                if (i < collector.size) {
                    int32_t byteOffset = 0;
                    do {
                        const QueryResult_140219d00* hit = reinterpret_cast<const QueryResult_140219d00*>(
                            reinterpret_cast<const char*>(collector.data) + byteOffset);
                        // Q14: Copy the body ID by value and keep the set key separate from the current reference.
                        TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*world, hknpBodyId(hit->bodyId));
                        TESObjectREFR* curRef = ref;
                        if (!curRef)
                            continue;
                        Actor* candidate = curRef->cFormType == actorReferenceForm ? static_cast<Actor*>(curRef) : nullptr;
                        // Q14: Preserve the positive liveness result for both kinds of reference.
                        bool alive = true;
                        if (candidate)
                            alive = !ReferenceQueries_140219d00(curRef)->isDead(curRef, true);
                        if (!alive)
                            continue;
                        TESObjectREFR* linked = curRef->spExtraList.pPtr->GetLinkedRef(DAT_1458dff40, true);
                        if (!linked)
                            continue;
                        const BGSKeyword* keyword = DAT_1458dfde8;
                        if (!keyword)
                            continue;
                        const IKeywordFormBase* keywordForm = static_cast<const IKeywordFormBase*>(linked);
                        typedef bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
                        const auto* linkedVtable = *reinterpret_cast<const HasKeyword* const*>(keywordForm);
                        if (!linkedVtable[1](keywordForm, keyword, nullptr))
                            continue;
                        if (FUN_1403f4070(curRef))
                            continue;
                        // Q14: Keep the optional link test as a positive predicate.
                        const auto isUnlinked = [](const TESObjectREFR* item) -> bool {
                            return DAT_1458df790 ? !FUN_140481000(item, DAT_1458df790) : true;
                        };
                        if (!isUnlinked(curRef))
                            continue;
                        Actor* actor = curRef->cFormType == actorReferenceForm ? static_cast<Actor*>(curRef) : nullptr;
                        if (actor) {
                            if (!FUN_140da75a0(actor) || IsMannequin(curRef))
                                continue;
                        }
                        if (!WorkshopCanCreateRef(nullptr, *curRef))
                            continue;
                        if (SetContains_140219d00(foundExpansionRefrSet.root, ref))
                            continue;

                        FUN_1400674e0(&foundExpansionRefrSet, ref, ref);
                        found = true;

                        const TransformObject_140219d00* refTransform = ReferenceQueries_140219d00(ref)->get3D(ref);
                        __declspec(align(4)) NiPoint3 localRefBound;
                        const NiPoint3* refBoundMin = ReferenceQueries_140219d00(ref)->getBoundMin(ref, &localRefBound);
                        __declspec(align(16)) NiPoint3A candPos;
                        __declspec(align(16)) float lowScaled[4];
                        __declspec(align(16)) float lowSum[4];
                        TransformBound_140219d00(refTransform->worldTransform, *refBoundMin, lowScaled, lowSum, candPos);

                        const TransformObject_140219d00* refTransform2 = ReferenceQueries_140219d00(ref)->get3D(ref);
                        __declspec(align(4)) NiPoint3 localRefUpperBound;
                        const NiPoint3* refBoundMax = ReferenceQueries_140219d00(ref)->getBoundMax(ref, &localRefUpperBound);
                        __declspec(align(16)) NiPoint3A candRot;
                        __declspec(align(16)) float highScaled[4];
                        __declspec(align(16)) float highSum[4];
                        TransformBound_140219d00(refTransform2->worldTransform, *refBoundMax, highScaled, highSum, candRot);

                        const float cz = _mm_cvtss_f32(_mm_shuffle_ps(candPos, candPos, _MM_SHUFFLE(2, 2, 2, 2)));
                        const float absdz = fabsf(lowestA - cz);
                        uint32_t index = 0xffffffff;
                        if (absdz > heightTolerance && cz < lowestA) {
                            lowestA = cz;
                            refs.Clear();
                            const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs);
                            index = refs.AddUninitialized(functor, refs.capacity, sizeof(ref));
                        } else if (!(absdz > heightTolerance) || cz == lowestA) {
                            const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs);
                            index = refs.AddUninitialized(functor, refs.capacity, sizeof(ref));
                        }
                        if (index != 0xffffffff) {
                            TESObjectREFR** slot = static_cast<TESObjectREFR**>(refs.data) + index;
                            if (slot)
                                *slot = ref;
                        }

                        if (lowerX >= candPos.x) lowerX = candPos.x;
                        if (lowerY >= candPos.y) lowerY = candPos.y;
                        if (!(upperX > candRot.x)) upperX = candRot.x;
                        if (!(upperY > candRot.y)) upperY = candRot.y;
                    } while (++i, byteOffset += sizeof(QueryResult_140219d00), i < collector.size);
                }
            }
        }

        void* memPtr = aabbQuery.memCopy;
        uint32_t batchSize = aabbQuery.batch;
        if (memPtr == aabbQuery.mem)
            aabbQuery.count = 0;
        const int32_t size = (batchSize * static_cast<int>(sizeof(hkAabb)) + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(memPtr, size);
        aabbQuery.count = 0;
        if (static_cast<int32_t>(aabbQuery.flags) >= 0) {
            auto& allocator = hkContainerHeapAllocator().get(&aabbQuery);
            allocator.bufFree(aabbQuery.mem, (aabbQuery.flags & 0x3fffffff) * sizeof(hkAabb));
        }
    } while (found);

    if (foundExpansionRefrSet.entryCount > 1 && refs.size > 0) {
        float centerX = lowerX + (upperX - lowerX) * DAT_142c4b1a0;
        float centerY = lowerY + (upperY - lowerY) * DAT_142c4b1a0;
        TESObjectREFR* closest = refs.size == 1 ? *static_cast<TESObjectREFR**>(refs.data) : nullptr;
        if (!closest) {
            float best = DAT_142c48d68;
            auto it = refs.begin();
            const auto end = refs.end();
            __declspec(align(16)) float center[4];
            __declspec(align(16)) float delta[4];
            for (; it != end; ++it) {
                center[0] = centerX;
                center[1] = centerY;
                center[2] = lowestA;
                _mm_store_ps(delta, _mm_sub_ps((*it)->data.Location, _mm_load_ps(center)));
                const __m128 packedDelta = _mm_load_ps(delta);
                const __m128 dy = _mm_shuffle_ps(packedDelta, packedDelta, _MM_SHUFFLE(1, 1, 1, 1));
                const float dist2 = _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(packedDelta, packedDelta)));
                if (dist2 < best) {
                    best = dist2;
                    closest = (*it);
                }
            }
        }

        __declspec(align(4)) NiPoint3 basisLoc = sprefr->data.Location;
        float basisZAngle = sprefr->data.Angle.z;
        DAT_1458dfe60.Set(*closest);
        PlacementVisit_140219d00 context = {&basisLoc, &basisZAngle};
        PlacementVisitShim_140219d00 visitor = {&context};
        ScrapSetNode_140219d00* node = foundExpansionRefrSet.root;
        if (node && node->count) {
            uint32_t remaining = node->count;
            TESObjectREFR** item = node->items;
            ScrapSetNode_140219d00** link = node->links;
            while ((!*link || FUN_1402298f0(*link, &visitor) == 1) &&
                   FUN_14021a970(visitor.functor, *item) == 1) {
                ++item;
                ++link;
                if (--remaining == 0) {
                    if (*link)
                        FUN_1402298f0(*link, &visitor);
                    break;
                }
            }
        }
        PrepareMovingStackedWires();
        DAT_1458df5f1 = 1;
    }
}
