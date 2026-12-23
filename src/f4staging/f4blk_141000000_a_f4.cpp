// src/f4staging/f4blk_141000000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x14100aa20
namespace f4m_14100aa20 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// NiRefObject::ms_uiObjects, the count of live reference-counted objects.
extern long DAT_145c08e70;

// The sentinels of the two key sets.
extern const uint32_t DAT_1436d13e4;
extern const uint32_t DAT_1436cfe80;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14100aa20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors, BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14100aa20Functor& functor, uint32_t count, uint32_t itemSize);

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown14100aa20Point {
    Unknown14100aa20Point(const Unknown14100aa20Point& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A BSTArray on the heap allocator.
template <class T>
struct Unknown14100aa20Array {
    explicit Unknown14100aa20Array(uint32_t count)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        Unknown14100aa20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
        functor.vtable = DAT_142c496c8;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTSet on the default scatter table.  src: PC_PDB_2019 (BSTSet layout)
struct Unknown14100aa20Set {
    explicit Unknown14100aa20Set(const uint32_t* sentinel)
    {
        uiCapacity = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = sentinel;
        pEntries = nullptr;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const uint32_t* pSentinel;
    void* pAllocator;
    void* pEntries;
};

// A navmesh edge.  src: PC_PDB_2019 (BSNavmeshEdgeHandle, 24 bytes)
struct Unknown14100aa20EdgeHandle {
    void* pNavmeshInfo;
    void* spNavmesh;
    uint16_t usTriangle;
    uint8_t ucEdge;
};

// A stretch of cover.  src: PC_PDB_2019 (CombatCoverEdge layout)
struct CombatCoverEdge {
    Unknown14100aa20EdgeHandle hEdge;
    Unknown14100aa20Point VertexArray[2];
    Unknown14100aa20Point Normal;
    Unknown14100aa20Point EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

// A part of a stretch of cover.  src: PC_PDB_2019 (CombatCoverEdgeSegment layout)
struct CombatCoverEdgeSegment {
    int32_t eCoverType;
    uint8_t ucMinCoverHeight;
    uint8_t ucMaxCoverHeight;
    int16_t Flags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// A place along a stretch of cover.  src: PC_PDB_2019 (CombatCoverEdgeLocation layout)
struct CombatCoverEdgeLocation {
    uint16_t usCoverEdgeIndex;
    uint16_t usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

// The zero point.  src: PC_PDB_2019 (NiPoint3::ZERO)
extern Unknown14100aa20Point DAT_145c08da0;

// A BSSpinLock that starts unlocked.
struct Unknown14100aa20Lock : BSSpinLock {
    Unknown14100aa20Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// What a cover search is looking for.  src: PC_PDB_2019 (CombatCoverSearchData layout)
class CombatCoverSearchData {
public:
    CombatCoverSearchData(const CombatCoverSearchData& other);

    uint32_t hActor;
    int32_t Flags;
    float OptimalRange;
    float OptimalRangeMax;
    float MaximumRange;
    float MaximumRangeMax;
    float fActorRadius;
    float fActorHighAttackOffset;
    float fActorLowAttackOffset;
    float fActorSpeed;
    uint8_t ucActorMinCoverHeight;
    uint8_t ucActorVeryLowCoverHeight;
    uint8_t ucActorLowCoverHeight;
    uint8_t ucActorLowNarrowCoverHeight;
    uint8_t ucActorMidCoverHeight;
    uint8_t ucActorHighCoverHeight;
    uint8_t ucActorStandCoverHeight;
    uint8_t ucActorCrouchCoverHeight;
    Unknown14100aa20Point ActorLocation;
    Unknown14100aa20Point ThreatLocation;
    Unknown14100aa20Point ThreatAimLocation;
    Unknown14100aa20Array<Unknown14100aa20Point> SecondaryThreatArray;
    void* spAimController;
};

// One cover search of a combat actor.  src: PC_PDB_2019 (CombatCoverSearch layout)
class CombatCoverSearch : public CombatObject {
public:
    explicit CombatCoverSearch(const CombatCoverSearchData& arSearchData);
    virtual ~CombatCoverSearch();

    CombatCoverSearchData SearchData;
    Unknown14100aa20Array<CombatCoverEdge> CoverEdgeArray;
    Unknown14100aa20Array<CombatCoverEdgeSegment> CoverEdgeSegmentArray;
    Unknown14100aa20Array<CombatCoverEdgeLocation> CoverEdgeLocationArray;
    Unknown14100aa20Set CoverKeySet;
    Unknown14100aa20Set CoverLocationKeySet;
    void* pCoverSearchResult;
    const void* pRequest;
    void* spSearchArea;
    int32_t eResult;
    Unknown14100aa20Point CoverLocation;
    Unknown14100aa20Point CurrentLocation;
    float fCurrentDistance;
    float fCurrentCoverOffset;
    Unknown14100aa20Lock ResultLock;
};

// src: PC_PDB_2019 0x14100aa20
CombatCoverSearch::CombatCoverSearch(const CombatCoverSearchData& arSearchData)
    : SearchData(arSearchData),
      CoverEdgeArray(0x40),
      CoverEdgeSegmentArray(0x80),
      CoverEdgeLocationArray(0x100),
      CoverKeySet(&DAT_1436d13e4),
      CoverLocationKeySet(&DAT_1436cfe80),
      pCoverSearchResult(nullptr),
      pRequest(nullptr),
      spSearchArea(nullptr),
      eResult(0),
      CoverLocation(DAT_145c08da0),
      CurrentLocation(DAT_145c08da0),
      fCurrentDistance(-FLT_MAX),
      fCurrentCoverOffset(-FLT_MAX)
{
}
}   // namespace f4m_14100aa20

// @f4 0x14100ae70
namespace f4m_14100ae70 {
// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
    uint32_t unk0C;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = object;
        T* newObject = other.object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCoverLocation : public NiRefObject {
public:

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
    NiPoint3 location;      // src: reasoned name
    NiPoint3 coverLocation; // src: reasoned name
    uint64_t unk98;
    uint64_t unkA0;
    int32_t type;           // src: reasoned name
};

// The search's pending request, which holds the chosen cover location.  src: reasoned name
struct CombatCoverSearchRequest_14100ae70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<CombatCoverLocation> coverLocation;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class CombatCoverSearch {
public:
    // src: PC_PDB_2019 0x14100ae70
    void SetCoverLocation(const NiPointer<CombatCoverLocation>& location);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    CombatCoverSearchRequest_14100ae70* request;  // src: reasoned name
    uint64_t unk138;
    uint64_t unk140;
    uint32_t state;         // src: reasoned name
    NiPoint3 location;      // src: reasoned name
    uint32_t unk158;
    uint32_t unk15C;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    BSSpinLock lock;
};

// Records the found cover location: the search state becomes found, the search position is the location's cover
// point for cover types 2 to 5 and its plain point otherwise, and a pending request takes the location.
// src: PC_PDB_2019 0x14100ae70
void CombatCoverSearch::SetCoverLocation(const NiPointer<CombatCoverLocation>& location)
{
    state = 0x15;
    CombatCoverLocation* cover = location.object;
    const NiPoint3* point;
    switch (cover->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        point = &cover->coverLocation;
        break;
    default:
        point = &cover->location;
        break;
    }
    this->location = *point;
    BSAutoLock<BSSpinLock> guard(lock);
    if (request) {
        request->coverLocation = location;
    }
}
}   // namespace f4m_14100ae70
