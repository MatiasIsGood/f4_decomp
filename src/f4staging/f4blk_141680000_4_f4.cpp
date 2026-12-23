// src/f4staging/f4blk_141680000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141684ff0
namespace f4m_141684ff0 {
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

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpExternMeshShapeInternals {
    template <typename T>
    struct AabbOverlaps {};
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6 {};
    class DynamicStorage6 {};

    template <typename Storage>
    struct Tree {
        struct Slot {
            unsigned int m_data[12];
        };
    };
}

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
    struct AabbOverlapsNoEarlyExitWrapper {};

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static void unary(const TREE& tree, QUERY& query);
};

// src: PC_PDB_2019 0x141684ff0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > > >(
    const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >& query)
{
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
    unary(tree, stack, query);
}
}   // namespace f4m_141684ff0
