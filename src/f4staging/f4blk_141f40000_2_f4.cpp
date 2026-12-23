// src/f4staging/f4blk_141f40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f42270
namespace f4m_141f42270 {
// class key unknown (no RTTI)
struct hkcdSlotPairStorage6 {
    unsigned char data[0x60];
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141f42270
template <>
hkLocalArray<hkcdSlotPairStorage6>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkcdSlotPairStorage6>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f42270

// @f4 0x141f42420
namespace f4m_141f42420 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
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
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    ~hkLocalArray();
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdStaticTree { class DefaultTreeStorage6; }
struct hkcdTreeQueriesStacks { struct Dynamic; };
template <class S, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B> struct SlotPair { uint8_t data[0x60]; };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6> TQSlotPair;

// src: PC_PDB_2019 0x141f42420
template <>
hkLocalArray<TQSlotPair>::~hkLocalArray() {
    if (m_localMemory == this->m_data)
        this->m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141f42420

// @f4 0x141f42ed0
namespace f4m_141f42ed0 {
// src: PC_PDB_2019 0x141f42ed0
// hkbAnimatedSkeletonGenerator default constructor: the node part with node type 0xe, the generator part (partition
// info and no sync info), then no animated skeleton.

enum hkbNodeType
{
    HKB_NODE_TYPE_ANIMATED_SKELETON_GENERATOR = 0xe
};

// src: Havok (hkReferencedObject / hkbBindable / hkbNode layout)
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    uint32_t m_memSizeAndRefCount;        // 08
    void* m_variableBindingSet;           // 10
    void* m_cachedBindablesData;          // 18
    int32_t m_cachedBindablesSize;        // 20
    int32_t m_cachedBindablesCapacity;    // 24
    bool m_areBindablesCached;            // 28
    bool m_hasEnableChanged;              // 29
    uint64_t m_userData;                  // 30
    const char* m_name;                   // 38
    int16_t m_id;                         // 40
    int8_t m_cloneState;                  // 42
    uint8_t m_type;                       // 43
    void* m_nodeInfo;                     // 48
};

// src: Havok (hkbGeneratorPartitionInfo)
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();

    uint32_t m_boneMask[8];               // 00
    uint32_t m_partitionMask[1];          // 20
    int16_t m_numBones;                   // 24
    int16_t m_numMaxPartitions;           // 26
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
    void* m_syncInfo;                            // 78
    int8_t m_pad[4];                             // 80
};

class hkaAnimatedSkeleton;

// src: Havok (hkRefPtr)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator();
    virtual ~hkbAnimatedSkeletonGenerator();

    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator() : hkbGenerator(HKB_NODE_TYPE_ANIMATED_SKELETON_GENERATOR)
{
}
}   // namespace f4m_141f42ed0
