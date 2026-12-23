// src/f4staging/f4blk_141730000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14173a0c0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14173a0c0 {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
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
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a0c0
    hkbBehaviorGraph();

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an empty, inactive graph.
// src: PC_PDB_2019 0x14173a0c0
hkbBehaviorGraph::hkbBehaviorGraph() :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace f4m_14173a0c0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14173a2b0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14173a2b0 {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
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
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a2b0
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data);

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an inactive graph around a root generator and its data.
// src: PC_PDB_2019 0x14173a2b0
hkbBehaviorGraph::hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data) :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0), m_rootGenerator(rootGenerator), m_data(data),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace f4m_14173a2b0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14173a500
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14173a500 {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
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
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
class hkPseudoRandomGenerator;
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a500
    hkbBehaviorGraph(const hkbBehaviorGraph& that);

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Copies the graph; the new graph shares the template's generators and maps and starts inactive.
// src: PC_PDB_2019 0x14173a500
hkbBehaviorGraph::hkbBehaviorGraph(const hkbBehaviorGraph& that) :
    hkbGenerator(that), m_variableMode(that.m_variableMode), m_idToStateMachineTemplateMap(0),
    m_pseudoRandomGenerator(0), m_rootGenerator(that.m_rootGenerator), m_data(that.m_data),
    m_template(that.m_template), m_rootGeneratorClone(0), m_activeNodes(0), m_globalTransitionData(0),
    m_eventIdMap(that.m_eventIdMap), m_attributeIdMap(that.m_attributeIdMap), m_variableIdMap(that.m_variableIdMap),
    m_characterPropertyIdMap(that.m_characterPropertyIdMap), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(that.m_isLinked), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_stateOrTransitionChanged(false)
{
}
}   // namespace f4m_14173a500
#pragma pop_macro("HK_FORCE_INLINE")
