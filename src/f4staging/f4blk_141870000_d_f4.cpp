// src/f4staging/f4blk_141870000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14187dae0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14187dae0 {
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
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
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
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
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
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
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
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};
class hkbEvent;
// Havok's ring-buffer queue.  src: modding community (Buffout 4 PDB)
template <typename T>
class hkQueue {
public:
    // src: PC_PDB_2019 (bound name)
    hkQueue();
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
// The events waiting for a character's behavior.  src: PC_PDB_2019 (class name)
class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
};
class hkbGeneratorOutput;
class hkbRagdollDriver : public hkReferencedObject {
};
class hkbRagdollInterface : public hkReferencedObject {
};
class hkbCharacterControllerDriver : public hkReferencedObject {
};
class hkbFootIkDriver : public hkReferencedObject {
};
class hkbHandIkDriver : public hkReferencedObject {
};
class hkbDockingDriver : public hkReferencedObject {
};
class hkbCharacterSetup : public hkReferencedObject {
};
class hkbBehaviorGraph : public hkReferencedObject {
};
class hkbProjectData : public hkReferencedObject {
};
class hkbAnimationBindingSet : public hkReferencedObject {
};
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

// A character driven by a behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14187dc00)
class hkbCharacter : public hkReferencedObject {
public:
    // src: reasoned
    enum Capabilities { FULL_FEATURE = 0x7f };

    hkbCharacter();

    // src: PC_PDB_2019 (bound name)
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;          // +10
    unsigned __int64 m_userData;                                                  // +20
    short m_currentLod;                                                           // +28
    short m_numTracksInLod;                                                       // +2A
    hkbGeneratorOutput* m_generatorOutput;                                        // +30
    hkStringPtr m_name;                                                           // +38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                                   // +40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                             // +48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;           // +50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                     // +58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                     // +60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                                   // +68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                               // +70
    hkRefPtr<hkbCharacterSetup> m_setup;                                          // +78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                                   // +80
    hkRefPtr<hkbProjectData> m_projectData;                                       // +88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                       // +90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                            // +98
    hkbWorld* m_world;                                                            // +A0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;      // +A8
    hkbEventQueue* m_eventQueue;                                                  // +B8
    void* m_characterLuaState;                                                    // +C0
    hkbProjectAssetManager* m_assetManager;                                       // +C8
    int m_capabilities;                                                           // +D0
    int m_effectiveCapabilities;                                                  // +D4
};

// Makes a character with every capability and no graph, drivers or world yet.
// src: PC_PDB_2019 0x14187dae0
hkbCharacter::hkbCharacter() :
    m_currentLod(-1), m_numTracksInLod(-1), m_generatorOutput(0), m_spatialQueryInterface(0), m_world(0),
    m_eventQueue(0), m_characterLuaState(0), m_assetManager(0)
{
    m_eventQueue = new hkbEventQueue();
    setCapabilities(FULL_FEATURE);
}
}   // namespace f4m_14187dae0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14187dc00
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14187dc00 {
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
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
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
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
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
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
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
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};
class hkbEvent;
// Havok's ring-buffer queue.  src: modding community (Buffout 4 PDB)
template <typename T>
class hkQueue {
public:
    // src: PC_PDB_2019 (bound name)
    hkQueue();
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
// The events waiting for a character's behavior.  src: PC_PDB_2019 (class name)
class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
};
class hkbGeneratorOutput;
class hkbRagdollDriver : public hkReferencedObject {
};
class hkbRagdollInterface : public hkReferencedObject {
};
class hkbCharacterControllerDriver : public hkReferencedObject {
};
class hkbFootIkDriver : public hkReferencedObject {
};
class hkbHandIkDriver : public hkReferencedObject {
};
class hkbDockingDriver : public hkReferencedObject {
};
class hkbCharacterSetup : public hkReferencedObject {
};
class hkbBehaviorGraph : public hkReferencedObject {
};
class hkbProjectData : public hkReferencedObject {
};
class hkbAnimationBindingSet : public hkReferencedObject {
};
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

// A character driven by a behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14187dc00)
class hkbCharacter : public hkReferencedObject {
public:
    // src: reasoned
    enum Capabilities { FULL_FEATURE = 0x7f };

    hkbCharacter(int capabilities);

    // src: PC_PDB_2019 (bound name)
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;          // +10
    unsigned __int64 m_userData;                                                  // +20
    short m_currentLod;                                                           // +28
    short m_numTracksInLod;                                                       // +2A
    hkbGeneratorOutput* m_generatorOutput;                                        // +30
    hkStringPtr m_name;                                                           // +38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                                   // +40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                             // +48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;           // +50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                     // +58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                     // +60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                                   // +68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                               // +70
    hkRefPtr<hkbCharacterSetup> m_setup;                                          // +78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                                   // +80
    hkRefPtr<hkbProjectData> m_projectData;                                       // +88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                       // +90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                            // +98
    hkbWorld* m_world;                                                            // +A0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;      // +A8
    hkbEventQueue* m_eventQueue;                                                  // +B8
    void* m_characterLuaState;                                                    // +C0
    hkbProjectAssetManager* m_assetManager;                                       // +C8
    int m_capabilities;                                                           // +D0
    int m_effectiveCapabilities;                                                  // +D4
};

// Makes a character with no graph, drivers or world yet.
// src: PC_PDB_2019 0x14187dc00
hkbCharacter::hkbCharacter(int capabilities) :
    m_currentLod(-1), m_numTracksInLod(-1), m_generatorOutput(0), m_spatialQueryInterface(0), m_world(0),
    m_eventQueue(0), m_characterLuaState(0), m_assetManager(0)
{
    m_eventQueue = new hkbEventQueue();
    setCapabilities(capabilities);
}
}   // namespace f4m_14187dc00
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14187dd20
namespace f4m_14187dd20 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};
class hkbEvent;
template<class T> class hkQueue
{
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_numElements;
    ~hkQueue();
};
class hkbEventQueue : public hkQueue<hkbEvent>
{
public:
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbEventQueue) == 24, "event queue size");
class hkbGeneratorOutput
{
public:
    struct Tracks;
    Tracks* m_tracks;
    hkBool m_ownsTracks;
    __forceinline ~hkbGeneratorOutput()
    {
        if (m_ownsTracks)
        {
            Tracks* tracks = m_tracks;
            hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), tracks);
        }
    }
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbGeneratorOutput) == 16, "generator output size");
class hkbRagdollDriver : public hkReferencedObject {};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbCharacterControllerDriver : public hkReferencedObject {};
class hkbFootIkDriver : public hkReferencedObject {};
class hkbHandIkDriver : public hkReferencedObject {};
class hkbDockingDriver : public hkReferencedObject {};
class hkbCharacterSetup : public hkReferencedObject {};
class hkbBehaviorGraph : public hkReferencedObject {};
class hkbProjectData : public hkReferencedObject {};
class hkbAnimationBindingSet : public hkReferencedObject {};
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
    void setAssetManager(hkbProjectAssetManager*);
    void clearLuaState();
    virtual ~hkbCharacter();
};
static_assert(sizeof(hkbCharacter) == 216, "character size");

// src: PC_PDB_2019 0x14187dd20
hkbCharacter::~hkbCharacter()
{
    setAssetManager(0);
    clearLuaState();
    delete m_eventQueue;
    delete m_generatorOutput;
}
}   // namespace f4m_14187dd20
