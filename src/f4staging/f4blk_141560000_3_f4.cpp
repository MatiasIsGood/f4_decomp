// src/f4staging/f4blk_141560000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141563da0
namespace f4m_141563da0 {
struct hknpStaticCompoundShapeTree {};
class hknpStaticCompoundShapeInternals {};
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

struct Param0 {
    void* m_0;
    void* m_8;
};

struct Param1 {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct TreeHolder {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct CompoundShape {
    char pad0[0xc0];
    TreeHolder* m_treeHolder;
};

struct Param4 {
    char pad0[0x28];
    void* m_28;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<hkUint32> > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void FUN_141563da0(
    Param0* a,
    const Param1* b,
    void* c,
    CompoundShape* shape,
    Param4* p4,
    void* p5,
    void* p6,
    hkAabb* nearMiss)
{
    QueryType query;
    query.m_shape = shape;
    query.m_p4_28 = p4->m_28;
    query.m_aabb = b->m_aabb;
    query.m_a = a;
    query.m_b = (void*)b;
    query.m_c = c;
    query.m_p5 = p5;
    query.m_p4 = p4;
    query.m_a_8 = a->m_8;
    query.m_p6 = p6;

    if (nearMiss) {
        QueriesType::aabbOverlapsNearMiss(shape->m_treeHolder->m_tree, query.m_aabb, query, *nearMiss);
    } else {
        const hknpStaticCompoundShapeTree& tree = shape->m_treeHolder->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = query.m_aabb;
        wrapper.m_query = &query;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace f4m_141563da0

// @f4 0x141563f80
namespace f4m_141563f80 {
struct hknpStaticCompoundShapeTree {};
class hknpStaticCompoundShapeInternals {};
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

struct Param0 {
    void* m_0;
    void* m_8;
};

struct Param1 {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct TreeHolder {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct CompoundShape {
    char pad0[0xc0];
    TreeHolder* m_treeHolder;
};

struct Param4 {
    char pad0[0x28];
    void* m_28;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hknpCollisionQueryCollector > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void FUN_141563f80(
    Param0* a,
    const Param1* b,
    void* c,
    CompoundShape* shape,
    Param4* p4,
    void* p5,
    void* p6,
    hkAabb* nearMiss)
{
    QueryType query;
    query.m_shape = shape;
    query.m_p4_28 = p4->m_28;
    query.m_aabb = b->m_aabb;
    query.m_a = a;
    query.m_b = (void*)b;
    query.m_c = c;
    query.m_p5 = p5;
    query.m_p4 = p4;
    query.m_a_8 = a->m_8;
    query.m_p6 = p6;

    if (nearMiss) {
        QueriesType::aabbOverlapsNearMiss(shape->m_treeHolder->m_tree, query.m_aabb, query, *nearMiss);
    } else {
        const hknpStaticCompoundShapeTree& tree = shape->m_treeHolder->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = query.m_aabb;
        wrapper.m_query = &query;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace f4m_141563f80
