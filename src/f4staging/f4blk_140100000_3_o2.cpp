// src/f4staging/f4blk_140100000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140103b20
namespace f4m_140103b20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140102c30(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESForm {
    virtual ~TESForm();
    void* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_140104160(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140103b20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        GridCellArray* pGrid = pGridCellA;
        result = pGrid->FUN_140102c30(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
        if (sky && sky->cCellState == 8)
            result = sky->FUN_140104160(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_140104160(arFunc);
done:
    return result;
}
}   // namespace f4m_140103b20

// @f4 0x140103bc0
namespace f4m_140103bc0 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void FUN_140102f80(void* a_owner, QueryData** a_context);

void FUN_140103bc0(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData* context = &data;
    FUN_140102f80(a_owner, &context);
}
}   // namespace f4m_140103bc0

// @f4 0x140103c10
namespace f4m_140103c10 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103c10
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void FUN_140103170(void* a_owner, QueryData_140103c10** a_context);

void FUN_140103c10(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103c10 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103c10* context = &data;
    FUN_140103170(a_owner, &context);
}
}   // namespace f4m_140103c10

// @f4 0x140103c60
namespace f4m_140103c60 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103c60
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void FUN_140103360(void* a_owner, QueryData_140103c60** a_context);

void FUN_140103c60(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103c60 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103c60* context = &data;
    FUN_140103360(a_owner, &context);
}
}   // namespace f4m_140103c60

// @f4 0x140103cb0
namespace f4m_140103cb0 {
// Forward declarations
struct NiPoint3; // src: PDB 1.10.155
class TES;       // src: PDB 1.10.155

// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
struct FilterRefsByRadius
{
    const void* rFunc;
    const NiPoint3* rCenter;
    float fRadius;
    float fRadiusSqr;
    bool bOriginOnly;
    bool bXYOnly;
};

// ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > // src: PDB 1.10.155
struct ForEachReferenceFunc
{
    const FilterRefsByRadius* rFunc;
};

// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > > // src: PDB 1.10.155
uint32_t FUN_140103550(TES* apThis, const ForEachReferenceFunc* apFunc, const NiPoint3* arCenter, float afRadius);

// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
uint32_t FUN_140103cb0(
    TES* apThis,
    const void* arFunc,
    const NiPoint3* arCenter,
    float afRadius,
    bool abOriginOnly,
    bool abXYOnly)
{
    FilterRefsByRadius filterRef;
    ForEachReferenceFunc func;

    filterRef.rFunc = arFunc;
    filterRef.bOriginOnly = abOriginOnly;
    filterRef.fRadius = afRadius;
    filterRef.fRadiusSqr = afRadius * afRadius;
    filterRef.bXYOnly = abXYOnly;
    filterRef.rCenter = arCenter;
    func.rFunc = &filterRef;
    return FUN_140103550(apThis, &func, arCenter, afRadius);
}
}   // namespace f4m_140103cb0

// @f4 0x140103d00
namespace f4m_140103d00 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103d00
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void FUN_140103740(void* a_owner, QueryData_140103d00** a_context);

void FUN_140103d00(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103d00 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103d00* context = &data;
    FUN_140103740(a_owner, &context);
}
}   // namespace f4m_140103d00

// @f4 0x140103d50
namespace f4m_140103d50 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103d50
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void FUN_140103930(void* a_owner, QueryData_140103d50** a_context);

void FUN_140103d50(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103d50 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103d50* context = &data;
    FUN_140103930(a_owner, &context);
}
}   // namespace f4m_140103d50

// @f4 0x140103ee0
namespace f4m_140103ee0 {
class TESObjectREFR;
struct SpatialReferenceVisitor;
struct TESFileArray;
struct ExtraDataList;
struct CellData;
struct CellLandscape;
struct NavMeshArray;
struct AutoWater;
struct WaterUpdateEntry;

enum class TraversalResult : uint32_t
{
    Stop = 0,
    Continue = 1
};

struct ReferencePointer
{
    TESObjectREFR* reference;

    TESObjectREFR* Get() const { return reference; }
};

struct ReferenceArray
{
    struct Allocator
    {
        ReferencePointer* entries;
        uint32_t capacity;
    };

    Allocator storage;
    uint32_t count;

    const ReferencePointer& At(ptrdiff_t index) const { return storage.entries[index]; }
};

struct ReferenceLock
{
    uint32_t owningThread;
    volatile long depth;

    void Release()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (!remaining)
        {
            owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct WaterUpdateSet
{
    uint64_t hashPolicy;
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    WaterUpdateEntry* chainEnd;
    void* allocator;
    WaterUpdateEntry* entries;
};

void FUN_1400244d0(ReferenceLock* lock, uint32_t spinCount);
TraversalResult FUN_140107b20(SpatialReferenceVisitor* visitor, TESObjectREFR* reference);

struct ScopedReferenceLock
{
    ReferenceLock* lock;

    void Enter(ReferenceLock* referencesLock)
    {
        lock = referencesLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

class TESObjectCELL
{
public:
    TraversalResult FUN_140103ee0(SpatialReferenceVisitor* visitor);

private:
    void* formVtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    ReferenceLock grassCreateLock;
    ReferenceLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraData;
    CellData* cellData;
    CellLandscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    ReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    ReferenceLock referencesLock;
};

TraversalResult TESObjectCELL::FUN_140103ee0(SpatialReferenceVisitor* visitor)
{
    ScopedReferenceLock guard;
    guard.Enter(&referencesLock);

    TraversalResult result = TraversalResult::Continue;
    for (ptrdiff_t index = static_cast<int32_t>(references.count) - 1;
         index >= 0 && result == TraversalResult::Continue; --index)
    {
        result = FUN_140107b20(visitor, references.At(index).Get());
    }

    guard.Leave();
    return result;
}
}   // namespace f4m_140103ee0
