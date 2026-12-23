// src/f4staging/f4blk_142520000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x142527580
namespace f4m_142527580 {
struct NavigationQuery;
struct NavigationMesh;
struct PathSmoother;
struct TrianglePath;
struct PathEndpoints;
struct PathOptions;
struct SmoothedPath;
struct PathSegments;

struct PreferredTriangles
{
    virtual ~PreferredTriangles();
    long referenceCount;
};

struct RayCastSettings
{
    uint32_t flags;
    PreferredTriangles* preferredTriangles;
    bool useWater;
    bool restrictToPreferred;

    void Release()
    {
        PreferredTriangles* triangles = preferredTriangles;
        if (triangles && !_InterlockedDecrement(&triangles->referenceCount))
            delete triangles;
    }
};

struct PreferredTriangleRayCast
{
    const void* dispatch;
    RayCastSettings settings;
};

struct PathSmoothingJob
{
    uint64_t pathSearchState[7];
    NavigationQuery* query;
    NavigationMesh* mesh;

    NavigationQuery* Query() const { return query; }
    NavigationMesh* Mesh() const { return mesh; }

    bool FUN_142527580(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                       SmoothedPath* result, PathSegments* segments);
};

extern PathSmoother* DAT_1458ceb18;
void FUN_1424c29d0(NavigationQuery* query, RayCastSettings* settings);
PreferredTriangleRayCast* FUN_14252a100(PreferredTriangleRayCast* rayCast, const RayCastSettings* settings);
void FUN_14252a140(PreferredTriangleRayCast* rayCast);
bool FUN_1424929c0(PathSmoother* smoother, NavigationQuery* query, NavigationMesh* mesh,
                   PreferredTriangleRayCast* rayCast, const TrianglePath* path, const PathEndpoints* endpoints,
                   const PathOptions* options, SmoothedPath* result, PathSegments* segments);

bool PathSmoothingJob::FUN_142527580(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                                    SmoothedPath* result, PathSegments* segments)
{
    RayCastSettings settings;
    settings.preferredTriangles = 0;
    FUN_1424c29d0(Query(), &settings);

    PreferredTriangleRayCast rayCast;
    FUN_14252a100(&rayCast, &settings);
    const bool success = FUN_1424929c0(DAT_1458ceb18, Query(), Mesh(), &rayCast, path, endpoints, options, result, segments);
    FUN_14252a140(&rayCast);
    settings.Release();
    return success;
}
}   // namespace f4m_142527580

// @f4 0x142527660
#pragma push_macro("NIPOINT3_ZERO")
namespace f4m_142527660 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
#define NIPOINT3_ZERO (*reinterpret_cast<const NiPoint3 *>(&DAT_145c08da0))
extern const float DAT_145c08da0[3];

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A &operator=(const NiPoint3A &p) {
    _mm_store_ps(&x, p.Get());
    return *this;
  }
  __m128 Get() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return NiPoint3A(_mm_sub_ps(Get(), p.Get()));
  }
  NiPoint3A operator-() const {
    return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), Get()));
  }
  float Dot(const NiPoint3A &p) const {
    __m128 m = _mm_mul_ps(Get(), p.Get());
    __m128 t = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    m = _mm_add_ss(m, t);
    return _mm_cvtss_f32(m);
  }
  float SqrLength() const { return Dot(*this); }
};

extern float DAT_1438a6bfc;

struct BSPathingNode {
  char location[0x38];
  NiPoint3 kTangent;
  char pad[0x48 - 0x44];
};

class BSPathingSolution {
public:
  bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward,
                       float &arfNewSplineT, NiPoint3A &arNewPoint,
                       float afTolerance) const;
  bool ComputeLocationFromParameter(float afCurrentSplineParameter,
                                    NiPoint3A &arOutLoc) const;
  bool FindTangentOnPath(float afCurrentParameter,
                         NiPoint3 &arReturnTangent) const;
  char pad[0x90];
  BSPathingNode *pNodes;
  unsigned uiCapacity;
  unsigned uiPad;
  unsigned uiSize;
  BSPathingNode *GetNode(unsigned i) { return &pNodes[i]; }
};

class BSPathBuilder {
public:
  bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution &arPath,
                                             unsigned aNodeToCheckC,
                                             float aRadiusC);
};

// src: PC_PDB_2019 0x142527660
bool BSPathBuilder::ValidateCurvatureOrClearTangentAtNode(
    BSPathingSolution &arPath, unsigned aNodeToCheckC, float aRadiusC) {
  bool bForward = aNodeToCheckC != arPath.uiSize - 1;
  float unusedParameter = 0;
  NiPoint3A radiusAwayPoint(NIPOINT3_ZERO);
  NiPoint3A parameterLocation(NIPOINT3_ZERO);
  NiPoint3A parameterTangent(NIPOINT3_ZERO);
  float fParameter = (float)aNodeToCheckC;
  if (arPath.FindPointOnPath(fParameter, aRadiusC, bForward, unusedParameter,
                             radiusAwayPoint, 1.0f) &&
      arPath.ComputeLocationFromParameter(fParameter, parameterLocation) &&
      arPath.FindTangentOnPath(fParameter, parameterTangent)) {
    NiPoint3A dir = radiusAwayPoint - parameterLocation;
    if (!bForward)
      dir = -dir;
    if (dir.SqrLength() > DAT_1438a6bfc &&
        parameterTangent.SqrLength() > DAT_1438a6bfc &&
        !(parameterTangent.Dot(dir) >= 0)) {
      BSPathingNode *pNode = arPath.GetNode(aNodeToCheckC);
      if (pNode)
        pNode->kTangent = NIPOINT3_ZERO;
      return false;
    }
  }
  return true;
}
}   // namespace f4m_142527660
#pragma pop_macro("NIPOINT3_ZERO")

// @f4 0x142527840
namespace f4m_142527840 {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142527840Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
void FUN_141b107a0(uint32_t& auiCRC, uint32_t auiKey, uint32_t auiSeed);

// One navmesh of the pathing graph.  src: PC_PDB_2019 BSNavmeshInfo
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
};

// A BSScrapArray<const BSNavmeshInfo*>.  src: PC_PDB_2019 BSScrapArray
class Unknown142527840InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const BSNavmeshInfo* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<const BSNavmeshInfo* const*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const BSNavmeshInfo* const& item)
    {
        Unknown142527840Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            const BSNavmeshInfo** slot = static_cast<const BSNavmeshInfo**>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
struct Unknown142527840Location {
    float x;
    float y;
    float z;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
struct BSVirtualPathingNode {
    Unknown142527840Location Location;
    void* spActionAtNode;
};

// A BSTSmallArray<BSVirtualPathingNode, 2>.
class Unknown142527840NodeArray {
public:
    const BSVirtualPathingNode& operator[](uint32_t auiIndex) const
    {
        const BSVirtualPathingNode* pNodes;
        if (uiCapacityAndFlag & 0x80000000) {
            pNodes = reinterpret_cast<const BSVirtualPathingNode*>(&LocalNodes);
        } else {
            pNodes = pHeapNodes;
        }
        return pNodes[auiIndex];
    }

    uint32_t uiCapacityAndFlag;
    union {
        BSVirtualPathingNode* pHeapNodes;
        BSVirtualPathingNode LocalNodes[2];
    };
    BSTArrayBase kBase;
};

// A path being built.  src: PC_PDB_2019 BSPathingSolution (VirtualPathingNodes, a BSTSmallArray<BSVirtualPathingNode,2>, at 0x08)
class BSPathingSolution {
public:
    uint32_t uiRefCount;
    Unknown142527840NodeArray VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
};

class BSNavmesh;

// One slot of the loaded-navmesh table.
struct Unknown142527840Entry {
    uint32_t uiKey;
    BSNavmesh* spValue;
    Unknown142527840Entry* pNext;
};

// A BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >.  src: PC_PDB_2019 BSTScrapHashMap
class Unknown142527840Map {
public:
    bool Contains(uint32_t auiKey) const
    {
        uint32_t uiHash;
        FUN_141b107a0(uiHash, auiKey, 0);
        bool bFound = false;
        if (pEntries) {
            const Unknown142527840Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        bFound = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const Unknown142527840Entry* pSentinel;
    void* pAllocator;
    Unknown142527840Entry* pEntries;
};

// Adds the loaded navmeshes of the path's loaded nodes to arOutAllowedMeshesA, once each.
// src: PC_PDB_2019 0x142527840 (`anonymous namespace'::AddLoadedPathMeshes)
void FUN_142527840(Unknown142527840InfoArray& arOutAllowedMeshesA, const BSPathingSolution& arPathSoFar, uint32_t auiFirstLoadedVirtualNode, uint32_t auiLastLoadedVirtualNode, const Unknown142527840Map& aspLoadedNavmeshes)
{
    for (uint32_t i = auiFirstLoadedVirtualNode; i <= auiLastLoadedVirtualNode; ++i) {
        const BSNavmeshInfo* pInfo = arPathSoFar.VirtualPathingNodes[i].Location.pNavMesh;
        if (aspLoadedNavmeshes.Contains(pInfo->NavMeshID)) {
            if (arOutAllowedMeshesA.GetItemIndex(pInfo) == (uint32_t)-1) {
                arOutAllowedMeshesA.Add(pInfo);
            }
        }
    }
}
}   // namespace f4m_142527840

// @f4 0x1425279d0
namespace f4m_1425279d0 {
struct vc0 {
    virtual float s0();
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_145a05f90[];
extern unsigned char DAT_145a060e0[];
void FUN_141b107a0(__int64, int, int);
void FUN_141b10d00(__int64);
void FUN_141b10d50(__int64, __int64, int, int);
__int64 FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);
__int64 FUN_1425147a0(__int64, __int64, __int64, float, __int64);
void FUN_142514830(__int64, __int64);

__int64 FUN_1425279d0(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1008;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1047;
    __int64 v1049;
    float v1057;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    float v1067;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 v1102;
    unsigned int v1103;
    __int64 v1104;
    int v_lh1;
    __int64 v1105;
    __int64 v1106;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1126;
    __int64 v1140;
    __int64 t18;
    __int64 t19;
    __int64 t25;
    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a1)) + 58));
    if ((unsigned short)*(unsigned short*)((char*)((__int64)(a1)) + 88) < (unsigned short)(v1008)) {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1013);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1013);
        *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1013));
        FUN_141b10d00((__int64)(v1014));
        v1028 = (__int64)((__int64)DAT_142c49db8);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1028);
        v1029 = (__int64)((__int64)&lframe + (__int64)16);
        v1030 = (unsigned int)((unsigned int)(v1013) + (unsigned int)8);
        v1031 = (unsigned int)((unsigned int)(v1013) + (unsigned int)32);
        v1032 = (__int64)((__int64)&lframe);
        v1033 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1029);
        FUN_141b10d50((__int64)(v1033), (__int64)(v1032), (int)((int)(v1031)), (int)((int)(v1030)));
        v1047 = (__int64)((__int64)(*(__int64*)DAT_145a060e0));
        (*(__int64*)((char*)(v1047)));
        v1049 = (__int64)((__int64)(*(__int64*)DAT_145a05f90));
        v1057 = (float)((vc0*)(v1047))->s0();
        v1063 = (__int64)((__int64)&lframe + (__int64)16);
        v1064 = (__int64)(a2);
        v1065 = (__int64)(a1);
        v1066 = (__int64)(v1049);
        v1067 = (float)(v1057);
        FUN_1425147a0((__int64)(v1066), (__int64)(v1065), (__int64)(v1064), (float)(v1067), (__int64)(v1063));
        v1081 = (unsigned int)((unsigned int)(v1013));
        if ((unsigned int)*(int*)((char*)((__int64)&lframe) + 40) > (unsigned int)(v1013)) {
            do {
                v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                v1083 = (unsigned int)(v1081);
                v1084 = (unsigned int)((unsigned int)0);
                v1085 = (__int64)(*(__int64*)((char*)(v1082) + (v1083)*8));
                v1086 = (unsigned int)(*(int*)((char*)(v1085)));
                v1087 = (__int64)((__int64)&v_lh1);
                v1088 = (unsigned int)(v1086);
                FUN_141b107a0((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1084)));
                v1102 = (__int64)(*(__int64*)((char*)(a3) + 40));
                if (v1102 != (__int64)0) {
                    v1103 = (unsigned int)(*(int*)((char*)(a3) + 12));
                    v1104 = (unsigned int)(v_lh1);
                    v1105 = (unsigned int)(v1103 - (unsigned int)1);
                    v1106 = (__int64)(v1105 & v1104);
                    t18 = (__int64)(v1106 << (int)1);
                    v1107 = (__int64)(v1106 + t18);
                    t19 = (__int64)(v1107 << (int)3);
                    v1108 = (__int64)(v1102 + t19);
                    if (v1108 != (__int64)0) {
                        if ((__int64)*(__int64*)((char*)(v1108) + 16) != v1013) {
                            L142527ae0:;
                            if ((int)*(int*)((char*)(v1108)) != (int)(v1086)) {
                                v1108 = (__int64)(*(__int64*)((char*)(v1108) + 16));
                                if (v1108 == (__int64)0) goto L142527b06;
                                if (v1108 != (__int64)*(__int64*)((char*)(a3) + 24)) goto L142527ae0;
                                goto L142527b06;
                            }
                            v1109 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                            v1110 = (__int64)(a0);
                            t25 = (__int64)(v1083 << (int)3);
                            v1111 = (__int64)(v1109 + t25);
                            FUN_142514830((__int64)(v1110), (__int64)(v1111));
                        }
                    }
                }
                L142527b06:;
                v1081 = (unsigned int)(v1081 + (unsigned int)1);
            } while (v1081 < (unsigned int)*(int*)((char*)((__int64)&lframe) + 40));
        }
        if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1013) {
            v1126 = (__int64)((__int64)&lframe + (__int64)16);
            FUN_141b114b0((__int64)(v1126));
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1013));
        }
        v1140 = (__int64)((__int64)&lframe + (__int64)40);
        v1008 = (__int64)FUN_141b10fc0((__int64)(v1140));
    }
    return (__int64)(v1008);
}
}   // namespace f4m_1425279d0

// @f4 0x142527db0
namespace f4m_142527db0 {
extern uint32_t DAT_1438a6c80;
void FUN_142527840(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
void FUN_1425279d0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_142527b60(uint64_t, uint64_t);

void FUN_142527db0(short arg1,int64_t arg2,uint64_t arg3,uint32_t arg4, uint64_t arg5,uint32_t arg6,uint64_t arg7,uint64_t arg8)
{
  uint32_t value1;
  int64_t value2;
  int64_t value3;
  
  if (arg1 == 0) {
    FUN_142527840((uint64_t)(arg2), (uint64_t)(arg3), (uint32_t)(arg4), (uint32_t)(arg6), (uint64_t)(arg8));
    value1 = *(uint32_t *)(arg2 + 0x18);
    if (value1 == 0) {
      FUN_142527b60((uint64_t)(arg2), (uint64_t)(arg8));
      return;
    }
    if (value1 <= DAT_1438a6c80) {
      value2 = **(int64_t **)(arg2 + 8);
      value3 = (*(int64_t **)(arg2 + 8))[value1 - 1];
      if ((value2 != 0) && (value3 != 0)) {
        FUN_1425279d0((uint64_t)(arg2), (uint64_t)(value2), (uint64_t)(arg5), (uint64_t)(arg8));
        FUN_1425279d0((uint64_t)(arg2), (uint64_t)(value3), (uint64_t)(arg7), (uint64_t)(arg8));
      }
    }
  }
  else if (arg1 == 1) {
    FUN_142527b60((uint64_t)(arg2), (uint64_t)(arg8));
    return;
  }
  return;
}
}   // namespace f4m_142527db0

// @f4 0x142527e80
namespace f4m_142527e80 {
struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct Object2
{
    uint8_t pad0[0x90];
    unsigned char m90;
};

struct Entry
{
    void* m0;
    uint32_t pad8[0x8];
    uint8_t m10[0x10];
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void* FUN_1407990d0(void*, void*, void*);
void* FUN_142488de0(void*, void*);
void* FUN_142489070(void*, void*, void*);
void* FUN_1424891c0(void*);
void* FUN_1424acdf0(void*);

void FUN_142527e80(Object* arNodes, Object2* arPathSoFar)
{
    unsigned char loc[48];
    unsigned char tmp2[48];
    StackObj20 point;
    uint32_t i = 0;
    if ((&arNodes->m18)[0] > i)
    {
        uint8_t* pathBase = (uint8_t*)arPathSoFar + 0x90;
        do
        {
            void* entries = arNodes->m8;
            uint64_t offset = (uint64_t)i << 5;
            FUN_142489070(loc, (uint8_t*)entries + 0x10 + offset, (FUN_1424acdf0(*(void**)((uint8_t*)entries + offset))));
            point.m0 = DAT_145c08da0;
            point.m4 = DAT_145c08da4;
            point.m8 = DAT_145c08da8;
            void* copy = FUN_142488de0(tmp2, loc);
            FUN_1407990d0(pathBase, copy, &point);
            FUN_1424891c0(loc);
        } while (++i < arNodes->m18);
    }
}
}   // namespace f4m_142527e80

// @f4 0x142527f60
namespace f4m_142527f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern float DAT_145c08da0;
int FUN_141b10d80(void*, void*, int, int);
void* FUN_142488de0(void*, void*);
void FUN_1424891c0(void*);
void FUN_1424cace0(void*, void*, const float&);

int FUN_142527f60(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[48];
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = FUN_141b10d80(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    if (result != -1)
    {
        void* result2 = FUN_142488de0(tmp2, apArg2);
        uint64_t offset = (uint64_t)result * 9;
        if (((uint8_t*)apArg1->m8 + offset * 8) != 0)
        {
            FUN_1424cace0((uint8_t*)apArg1->m8 + offset * 8, result2, DAT_145c08da0);
        }
        FUN_1424891c0(result2);
    }
    FUN_1424891c0(apArg2);
    return result;
}
}   // namespace f4m_142527f60
