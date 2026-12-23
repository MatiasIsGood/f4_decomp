// src/f4staging/f4blk_141780000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x14178a1d0
namespace f4m_14178a1d0 {
struct hkAabb16;
template<class Key,class Index,class Volume> class hknpHybridAabbTree {
    char treeStorage[88];
public:
    hknpHybridAabbTree(int maxObjectsPerLeaf);
    static void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    static void operator delete(void* tree,hk_size_t n) { hkMemoryRouter::getInstance().heap().blockFree(tree,int(n)); }
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer { unsigned m_collideWithLayerMask; hkBool m_isVolatile; };
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(unsigned char) const = 0;
};
class hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
public:
    __forceinline hkBitField(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        int words = (numBits + 31) >> 5;
        m_words.setSize(words);
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
};
class hknpHybridBroadPhase {
    typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> Tree;
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned m_minDirtyBodiesBit, m_maxDirtyBodiesBit;
    void* m_taskContext;
public:
    virtual ~hknpHybridBroadPhase();
    hknpHybridBroadPhase(int maxNumBodies,const hknpBroadPhaseConfig* broadPhaseConfig);
};

// src: PC_PDB_2019 0x14178a1d0
hknpHybridBroadPhase::hknpHybridBroadPhase(int maxNumBodies, const hknpBroadPhaseConfig* broadPhaseConfig)
    : m_dirtyBodies(maxNumBodies), m_minDirtyBodiesBit(~0u), m_maxDirtyBodiesBit(0), m_taskContext(0) {
    m_broadPhaseConfig = broadPhaseConfig;
    m_numLayers = broadPhaseConfig->getNumLayers();
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layer = broadPhaseConfig->getLayer(i);
        m_trees[i] = new Tree(29);
        m_isTreeVolatile[i] = layer.m_isVolatile;
        m_isTreeDirty[i] = false;
    }
    for (unsigned char i=(unsigned char)m_numLayers; i<8; ++i) m_trees[i]=0;
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layerA = broadPhaseConfig->getLayer(i);
        for (unsigned char j=i; j<m_numLayers; ++j) {
            const hknpBroadPhaseConfig::Layer& layerB = broadPhaseConfig->getLayer(j);
            if ((layerA.m_collideWithLayerMask & (1u<<j)) || (layerB.m_collideWithLayerMask & (1u<<i))) {
                m_collideTreePairs.pushBack(i);
                m_collideTreePairs.pushBack(j);
            }
        }
    }
}
}   // namespace f4m_14178a1d0

// @f4 0x14178a510
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14178a510 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A bit array.  src: modding community (Havok headers)
class hkBitField {
public:
    hkArray<unsigned int> m_words;    // +00
    int m_numBits;                    // +10
};
// A box with 16-bit integer corners.  src: modding community (Buffout 4 PDB); layout src: reasoned
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A bounding volume tree of one broad phase layer.  src: PC_PDB_2019 (class name)
template <class KEY, class VALUE, class AABB>
class hknpHybridAabbTree {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridAabbTree)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridAabbTree();
    unsigned char pad00[0x58];
};
// The scratch state of the broad phase tasks.  src: PC_PDB_2019 (class name)
class hknpHybridBroadPhaseTaskContext {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridBroadPhaseTaskContext)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridBroadPhaseTaskContext();
    unsigned char pad00[0x100];
};
class hknpBroadPhaseConfig : public hkReferencedObject {
};
// The base of broad phases.  src: modding community (Buffout 4 PDB)
class hknpBroadPhase {
public:
    virtual ~hknpBroadPhase() {}
};
// A broad phase made of one tree per layer.  src: PC_PDB_2019 0x14178a510 (class, field names and types)
class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHybridBroadPhase();

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                     // +08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];        // +10
    hkBool m_isTreeVolatile[8];                                                  // +50
    hkBool m_isTreeDirty[8];                                                     // +58
    int m_numLayers;                                                             // +60
    hkArray<int> m_collideTreePairs;                                             // +68
    hkBitField m_dirtyBodies;                                                    // +78
    unsigned int m_minDirtyBodiesBit;                                            // +90
    unsigned int m_maxDirtyBodiesBit;                                            // +94
    hknpHybridBroadPhaseTaskContext* m_taskContext;                              // +98
};

// Frees the tree of each layer and the task state.  src: PC_PDB_2019 0x14178a510
hknpHybridBroadPhase::~hknpHybridBroadPhase()
{
    for (int i = 0; i < m_numLayers; i++) {
        delete m_trees[i];
    }
    delete m_taskContext;
}
}   // namespace f4m_14178a510
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14178a6a0
namespace f4m_14178a6a0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
struct hkAabb16 {
    unsigned short m_min[3], m_key, m_max[3], m_key1;
    unsigned getKey() const { return m_key | (unsigned(m_key1) << 16); }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Volume m_volume;
        Index m_leafData, m_parent;
        int m_totalNumberOfLeafs;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Volume m_aabbs[31];
    };
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeList;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    const Node *getRootNode() const {
        return m_rootNodeIdx == 0x7fffffff ? 0 : &m_nodes[m_rootNodeIdx];
    }
    static void collectLeaves(const Node *,const hknpHybridAabbTree *,hkArray<const Node *> &);
};
typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> HybridTree;
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
class hknpHybridBroadPhase {
    virtual ~hknpHybridBroadPhase();
    const void *m_broadPhaseConfig;
    HybridTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    void checkConsistency();
};
// src: PC_PDB_2019 0x14178a6a0
void hknpHybridBroadPhase::checkConsistency() {
    hkMonitorStream::getInstance().timer("TtCheckBroadPhaseConsistency");
    hkArray<hknpBodyId> bodies[8];
    for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
        hkArray<const HybridTree::Node *> leaves;
        HybridTree::collectLeaves(m_trees[layer]->getRootNode(),m_trees[layer],leaves);
        for (int i = 0; i < leaves.getSize(); ++i) {
            const HybridTree::LeafData &leafData = m_trees[layer]->m_leafDatas[leaves[i]->m_leafData];
            for (int j = 0; j < leafData.m_numAabbs; ++j) {
                hknpBodyId bid(leafData.m_aabbs[j].getKey());
                bodies[layer].pushBack(bid);
            }
        }
    }
    for (unsigned char layerA = 0; layerA < m_numLayers; ++layerA)
        for (unsigned char layerB = layerA + 1; layerB < m_numLayers; ++layerB) {
            // The pairwise consistency checks compile out in this build.
        }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14178a6a0

// @f4 0x14178a9f0
namespace f4m_14178a9f0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
  explicit hknpBodyId(unsigned v) : m_value(v) {}
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
struct Tree;
class BroadPhaseConfig {
public:
    virtual ~BroadPhaseConfig();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void getLayers(const hknpBodyId*, int, hknpBody*, unsigned char*);
};
extern void FUN_1417907a0(Tree*, hknpBodyId, hknpBody*);
extern void FUN_141790980(Tree*, unsigned char, const hknpBodyId*, int, hknpBody*);
class hknpHybridBroadPhase {
    BroadPhaseConfig* m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
public:
    virtual void addBodies(const hknpBodyId* ids, int numBodies, hknpBody* bodies);
};
// src: PC_PDB_2019 0x14178a9f0
void hknpHybridBroadPhase::addBodies(const hknpBodyId* ids, int numBodies, hknpBody* bodies) {
    hkLocalArray<unsigned char> layerIds(numBodies);
    layerIds.setSize(numBodies);
    m_broadPhaseConfig->getLayers(ids, numBodies, bodies, layerIds.begin());
    if (numBodies == 1) {
        unsigned char treeIdx = layerIds[0];
        hknpBody& body = bodies[ids[0].m_value];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIdx) << 29);
        FUN_1417907a0(m_trees[treeIdx], ids[0], bodies);
        m_isTreeDirty[treeIdx] = true;
    } else {
        hkLocalArray<hknpBodyId> bodyIds(numBodies);
        for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
            for (int i = 0; i < numBodies; ++i)
                if (layerIds[i] == layer) bodyIds.pushBackUnchecked(ids[i]);
            if (bodyIds.getSize()) {
                FUN_141790980(m_trees[layer], layer, bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace f4m_14178a9f0
