// src/f4staging/f4blk_141840000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141847320
namespace f4m_141847320 {
struct hkVector4f
{
    __m128 m_quad;
};

namespace hkcdSimdTree
{
    struct Node;
}

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromAabbs16
{
    __m128 m_data[7];
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        GetClusterAabb(const GetLeafAabb& getLeaf, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeaf), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterMask((1 << log2ClusterSize) - 1) {}

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        int m_log2ClusterSize;
        int m_clusterMask;
    };

    virtual void Slot0();
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const = 0;

protected:
    template<class Getter>
    static void _refitBranch(const Getter& getter, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes);
};

template<class GetLeafAabb>
class RefitT : public IRefit
{
public:
    // src: PC_PDB_2019 0x141847320
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const;

    GetLeafAabb m_getLeafAabb;
};

template<class GetLeafAabb>
void RefitT<GetLeafAabb>::refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const
{
    if (log2ClusterSize)
    {
        GetClusterAabb<GetLeafAabb> getter(m_getLeafAabb, points, log2ClusterSize);
        _refitBranch(getter, nodes, firstNode, numNodes);
    }
    else
    {
        _refitBranch(m_getLeafAabb, nodes, firstNode, numNodes);
    }
}

template class RefitT<GetLeafAabbFromAabbs16>;

}}
}   // namespace f4m_141847320

// @f4 0x1418473d0
namespace f4m_1418473d0 {
struct Owner_1418473d0
{
    uint32_t unk00;
    void* unk08;
};

struct Range_1418473d0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_14183e850(Range_1418473d0* range, void* arg, uint32_t count, uint32_t extra);
void FUN_141840490(void** slot, void* arg, uint32_t count, uint32_t extra);

void FUN_1418473d0(Owner_1418473d0* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_1418473d0 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        FUN_14183e850(&range, arg2, extra, extra2);
    }
    else
    {
        FUN_141840490(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_1418473d0

// @f4 0x141847430
namespace f4m_141847430 {
struct Owner_141847430
{
    uint32_t unk00;
    void* unk08;
};

struct Range_141847430
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_14183ef50(Range_141847430* range, void* arg, uint32_t count, uint32_t extra);
void FUN_1418409f0(void** slot, void* arg, uint32_t count, uint32_t extra);

void FUN_141847430(Owner_141847430* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_141847430 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        FUN_14183ef50(&range, arg2, extra, extra2);
    }
    else
    {
        FUN_1418409f0(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_141847430

// @f4 0x141847490
namespace f4m_141847490 {
struct Owner_141847490
{
    uint32_t unk00;
    void* unk08;
};

struct Range_141847490
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_14183f720(Range_141847490* range, void* arg, uint32_t count, uint32_t extra);
void FUN_141840ff0(void** slot, void* arg, uint32_t count, uint32_t extra);

void FUN_141847490(Owner_141847490* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_141847490 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        FUN_14183f720(&range, arg2, extra, extra2);
    }
    else
    {
        FUN_141840ff0(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_141847490
