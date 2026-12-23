// src/f4staging/f4blk_141650000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14165d860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165d860 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char DAT_142dbfe40[];
extern const char DAT_142dbfea0[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    __forceinline void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(hkMonitorStream*& stream) : m_stream(stream) {}
    __forceinline ~hkTimeBlock() { m_stream->addTimer("Et"); }

    hkMonitorStream*& m_stream;
};

// Q14: the Prepare block keeps its own copy of the stream pointer (taken by const reference)
class hkTimeBlockCopy
{
public:
    __forceinline hkTimeBlockCopy(hkMonitorStream* const& stream) : m_stream(stream) {}
    __forceinline ~hkTimeBlockCopy() { m_stream->addTimer("Et"); }

    hkMonitorStream* m_stream;
};

template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
};

class hkcdSimdTree
{
public:
    struct Node
    {
        hkVector4 m_lx;
        hkVector4 m_hx;
        hkVector4 m_ly;
        hkVector4 m_hy;
        hkVector4 m_lz;
        hkVector4 m_hz;
        hkUint32 m_data[4];
    };

    struct BuildContext
    {
        hkUint64 m_unk00;
        hkUint64 m_unk08;
        hkUint64 m_unk10;
        hkUint32 m_unk18;
        hkBool m_fitOnly;
        hkArray<hkVector4> m_points;
    };

    void clear();
    void buildFromAabbs(BuildContext& context, const hkAabb* aabbs);

    hkUint64 m_unk00;
    hkArray<Node> m_nodes;
};

namespace hkcdTriangleUtil
{
    hkBool32 __cdecl isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

struct hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext
{
    hkcdSimdTree m_tree;
    hkSignal1<hkUint8> m_treeChangedSignal;
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
    hkUint64 m_unk10;
    hkUint64 m_unk18;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext* m_buildContext;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int index, hkVector4* verticesOut) const = 0;
};

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    enum RebuildFlagsEnum
    {
        REBUILD_TREE_INCREMENTAL = 1,
        REBUILD_KEEP_POINTS = 2,
    };

    hkResult rebuild(hkFlags<RebuildFlagsEnum, hkUint32> flags, hkReal degenerateTriangleTolerance);

    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 0x14165d860
hkResult hknpExternMeshShape::rebuild(hkFlags<RebuildFlagsEnum, hkUint32> flags, hkReal degenerateTriangleTolerance)
{
    // Q14: restrict-qualified timer stream pointers, as the library's timer macro declares them
    hkMonitorStream* __restrict _timerStreamPtr76 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr76->addTimer("TthknpExternMeshShape::rebuild");
    hkTimeBlock timer76(_timerStreamPtr76);

    hknpExternMeshShapeData* data = const_cast<hknpExternMeshShapeData*>(m_boundingVolumeData);
    hknpExternMeshShapeBuildContext& buildContext = *data->m_buildContext;
    buildContext.m_fitOnly = flags.anyIsSet(REBUILD_KEEP_POINTS) != 0;

    const int numTriangles = m_geometry->getNumTriangles();
    const int shapeKeyMask = (1 << m_numShapeKeyBits) - 1;
    const int maxTriangleIndex = numTriangles - 1;
    if (!(maxTriangleIndex <= shapeKeyMask))
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dbfe40;
        if (hkError::messageError(0xcccbf76d, assertBuf, DAT_142dbfea0, 94))
        {
            __debugbreak();
        }
    }

    if (numTriangles != buildContext.m_points.getSize())
    {
        buildContext.m_points.setSize(numTriangles);
        for (int i = 0; i < numTriangles; i++)
        {
            buildContext.m_points[i].setInt24W(i);
        }
        buildContext.m_fitOnly = false;
    }

    hkArray<hkAabb, hkContainerTempAllocator> tempAabbs(numTriangles);

    {
        hkMonitorStream* __restrict _timerStreamPtr110 = hkMonitorStream::getInstancePtr();
        _timerStreamPtr110->addTimer("TtGather AABBs");
        hkTimeBlock timer110(_timerStreamPtr110);

        const bool checkAndInvalidateDegeneratedTriangles = degenerateTriangleTolerance > 0.0f;
        const hkSimdReal tolerance = hkSimdReal::fromFloat(degenerateTriangleTolerance);
        const hkSimdReal invalidTriangleMargin = hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_2>();

        for (int triangleIndex = 0; triangleIndex < numTriangles; triangleIndex++)
        {
            hkVector4 vertices[3];
            m_geometry->getTriangleVertices(triangleIndex, vertices);

            // Q14: restrict-qualified AABB pointer: the max corner is stored before the min corner
            hkAabb* __restrict aabb = &tempAabbs[triangleIndex];
            aabb->setFromTriangle(vertices[0], vertices[1], vertices[2]);

            if (vertices[0].equal(vertices[1]).allAreSet<hkVector4ComparisonMask::MASK_XYZ>() ||
                (checkAndInvalidateDegeneratedTriangles &&
                 hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance)))
            {
                hkVector4 centroid;
                centroid.setInterpolate(aabb->m_min, aabb->m_max, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
                aabb->m_min.setAdd(centroid, invalidTriangleMargin);
                aabb->m_max.setSub(centroid, invalidTriangleMargin);
            }
        }
    }

    if (!buildContext.m_fitOnly)
    {
        hkMonitorStream* __restrict _timerStreamPtr132 = hkMonitorStream::getInstancePtr();
        // Q14: the command pointer is read before the space check in this block
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr132->getEnd());
        if (_timerStreamPtr132->memoryAvailable())
        {
            h->m_commandAndMonitor = "TtPrepare";
            h->setTime();
            _timerStreamPtr132->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeBlockCopy timer132(_timerStreamPtr132);

        // Q14: restrict-qualified point pointer lets the half constant and the stream limit stay in registers
        hkVector4* __restrict points = buildContext.m_points.begin();
        for (int i = 0; i < numTriangles; i++)
        {
            hkVector4 centroid;
            tempAabbs[points[i].getInt24W()].getCenter(centroid);
            points[i].setXYZ(centroid);
        }
    }

    {
        hkMonitorStream* __restrict _timerStreamPtr144 = hkMonitorStream::getInstancePtr();
        _timerStreamPtr144->addTimer("TtRebuild");
        hkTimeBlock timer144(_timerStreamPtr144);

        if (flags.anyIsSet(REBUILD_TREE_INCREMENTAL))
        {
            if (buildContext.m_fitOnly)
            {
                buildContext.m_tree.m_nodes.clear();
                buildContext.m_tree.m_nodes.append(data->m_simdTree.m_nodes);
            }
            buildContext.m_tree.buildFromAabbs(buildContext, tempAabbs.begin());
        }
        else
        {
            buildContext.m_tree.clear();
            data->m_simdTree.buildFromAabbs(buildContext, tempAabbs.begin());
            buildContext.m_treeChangedSignal.fire(3);
        }
    }

    return HK_SUCCESS;
}
}   // namespace f4m_14165d860
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
