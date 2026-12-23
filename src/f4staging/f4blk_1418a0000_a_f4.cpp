// src/f4staging/f4blk_1418a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418aa270
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418aa270 {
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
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
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Entries of Havok's vector constant table: the identity rotation (0, 0, 0, 1) and all ones.  src: reasoned (values
// read from the game's data; the symbol map has no names for them)
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
HK_FORCE_INLINE hkQsTransformf::hkQsTransformf(IdentityInitializer)
{
    m_translation.m_quad = _mm_setzero_ps();
    m_rotation.m_vec.m_quad = DAT_143828650;
    m_scale.m_quad = DAT_143828480;
}
class hkbClipTriggerArray : public hkReferencedObject {
};
class hkaAnimationBinding;
class hkaDefaultAnimationControlMapperData;
// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name)
class hkaAnimationControl : public hkReferencedObject {
public:
    float getLocalTime() const { return m_localTime; }
    float m_localTime;    // +10
};
// An animation control with ease curves, cropping and an optional skeleton mapper.  src: PC_PDB_2019 (class name)
class hkaDefaultAnimationControl : public hkaAnimationControl {
};
// Sampling jobs for animations.  src: PC_PDB_2019 (class name)
struct hkaAnimationSampleOnlyJob {
    struct AnimationData;
};

// Plays one animation clip.  src: PC_PDB_2019 (class name, field names and types of 0x1418aa3b0)
class hkbClipGenerator : public hkbGenerator {
public:
    // src: reasoned
    enum PlaybackMode {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3,
        MODE_COUNT = 4
    };
    struct Echo;

    hkbClipGenerator();

    hkStringPtr m_animationBundleName;                                                      // +88
    hkStringPtr m_animationName;                                                            // +90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                                               // +98
    unsigned int m_userPartitionMask;                                                       // +A0
    float m_cropStartAmountLocalTime;                                                       // +A4
    float m_cropEndAmountLocalTime;                                                         // +A8
    float m_startTime;                                                                      // +AC
    float m_playbackSpeed;                                                                  // +B0
    float m_enforcedDuration;                                                               // +B4
    float m_userControlledTimeFraction;                                                     // +B8
    short m_animationBindingIndex;                                                          // +BC
    hkEnum<PlaybackMode, signed char> m_mode;                                               // +BE
    char m_flags;                                                                           // +BF
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;  // +C0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;                                // +D0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                                       // +D8
    hkaDefaultAnimationControlMapperData* m_mapperData;                                     // +E0
    hkaAnimationBinding* m_binding;                                                         // +E8
    int m_numAnimationTracks;                                                               // +F0
    hkQsTransformf m_extractedMotion;                                                       // +100
    hkArray<Echo, hkContainerHeapAllocator> m_echos;                                        // +130
    float m_localTime;                                                                      // +140
    float m_time;                                                                           // +144
    float m_previousUserControlledTimeFraction;                                             // +148
    int m_bufferSize;                                                                       // +14C
    hkBool m_atEnd;                                                                         // +150
    hkBool m_ignoreStartTime;                                                               // +151
    hkBool m_pingPongBackward;                                                              // +152
};

// Makes a looping clip generator with no animation control yet.
// src: PC_PDB_2019 0x1418aa270
hkbClipGenerator::hkbClipGenerator() :
    hkbGenerator(HKB_NODE_TYPE_CLIP_GENERATOR), m_triggers(0), m_userPartitionMask(0), m_cropStartAmountLocalTime(0.0f),
    m_cropEndAmountLocalTime(0.0f), m_startTime(0.0f), m_playbackSpeed(1.0f), m_enforcedDuration(0.0f),
    m_userControlledTimeFraction(0.0f), m_animationBindingIndex(-1), m_mode(MODE_LOOPING), m_flags(0),
    m_originalTriggers(0), m_mapperData(0), m_binding(0), m_numAnimationTracks(0),
    m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0.0f), m_time(0.0f), m_previousUserControlledTimeFraction(0.0f),
    m_bufferSize(0), m_atEnd(false), m_ignoreStartTime(false), m_pingPongBackward(false)
{
}
}   // namespace f4m_1418aa270
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418aa3b0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418aa3b0 {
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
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
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Entries of Havok's vector constant table: the identity rotation (0, 0, 0, 1) and all ones.  src: reasoned (values
// read from the game's data; the symbol map has no names for them)
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
HK_FORCE_INLINE hkQsTransformf::hkQsTransformf(IdentityInitializer)
{
    m_translation.m_quad = _mm_setzero_ps();
    m_rotation.m_vec.m_quad = DAT_143828650;
    m_scale.m_quad = DAT_143828480;
}
class hkbClipTriggerArray : public hkReferencedObject {
};
class hkaAnimationBinding;
class hkaDefaultAnimationControlMapperData;
// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name)
class hkaAnimationControl : public hkReferencedObject {
public:
    float getLocalTime() const { return m_localTime; }
    float m_localTime;    // +10
};
// An animation control with ease curves, cropping and an optional skeleton mapper.  src: PC_PDB_2019 (class name)
class hkaDefaultAnimationControl : public hkaAnimationControl {
};
// Sampling jobs for animations.  src: PC_PDB_2019 (class name)
struct hkaAnimationSampleOnlyJob {
    struct AnimationData;
};

// Plays one animation clip.  src: PC_PDB_2019 (class name, field names and types of 0x1418aa3b0)
class hkbClipGenerator : public hkbGenerator {
public:
    // src: reasoned
    enum PlaybackMode {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3,
        MODE_COUNT = 4
    };
    struct Echo;

    hkbClipGenerator(hkaDefaultAnimationControl* animationControl);

    hkStringPtr m_animationBundleName;                                                      // +88
    hkStringPtr m_animationName;                                                            // +90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                                               // +98
    unsigned int m_userPartitionMask;                                                       // +A0
    float m_cropStartAmountLocalTime;                                                       // +A4
    float m_cropEndAmountLocalTime;                                                         // +A8
    float m_startTime;                                                                      // +AC
    float m_playbackSpeed;                                                                  // +B0
    float m_enforcedDuration;                                                               // +B4
    float m_userControlledTimeFraction;                                                     // +B8
    short m_animationBindingIndex;                                                          // +BC
    hkEnum<PlaybackMode, signed char> m_mode;                                               // +BE
    char m_flags;                                                                           // +BF
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;  // +C0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;                                // +D0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                                       // +D8
    hkaDefaultAnimationControlMapperData* m_mapperData;                                     // +E0
    hkaAnimationBinding* m_binding;                                                         // +E8
    int m_numAnimationTracks;                                                               // +F0
    hkQsTransformf m_extractedMotion;                                                       // +100
    hkArray<Echo, hkContainerHeapAllocator> m_echos;                                        // +130
    float m_localTime;                                                                      // +140
    float m_time;                                                                           // +144
    float m_previousUserControlledTimeFraction;                                             // +148
    int m_bufferSize;                                                                       // +14C
    hkBool m_atEnd;                                                                         // +150
    hkBool m_ignoreStartTime;                                                               // +151
    hkBool m_pingPongBackward;                                                              // +152
};

// Makes a looping clip generator that plays through the given control.
// src: PC_PDB_2019 0x1418aa3b0
hkbClipGenerator::hkbClipGenerator(hkaDefaultAnimationControl* animationControl) :
    hkbGenerator(HKB_NODE_TYPE_CLIP_GENERATOR), m_triggers(0), m_userPartitionMask(0), m_cropStartAmountLocalTime(0.0f),
    m_cropEndAmountLocalTime(0.0f), m_startTime(0.0f), m_playbackSpeed(1.0f), m_enforcedDuration(0.0f),
    m_userControlledTimeFraction(0.0f), m_animationBindingIndex(-1), m_mode(MODE_LOOPING), m_flags(0),
    m_animationControl(animationControl), m_originalTriggers(0), m_mapperData(0), m_binding(0), m_numAnimationTracks(0),
    m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0.0f), m_time(0.0f), m_previousUserControlledTimeFraction(0.0f),
    m_bufferSize(0), m_atEnd(false), m_ignoreStartTime(false), m_pingPongBackward(false)
{
    if (m_animationControl) {
        m_localTime = m_animationControl->getLocalTime();
    }
}
}   // namespace f4m_1418aa3b0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418aa530
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418aa530 {
#define g_vectorfConstants DAT_143828450
class hkbNode : public hkReferencedObject {
    char m_nodeState[64];
protected:
    hkbNode(const hkbNode&);
};
class hkbGeneratorPartitionInfo {
    unsigned m_boneMask[8], m_partitionMask;
    short m_numBones, m_numMaxPartitions;
public:
    hkbGeneratorPartitionInfo();
};
class hkbGenerator : public hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m_syncInfo;
    void* m_runtimeState;
protected:
    hkbGenerator(const hkbGenerator& src) : hkbNode(src), m_syncInfo(0) {}
    virtual ~hkbGenerator();
};
class hkaAnimationBinding : public hkReferencedObject {};
class hkaAnimationControl : public hkReferencedObject {
public:
    float m_localTime, m_weight;
    hkArray<unsigned char> m_transformTrackWeights, m_floatTrackWeights;
    hkRefPtr<hkaAnimationBinding> m_binding;
};
class hkaDefaultAnimationControl : public hkaAnimationControl {
    char playbackState[128];
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding*, hkBool, int);
};
class hkbClipTriggerArray : public hkReferencedObject {};
class hkaDefaultAnimationControlMapperData;
class hkbClipGenerator : public hkbGenerator {
    hkStringPtr m_animationBundleName, m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned m_userPartitionMask;
    float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime, m_startTime, m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
    short m_animationBindingIndex;
    char m_mode, m_flags;
    hkArray<void*> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    hkaAnimationBinding* m_binding;
    int m_numAnimationTracks;
    hkQsTransformf m_extractedMotion;
    hkArray<void*> m_echos;
    float m_localTime, m_time, m_previousTime, m_fraction;
    short m_bufferSize;
    bool m_atEnd;
protected:
    hkbClipGenerator(const hkbClipGenerator&);
    virtual ~hkbClipGenerator();
};
extern void FUN_1416550a0(void*, const void*, int);
// src: PC_PDB_2019 0x1418aa530
hkbClipGenerator::hkbClipGenerator(const hkbClipGenerator& clipGen)
    : hkbGenerator(clipGen), m_animationBundleName(clipGen.m_animationBundleName), m_animationName(clipGen.m_animationName),
      m_userPartitionMask(clipGen.m_userPartitionMask), m_mapperData(clipGen.m_mapperData), m_binding(0),
      m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0), m_time(0), m_previousTime(0), m_fraction(0), m_bufferSize(0), m_atEnd(false) {
    FUN_1416550a0(&m_cropStartAmountLocalTime, &clipGen.m_cropStartAmountLocalTime, 28);
    if (clipGen.m_animationControl) {
        m_animationControl.setAndDontIncrementRefCount(new hkaDefaultAnimationControl(clipGen.m_animationControl->m_binding, true, 2));
        m_localTime = m_animationControl->m_localTime;
    }
    m_triggers = clipGen.m_triggers;
}
}   // namespace f4m_1418aa530
#pragma pop_macro("g_vectorfConstants")
