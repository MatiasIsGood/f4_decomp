// src/f4staging/f4blk_142550000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <math.h>
#include <float.h>

// @f4 0x142558010
namespace f4m_142558010 {
struct BSFastNavmeshEdgeLocation;
struct NiPoint3;
struct BSPathingNode;

struct PathSmootherAddNodeForWaterPath {
    void* pIntersections;                              // +0x00
    uint32_t nIntersections;                           // +0x08
    uint32_t nIntersectionsCapacity;                   // +0x0c
    void* pAllocator;                                  // +0x10
    uint32_t nCount;                                   // +0x18
    uint32_t nUnk1c;                                   // +0x1c
    const BSFastNavmeshEdgeLocation* rStart;           // +0x20
    const BSFastNavmeshEdgeLocation* rEnd;             // +0x28
    const NiPoint3* rUnitDelta;                        // +0x30
    float fActorRadius;                                // +0x38
    float fMaxDistanceFromNavmesh;                     // +0x3c
    const NiPoint3* rPointOnPlane;                     // +0x40
    const NiPoint3* rPlaneNormal;                      // +0x48
    void* rOutNodes;                                   // +0x50

    bool GenerateLocationsAndTangents();
};

bool FUN_14255aa30(void* array, unsigned int index, const BSFastNavmeshEdgeLocation& element);
unsigned int FUN_14255a9a0(void* array, const BSFastNavmeshEdgeLocation& element);
bool FUN_142558890(PathSmootherAddNodeForWaterPath* owner, void* outNodes, const NiPoint3* unitDelta, float maxDist, float actorRadius);

// src: PC_PDB_2019 0x142558010
bool PathSmootherAddNodeForWaterPath::GenerateLocationsAndTangents()
{
    bool bResult = (nCount != 0);
    if (bResult) {
        FUN_14255aa30(this, 0, *rStart);
        FUN_14255a9a0(this, *rEnd);
        bResult = FUN_142558890(this, rOutNodes, rUnitDelta, fMaxDistanceFromNavmesh, fActorRadius);
    }
    return bResult;
}
}   // namespace f4m_142558010

// @f4 0x142558090
namespace f4m_142558090 {
// FUN_142558090: IPathingNodeGenerator, virtual function slot 1: adds a node for the given
// position to the generator's output; always succeeds.

struct PathPoint
{
    float x;
    float y;
    float z;
};

struct PathNodeData
{
    PathNodeData* FUN_142488f30();

    unsigned char data[0x30];
};

struct PathNodeSink
{
    void FUN_142558de0(PathNodeData* a_node, PathPoint* a_position);
};

class IPathingNodeGenerator
{
public:
    virtual void Unk_00();
    virtual bool FUN_142558090(void* a_unused, const PathPoint* a_position);

    PathNodeSink* sink;
};

bool IPathingNodeGenerator::FUN_142558090(void* a_unused, const PathPoint* a_position)
{
    PathPoint position;
    position.x = a_position->x;
    position.y = a_position->y;
    position.z = a_position->z;
    PathNodeData node;
    sink->FUN_142558de0(node.FUN_142488f30(), &position);
    return true;
}
}   // namespace f4m_142558090

// @f4 0x142558110
namespace f4m_142558110 {
struct Object;

struct Object
{
	float f0;
	unsigned int u4;
	float f8;
	float fc;
};

extern float DAT_1465950a4;
extern float DAT_1465950a8;
extern float DAT_1465950ac;

Object* FUN_142558110(Object* apThis)
{
	float v0 = DAT_1465950a4;
	float v1 = DAT_1465950a8;
	apThis->u4 = 0x42480000;
	apThis->f0 = v0;
	float v2 = DAT_1465950ac;
	apThis->f8 = v1;
	apThis->fc = v2;
	return apThis;
}
}   // namespace f4m_142558110

// @f4 0x142558150
namespace f4m_142558150 {
extern "C" void* DAT_143036260;

struct GroundPathPathingNodeGenerator_142558150 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

struct Source_142558150 {
    uint8_t unk00[0xc0];
    uint32_t unkC0;
    uint32_t unkC4;
    uint8_t unkC8[0x14];
    uint8_t unkDC;
};

extern "C" GroundPathPathingNodeGenerator_142558150* FUN_142558150(GroundPathPathingNodeGenerator_142558150* self, Source_142558150* src, void* a3, void* a4)
{
    self->unk08 = a4;
    self->unk10 = a3;
    self->vtable = &DAT_143036260;
    self->unk18 = src->unkC0;
    self->unk1c = src->unkC4;
    self->unk20 = static_cast<uint8_t>((src->unkDC >> 3) & 1);
    return self;
}
}   // namespace f4m_142558150

// @f4 0x142558190
namespace f4m_142558190 {
struct A;
struct B;
struct C;
struct D;
struct Inner;
struct Extra;

// src: reasoned name
struct Tag {};

// src: reasoned name
struct Context {
    void* unknown000;
    Inner* inner;
    Extra* extra;
};

// Captured by reference.  src: reasoned name
struct Pack {
    Inner* inner;
    Tag* tag;
};

void FUN_142559ae0(A* a, B* b, C* c, D* d, Extra* extra, Pack* pack);

// Runs the worker with the context's parts captured.
void FUN_142558190(Context* context, A* a, B* b, C* c, D* d)
{
    Tag tag;
    Pack pack = { context->inner, &tag };
    FUN_142559ae0(a, b, c, d, context->extra, &pack);
}
}   // namespace f4m_142558190

// @f4 0x1425583f0
namespace f4m_1425583f0 {
struct Object;
struct Arg1;
struct Arg3;
struct Arg4;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0xc0];
	unsigned int uc0;
	unsigned int uc4;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg4
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_143036288[];

Object* FUN_1425583f0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned __int64 auiArg5)
{
	apThis->u10 = auiArg2;
	apThis->u8 = auiArg5;
	apThis->pVtable = DAT_143036288;
	apThis->u18 = apArg1->uc0;
	apThis->u1c = apArg1->uc4;
	apThis->u20 = apArg3->u0;
	apThis->u24 = apArg3->u4;
	apThis->u28 = apArg3->u8;
	apThis->u2c = apArg4->u0;
	apThis->u30 = apArg4->u4;
	apThis->u34 = apArg4->u8;
	return apThis;
}
}   // namespace f4m_1425583f0

// @f4 0x142558460
namespace f4m_142558460 {
struct BSFastNavmeshEdgeLocation;
struct GenerateNodeForArcParameters;
class BSNavmeshInfo;

// src: PC_PDB_2019 0x142488f30
class BSPathingLocation {
public:
    explicit BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();

private:
    // src: reasoned from the location and navmesh queries
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned short locationFlags;
    const BSNavmeshInfo* navmeshInfo;
    uint64_t unresolved18;
    uint64_t unresolved20;
    uint64_t unresolved28;
};

// src: PC_PDB_2019 0x1424cace0
class BSPathingNode {
public:
    ~BSPathingNode();

private:
    // src: reasoned from the constructor arguments and element stride
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t unresolved3C;
    uint64_t unresolved40;
};

// src: PC_PDB_2019 0x142558de0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void RemoveLast()
    {
        (*this)[size - 1].~T();
        --size;
    }
};

// src: PC_PDB_2019 0x142558de0
// Q14: The by-value tangent uses an indirect argument with a separate copy.
uint32_t FUN_142558de0(BSTArray<BSPathingNode, BSScrapArrayAllocator>* nodes,
                       BSPathingLocation location, const NiPoint3& tangent);

// src: RTTI
struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) = 0;

    // src: reasoned from the array used to append generated nodes
    BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
};

struct WaterPathPathingNodeGenerator : IPathingNodeGenerator {
    bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) override;

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    NiPoint3 PlaneOrigin;
    NiPoint3 PlaneNormal;
};

namespace {

// src: PC_PDB_2019 0x14255a6a0
struct WaterNodeAndTangentModifyFunctor {
    WaterNodeAndTangentModifyFunctor(const NiPoint3& origin, const NiPoint3& normal)
        : planeOrigin(origin), planeNormal(normal)
    {
    }

    const NiPoint3& planeOrigin;
    const NiPoint3& planeNormal;

    bool operator()(BSPathingNode& node) const;

    bool ModifyLast(const IPathingNodeGenerator& generator) const
    {
        auto& nodes = *generator.pNodes;
        const uint32_t nodeCount = nodes.size;
        BSPathingNode* const nodeData = static_cast<BSPathingNode*>(nodes.QBuffer());
        return (*this)(nodeData[nodeCount - 1]);
    }
};

}  // namespace

// src: PC_PDB_2019 0x142558460
bool WaterPathPathingNodeGenerator::AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent)
{
    {
        NiPoint3 tangent = { arTangent.x, arTangent.y, arTangent.z };
        FUN_142558de0(pNodes, BSPathingLocation(arLocation), tangent);
    }

    // Q14: Apply the modifier to the last node after both plane references are set.
    const bool modified = WaterNodeAndTangentModifyFunctor(PlaneOrigin, PlaneNormal).ModifyLast(*this);
    if (!modified) {
        pNodes->RemoveLast();
    }
    return modified;
}
}   // namespace f4m_142558460

// @f4 0x142558520
namespace f4m_142558520 {
uint64_t FUN_142559c40(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142558520(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = arg1 + 0x20;
    localState1.value2 = arg1 + 0x2c;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState2.value1 = value3;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_142559c40(arg2, arg3, arg4, arg5, value6, reinterpret_cast<uintptr_t>(&localState2));
    return;
}
}   // namespace f4m_142558520

// @f4 0x142558790
namespace f4m_142558790 {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

class BSNavmesh;
struct BSFastNavmeshEdgeLocation;

struct AngleSinCos
{
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(float afAngle) : fCos(cosf(afAngle)), fSin(sinf(afAngle)) {}
    AngleSinCos() : fCos(0.0f), fSin(0.0f) {}

    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos& arOther) const
    {
        return AngleSinCos(fCos * arOther.fCos - fSin * arOther.fSin, fCos * arOther.fSin + fSin * arOther.fCos);
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}
    AngleSinCosArc() : Start(), End(), Dir(AD_NONE) {}

    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX = 0,
        POV_TYPE_RIGHT_VERTEX = 1,
        POV_TYPE_START = 2,
        POV_TYPE_GOAL = 3,
        POV_TYPE_AVOIDNODE = 4,
        POV_TYPE_AVOIDNODE_ACTOR = 5,
        POV_TYPE_NAVMESH_START_EDGE_HELPER = 6,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER = 7,
        POV_TYPE_AVOIDNODE_START_HELPER = 8,
        POV_TYPE_AVOIDNODE_GOAL_HELPER = 9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
    bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arArcStartLocation, const Sphere& arSphere,
                                       const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arOutLocation);
}

namespace
{
    // src: PC_PDB_2019 0x142558790
    bool FindArcMidPoint(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                         const BSFastNavmeshEdgeLocation& arArcStartLocation, AngleSinCos& arOutMidPointAngle,
                         BSFastNavmeshEdgeLocation& arOutMidPointLocation)
    {
        float fAngleLength = arArc.GetAngleLength();
        arOutMidPointAngle = arArc.Start + (arArc.Dir == AD_CCW ? AngleSinCos(fAngleLength * 0.5f) : AngleSinCos(fAngleLength * -0.5f));
        AngleSinCosArc midPointArc(arArc.Start, arOutMidPointAngle, arArc.Dir);
        return BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(arArcStartLocation, arPOV.SphereData, midPointArc, arOutMidPointLocation);
    }
}
}   // namespace f4m_142558790

// @f4 0x142558890
namespace f4m_142558890 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmesh;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float FUN_1424c49e0(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *FUN_142488f30(PathingLocation *, const NavLocation &);
extern void FUN_142558de0(Waypoints *, PathingLocation *, const NiPoint3 &);

bool FUN_142558890(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start];
      const NavLocation &b = path.steps[end];
      for (unsigned i = start + 1; i < end && !split; ++i) {
        split = FUN_1424c49e0(path.steps[i].position, a.position, b.position) >= tolerance;
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        FUN_142558de0(out, FUN_142488f30(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace f4m_142558890

// @f4 0x142558ae0
namespace f4m_142558ae0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned references;
  PathArray<NiPoint3> vertices;
  PathArray<BSNavmeshTriangle> triangles;
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
  const BSNavmeshTriangle *face() const {
    return mesh ? &mesh->triangles[triangle] : 0;
  }
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float FUN_1424c49e0(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *FUN_142488f30(PathingLocation *, const NavLocation &);
extern void FUN_142558de0(Waypoints *, PathingLocation *, const NiPoint3 &);

bool FUN_142558ae0(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start], &b = path.steps[end];
      const BSNavmeshTriangle *first = a.face(), *last = b.face();
      float startHeight = first ? first->height : FLT_MAX;
      float endHeight = last ? last->height : FLT_MAX;
      float height = startHeight > endHeight ? startHeight : endHeight;
      for (unsigned i = start + 1; i < end && !split; ++i) {
        const NavLocation &mid = path.steps[i];
        const BSNavmeshTriangle *face = mid.face();
        split =
            FUN_1424c49e0(mid.position, a.position, b.position) >= tolerance ||
            (face && height > face->height);
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        FUN_142558de0(out, FUN_142488f30(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace f4m_142558ae0

// @f4 0x142558de0
namespace f4m_142558de0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern "C" int FUN_141b10d80(void*, void*, int, int);
extern "C" void* FUN_142488de0(void*, void*);
extern "C" void* FUN_1424891c0(void*);
extern "C" void* FUN_1424cace0(void*, void*, void*);

int FUN_142558de0(Object* apArg1, void* apArg2, Object2* apArg3, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = FUN_141b10d80(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    void* value8 = apArg3;
    if (result != -1)
    {
        float value3 = apArg3->m4;
        tmp3.m0 = apArg3->m0;
        float value4 = apArg3->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = FUN_142488de0(tmp2, apArg2);
        void* entry = (uint8_t*)apArg1->m8 + (uint64_t)result * 72;
        if (entry != 0)
        {
            FUN_1424cace0(entry, result2, &tmp3);
        }
        FUN_1424891c0(result2);
        value8 = result2;
    }
    FUN_1424891c0(apArg2);
    return result;
}
}   // namespace f4m_142558de0
