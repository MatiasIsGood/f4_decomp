// src/f4staging/f4blk_1403c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1403c5080
namespace f4m_1403c5080 {
// src: PC_PDB_2019 0x1403c5080
// Shared/TESForms/World/TESObjectCELL.cpp

class bhkWorld
{
public:
    virtual void Unused(); // vtable slot 0

    long m_refCount; // +0x08

    void IncRef() { _InterlockedIncrement(&m_refCount); }
};

class MemoryContext
{
public:
    explicit MemoryContext(unsigned int auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContext() { DAT_146a8c9c0 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

extern "C"
{
    void FUN_1403c8330(); // CELLJobs::Init
    void FUN_14035dcd0(); // BGSCombinedCellGeometryDB::InitSDM
    void FUN_1403e3ba0(); // TESObjectCELL::InitQueuedAttachSystem
    bhkWorld* FUN_1403c5280(NiPoint3* apCenter, void* apCell); // CreateWorld
    void FUN_141c91e10(void* apSetting);                       // SettingUpdated
    void* FUN_141b0efd0(void* apManager, uint64_t aSize, unsigned int aAlign,
                        bool abUnknown);
    void FUN_141b0f450(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern float DAT_145c08da0;
    extern float DAT_145c08da4;
    extern float DAT_145c08da8;
    extern unsigned int DAT_1459d6be0;
    extern void* DAT_1458d0a90;
    extern void* DAT_1459d6bf0;
    extern float DAT_142c4cfe8;
    extern char DAT_1436e9b20[]; // TESObjectCELL::fSeenDataUpdateRadius
}

inline void* AllocateMemory(uint64_t aSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, aSize, 0, false);
}

class TESObjectCELL
{
private:
    static void InitStatics();
};

void TESObjectCELL::InitStatics()
{
    MemoryContext context(0x67);

    FUN_1403c8330();
    FUN_14035dcd0();
    FUN_1403e3ba0();

    NiPoint3 center;
    center.x = DAT_145c08da0;
    center.y = DAT_145c08da4;
    center.z = DAT_145c08da8;
    DAT_1459d6be0 = 0;

    void* pMemory = AllocateMemory(8);
    if (pMemory)
    {
        bhkWorld* pWorld = (bhkWorld*)FUN_1403c5280(&center, 0);
        DAT_1458d0a90 = pMemory;
        *(bhkWorld**)pMemory = pWorld;
        if (pWorld)
            pWorld->IncRef();
        DAT_1459d6bf0 = pMemory;
    }
    else
    {
        DAT_1459d6bf0 = 0;
    }

    if (*(float*)(DAT_1436e9b20 + 8) > DAT_142c4cfe8)
    {
        *(unsigned int*)(DAT_1436e9b20 + 8) = 0x45000000;
        FUN_141c91e10(DAT_1436e9b20);
    }
}
}   // namespace f4m_1403c5080

// @f4 0x1403c51b0
namespace f4m_1403c51b0 {
// addr: 0x1403c51b0
// src: reasoned; PC_PDB_2019 0x1403c51b0 (TESObjectCELL::KillStatics)

class bhkWorld;

struct NiRefObject1403c51b0 {
    virtual ~NiRefObject1403c51b0();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct WorldHolder1403c51b0;
extern WorldHolder1403c51b0* DAT_1458d0a90;

struct MemoryManager1403c51b0;
void FUN_141b0f2e0(MemoryManager1403c51b0* apManager, void* apMem, bool abAligned);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(MemoryManager1403c51b0* apManager, int* apState);

struct StaticsHolder1403c51b0 {
    NiRefObject1403c51b0* m_pObject;
    ~StaticsHolder1403c51b0()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        DAT_1458d0a90 = 0;
    }
    void operator delete(void* apMem)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((MemoryManager1403c51b0*)&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0((MemoryManager1403c51b0*)&DAT_1438cc980, apMem, false);
    }
};

struct WorldHolder1403c51b0 {
    bhkWorld* pWorld;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern StaticsHolder1403c51b0* DAT_1459d6bf0;

void FUN_140632180(bhkWorld* apWorld);
void FUN_14035dd70();

struct ContextGuard1403c51b0 {
    unsigned int saved;
    ContextGuard1403c51b0(unsigned int id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    void Leave() { DAT_146a8c9c0 = saved; }
};

struct Unit1403c51b0 {
    static void FUN_1403c51b0();
};

void Unit1403c51b0::FUN_1403c51b0()
{
    ContextGuard1403c51b0 guard(0x67);
    FUN_140632180(DAT_1458d0a90->pWorld);
    FUN_14035dd70();
    delete DAT_1459d6bf0;
    guard.Leave();
    DAT_1459d6bf0 = 0;
}
}   // namespace f4m_1403c51b0

// @f4 0x1403c57e0
namespace f4m_1403c57e0 {
extern "C" void* FUN_140093a10(void* self);

struct Cls_1403c57e0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
};

struct Cls_1403c57e0_arg {
    void* vtable;
};

extern "C" void FUN_1403c57e0(Cls_1403c57e0* self, Cls_1403c57e0_arg* arg)
{
    if (self->flags40 & 1) {
        void* vtable = arg->vtable;
        void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x100);
        void* r = FUN_140093a10(p);
        if (r == nullptr) {
            return;
        }
        void* vtable2 = arg->vtable;
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable2) + 0xe0);
        if (q == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(q) + 0x1a) != 0x1b) {
            return;
        }
    }
    void* vtable3 = arg->vtable;
    void** fn = *reinterpret_cast<void***>(vtable3);
    reinterpret_cast<void(*)(void*, int)>(fn[0x420 / 8])(vtable3, 0);
}
}   // namespace f4m_1403c57e0

// @f4 0x1403c5840
namespace f4m_1403c5840 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual NiNode* IsNode();
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct ObjectRefLoadedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t bit0 : 1;
    bool hasAddonNodes : 1;
};

class TESObjectREFR
{
public:
    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual NiAVObject* Get3D(); // +0x460

    static bool AddMasterParticleAddonNodes(NiNode* node, bool flag);
    static bool RemoveMasterParticleAddonNodes(NiNode* node);

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    BSHandleRefObject refHandle; // +0x20
    uint64_t ref30;
    uint64_t ref38;
    uint64_t ref40;
    uint64_t ref48;
    uint64_t ref50;
    uint64_t ref58;
    uint64_t ref60;
    uint64_t ref68;
    uint64_t ref70;
    uint64_t ref78;
    uint64_t ref80;
    uint64_t ref88;
    uint64_t ref90;
    uint64_t ref98;
    uint64_t refA0;
    uint64_t refA8;
    uint64_t refB0;
    uint64_t refB8;
    uint64_t refC0;
    uint64_t refC8;
    uint64_t refD0;
    uint64_t refD8;
    uint64_t refE0;
    uint64_t refE8;
    ObjectRefLoadedData* loadedData; // +0xF0
};

struct RefArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    TESObjectREFR* operator[](int32_t index) const
    {
        return static_cast<TESObjectREFR**>(allocator.data)[index];
    }
};

class TESObjectCELL
{
    uint64_t form00;
    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    uint64_t fullName20;
    uint64_t fullName28;
    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;     // 0x38
    uint16_t sCellFlags;          // 0x40
    uint16_t sCellGameFlags;      // 0x42
    uint8_t cCellState;           // 0x44
    bool bAutoWaterLoaded;        // 0x45
    bool bCellDetached;           // 0x46
    void* spExtraList;            // 0x48
    void* pCellData;              // 0x50
    void* pCellLand;              // 0x58
    float fWaterHeight;           // 0x60
    void* pNavMeshes;             // 0x68
    RefArray ReferencesA;         // 0x70
    void* spAutoWater;            // 0x88
    uint64_t waterSet90;
    uint64_t waterSet98;
    uint64_t waterSetA0;
    uint64_t waterSetA8;
    uint64_t waterSetB0;
    uint64_t waterSetB8;
    BSSpinLock kSpinLock;         // 0xC0

    void CellRefLockEnter();
    void ProcessAddonNodesForRefs(bool abAttach);
};

// src: PC_PDB_2019 0x1403c5840
void TESObjectCELL::ProcessAddonNodesForRefs(bool abAttach)
{
    CellRefLockEnter();
    if (abAttach)
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::AddMasterParticleAddonNodes(ref->Get3D()->IsNode(), false);
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    else
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::RemoveMasterParticleAddonNodes(ref->Get3D()->IsNode());
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace f4m_1403c5840

// @f4 0x1403c5a20
namespace f4m_1403c5a20 {
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <const uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the four maps (0xDEADBEEF).  src: PC_PDB_2019 (deadbeef)
extern const uint32_t DAT_1436e9e18;
extern const uint32_t DAT_1436e9e1c;
extern const uint32_t DAT_1436e9e20;
extern const uint32_t DAT_1436e9e24;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A list of handles.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class BSSimpleList {
public:
    BSSimpleList() : kItem(0), pNext(0) {}
    T kItem;
    BSSimpleList* pNext;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
// A resource handle.  src: PC_PDB_2019 (class name RHandleType); layout src: reasoned
class CombinedGeometryHandle {
public:
    CombinedGeometryHandle() : pEntry(0) {}
    void* pEntry;
};
// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
class NiNode;
class QueuedFile;
class BSPortalGraph;
class BGSEncounterZone;

// What a loaded cell keeps while it is loaded.  src: PC_PDB_2019 (struct, field names and types); the map and
// array element types are left out (src: reasoned)
struct LOADED_CELL_DATA {
    // src: PC_PDB_2019 (bound name)
    LOADED_CELL_DATA();

    BSTHashMap<&DAT_1436e9e18> EmittanceSourceRefMap;     // +00
    BSTHashMap<&DAT_1436e9e1c> EmittanceLightRefMap;      // +30
    BSTHashMap<&DAT_1436e9e20> MultiboundRefMap;          // +60
    BSTHashMap<&DAT_1436e9e24> RefMultiboundMap;          // +90
    BSTArray<NiPointer<NiNode> > PreCombinedA;            // +C0
    BSTArray<NiPointer<NiNode> > AttachedTransitionCellA; // +D8
    BSTArray<void*> AnimatedRefA;                         // +F0
    BSTArray<uint32_t> FlickeringLightA;                  // +108
    BSTArray<uint32_t> MovingRefs;                        // +120
    BSTArray<uint32_t> DecalRefsA;                        // +138
    BSTArray<uint32_t> SkyActorsA;                        // +150
    BSTArray<uint32_t> FlightAvoidAreasA;                 // +168
    BSReadWriteLock kWaterLock;                           // +180
    CombinedGeometryHandle hCombinedGeometry;             // +188
    NiPointer<QueuedFile> spCombinedGeometryTask;         // +190
    BSSimpleList<uint32_t> ActivatingRefs;                // +198
    BSSimpleList<uint32_t> WaterRefs;                     // +1A8
    NiPointer<BSPortalGraph> spPortalGraph;               // +1B8
    NiPointer<NiNode> spCell3D;                           // +1C0
    NiPointer<NiNode> spLightMarkerNode;                  // +1C8
    NiPointer<NiNode> spSoundMarkerNode;                  // +1D0
    NiPointer<NiNode> spMultiBoundNode;                   // +1D8
    NiPointer<NiNode> spCombinedObjects;                  // +1E0
    NiPointer<NiNode> spCombinedStaticCollision;          // +1E8
    BGSEncounterZone* pEncounterZone;                     // +1F0
    unsigned __int64 uiVisibleDistantFadeInTime;          // +1F8
    int iCriticalQueuedRefCount;                          // +200
    int iQueuedRefCount;                                  // +204
    int iQueuedDistantRefCount;                           // +208
    unsigned int RefsAttachedDelay;                       // +20C
    BSTAtomicValue<unsigned int> CombinedObjectsAttached; // +210
    bool bDecalsQueued;                                   // +214
    bool bRefsFullyLoaded;                                // +215
    bool bCombinedObjectsRegistered;                      // +216
    bool bGrassIsShown;                                   // +217
};

// Starts empty: no references, nothing loaded, grass shown.  src: PC_PDB_2019 0x1403c5a20
LOADED_CELL_DATA::LOADED_CELL_DATA() : pEncounterZone(0), uiVisibleDistantFadeInTime(0xffffffffffffffff),
    iCriticalQueuedRefCount(0), iQueuedRefCount(0), iQueuedDistantRefCount(0), bDecalsQueued(false),
    bRefsFullyLoaded(false), bCombinedObjectsRegistered(false), bGrassIsShown(true)
{
}
}   // namespace f4m_1403c5a20

// @f4 0x1403c5cd0
namespace f4m_1403c5cd0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1403c5cd0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1403c5cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1403c5cd0
}   // namespace f4m_1403c5cd0
