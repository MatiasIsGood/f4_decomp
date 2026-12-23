// src/f4staging/f4blk_1411e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x1411e3310
namespace f4m_1411e3310 {
// src: PC_PDB_2019 0x1411e3310
// CombatRayCastPath::GetResult(BSPathingLocation const& arStart, BSPathingLocation const& arEnd)

extern "C" int atexit(void (*)());
extern "C" void DAT_142b51850();
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];

// The array base's constructor and destructor are not declared by the shared header.
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b11250(void*);
extern "C" void FUN_141b114b0(void*);
extern "C" bool FUN_1411e93e0(void const*, void*);
extern "C" void FUN_1424cae30(void*);

struct RefCounted { void** vtbl; volatile long refCount; };

class BSPathingRequest;

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(BSTSmartPointer const& o) throw() : ptr(o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    template <class U> BSTSmartPointer(BSTSmartPointer<U, Policy> const& o) throw() : ptr((T*)o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    ~BSTSmartPointer() throw() { T* p = ptr; if (p) { if (_InterlockedDecrement(&((RefCounted*)p)->refCount) == 0) ((void(*)(void*, int))((RefCounted*)p)->vtbl[0])(p, 1); } }
    template <class U> BSTSmartPointer& operator=(BSTSmartPointer<U, Policy> const& o) throw() {
        T* n = (T*)o.ptr;
        T* old = ptr;
        if (n) _InterlockedIncrement(&((RefCounted*)n)->refCount);
        ptr = n;
        if (old) { if (_InterlockedDecrement(&((RefCounted*)old)->refCount) == 0) ((void(*)(void*, int))((RefCounted*)old)->vtbl[0])(old, 1); }
        return *this;
    }
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class CombatPathingRequest {};

class BSPathingNode { public: char pad[0x48]; };

class BSPathingLocation {
public:
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();
    BSPathingLocation& operator=(BSPathingLocation const& arOther) throw();
    float x, y, z;
    void const* pNavMesh;
    void const* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : block(0) {}
    void* block;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArray() throw() : block(0), data(0), size(0) {}
    void* block;
    T* data;
    uint32_t size;
    uint32_t pad;
    BSTArrayBase base;
};

class BSTHeapNodeArray : public BSTArrayHeapAllocator {
public:
    BSTHeapNodeArray() throw() {}
    BSTArrayBase base;
};

enum RAYCASTPATH_RESULT { RAYCASTPATH_NONE = 0, RAYCASTPATH_SUCCESS = 1 };

class BSPathManager {
public:
    RAYCASTPATH_RESULT GetRayCastPath(
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arRequest,
        BSPathingLocation const& arStart,
        BSPathingLocation const& arEnd,
        BSScrapArray<BSPathingNode>& arNodeArray) throw();
};

namespace BSPathManagerUtils {
    bool QIsTaskletThread() throw();
}

unsigned char* InitializeFields8And10And19And0(unsigned char* apFields) throw();

struct BSRayCastPathRequest {
    int eType;
    int iPad;
};

class CombatRayCastPath {
public:
    bool GetResult() throw();
protected:
    void BuildPath(BSRayCastPathRequest& arRequest) throw();
public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTHeapNodeArray PathNodeArray;
};


bool CombatRayCastPath::GetResult() throw()
{
    if (eResult == RAYCASTPATH_NONE)
    {
        BSScrapArray<BSPathingNode> nodeArray;
        FUN_141b10d00(&nodeArray.base);

        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequestCopy(spRequest);

            if (!(DAT_1458cd0c8 & 1))
            {
                DAT_1458cd0c8 |= 1;
                InitializeFields8And10And19And0(DAT_1458cd0a8);
                atexit(&DAT_142b51850);
            }

            eResult = ((BSPathManager*)DAT_1458cd0a8)->GetRayCastPath(
                spRequestCopy, StartLocation, EndLocation, nodeArray);
        }

        FUN_1411e93e0(&nodeArray, &PathNodeArray);

        if (nodeArray.data)
        {
            if (nodeArray.base.size)
            {
                BSPathingNode* node = nodeArray.data;
                uint32_t cc = nodeArray.base.size;
                uint64_t count = cc;
                do { FUN_1424cae30(node); ++node; } while (--count);
            }
            FUN_141b114b0(&nodeArray);
            nodeArray.base.size = 0;
        }

        FUN_141b10fc0(&nodeArray.base);
    }

    return eResult == RAYCASTPATH_SUCCESS;
}
}   // namespace f4m_1411e3310

// @f4 0x1411e3440
namespace f4m_1411e3440 {
class BSPathingNode  // src: RTTI
{
public:
	uint8_t raw[0x48];
};

template <class T, class Allocator>
class BSTArray :  // src: symbol registry
	public Allocator,
	public BSTArrayBase
{
public:
	uint32_t Add(const T& a_item);

	T& operator[](uint32_t a_index) { return static_cast<T*>(this->data)[a_index]; }
};

struct PathLocation
{
	uint8_t  unk00[0x30];
	uint32_t flags;  // 30
	uint8_t  unk34[0x2C];
};

class PathNodeTarget
{
public:
	uint8_t                                         unk00[0x90];
	BSTArray<BSPathingNode, BSTArrayHeapAllocator>  nodes;  // 90
};

class PathNodeSource
{
public:
	void FUN_1411e3440(PathNodeTarget*& a_target);

	uint8_t                                         unk00[0x32];
	uint8_t                                         startFlags;  // 32
	uint8_t                                         unk33[0x2F];
	uint8_t                                         endFlags;    // 62
	uint8_t                                         unk63[0xD];
	BSTArray<BSPathingNode, BSTArrayHeapAllocator>  nodes;       // 70
};

void PathNodeSource::FUN_1411e3440(PathNodeTarget*& a_target)
{
	int32_t count = nodes.size;
	if (count) {
		if (!((startFlags & 2) > 0)) {
			if ((endFlags & 2) > 0)
				--count;
			for (int32_t i = 0; i < count; ++i)
				a_target->nodes.Add(nodes[i]);
		} else {
			for (int32_t i = count - 2; i >= 0; --i)
				a_target->nodes.Add(nodes[i]);
		}
	}
}
}   // namespace f4m_1411e3440

// @f4 0x1411e34f0
namespace f4m_1411e34f0 {
struct BSPathingNode
{
    ~BSPathingNode();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
};

struct BSPathingLocation
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
};

struct BSRayCastPathRequest
{
    uint32_t eType;
    void* spInitialPathRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation GoalLocation;
    uint64_t Edges0, Edges8, Edges10;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_NONE = 0,
    RAYCASTPATH_SUCCESS = 1
};

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator) throw();
void FUN_141b10d00(BSTArrayBase* a_base) throw();
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

struct BSRayCastPath
{
    BSRayCastPath()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    ~BSRayCastPath()
    {
        BSPathingNode* nodes = static_cast<BSPathingNode*>(allocator.data);
        if (nodes)
        {
            uint32_t count = base.size;
            if (count != 0)
            {
                uint64_t remaining = count;
                do
                {
                    nodes->~BSPathingNode();
                    ++nodes;
                    --remaining;
                } while (remaining != 0);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afRadius) throw();
    virtual ~BSPathingSearchRayCast() throw();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& arRequest, BSRayCastPath& arPath) throw();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
};

extern float DAT_142c48d68;
bool FUN_1411e95c0(const BSTArrayHeapAllocator* a_source, void* a_dest) throw();

struct CombatRayCastPath
{
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArrayHeapAllocator PathNodeAllocator;
    BSTArrayBase PathNodeBase;

    void BuildPath(BSRayCastPathRequest& arRequest);
};

// src: PC_PDB_2019 0x1411e34f0
void CombatRayCastPath::BuildPath(BSRayCastPathRequest& arRequest)
{
    BSRayCastPath kPath;
    BSPathingSearchRayCast kSearch(DAT_142c48d68);
    eResult = RAYCASTPATH_NONE;
    while (eResult == RAYCASTPATH_NONE)
        eResult = kSearch.BuildPath(arRequest, kPath);
    if (eResult == RAYCASTPATH_SUCCESS)
        FUN_1411e95c0(&kPath.allocator, &PathNodeAllocator);
}
}   // namespace f4m_1411e34f0

// @f4 0x1411e35d0
namespace f4m_1411e35d0 {
struct BSTSmartPointerIntrusiveRefCount {};
class CombatPathingRequest;
class BSPathingSolution;
class BSPathingLocation;

struct FindTriangleForLocationFilter {};

extern "C" {
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_142488da0(BSPathingLocation* location);
}

class BSPathingLocation {
public:
    BSPathingLocation() { FUN_142488da0(this); }
    BSPathingLocation& operator=(BSPathingLocation const& other);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    bool ResolveNavMeshLocation();
    void ClearTriangleData();
    unsigned char data[0x30];
};

class CombatPathingRequest {
public:
    void* refWord;
    volatile long refCount;
    unsigned char align0[4];
    BSPathingLocation start;
    unsigned char gap[0x18];
    BSPathingLocation goal;
    unsigned char gap2[0x54];
    unsigned char waterFlag;
};

class BSPathingSolution { public: volatile long refCount; };

static inline void AddRef(CombatPathingRequest* p) {
    if (p) _InterlockedIncrement(&p->refCount);
}
static inline void AddRef(BSPathingSolution* p) {
    if (p) _InterlockedIncrement(&p->refCount);
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(BSTSmartPointer const& other) {
        pPtr = other.pPtr;
        if (other.pPtr) AddRef(other.pPtr);
    }
};

struct NavmeshQuery {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual float GetWaterHeight(BSPathingLocation& loc);
};

struct Pathing {
    unsigned char gap[0x38];
    NavmeshQuery query;
};
extern Pathing* DAT_1458cd038;
extern char DAT_142d79de8[];
extern float DAT_142c4b1c4;

struct BadLinkArrayType {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned char tail[4];
    BadLinkArrayType() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationWaterFilter(float a, unsigned char b, float c, float d);
    unsigned char data[0x20];
};

class CombatPathBuilder {
public:
    CombatPathBuilder(BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
                      BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const& arspSolution);
    void* vptr;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    BSPathingLocation StartLocation;
    uint32_t eState;
    uint32_t uiStage;
    void* spSearch;
    unsigned char NavmeshLock;
    unsigned char pad[7];
    BadLinkArrayType BadLinkArray;
    uint32_t uiRetryCount;
};

// src: PC_PDB_2019 0x1411e35d0
CombatPathBuilder::CombatPathBuilder(
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const& arspSolution)
    : vptr(DAT_142d79de8),
      spRequest(arspRequest),
      spSolution(arspSolution),
      StartLocation(),
      eState(0),
      uiStage(0),
      spSearch(nullptr),
      NavmeshLock(0),
      BadLinkArray(),
      uiRetryCount(0)
{
    spRequest.pPtr->start.ClearTriangleData();
    spRequest.pPtr->goal.ClearTriangleData();
    CombatPathingRequest* pRequest = spRequest.pPtr;
    unsigned char waterFlag = pRequest->waterFlag;
    FindTriangleForLocationWaterFilter filter(DAT_1458cd038->query.GetWaterHeight(pRequest->start), waterFlag, 0.0f, DAT_142c4b1c4);
    BSPathingLocation* start = &pRequest->start;
    start->ResolveNavMeshInfo(filter);
    StartLocation = spRequest.pPtr->start;
    StartLocation.ResolveNavMeshLocation();
}
}   // namespace f4m_1411e35d0

// @f4 0x1411e36f0
namespace f4m_1411e36f0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void FUN_14249c4f0(BSPathingSolution*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct BSPathingLocation_FUN_1424891c0 { char data[0x30]; ~BSPathingLocation_FUN_1424891c0() throw(); };

struct ExpiredNavmeshesReadLock { void* p; void Unlock() throw(); ~ExpiredNavmeshesReadLock() throw() { Unlock(); } };

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest() throw();
    volatile long refCount;     // 0x08
};

class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch() throw();
    volatile long refCount;     // 0x08
};

class IPathBuilder_FUN_142520440
{
public:
    virtual ~IPathBuilder_FUN_142520440() throw();
};

struct PathArray_1411e36f0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~PathArray_1411e36f0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

struct PathSolutionPtr_1411e36f0 {
    BSPathingSolution* ptr;
    ~PathSolutionPtr_1411e36f0() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
};

template <class T>
struct IntrusivePtr_1411e36f0 {
    T* ptr;
    ~IntrusivePtr_1411e36f0() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

class CombatPathBuilder : public IPathBuilder_FUN_142520440
{
public:
    virtual ~CombatPathBuilder() throw();

    IntrusivePtr_1411e36f0<CombatPathingRequest> spRequest;    // 0x08
    PathSolutionPtr_1411e36f0 spSolution;                      // 0x10
    BSPathingLocation_FUN_1424891c0 StartLocation;             // 0x18
    char pad48[0x50 - 0x48];
    IntrusivePtr_1411e36f0<CombatNavmeshSearch> spSearch;      // 0x50
    ExpiredNavmeshesReadLock NavmeshLock;                      // 0x58
    PathArray_1411e36f0 BadLinkArray;                          // 0x60
};

// src: PC_PDB_2019 0x1411e36f0
CombatPathBuilder::~CombatPathBuilder() throw()
{
}
}   // namespace f4m_1411e36f0

// @f4 0x1411e37e0
namespace f4m_1411e37e0 {
// src: PC_PDB_2019 0x1411e37e0

class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Abandon(CombatPathBuilder* builder);
};

struct BSPathingLocation
{
    char          abUnknown[0x2A];
    unsigned char ucFlags;
    char          abTail[5];
};

enum STATE
{
    kStateNone = 0,
    kStateRetry = 1,
    kStateSearching = 2,
    kStateFailed = 3,
    kStateDone = 4
};

class IPathBuilder
{
public:
    virtual void Unknown();
};

class CombatPathBuilder : public IPathBuilder
{
public:
    virtual bool BuildPath();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Advance();
    virtual void Finish();

    CombatPathingRequest* spRequest;    // 0x08
    void*                 spSolution;   // 0x10
    BSPathingLocation     StartLocation;// 0x18
    int                   eState;       // 0x48
    unsigned int          uiStage;      // 0x4C
};

bool CombatPathBuilder::BuildPath()
{
    if (spRequest && spSolution && !((StartLocation.ucFlags & 2) > 0u))
    {
        if (eState == kStateFailed)
            eState = kStateRetry;

        while (eState < kStateFailed)
        {
            Advance();
            if (eState == kStateNone || eState == kStateRetry)
            {
                ++uiStage;
                eState = kStateNone;
            }
            else if (eState == kStateSearching)
            {
                eState = kStateNone;
            }
        }

        if (eState == kStateDone)
            Finish();

        if (eState != kStateFailed)
            spRequest->Abandon(this);
    }

    return eState == kStateDone;
}
}   // namespace f4m_1411e37e0

// @f4 0x1411e3e90
namespace f4m_1411e3e90 {
extern "C" float FUN_1410b6740(void* a, void* b, float c, float d);
extern "C" float DAT_142c52e94;

struct Cls_1411e3e90_08 {
    uint8_t unk00[0xc4];
    float fieldC4;
    uint8_t unkC8[0x80];
    float field148;
};

struct Cls_1411e3e90_10 {
    uint8_t unk00[0xad];
    uint8_t fieldAD;
};

struct Cls_1411e3e90 {
    uint8_t unk00[8];
    Cls_1411e3e90_08* field08;
    Cls_1411e3e90_10* field10;
};

extern "C" bool FUN_1411e3e90(Cls_1411e3e90* self, void* a, void* b, float dist)
{
    Cls_1411e3e90_10* p = self->field10;
    float radius;
    if (p->fieldAD != 0) {
        radius = DAT_142c52e94;
    } else {
        radius = self->field08->field148;
    }
    float scale = self->field08->fieldC4;
    float d = FUN_1410b6740(a, b, scale, radius);
    float sq = dist * dist;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return sq > d;
}
}   // namespace f4m_1411e3e90

// @f4 0x1411e3f00
namespace f4m_1411e3f00 {
// src: PC_PDB_2019 0x1411e3f00
// Game/AI/Combat/CombatPathBuilder.cpp: can the actor walk straight from the start to the end location? The end must
// lie in the search area, the segment must not pass through an avoid node the start is outside of, and the navmesh
// must connect the two.

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) { }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) { }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// ShapeT<Sphere>'s debug-draw default.
extern bool DAT_145a5cfb4;

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>)
    template <class T>
    class ShapeT
    {
    public:
        ShapeT() : usFlags(0), bDebugDraw(DAT_145a5cfb4), bDrawn(false) { }

        unsigned short usFlags;   // 00
        bool bDebugDraw;          // 02
        bool bDrawn;              // 03
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment)
    class LineSegment
    {
    public:
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) :
            Start(arStart), Direction(arEnd - arStart)
        {
            fLengthSquared = Direction.SqrLength();
        }

        NiPoint3 Start;          // 00
        NiPoint3 Direction;      // 0c
        float fLengthSquared;    // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Sphere)
    class Sphere : public ShapeT<Sphere>
    {
    public:
        Sphere(const NiPoint3& arCenter, float afRadius) : Center(arCenter), fRadius(afRadius) { }

        NiPoint3 Center;   // 04
        float fRadius;     // 10
    };

    bool CheckIntersection(const LineSegment& arSegment, const Sphere& arSphere);
}

// An avoid node of a combat pathing request (36 bytes). Only Location and fRadius are read here; the names of the
// other fields are reasoned guesses.
struct CombatPathingAvoidNode
{
    NiPoint3 Location;     // 00
    NiPoint3 Velocity;     // 0c
    float fRadius;         // 18
    float fStartTime;      // 1c
    float fDuration;       // 20
};

class CombatPathingSearchArea
{
public:
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced)
class CombatPathingRequest
{
public:
    char pad000[0x98];
    const BSTArray<CombatPathingAvoidNode>* pAvoidNodes;   // 098
    char pad0a0[0xc0 - 0xa0];
    float fActorRadius;                                    // 0c0
    char pad0c4[0x158 - 0xc4];
    CombatPathingSearchArea* pSearchArea;                  // 158
};

// src: PC_PDB_2019 (BSPathingLocation, reduced)
class BSPathingLocation
{
public:
    NiPoint3 Location;   // 00
};

// src: PC_PDB_2019 (CombatPathBuilder, reduced)
class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();

    bool CheckStraightPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation, bool abIgnoreAvoidNodes);
    bool CheckNavmeshPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation);

    CombatPathingRequest* spRequest;   // 08
};

bool CombatPathBuilder::CheckStraightPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation, bool abIgnoreAvoidNodes)
{
    CombatPathingSearchArea* pSearchArea = spRequest->pSearchArea;
    if (pSearchArea && !pSearchArea->CheckLocation(arEndLocation.Location, spRequest->fActorRadius))
        return false;

    const BSTArray<CombatPathingAvoidNode>* pAvoidNodes = spRequest->pAvoidNodes;
    if (!abIgnoreAvoidNodes && pAvoidNodes)
    {
        CombatMathUtilities::LineSegment movementSegment(arStartLocation.Location, arEndLocation.Location);
        for (uint32_t i = 0; i < pAvoidNodes->GetSize(); ++i)
        {
            const CombatPathingAvoidNode& node = (*pAvoidNodes)[i];
            CombatMathUtilities::Sphere avoidNodeSphere(node.Location, node.fRadius);
            if (CombatMathUtilities::CheckIntersection(movementSegment, avoidNodeSphere) &&
                (avoidNodeSphere.Center - arStartLocation.Location).SqrLength() > avoidNodeSphere.fRadius * avoidNodeSphere.fRadius)
                return false;
        }
    }

    return CheckNavmeshPath(arStartLocation, arEndLocation);
}
}   // namespace f4m_1411e3f00
