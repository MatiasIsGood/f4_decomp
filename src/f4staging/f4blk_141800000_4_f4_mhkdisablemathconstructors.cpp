// src/f4staging/f4blk_141800000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141804d10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141804d10 {
// src: PC_PDB_2019 0x141804d10
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/PseudoRandom/hkPseudoRandomGenerator.h
class hkPseudoRandomGenerator
{
public:
    hkPseudoRandomGenerator(unsigned int s)
    {
        m_seed = hkUint32(s);
        m_current = m_seed;
    }
    hkUint32 m_seed;
    hkUint32 m_current;
};

struct hkGeometry;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (IFunction, ConstFunction)
struct hkGeometryProcessing
{
    template <typename IN_TYPE, typename OUT_TYPE>
    struct IFunction
    {
        typedef IN_TYPE typeIn;
        typedef OUT_TYPE typeOut;
        virtual ~IFunction() {}
        virtual typeOut evaluate(const typeIn&) const = 0;
    };

    template <typename FUNCTION_TYPE>
    struct ConstFunction : public FUNCTION_TYPE
    {
        ConstFunction(const typename FUNCTION_TYPE::typeOut& value) : m_value(value) {}
        typename FUNCTION_TYPE::typeOut evaluate(const typename FUNCTION_TYPE::typeIn&) const { return m_value; }
        typename FUNCTION_TYPE::typeOut m_value;
    };

    static bool generateUniformDistribution(const hkGeometry& geometry, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, int maxIterations, int seed, const IFunction<hkVector4f, float>* densityFunction);
};

// Partial mesh layout from the controller and its mesh calls.
class hkgpMesh : public hkReferencedObject
{
public:
    hkgpMesh();
    virtual ~hkgpMesh();
    void appendFromGeometry(const hkGeometry& geometry, const hkTransformf& transform, int materialIndex, bool weldVertices, bool transformVertices);
    void assignVertexNormals();
    void rebuildTrianglesTree(float margin);
    hkUint8 unknown010[0x30];
    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<void*, hkContainerHeapAllocator> m_planeRoots;
    void* m_convexHull;
    char m_hasErrors;
    bool m_hasPerVertexNormals;
    hkUint8 unknown08A[2];
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicTree.h

// Q14: The SDK inlines the tree insert, remove, update and local array operations.

namespace hkcdDynamicTree
{
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4f m_center;
            hkVector4f m_extent;
        };
        void metricInitialize(const hkAabb& aabb, MetricData& data) const
        {
            aabb.getCenter2(data.m_center);
            aabb.getExtents(data.m_extent);
        }

        template <typename CODEC>
        int metricSelect(const hkAabb& aabb, const CODEC* nodeA, const CODEC* nodeB) const
        {
            MetricData data;
            metricInitialize(aabb, data);
            hkAabb aabbA, aabbB;
            nodeA->getAabb(aabbA);
            nodeB->getAabb(aabbB);
            hkVector4f cA, cB, eA, eB;
            aabbA.getExtents(eA);
            aabbB.getExtents(eB);
            aabbA.getCenter2(cA);
            aabbB.getCenter2(cB);
            cA.sub(data.m_center);
            cB.sub(data.m_center);
            eA.add(data.m_extent);
            eB.add(data.m_extent);
            // Q14: Both costs multiply squared separation by the sum of extents.
            // Keep the second product broadcast until the scalar comparison.
            const hkSimdFloat32 costA = eA.horizontalAdd<3>() * cA.lengthSquared<3>();
            hkVector4f costB;
            costB.setAll(cB.lengthSquared<3>());
            costB.mul(eB.horizontalAdd<3>());
            return (_mm_ucomigt_ss(costA.m_real, costB.m_quad)) ? 1 : 0;
        }
    };

    template <typename HandleType>
    struct CodecRaw
    {
        typedef HandleType Handle;
        static const HandleType INVALID_NODE_HANDLE = 0;
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        hkBool32 isInternal() const { return static_cast<hkBool32>(m_children[0]); }
        HandleType getParent() const { return m_parent; }
        void setParent(const HandleType& p) { m_parent = p; }
        HandleType getChild(int i) const { return m_children[i]; }
        void setChild(int i, const HandleType& c) { m_children[i] = c; }
        HandleType getData() const { return m_children[1]; }
        void setData(HandleType d) { m_children[0] = 0; m_children[1] = d; }
        void getAabb(hkAabb& out) const { out = m_aabb; }
        void setAabb(const hkAabb& in) { m_aabb = in; }
        void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
        hkAabb m_aabb;
        HandleType m_parent;
        HandleType m_children[2];
    };

    struct CodecRawUlong : CodecRaw<hkUlong>
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };

    template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
    struct DynamicStorage : METRIC
    {
        typedef CODEC Codec;
        typedef typename CODEC::Handle Handle;
        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
        Handle m_firstFree;
        void releaseAll()
        {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
        DynamicStorage() { releaseAll(); }
        ~DynamicStorage() {}
        hkResult reserveNodes(int numNodes);
        void releaseNode(Handle idx)
        {
            *reinterpret_cast<Handle*>(&m_nodes[static_cast<int>(idx)]) = m_firstFree;
            m_firstFree = idx;
        }
        Handle getNextFreeNode(Handle node) const
        {
            return *reinterpret_cast<const Handle*>(&m_nodes[static_cast<int>(node)]);
        }
        Handle allocateNode()
        {
            if (m_firstFree == 0)
            {
                reserveNodes(1);
            }
            const Handle index = m_firstFree;
            m_firstFree = getNextFreeNode(m_firstFree);
            return index;
        }
    };

    template <typename CODEC>
    struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
    {
    };

    struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
    template <typename STORAGE>
    struct Tree : STORAGE
    {
        typedef typename STORAGE::Codec Codec;
        typedef typename STORAGE::Handle Handle;
        Tree() { m_root = 0; m_numLeaves = 0; m_path = 0; }
        hkUint32 m_numLeaves;
        hkUint32 m_path;
        Handle m_root;

        Codec* getNode(const Handle& i)
        {
            Codec* const nodes = &this->m_nodes[0];
            const hkLong offset = sizeof(Codec) * i;
            return hkAddByteOffset(nodes, offset);
        }
        const Codec* getNode(const Handle& i) const
        {
            const Codec* const nodes = &this->m_nodes[0];
            const hkLong offset = sizeof(Codec) * i;
            return hkAddByteOffsetConst(nodes, offset);
        }
        Handle getIndex(const Codec* n) const { return static_cast<Handle>(n - this->m_nodes.begin()); }
        uint32_t internalIndex(const Handle& parentIdx, const Handle& childIdx) const
        {
            return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
        }
        void replaceChild(const Handle& parentIdx, const Handle& oldChild, const Handle& newChild)
        {
            getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
        }
        Handle getRoot() const { return m_root; }
        hkBool32 updateAabbFromChildrenAndCheckContainment(Handle node, const hkAabb& childAabb)
        {
            Codec* n = getNode(node);
            hkAabb a, b;
            getNode(n->getChild(0))->getAabb(a);
            getNode(n->getChild(1))->getAabb(b);
            hkAabb merged;
            merged.setUnion(a, b);
            n->setAabb(merged);
            return merged.contains(childAabb);
        }

        __forceinline void internalRemove(Handle leaf)
        {
            const Codec* leafNode = getNode(leaf);
            hkAabb leafAabb;
            leafNode->getAabb(leafAabb);
            if (leaf != m_root)
            {
                Codec* parent = getNode(leafNode->getParent());
                Codec* sibling = getNode(parent->getChild(1 - internalIndex(leafNode->getParent(), leaf)));
                if (parent->getParent() != 0)
                {
                    sibling->setParent(parent->getParent());
                    replaceChild(parent->getParent(), leafNode->getParent(), getIndex(sibling));
                    this->releaseNode(leafNode->getParent());
                    Codec* node = getNode(sibling->getParent());
                    do
                    {
                        const Handle next = node->getParent();
                        if (updateAabbFromChildrenAndCheckContainment(getIndex(node), leafAabb))
                        {
                            return;
                        }
                        node = next ? getNode(next) : 0;
                    } while (node);
                }
                else
                {
                    this->releaseNode(m_root);
                    m_root = getIndex(sibling);
                    sibling->setParent(0);
                }
            }
            else
            {
                m_root = 0;
            }
        }

        // Insert the leaf below the least costly sibling.
        __forceinline void internalInsert(Handle leafIndex)
        {
            hkAabb leafAabb;
            getNode(leafIndex)->getAabb(leafAabb);
            // Q14: Preserve the current root across node allocation.
            const Handle root = m_root;
            if (root != 0)
            {
                Codec* newParent = getNode(this->allocateNode());
                Codec* node = getNode(root);
                while (node->isInternal())
                {
                    Codec* children[2] = { getNode(node->getChild(0)), getNode(node->getChild(1)) };
                    node->include(leafAabb);
                    node = children[this->metricSelect(leafAabb, children[0], children[1])];
                }
                const Handle newParentIndex = getIndex(newParent);
                const Handle oldParent = node->getParent();
                if (oldParent)
                {
                    replaceChild(oldParent, getIndex(node), newParentIndex);
                }
                else
                {
                    m_root = newParentIndex;
                }
                newParent->setParent(node->getParent());
                newParent->setChild(0, getIndex(node));
                newParent->setChild(1, leafIndex);
                node->setParent(newParentIndex);
                getNode(leafIndex)->setParent(newParentIndex);
                hkAabb aabb;
                node->getAabb(aabb);
                hkAabb merged;
                merged.setUnion(aabb, leafAabb);
                newParent->setAabb(merged);
            }
            else
            {
                m_root = leafIndex;
                getNode(leafIndex)->setParent(0);
            }
        }

        template <typename DataType>
        __forceinline Handle insert(const hkAabb& aabbToInsert, DataType data)
        {
            const Handle leafIndex = this->allocateNode();
            // Q14: Address the newly allocated leaf in the current node buffer.
            Codec* leaf = &this->m_nodes[0] + leafIndex;
            leaf->setData(data);
            leaf->setAabb(aabbToInsert);
            internalInsert(leafIndex);
            ++m_numLeaves;
            return leafIndex;
        }

        __forceinline void update(Handle leaf, const hkAabb& aabb)
        {
            internalRemove(leaf);
            getNode(leaf)->setAabb(aabb);
            internalInsert(leaf);
        }

        hkResult rebuildBranchSAH(hkUlong handle, hkBool forceRebuild, int numLevels, int numSamples);
        void compactIndices();
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<ElementType>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<ElementType, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<ElementType>(m_localMemory, m_initialCapacity);
    }
    ElementType* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/TreeQueries/hkcdTreeQueries.h
struct hkcdTreeQueriesStacks
{
    template <int StackSize, typename Element>
    struct Dynamic
    {
        Dynamic() : m_stack(StackSize) {}
        ~Dynamic() {}
        hkLocalArray<Element> m_stack;
    };
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY& m_query;
        BaseWrapper(QUERY& q) : m_query(q) {}
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : BaseWrapper<QUERY>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        unsigned int m_selectResult;
        ClosestFromPointWrapper(QUERY& q) : BaseWrapper<QUERY>(q) {}
    };

    template <typename TREE, typename STACK, typename QUERY>
    static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

struct hkGeometryProcessingInternals : hkGeometryProcessing
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
    };

    static bool generateRandomDistribution(const hkgpMesh& mesh, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, hkPseudoRandomGenerator& rndGen);
};

// Storage, initialization flag, and cleanup callback for the default density.
extern unsigned int DAT_145b070e0;
extern unsigned char DAT_145b070d0[sizeof(hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float> >)];
extern void FUN_142bfcac0();

// src: PC_PDB_2019 0x141804d10
bool hkGeometryProcessing::generateUniformDistribution(const hkGeometry& geometry, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, int maxIterations, int seed, const IFunction<hkVector4f, float>* densityFunction)
{
    // Initialize the shared unit-density fallback on first use.
    const unsigned int guard = DAT_145b070e0;
    if ((guard & 1) == 0)
    {
        DAT_145b070e0 = guard | 1;
        new (DAT_145b070d0) ConstFunction<IFunction<hkVector4f, float> >(1.0f);
        atexit(FUN_142bfcac0);
    }

    hkPseudoRandomGenerator rndGen(seed);
    const IFunction<hkVector4f, float>* function = densityFunction
        ? densityFunction
        : reinterpret_cast<const IFunction<hkVector4f, float>*>(DAT_145b070d0);

    hkgpMesh mesh;
    mesh.appendFromGeometry(geometry, hkTransformf::getIdentity(), -1, false, true);
    mesh.assignVertexNormals();
    mesh.rebuildTrianglesTree(0.0f);

    // Q14: Only relax the newly generated suffix of the array.
    const int initialPointCount = points.getSize();
    if (!hkGeometryProcessingInternals::generateRandomDistribution(mesh, numPoints, points, rndGen))
    {
        return false;
    }

    if (maxIterations > 0)
    {
        hkVector4f* newPoints = points.begin() + initialPointCount;
        // Q14: Keep the SDK array ownership and expose its contiguous handle buffer.
        struct LeafArray : hkArray<hkUlong, hkContainerHeapAllocator>
        {
            using hkArray<hkUlong, hkContainerHeapAllocator>::m_data;
        };
        LeafArray leaves;
        hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> tree;
        leaves.setSize(numPoints);

        // Each leaf points to the weighted centroid it accumulates.
        for (int i = 0; i < numPoints; ++i)
        {
            hkAabb aabb;
            aabb.m_min.setSub(newPoints[i], hkVector4f::getZero());
            aabb.m_max.setAdd(newPoints[i], hkVector4f::getZero());
            aabb.m_min.setXYZ_0(aabb.m_min);
            aabb.m_max.setXYZ_0(aabb.m_max);
            leaves[i] = tree.insert(aabb, reinterpret_cast<hkUlong>(newPoints + i));

            const hkFloat32 densityValue = function->evaluate(newPoints[i]);
            hkSimdFloat32 density;
            density.load<1>(&densityValue);
            newPoints[i].mul(density);
            newPoints[i].setW(density);
        }

        {
            // Q14: Keep the rebuild result local to the compaction step.
            hkResult rebuildResult = tree.rebuildBranchSAH(tree.getRoot(), true, 32, 16);
            if (rebuildResult == HK_SUCCESS)
            {
                tree.compactIndices();
            }
        }

        typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
        typedef hkGeometryProcessingInternals::NearestFeaturePolicy FeaturePolicy;
        hkArray<hkVector4f, hkContainerHeapAllocator> probes;
        const int numProbes = hkMath::clamp(2 * numPoints, 256, 8192);
        probes.reserveExactly(numProbes);

        for (int iteration = 0; iteration < maxIterations; ++iteration)
        {
            probes.clear();
            if (hkGeometryProcessingInternals::generateRandomDistribution(mesh, numProbes, probes, rndGen))
            {
                // Each probe contributes to its closest existing centroid.
                for (int i = 0; i < probes.getSize(); ++i)
                {
                    FeaturePolicy policy;
                    TreeQueries::ClosestFromPointWrapper<FeaturePolicy> query(policy);
                    policy.m_leaf = 0;
                    {
                        // Q14: The heap probe and the stack query are disjoint for this copy.
                        const hkVector4f* __restrict point = &probes[i];
                        query.m_point = *point;
                    }
                    query.m_distanceSquared = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                    query.m_selectResult = 0;
                    {
                        hkcdTreeQueriesStacks::Dynamic<64, hkUlong> stack;
                        TreeQueries::unary(tree, stack, query);
                    }

                    if (policy.m_leaf)
                    {
                        hkVector4f* target = reinterpret_cast<hkVector4f*>(policy.m_leaf->getData());
                        const hkFloat32 densityValue = function->evaluate(probes[i]);
                        hkSimdFloat32 density;
                        density.load<1>(&densityValue);
                        probes[i].mul(density);
                        probes[i].setW(density);
                        target->add(probes[i]);
                    }
                }

                // Normalize centroids before refreshing leaf bounds and weights.
                for (int i = 0; i < numPoints; ++i)
                {
                    hkSimdFloat32 invW;
                    invW.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(newPoints[i].getW());
                    newPoints[i].mul(invW);

                    const hkUlong* slots = leaves.m_data;
                    hkAabb aabb;
                    aabb.m_min.setSub(newPoints[i], hkVector4f::getZero());
                    aabb.m_max.setAdd(newPoints[i], hkVector4f::getZero());
                    aabb.m_min.setXYZ_0(aabb.m_min);
                    aabb.m_max.setXYZ_0(aabb.m_max);
                    tree.update(slots[i], aabb);

                    const hkFloat32 densityValue = function->evaluate(newPoints[i]);
                    hkSimdFloat32 density;
                    density.load<1>(&densityValue);
                    newPoints[i].mul(density);
                    newPoints[i].setW(density);
                }
            }
            else
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141804d10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
