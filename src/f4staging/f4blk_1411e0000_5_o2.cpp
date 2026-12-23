// src/f4staging/f4blk_1411e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1411e5050
namespace f4m_1411e5050 {
class BSPathingNode {
public:
    ~BSPathingNode();

    uint64_t unk00[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            size = 0;
        }
    }
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
};

class BSVirtualPathingNode {
public:
    uint64_t unk00[7];
};

class BSPathingLocation {
public:
    uint64_t unk00[6];
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

class CombatPathingRequest;

class CombatPathBuilder : public IPathBuilder {
public:
    enum STATE {
    };

protected:
    void RetryPathSearch(unsigned int auiStage);

    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSPathingLocation StartLocation;
    STATE eState;
    unsigned int uiStage;
};

// src: PC_PDB_2019 0x1411e5050
void CombatPathBuilder::RetryPathSearch(unsigned int auiStage)
{
    spSolution->CurrentPathingNodes.clear();
    uiStage = auiStage;
}
}   // namespace f4m_1411e5050

// @f4 0x1411e50e0
namespace f4m_1411e50e0 {
extern float DAT_142c52e94;

float FUN_1411e50e0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xad);
    if (!(value2 == 0)) {
        const float value3 = DAT_142c52e94;
        return value3;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x8c);
    return value4;
}
}   // namespace f4m_1411e50e0

// @f4 0x1411e5110
namespace f4m_1411e5110 {
struct ValueSettings
{
    std::aligned_storage<0x148, 8>::type settings;
    float configuredValue;
};

struct ValueOverride
{
    std::aligned_storage<0xad, 1>::type state;
    bool useDefault;
};

struct ValueQuery
{
    const void* dispatch;
    const ValueSettings* settings;
    const ValueOverride* overrideState;
};

float FUN_1411e5110(const ValueQuery* query)
{
    if (query->overrideState->useDefault) {
        return 10.0f;
    }
    return query->settings->configuredValue;
}
}   // namespace f4m_1411e5110

// @f4 0x1411e5140
namespace f4m_1411e5140 {
uint32_t FUN_1411e5140(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x48);
    if (!(value1 <= 1)) {
        if (!(value1 != 2)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
            return value1;
        }
        return value1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x4c) + 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    return value1;
}
}   // namespace f4m_1411e5140

// @f4 0x1411e5400
namespace f4m_1411e5400 {
struct ActorBase_1411e5400
{
    uint8_t unk00[0xAD];
    uint8_t unkAD;
};

struct ActorData_1411e5400
{
    uint8_t unk00[0x8C];
    float unk8C;
};

struct Actor_1411e5400
{
    uint64_t unk00;
    ActorData_1411e5400* data;   
    ActorBase_1411e5400* base;   
    uint8_t unk18[0xBC - 0x18];
    float unkBC;
};

extern float DAT_142c52e94;

float FUN_1411e5400(Actor_1411e5400* actor)
{
    float result = actor->unkBC;
    if (result > 0.0f)
        return result;
    if (actor->base->unkAD != 0)
        return DAT_142c52e94;
    return actor->data->unk8C;
}
}   // namespace f4m_1411e5400

// @f4 0x1411e5440
namespace f4m_1411e5440 {
struct StateObject_1411e5440
{
    uint8_t unk00[0x4c];
    uint32_t state;  
};

void FUN_1411e5560(StateObject_1411e5440* object);
void FUN_1411e59d0(StateObject_1411e5440* object);
void FUN_1411e5ad0(StateObject_1411e5440* object);
void FUN_1411e5c80(StateObject_1411e5440* object);
void FUN_1411e5dd0(StateObject_1411e5440* object);
void FUN_1411e6010(StateObject_1411e5440* object);

void FUN_1411e5440(StateObject_1411e5440* object)
{
    switch (object->state)
    {
    case 0: FUN_1411e5560(object); break;
    case 1: FUN_1411e59d0(object); break;
    case 2: FUN_1411e5ad0(object); break;
    case 3: FUN_1411e5c80(object); break;
    case 4: FUN_1411e5dd0(object); break;
    case 5: FUN_1411e6010(object); break;
    }
}
}   // namespace f4m_1411e5440

// @f4 0x1411e59d0
namespace f4m_1411e59d0 {
// src: PC_PDB_2019 0x1411e59d0
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { NiPoint3 d(*this); d.x -= rhs.x; d.y -= rhs.y; d.z -= rhs.z; return d; }
    float SqrLength() const { return y*y + x*x + z*z; }
};
class BSPathingLocation {
public:
    NiPoint3 position;
    char locationState[0x24];
    bool HasNavMeshData() const;
};
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer { T* ptr; };
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
class CombatRayCastPath {
public:
    bool BuildPath(const BSPathingLocation&, const BSPathingLocation&);
    bool GetResult();
    void CopyToPath(const SolutionPtr&);
};
extern float DAT_1437240e0;
class CombatPathBuilderStandard {
    char builderState[0x10];
    SolutionPtr solution;
    BSPathingLocation start;
    unsigned state;
    char pathState[0x34];
    BSPathingLocation goal;
    char rayState[0x10];
    CombatRayCastPath ray;
public:
    void BuildStraightRaycastPath();
};
void CombatPathBuilderStandard::BuildStraightRaycastPath() {
    if (state != 1) {
        bool startOnMesh = start.HasNavMeshData();
        goal.HasNavMeshData();
        if (!startOnMesh && !((start.position - goal.position).SqrLength() > DAT_1437240e0 * DAT_1437240e0))
            state = ray.BuildPath(start, goal) ? 1 : 3;
    } else {
        if (ray.GetResult()) {
            ray.CopyToPath(solution);
            state = 4;
        }
    }
}
}   // namespace f4m_1411e59d0

// @f4 0x1411e5ad0
namespace f4m_1411e5ad0 {
extern float DAT_1437242d8;
extern float DAT_1437242f0;

struct PathingLocation_1411e5ad0
{
    uint8_t unk00[0x30];                     
};

struct NiPoint3_1411e5ad0
{
    float x;                                 
    float y;                                 
    float z;                                 
};

struct ScrapAllocator_1411e5ad0
{
    void* unk00;                             
    void* block;                             
    uint32_t capacity;                       
    uint32_t unk14;                          
};

struct BSTArrayBase_1411e5ad0
{
    uint32_t size;                           
};

struct EdgeArray_1411e5ad0
{
    ScrapAllocator_1411e5ad0 allocator;      
    BSTArrayBase_1411e5ad0 base;             
};

struct RayCastPath_1411e5ad0
{
    uint8_t unk00[0x88];                     
};

struct CombatPathBuilder_1411e5ad0
{
    virtual float unk00_1411e5ad0();
    virtual float unk08_1411e5ad0();
    virtual float unk10_1411e5ad0();
    virtual float getRadius_1411e5ad0();

    uint8_t unk08[0x10];                     
    PathingLocation_1411e5ad0 start;         
    uint32_t status;                         
    uint8_t unk4c[0x34];                     
    PathingLocation_1411e5ad0 goal;          
    NiPoint3_1411e5ad0 point;                
    uint8_t unkbc[4];                        
    RayCastPath_1411e5ad0 raycast1;          
    RayCastPath_1411e5ad0 raycast2;          
};

void FUN_141b10d00(BSTArrayBase_1411e5ad0* base);
void FUN_141b10fc0(BSTArrayBase_1411e5ad0* base);
void FUN_141b114b0(ScrapAllocator_1411e5ad0* allocator);
bool FUN_142489a60(PathingLocation_1411e5ad0* location);
bool FUN_1411e3880(CombatPathBuilder_1411e5ad0* builder, PathingLocation_1411e5ad0* location,
                   float radius, EdgeArray_1411e5ad0* edges);
bool FUN_1411e2d20(RayCastPath_1411e5ad0* path, PathingLocation_1411e5ad0* location,
                   EdgeArray_1411e5ad0* edges);
bool FUN_1411e3cf0(CombatPathBuilder_1411e5ad0* builder, NiPoint3_1411e5ad0* point, float radius,
                   PathingLocation_1411e5ad0* location, EdgeArray_1411e5ad0* edges,
                   PathingLocation_1411e5ad0* goal);
bool FUN_1411e2f40(RayCastPath_1411e5ad0* path, EdgeArray_1411e5ad0* edges,
                   PathingLocation_1411e5ad0* goal);
bool FUN_1411e3160(RayCastPath_1411e5ad0* path, PathingLocation_1411e5ad0* location);

void FUN_1411e5ad0(CombatPathBuilder_1411e5ad0* builder)
{
    if (builder->status != 1)
    {
        EdgeArray_1411e5ad0 edges;
        edges.allocator.unk00 = 0;
        edges.allocator.block = 0;
        edges.allocator.capacity = 0;
        FUN_141b10d00(&edges.base);

        if (!FUN_142489a60(&builder->start))
        {
            if (FUN_1411e3880(builder, &builder->start, DAT_1437242d8, &edges))
            {
                if (FUN_1411e2d20(&builder->raycast1, &builder->start, &edges))
                    builder->status = 1;
                else
                    builder->status = 3;
            }
            else
                builder->status = 5;
        }

        PathingLocation_1411e5ad0* goal = &builder->goal;
        if (!FUN_142489a60(goal) && builder->status != 5)
        {
            if (FUN_1411e3880(builder, goal, DAT_1437242f0, &edges))
            {
                float radius = builder->getRadius_1411e5ad0();
                if (!FUN_1411e3cf0(builder, &builder->point, radius, &builder->start, &edges, goal))
                {
                    if (!FUN_1411e2f40(&builder->raycast2, &edges, goal))
                        builder->status = 3;
                    else if (builder->status != 3)
                        builder->status = 1;
                }
            }
            else
                builder->status = 5;
        }

        if (edges.allocator.block != 0)
        {
            FUN_141b114b0(&edges.allocator);
            edges.base.size = 0;
        }
        FUN_141b10fc0(&edges.base);
    }
    else
    {
        if (!FUN_1411e3160(&builder->raycast1, &builder->start) ||
            !FUN_1411e3160(&builder->raycast2, &builder->goal))
            builder->status = 5;
    }
}
}   // namespace f4m_1411e5ad0

// @f4 0x1411e5c80
namespace f4m_1411e5c80 {
// src: PDB 1.10.155
struct BSPathingNode;

// The engine's dynamic array of BSPathingNodes (the template itself is not in the shared headers yet).
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSPathingLocation;

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSPathingLocation {
    NiPoint3 Location;            // 0x00
    void* pNavMesh;               // 0x10
    void* pNavMeshes;             // 0x18
    void* spCell;                 // 0x20
    unsigned short usTriangle;    // 0x28
    unsigned char uiFlags;        // 0x2A
    unsigned char uiClientData;   // 0x2B
};

// src: PDB 1.10.155
class BSPathingSolution {
public:
    char pad0[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;  // 0x90
};

// src: PDB 1.10.155
class CombatPathingRequest;

// The request's virtual table; only the entry this function calls is modelled.
// src: PDB 1.10.155
struct CombatPathingRequestVtbl {
    char pad0[0x58];
    void (*FinishedPath)(CombatPathingRequest* pRequest, BSTSmartPointer<BSPathingSolution>* pSolution);  // 0x58
};

// src: PDB 1.10.155
class CombatPathingRequest {
public:
    const CombatPathingRequestVtbl* vftable;  // 0x00
private:
    char pad0[0x13C];
public:
    unsigned int uiFlags;  // 0x144, CombatFlagsT<int> Flags
};

// src: PDB 1.10.155
class CombatRayCastPath {
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 0x00
    BSPathingLocation StartLocation;                  // 0x08
    BSPathingLocation EndLocation;                    // 0x38
    int eResult;                                      // 0x68
    char pad6C[4];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;  // 0x70
};

// src: PDB 1.10.155
class CombatPathBuilder {
public:
    void* vftable;                                    // 0x00
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 0x08
    BSTSmartPointer<BSPathingSolution> spSolution;    // 0x10
    BSPathingLocation StartLocation;                  // 0x18
    int eState;                                       // 0x48
    char pad4C[0x34];                                 // uiStage, spSearch, NavmeshLock, BadLinkArray, uiRetryCount
};

// src: PDB 1.10.155
class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    BSPathingLocation GoalLocation;          // 0x80
    NiPoint3 GoalRadiusLocation;             // 0xB0
    float fGoalRadiusOverride;               // 0xBC
    CombatRayCastPath RayCastPathArray[2];   // 0xC0
protected:
    void BuildStraightPath();  // src: PC_PDB_2019 0x1411e5c80
};

// NiPoint3::ZERO
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

extern "C" bool FUN_1411e3f00(CombatPathBuilder* pBuilder, BSPathingLocation* pStart, BSPathingLocation* pGoal, bool bCheckStart);
extern "C" void FUN_1411e3440(CombatRayCastPath* pPath, BSTSmartPointer<BSPathingSolution>* pSolution);
extern "C" BSPathingLocation* FUN_142488de0(BSPathingLocation* pDest, const BSPathingLocation* pSource);
extern "C" void FUN_1407990d0(BSTArray<BSPathingNode, BSTArrayHeapAllocator>* pArray, const BSPathingLocation* pLocation, const NiPoint3* pOffset);

void CombatPathBuilderStandard::BuildStraightPath()
{
    if ((this->spRequest.pPtr->uiFlags & 0x30000) != 0)
        return;

    if (!FUN_1411e3f00(this, &this->StartLocation, &this->GoalLocation, false))
        return;

    FUN_1411e3440(&this->RayCastPathArray[0], &this->spSolution);

    // Insert the start of the path, then its goal; each location is copied into the array's element.
    BSPathingSolution* pSolution = this->spSolution.pPtr;
    NiPoint3 offset = { DAT_145c08da0, DAT_145c08da4, DAT_145c08da8 };  // NiPoint3::ZERO
    BSPathingLocation location;  // filled in by the copy constructor
    FUN_1407990d0(&pSolution->CurrentPathingNodes, FUN_142488de0(&location, &this->StartLocation), &offset);

    pSolution = this->spSolution.pPtr;
    offset.x = DAT_145c08da0;
    offset.y = DAT_145c08da4;
    offset.z = DAT_145c08da8;
    FUN_1407990d0(&pSolution->CurrentPathingNodes, FUN_142488de0(&location, &this->GoalLocation), &offset);

    FUN_1411e3440(&this->RayCastPathArray[1], &this->spSolution);

    CombatPathingRequest* pRequest = this->spRequest.pPtr;
    pRequest->vftable->FinishedPath(pRequest, &this->spSolution);

    this->eState = 4;
}
}   // namespace f4m_1411e5c80

// @f4 0x1411e5dd0
namespace f4m_1411e5dd0 {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer(T *p) : pObject(p) {
    if (pObject)
      _InterlockedIncrement(&pObject->refCount);
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathManager {
public:
  static BSPathManager *QInstance() throw(); // Q14: conditional temporary cleanup
  bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest> &arspRequest) throw(); // Q14: conditional temporary cleanup
};
namespace BSPathManagerUtils {
bool QIsTaskletThread();
}

class ExpiredNavmeshesReadLock {
public:
  void *pLock;
  void Lock();
};

struct CombatPathingRequest : public BSPathingRequest {
  char Start[56];
  char Goal[80];
  char Restrictions[24];
  struct {
    float fPreferredCostFactor, fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
  } SearchParameters;
  bool IsFlagSet(unsigned bit) const { return ((SearchParameters.uiFlags >> bit) & 1) != 0; }
};

struct CombatNavmeshSearchNode {
  char triangle[0x10];
  NiPoint3 Location;
  char locationAlignment[4];
  float fDistance;
  unsigned short usUserData;
  unsigned char ucGoalIndex, Flags;
};
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  CombatNavmeshSearchNode &Last() { return (*this)[size - 1]; }
  CombatNavmeshSearchNode &operator[](unsigned i) { return static_cast<CombatNavmeshSearchNode *>(data)[i]; }
};

class CombatPathBuilder;
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual unsigned GetSearchResult();
  char searchData[0x168 - 8];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  CombatNavmeshSearchNodeArray NodeArray;
  char LinkArray[24], WaypointArray[24];
  const void *pAlternateGoalNode;
  unsigned eState;
};

class CombatPathBuilder {
public:
  virtual ~CombatPathBuilder();
  CombatPathingRequest *spRequest;
  struct BSPathingSolution {
    char pathData[0xad];
    bool bRequestGoalUnused;
  } *spSolution;
  char StartLocation[0x30];
  unsigned eState, uiStage;
  CombatNavmeshSearch *spSearch;
  ExpiredNavmeshesReadLock NavmeshLock;

protected:
  char BadLinkArray[24];
  unsigned uiRetryCount;
  bool CreateSearch();
};

struct CombatRayCastPath {
  CombatPathingRequest *spRequest;
  char StartLocation[48], EndLocation[48];
  unsigned eResult;
  char PathNodeArray[24];
  void ClearPath();
};
class CombatPathBuilderStandard : public CombatPathBuilder {
protected:
  char GoalLocation[48];
  NiPoint3 GoalRadiusLocation;
  float fGoalRadiusOverride;
  CombatRayCastPath RayCastPathArray[2];
  bool CheckGoalRadius(const NiPoint3 &) const;
  void BuildDetailedPath();
};
extern float DAT_143724158;

// src: PC_PDB_2019 0x1411e5dd0
void CombatPathBuilderStandard::BuildDetailedPath() {
  if (spRequest->IsFlagSet(4) && BSPathManagerUtils::QIsTaskletThread()) {
    eState = eState == 0 && BSPathManager::QInstance()->QueueHavokPathRequest(
                                BSTSmartPointer<BSPathingRequest>(spRequest))
                 ? 3
                 : (spSearch && spSearch->eState == 1 ? 0 : 5);
  } else {
    unsigned eResult = 2;
    NavmeshLock.Lock();
    if (CreateSearch()) {
      eResult = spSearch->GetSearchResult();
      if (eResult == 2) {
        if (spSearch->NodeArray.GetSize() >= 2) {
          if (!CheckGoalRadius(spSearch->NodeArray.Last().Location)) {
            if (!(spRequest->SearchParameters.uiFlags & 1)) goto finish;
            const NiPoint3 &last = spSearch->NodeArray.Last().Location;
            const NiPoint3 &first = spSearch->NodeArray[0].Location;
            float x = first.x - last.x;
            float y = first.y - last.y;
            float z = first.z - last.z;
            if (!(x * x + y * y + z * z > DAT_143724158 * DAT_143724158)) goto finish;
          }
          eResult = 1;
          spSearch->eState = 1;
          RayCastPathArray[1].ClearPath();
        }
      } else if (eResult == 1 && spSolution->bRequestGoalUnused) {
        GoalRadiusLocation = spSearch->NodeArray.Last().Location;
      }
    }
    finish:
    eState = eState == 1 ? 3 : (eResult != 2 ? 0 : 5);
  }
}
}   // namespace f4m_1411e5dd0
