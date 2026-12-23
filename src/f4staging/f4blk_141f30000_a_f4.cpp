// src/f4staging/f4blk_141f30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f3a9c0
namespace f4m_141f3a9c0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long DAT_145b02960;
}

struct hkMemoryAllocator {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocatorObj : public hkMemoryAllocator {};
extern "C" hkContainerHeapAllocatorObj DAT_14382a4d0;

struct hkLifoAllocator {
    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    int m_pad0;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytes);

public:
    __forceinline void* fastBlockAlloc(int numBytes) {
        int aligned = (numBytes + 0x7f) & ~0x7f;
        char* next = m_cur + aligned;
        if (aligned <= m_slabSize && next <= m_end) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(aligned);
    }

    __forceinline void fastBlockFree(void* p, int numBytes) {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_cur && m_firstNonLifoEnd != p) {
            m_cur = (char*)p;
        } else {
            slowBlockFree(p, aligned);
        }
    }
};

namespace hkcdDynamicTree {
    class DefaultTree48Storage {};
}

template <typename Storage>
struct WrappedRaycastQuery {};

namespace hkcdTreeQueriesStacks {
    template <int SIZE, typename T>
    struct Dynamic {
        T* m_data;
        int m_size;
        int m_capacityAndFlags;
        void* m_initialMemory;
        int m_initialCapacity;

        __forceinline Dynamic() {
            m_data = 0;
            m_size = 0;
            m_capacityAndFlags = (int)0x80000000;
            m_initialCapacity = SIZE;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
            void* mem = alloc->fastBlockAlloc(SIZE * (int)sizeof(T));
            m_data = (T*)mem;
            m_initialMemory = mem;
            m_capacityAndFlags = (int)(0x80000000 | SIZE);
        }

        __forceinline ~Dynamic() {
            void* p = m_initialMemory;
            if (p == m_data) {
                m_size = 0;
            }
            int numBytes = ((m_initialCapacity * (int)sizeof(T)) + 0x7f) & ~0x7f;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
            alloc->fastBlockFree(p, numBytes);
            m_size = 0;
            if ((m_capacityAndFlags & (int)0x80000000) == 0) {
                ((hkMemoryAllocator*)&DAT_14382a4d0)->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
            }
        }
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapper {};

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static void unary(const TREE& tree, QUERY& query);
};

// src: PC_PDB_2019 0x141f3a9c0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::DefaultTree48Storage,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(
    const hkcdDynamicTree::DefaultTree48Storage& tree,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query)
{
    hkcdTreeQueriesStacks::Dynamic<64, unsigned int> stack;
    unary(tree, stack, query);
}
}   // namespace f4m_141f3a9c0

// @f4 0x141f3aea0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f3aea0 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        __forceinline Tree() { clear(); }
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32> {
    public:
        DefaultTree48Storage();
    };

    // src: PC_PDB_2019 0x141f3aea0
    DefaultTree48Storage::DefaultTree48Storage() {
    }
}
}   // namespace f4m_141f3aea0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f3af10
namespace f4m_141f3af10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    __forceinline ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdDynamicTree { struct DefaultTree48Storage; }
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B>
    struct SlotPair { int m_a; int m_b; };
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic {
    ~Dynamic();
    hkLocalArray<T> m_stack;   // 00
};
}
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> SlotPair48;

// src: PC_PDB_2019 0x141f3af10
template <>
hkcdTreeQueriesStacks::Dynamic<64, SlotPair48>::~Dynamic() {}
}   // namespace f4m_141f3af10
