// src/f4staging/f4blk_141560000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141564160
namespace f4m_141564160 {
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

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<hkUint32> > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void FUN_141564160(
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
}   // namespace f4m_141564160

// @f4 0x141564340
namespace f4m_141564340 {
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

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void FUN_141564340(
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
}   // namespace f4m_141564340

// @f4 0x141564860
namespace f4m_141564860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_1415656a0(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564990(void* object, void* argument)
{
    LocalArray array(64);
    FUN_1415656a0(object, &array, argument);
}
}   // namespace f4m_141564860

// @f4 0x141564990
namespace f4m_141564990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_1415661f0(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564990(void* object, void* argument)
{
    LocalArray array(64);
    FUN_1415661f0(object, &array, argument);
}
}   // namespace f4m_141564990

// @f4 0x141564ac0
namespace f4m_141564ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_141566c60(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564ac0(void* object, void* argument)
{
    LocalArray array(64);
    FUN_141566c60(object, &array, argument);
}
}   // namespace f4m_141564ac0

// @f4 0x141564bf0
namespace f4m_141564bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_141567550(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564bf0(void* object, void* argument)
{
    LocalArray array(64);
    FUN_141567550(object, &array, argument);
}
}   // namespace f4m_141564bf0

// @f4 0x141564d20
namespace f4m_141564d20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_141567ed0(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564d20(void* object, void* argument)
{
    LocalArray array(64);
    FUN_141567ed0(object, &array, argument);
}
}   // namespace f4m_141564d20

// @f4 0x141564e50
namespace f4m_141564e50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_141568730(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564e50(void* object, void* argument)
{
    LocalArray array(64);
    FUN_141568730(object, &array, argument);
}
}   // namespace f4m_141564e50

// @f4 0x141564f80
namespace f4m_141564f80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_141568ff0(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141564f80(void* object, void* argument)
{
    LocalArray array(64);
    FUN_141568ff0(object, &array, argument);
}
}   // namespace f4m_141564f80
