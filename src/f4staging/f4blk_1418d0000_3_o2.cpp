// src/f4staging/f4blk_1418d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d3000
namespace f4m_1418d3000 {
// src: PC_PDB_2019 0x1418d3000 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbTransitionEffect
{
public:
    hkbTransitionEffect(hkbNodeType);
    virtual ~hkbTransitionEffect();
    uint8_t pad08[0xa0];
};

struct hkRefPtr_hkbGenerator
{
    hkRefPtr_hkbGenerator() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832
{
    hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_CD
{
    hkBool_CD() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c
{
    hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
};

struct hkBool_CF
{
    hkBool_CF() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_D0
{
    hkBool_D0() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023
{
    hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbGeneratorTransitionEffect();

    hkRefPtr_hkbGenerator m_transitionGenerator;   // A8 hkRefPtr<hkbGenerator>
    float m_blendInDuration;   // B0
    float m_blendOutDuration;   // B4
    hkBool m_syncToGeneratorStartTime;   // B8 hkBool
    uint8_t m_childState[0x3];   // B9 hkEnum<enum hkbGeneratorTransitionEffect::ChildState,signed char>[2B]
    float m_timeInTransition;   // BC
    float m_duration;   // C0
    float m_effectiveBlendInDuration;   // C4
    float m_effectiveBlendOutDuration;   // C8
    hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832 m_toGeneratorState;   // CC hkEnum<enum hkbGeneratorTransitionEffect::ToGeneratorState,signed char>
    hkBool_CD m_echoTransitionGenerator;   // CD hkBool
    hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c m_toGeneratorSelfTransitionMode;   // CE hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>
    hkBool_CF m_justActivated;   // CF hkBool
    hkBool_D0 m_updateActiveNodes;   // D0 hkBool
    hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023 m_stage;   // D1 hkEnum<enum hkbGeneratorTransitionEffect::Stage,signed char>
};

hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect()
    : hkbTransitionEffect((hkbNodeType)0x31), m_transitionGenerator(), m_blendInDuration(0.0f), m_blendOutDuration(0.0f), m_syncToGeneratorStartTime(), m_timeInTransition(0.0f), m_duration(0.0f), m_effectiveBlendInDuration(0.0f), m_effectiveBlendOutDuration(0.0f), m_toGeneratorState(), m_echoTransitionGenerator(), m_toGeneratorSelfTransitionMode(), m_justActivated(), m_updateActiveNodes(), m_stage()
{
}
}   // namespace f4m_1418d3000

// @f4 0x1418d3070
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418d3070 {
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
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
class hkFlags {
public:
    STORAGE m_storage;
};
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Plays a generator during the transition.  src: PC_PDB_2019 (class name, field names and types of 0x1418d3070)
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
    enum ChildState { CHILD_STATE_INACTIVE = 0, CHILD_STATE_ACTIVE = 1 };
    enum ToGeneratorState { STATE_INACTIVE = 0, STATE_READY_FOR_SET_LOCAL_TIME = 1, STATE_READY_FOR_APPLY_SELF_TRANSITION_MODE = 2, STATE_ACTIVE = 3 };
    enum Stage { STAGE_BLENDING_IN = 0, STAGE_PLAYING_TRANSITION_GENERATOR = 1, STAGE_BLENDING_OUT = 2 };

    // src: PC_PDB_2019 0x1418d3070
    hkbGeneratorTransitionEffect(const hkbGeneratorTransitionEffect& gte);

    hkRefPtr<hkbGenerator> m_transitionGenerator;                                // +A8
    float m_blendInDuration;                                                     // +B0
    float m_blendOutDuration;                                                    // +B4
    hkBool m_syncToGeneratorStartTime;                                           // +B8
    signed char m_childState[2];                                                 // +B9
    float m_timeInTransition;                                                    // +BC
    float m_duration;                                                            // +C0
    float m_effectiveBlendInDuration;                                            // +C4
    float m_effectiveBlendOutDuration;                                           // +C8
    hkEnum<ToGeneratorState, signed char> m_toGeneratorState;                    // +CC
    hkBool m_echoTransitionGenerator;                                            // +CD
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTransitionMode;     // +CE
    hkBool m_justActivated;                                                      // +CF
    hkBool m_updateActiveNodes;                                                  // +D0
    hkEnum<Stage, signed char> m_stage;                                          // +D1
};

// src: PC_PDB_2019 0x1418d3070
hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect(const hkbGeneratorTransitionEffect& gte) :
    hkbTransitionEffect(gte), m_transitionGenerator(gte.m_transitionGenerator), m_blendInDuration(gte.m_blendInDuration),
    m_blendOutDuration(gte.m_blendOutDuration), m_syncToGeneratorStartTime(gte.m_syncToGeneratorStartTime),
    m_timeInTransition(0.0f), m_duration(0.0f), m_effectiveBlendInDuration(0.0f), m_effectiveBlendOutDuration(0.0f),
    m_toGeneratorState(STATE_INACTIVE), m_echoTransitionGenerator(false),
    m_toGeneratorSelfTransitionMode(static_cast<SelfTransitionMode>(-1)), m_justActivated(false),
    m_updateActiveNodes(false), m_stage(STAGE_BLENDING_IN)
{
}
}   // namespace f4m_1418d3070
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418d3130
namespace f4m_1418d3130 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x88];
    void* m90;
    uint8_t pad98[0x10];
    void* ma8;
};

extern unsigned char DAT_142dd1568[];
void FUN_1418a4df0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1418d3130(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1568;
    if ((&apArg1->ma8)[0] != 0)
    {
        HkRemoveReference((&apArg1->ma8)[0]);
    }
    apArg1->ma8 = 0;
    if ((&apArg1->m90)[0] != 0)
    {
        HkRemoveReference((&apArg1->m90)[0]);
    }
    apArg1->m90 = 0;
    FUN_1418a4df0(apArg1);
}
}   // namespace f4m_1418d3130

// @f4 0x1418d3200
namespace f4m_1418d3200 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbGenerator : public hkReferencedObject
{
};

class hkbGeneratorTransitionEffect : public hkReferencedObject
{
public:
    void setTransitionGenerator(hkbGenerator* transitionGen);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    hkRefPtr<hkbGenerator> m_transitionGenerator;
};

// src: PC_PDB_2019 0x1418d3200
void hkbGeneratorTransitionEffect::setTransitionGenerator(hkbGenerator* transitionGen)
{
    m_transitionGenerator = transitionGen;
}
}   // namespace f4m_1418d3200

// @f4 0x1418d34e0
namespace f4m_1418d34e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xbc];
    int mbc; // +0xbc
    int mc0; // +0xc0
};


int FUN_1418d34e0(Object* apArg1)
{
    apArg1->mbc = apArg1->mc0;
    return apArg1->mc0;
}
}   // namespace f4m_1418d34e0

// @f4 0x1418d3500
namespace f4m_1418d3500 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_1418d3500()
{
    return 3;
}
}   // namespace f4m_1418d3500

// @f4 0x1418d3510
namespace f4m_1418d3510 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node, *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false),
        m_syncToParent(false), m_stopped(false) {}
};

class hkbNode {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void getChildren(int, ChildrenInfo &);
};
class hkbGenerator : public hkbNode {
  char generatorState[128];
};
class hkbTransitionEffect : public hkbGenerator {
protected:
    signed char m_selfTransitionMode, m_eventMode, m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator *m_fromGenerator, *m_toGenerator;
    int getEventMode();
};
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
    hkRefPtr<hkbGenerator> m_transitionGenerator;
    float m_blendInDuration, m_blendOutDuration;
    hkBool m_syncToGeneratorStartTime;
    signed char m_childState[2];
    float m_timeInTransition, m_duration, m_effectiveBlendInDuration, m_effectiveBlendOutDuration;
    signed char m_toGeneratorState;
    hkBool m_echoTransitionGenerator;
    signed char m_toGeneratorSelfTransitionMode;
    hkBool m_justActivated, m_updateActiveNodes;
    signed char m_stage;
public:
    virtual void getChildren(int, ChildrenInfo &);
};

// src: PC_PDB_2019 0x1418d3510
void hkbGeneratorTransitionEffect::getChildren(int flags, ChildrenInfo &childrenInfo) {
    if (m_stage != 1 && (flags & 1)) {
        childrenInfo.m_childInfos.setSize(2);
        bool ignoreFrom = getEventMode() == 2;
        if (m_stage == 0) {
            childrenInfo.m_childInfos[0].m_node = m_fromGenerator;
            childrenInfo.m_childInfos[1].m_node = m_transitionGenerator;
            m_childState[0] = 0;
            m_childState[1] = 1;
            childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreFrom;
            childrenInfo.m_childInfos[1].m_ignoreEvents = false;
            childrenInfo.m_childInfos[0].m_stopped = false;
            childrenInfo.m_childInfos[1].m_stopped = false;
        } else {
            bool ignoreTo = getEventMode() == 3;
            bool reset = false;
            if (m_toGeneratorState == 2 && m_selfTransitionMode == 2) {
                reset = m_toGeneratorSelfTransitionMode != 1;
                m_toGeneratorState = 3;
            }
            childrenInfo.m_childInfos[0].m_node = m_toGenerator;
            childrenInfo.m_childInfos[1].m_node = m_transitionGenerator;
            m_childState[0] = 2;
            m_childState[1] = 1;
            childrenInfo.m_childInfos[0].m_reset = reset;
            childrenInfo.m_childInfos[1].m_reset = false;
            childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreTo;
            childrenInfo.m_childInfos[1].m_ignoreEvents = ignoreFrom;
            return;
        }
    } else {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_transitionGenerator;
        m_childState[0] = 1;
        m_childState[1] = 3;
        if (!(flags & 1)) return;
        childrenInfo.m_childInfos[0].m_stopped = false;
    }
    int index = childrenInfo.m_childInfos.getSize();
    childrenInfo.m_childInfos.setSize(index + 1);
    childrenInfo.m_childInfos[index].m_node = m_toGenerator;
    childrenInfo.m_childInfos[index].m_stopped = true;
    childrenInfo.m_childInfos[index].m_ignoreEvents = false;
}
}   // namespace f4m_1418d3510

// @f4 0x1418d3840
namespace f4m_1418d3840 {
extern void FUN_1414b01e0(uint64_t, uint64_t);

uint8_t FUN_1418d3840(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0xa8) == 0) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("A child generator must be provided."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_1418d3840

// @f4 0x1418d3880
namespace f4m_1418d3880 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1418d3070(uint64_t, uint64_t);

void FUN_1418d3880(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd8));
  if (value1 == 0) {
    return;
  }
  FUN_1418d3070((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418d3880

// @f4 0x1418d38d0
namespace f4m_1418d38d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x78];
    Object3* m78; // +0x78
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_1419beb00(void*, void*);

void FUN_1418d38d0(void* apArg1, Object* apArg2)
{
    FUN_1419beb00(apArg1, apArg2->m0->m78->m20);
}
}   // namespace f4m_1418d38d0

// @f4 0x1418d3b90
namespace f4m_1418d3b90 {
struct Object;

struct Object
{
    uint8_t pad0[0xc4];
    float mc4; // +0xc4
};


float FUN_1418d3b90(Object* apArg1)
{
    return apArg1->mc4;
}
}   // namespace f4m_1418d3b90

// @f4 0x1418d3ba0
namespace f4m_1418d3ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    float mc8; // +0xc8
};


float FUN_1418d3ba0(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_1418d3ba0

// @f4 0x1418d3c60
namespace f4m_1418d3c60 {
// src: PC_PDB_2019 0x1418d3c60 (declaration types; members are read and written at byte offsets)

void FUN_1419bdfa0(uint8_t*, uint8_t*, uint8_t*, int32_t);
void FUN_1419bec40(uint8_t*, uint8_t*, uint8_t*);

void FUN_1418d3c60(uint8_t* self, uint8_t* a1)
{
    float h8;
    uint64_t h18[1];
    uint8_t t0;
    t0 = *(uint8_t*)(self + 0xcc);
    if (((uint8_t)t0 == (uint8_t)0x0)) {
        FUN_1419bec40(self, ((uint8_t*)h18), (uint8_t*)&h8);
        if (!((*(float*)(self + 0xc0) - *(float*)(self + 0xbc)) >= h8)) {
            *(uint8_t*)(self + 0xcc) = (uint8_t)0x1;
            *(uint8_t*)(self + 0xd0) = (uint8_t)0x1;
            return;
        } else {
            return;
        }
    } else {
        if (((uint8_t)t0 == (uint8_t)0x2)) {
            if ((*(uint8_t*)(self + 0x88) != (uint8_t)t0)) {
                FUN_1419bdfa0(self, a1, (uint8_t*)*(uint64_t*)(self + 0xa0), (int32_t)*(int8_t*)(self + 0xce));
                *(uint8_t*)(self + 0xcc) = (uint8_t)0x3;
                *(uint8_t*)(self + 0xd0) = (uint8_t)0x1;
            }
        }
        return;
    }
}
}   // namespace f4m_1418d3c60

// @f4 0x1418d3cf0
namespace f4m_1418d3cf0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hkbNode();
    char pad08[0x3b];
    int8_t m_type;      // 0x43
    char pad44[0x0c];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo() throw();
    char pad00[0x40];
};
// Havok reference-counting pointer (default ctor nulls it).
template <class T> class hkRefPtr { public: hkRefPtr() throw() : m_pntr(0) {} T* m_pntr; };
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode(flag) {}
    hkbGeneratorPartitionInfo m_partitionInfo;      // 0x50
};
class hkbTransitionEffect : public hkbGenerator
{
public:
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag) throw() : hkbGenerator(flag) {}
    hkRefPtr<hkbGenerator> m_unk90;     // 0x90 (not serialized)
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag) throw();
    char pad98[0xd8 - 0x98];
};

// src: PC_PDB_2019 0x1418d3cf0
hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag) throw()
    : hkbTransitionEffect(flag)
{
    if (flag.m_finishing)
        m_type = 0x31;
}
}   // namespace f4m_1418d3cf0

// @f4 0x1418d3e00
namespace f4m_1418d3e00 {
struct HkbGeneratorSub_1418d3e00
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
};

struct HkbTransitionEffect_1418d3e00
{
    const void* vtable;                     
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    uint64_t unk48;                         
    HkbGeneratorSub_1418d3e00 generatorSub; 
    uint64_t unk90;                         
};

extern "C" {
    extern const void* const DAT_142dc2218[];
    extern const void* const DAT_142dd1448[];
}

void FUN_1418bb890(HkbTransitionEffect_1418d3e00* object);
void FUN_141872490(HkbGeneratorSub_1418d3e00* sub);

HkbTransitionEffect_1418d3e00* FUN_1418d3e00(HkbTransitionEffect_1418d3e00* object)
{
    FUN_1418bb890(object);
    object->vtable = DAT_142dc2218;
    FUN_141872490(&object->generatorSub);
    const void*& vtableSlot = object->vtable;
    vtableSlot = DAT_142dd1448;
    object->unk90 = 0;
    return object;
}
}   // namespace f4m_1418d3e00

// @f4 0x1418d3e40
namespace f4m_1418d3e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};


void FUN_1418a4df0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1418d3e40(Object* apArg1)
{
    if (apArg1->m90 != 0)
    {
        HkRemoveReference(apArg1->m90);
    }
    apArg1->m90 = 0;
    FUN_1418a4df0(apArg1);
}
}   // namespace f4m_1418d3e40

// @f4 0x1418d3ea0
namespace f4m_1418d3ea0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418d3ea0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d3ea0

// @f4 0x1418d3ed0
namespace f4m_1418d3ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418d3ed0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d3ed0

// @f4 0x1418d3f20
namespace f4m_1418d3f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418d3f20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d3f20

// @f4 0x1418d3ff0
namespace f4m_1418d3ff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418d3130(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418d3ff0(hkObj* self, uint32_t flags) {
    FUN_1418d3130(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418d3ff0
