// src/f4staging/f4blk_141780000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14178b200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178b200 {
// hknpHybridBroadPhase::optimize
// src: PC_PDB_2019 0x14178b200
// Written after the Havok 2014.1.0 SDK headers (the container, allocator and Aabb16 headers named at the
// stand-ins below); the broad-phase classes are private stand-ins from the PDB layouts.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hkAabb;
class hknpBody;
class hknpHybridBroadPhaseTaskContext;
class hknpBroadPhaseConfig;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpWorld;
class hknpSimulationContext;
struct hknpSimulationThreadContext;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
// src: PDB 1.10.155 (class and nested discriminant)
struct hkTaskGraph
{
    struct TaskIdDiscriminant
    {
    };
};
// src: PDB 1.10.155 (template and nested Writer)
template <typename T0>
class hkBlockStream
{
public:
    class Writer;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (its data members) and
// hkAabb16.inl (getKey); a private stand-in until include/ carries the member bodies
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    __forceinline void getKey(hkUint32& key) const
    {
        key = static_cast<hkUint32>(m_key1 << 16) | m_key;
    }
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpBodyIdBaseDiscriminant
{
};

// src: PDB 1.10.155 (class, base and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId()
    {
    }
    hknpBodyId(int i) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(i)
    {
    }
};

// src: PDB 1.10.155 (class and size)
class hkBitField
{
    unsigned char unknown000[0x18];
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h; a private stand-in until include/ has it
template <typename T0>
class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T0>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T0, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T0, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T0>(m_localMemory, m_initialCapacity);
    }

    T0* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (template arguments, nested types, members, methods, parameter names and size)
template <typename TreeKey, typename TreeLeafIndex, typename TreeAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        hkAabb16 m_volume;
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };
        NodeLeafType m_leafData;
        int m_totalNumberOfLeafs;
    };

    class NodeManager
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        Node* getNode(unsigned int idx)
        {
            return &m_nodes[idx];
        }
        const Node* getNode(unsigned int idx) const
        {
            return &m_nodes[idx];
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        unsigned char unknown008[8];
        hkAabb16 m_aabbs[31];
    };

    static void collectLeaves(unsigned int rootIdx, const hknpHybridAabbTree* tree, hkArray<unsigned int, hkContainerHeapAllocator>& leafIdxOut);

    Node* getNode(unsigned int nodeIdx) const
    {
        return const_cast<Node*>(m_nodeManager.getNode(nodeIdx));
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    unsigned char unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    unsigned char unknown054[4];
};

// src: PDB 1.10.155 (class and static method parameter names)
class hknpHybridBroadPhaseUtils
{
public:
    static void build(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBody* bodies, hknpBodyId* ids, int numObjects);
};

// src: PDB 1.10.155 (class, base, virtual slots, parameter names and size)
class hknpBroadPhase
{
public:
    enum UpdateMode;
    struct AabbQuery;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut) = 0;
    virtual void getExtents(hkAabb16& extents) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const = 0;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots, static members, members, parameter names and size)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);
    virtual void update(hknpBody* bodies, UpdateMode mode);
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut);
    virtual void getExtents(hkAabb16& extents) const;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    static const unsigned int s_treeLeafIdxMask;
    static const unsigned int s_treeIdxMask;
    static const int s_treeIdxShift;
    static const int s_maxNumTrees;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    unsigned char unknown064[4];
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

namespace
{
// src: PDB 1.10.155 (class, base and size)
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase
{
public:
    // @f4-second-body 0x14179c6f0
    void fullRebuild(hknpBody* bodies, unsigned char layerIndex)
    {
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layerIndex];
        hkLocalArray<unsigned int> leafIndices(tree->m_numLeaves);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectLeaves(tree->m_rootNodeIdx, tree, leafIndices);
        hkLocalArray<hknpBodyId> bodyIndices(tree->m_numObjPerLeaf * leafIndices.getSize());
        for (int i = 0; i < leafIndices.getSize(); ++i)
        {
            unsigned int iLeaf = tree->getNode(leafIndices[i])->m_leafData.m_leafArrayIdx;
            for (int ib = 0; ib < tree->m_leafDatas[iLeaf].m_numAabbs; ++ib)
            {
                unsigned int bIdx;
                tree->m_leafDatas[iLeaf].m_aabbs[ib].getKey(bIdx);
                bodyIndices.pushBackUnchecked(hknpBodyId(bIdx));
            }
        }
        hknpHybridBroadPhaseUtils::build(tree, bodies, bodyIndices.begin(), bodyIndices.getSize());
    }
};
}

// src: PC_PDB_2019 0x14178b200
void hknpHybridBroadPhase::optimize(hknpBody* bodies)
{
    for (unsigned char layer = 0; layer < m_numLayers; ++layer)
    {
        if (!m_isTreeVolatile[layer])
        {
            static_cast<hknpHybridBroadPhaseInternals*>(this)->fullRebuild(bodies, layer);
        }
    }
}
}   // namespace f4m_14178b200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178b900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178b900 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14178b900 via hklayout; Havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h:25; adapted from sibling 0x14178bcc0)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class LinkedRange;
}
namespace hkBlockStreamBase {
    class Range;
}
namespace hkBlockStreamBase {
    class Stream;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
struct hknpCollisionQueryType { enum Enum { X }; };
struct hknpCollisionFlags;
class hknpCommandGrid;
struct hknpContactSolverType;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpHybridBroadPhaseTaskContext;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifierManager;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpQueryFilterData;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSpaceSplitterData;
class hknpTriangleShape;
class hknpWorld;

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
// src: PC_PDB_2019 havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const;   // the target
    hkRefPtr<hknpBroadPhaseConfig const > m_broadPhaseConfig;   // 0x8
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int,hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkBitField m_dirtyBodies;   // 0x78
    unsigned int m_minDirtyBodiesBit;   // 0x90
    unsigned int m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpHybridBroadPhaseTaskContext
{
public:
    hknpSimulationContext* m_simulationContext;   // 0x0
    hknpHybridBroadPhase* m_broadPhase;   // 0x8
    hknpBody* m_bodies;   // 0x10
    const hkAabb16* m_previousAabbs;   // 0x18
    hknpBodyManager* m_bodyManager;   // 0x20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // 0x28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];   // 0x30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];   // 0x70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;   // 0xf0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;   // 0xf8
};
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
};
class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
};
namespace hkBlockStreamBase {
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
struct hknpContactSolverType
{
    enum Enum {};
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    hknpCommandGrid m_commandGrid;   // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;   // 0x2ea0
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;   // 0x2fa0
    unsigned char pad_2fa8[0x8];
};
// src: PC_PDB_2019 havok/source/physics/physics/dynamics/body/hknpbodyid.h:18
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpHBPUpdateDirtyBodiesTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpHBPUpdateTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treeIndex;   // 0x18
};
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
};
class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treePairIndex;   // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};
class hknpHBPFinishUpdateTask : public hkTask
{
public:
    hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
struct hknpMaterialIdBaseDiscriminant
{
};

template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
    const Node* getNode(unsigned int idx) const { return &m_nodeManager.m_nodes[(int)idx]; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};

// src: PC_PDB_2019 Havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.inl:274
static __forceinline void queryTreeAabb(const hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* tree, unsigned int rootIdx, const hkAabb16& aabb, hkArray<unsigned int,hkContainerHeapAllocator>& leaves)
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootIdx;
    for (;;)
    {
        const Tree::Node* node = tree->getNode(iIdx);
        if (!node->m_volume.disjoint(aabb))
        {
            iIdx = node->m_children[1];
            if (iIdx != 0x7fffffff)
            {
                unsigned int c0 = node->m_children[0];
                stack.pushBack(c0);
                continue;
            }
            leaves.pushBack(node->m_children[0]);
        }
        if (stack.isEmpty()) break;
        iIdx = stack.back();
        stack.popBack();
    }
}

void hknpHybridBroadPhase::queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_collisionFilter)
        {
            if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, i)) continue;
        }
        const Tree* tree = m_trees[i];
        {
            hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
            if (tree->m_rootNodeIdx != 0x7fffffff)
            {
                queryTreeAabb(tree, m_trees[i]->m_rootNodeIdx, query.m_aabb16, leaves);
            }
            for (int k = 0; k < leaves.getSize(); k++)
            {
                const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[k]];
                const __int64 n = leafData.m_numAabbs;
                for (__int64 j = 0; j < n; j++)
                {
                    const hkAabb16& aabb = leafData.m_aabbs[j];
                    if (!aabb.disjoint(query.m_aabb16))
                    {
                        unsigned int bodyId;
                        aabb.getKey(bodyId);
                        bool enabled = true;
                        if (query.m_collisionFilter)
                        {
                            enabled = query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId]);
                        }
                        if (enabled)
                        {
                            hits.pushBack(hknpBodyId(bodyId));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14178b900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
