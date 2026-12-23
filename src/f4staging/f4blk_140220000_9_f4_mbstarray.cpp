// src/f4staging/f4blk_140220000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESObjectREFR.h"

// @f4 0x140229980
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140229980 {
#define BSTARRAY_SPECIAL_MEMBERS


namespace PowerUtils {
// Private layout of the power grid: only the node list at 0x50 is known.  src: reasoned name
class NodeIDArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t* Begin() { return static_cast<uint32_t*>(data); }
};

class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* node);

    uint64_t field00, field08, field10, field18, field20, field28, field30, field38, field40, field48;
    NodeIDArray nodeIDs;   // 0x50
};
}

namespace BSContainer {
enum ForEachResult : int { Stop, Continue };
}

struct GridLambda {
    PowerUtils::PowerGrid* grid;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* key) const
    {
        if (!key || !grid->ContainsNode(key))
            return BSContainer::Continue;

        uint32_t id = key->iFormID;
        PowerUtils::NodeIDArray& ids = grid->nodeIDs;
        uint32_t at = 0xFFFFFFFF;
        for (uint32_t j = 0; j < ids.size && at == 0xFFFFFFFF; ++j) {
            if (ids.Begin()[j] == id)
                at = j;
        }
        if (at == 0xFFFFFFFF) {
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ids);
                slot = ids.AddUninitialized(functor, ids.capacity, sizeof(uint32_t));
            }
            if (slot != 0xFFFFFFFF)
                new (&ids.Begin()[slot]) uint32_t(id);
        }
        return BSContainer::Continue;
    }
};

struct ConstShimFunctor {
    GridLambda* lambda;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* key) const
    {
        return (*lambda)(key);
    }
};

struct ScrapNode {
    TESObjectREFR* keys[6];
    ScrapNode* children[7];   // 0x30
    uint32_t count;           // 0x68
};

// Use a shared traversal result so each child and key can stop the walk.
// src: PC_PDB_2019 0x140229980
template<class Visitor>
BSContainer::ForEachResult IterateNode(const ScrapNode* apNode, const Visitor& arFunctor)
{
    BSContainer::ForEachResult state = BSContainer::Continue;
    uint32_t remaining = apNode->count;
    switch (remaining) {
    case 0:
        return state;
    default: {
        ScrapNode* const* child = apNode->children;
        TESObjectREFR* const* keyCursor = apNode->keys;
        do {
            if (*child) {
                state = IterateNode(*child, arFunctor);
                if (state != BSContainer::Continue)
                    return state;
            }
            state = arFunctor(*keyCursor);
            if (state != BSContainer::Continue)
                return state;
            ++child;
            ++keyCursor;
        } while (--remaining);
        if (*child)
            state = IterateNode(*child, arFunctor);
    }
    }
    return state;
}

template BSContainer::ForEachResult IterateNode<ConstShimFunctor>(const ScrapNode*, const ConstShimFunctor&);
}   // namespace f4m_140229980
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
