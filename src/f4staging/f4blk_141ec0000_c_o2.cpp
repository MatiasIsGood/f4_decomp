// src/f4staging/f4blk_141ec0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ecc030
namespace f4m_141ecc030 {
struct hkContainerHeapAllocator
{
    virtual void firstSlot();
    virtual void secondSlot();
    virtual void thirdSlot();
    virtual void fourthSlot();
    virtual void bufFree(void* apData, int aByteCount);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

inline hkContainerHeapAllocator& GetAllocator_141ecc030() { return DAT_14382a4d0; }

struct Object_141ecc030
{
    char pad00[0x58];
    void* m_data;               // 0x58
    int m_size;                 // 0x60
    int m_capacityAndFlags;     // 0x64
};

void FUN_14171ccb0(Object_141ecc030* self);

void FUN_141ecc030(Object_141ecc030* self)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        GetAllocator_141ecc030().bufFree(self->m_data, 8 * (self->m_capacityAndFlags & 0x3fffffff));
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    FUN_14171ccb0(self);
}
}   // namespace f4m_141ecc030

// @f4 0x141ecc090
namespace f4m_141ecc090 {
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

void FUN_141ecc090(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecc090

// @f4 0x141ecc0c0
namespace f4m_141ecc0c0 {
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

void FUN_141ecc0c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecc0c0

// @f4 0x141ecc110
namespace f4m_141ecc110 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbAttributeModifier
{
    struct Assignment
    {
        int m_attributeIndex;
        float m_attributeValue;
    };
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141ecc110
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>&
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbAttributeModifier::Assignment T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(DAT_14382a4d0, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace f4m_141ecc110

// @f4 0x141ecc2a0
namespace f4m_141ecc2a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141ecc2a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ecc2a0

// @f4 0x141ecc300
namespace f4m_141ecc300 {
struct HashSlot_141ecc300
{
    uint32_t value;
};

struct HashTable_141ecc300
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141ecc300* slot, void* key, HashTable_141ecc300* table, int capacity, int mode);

HashSlot_141ecc300* FUN_141ecc300(HashTable_141ecc300* table, HashSlot_141ecc300* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ecc300

// @f4 0x141ecc360
namespace f4m_141ecc360 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141ecc360 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141ecc360 DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141ecc360 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_141ecc360(PointerArray_141ecc360* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141ecc360* allocator = &DAT_14382a4d0;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ecc360

// @f4 0x141ecc3f0
namespace f4m_141ecc3f0 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
class hkbAttributeModifier {
public:
    struct Assignment {
        int m_attributeIndex;
        float m_attributeValue;
    };
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    void reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkArrayUtilT {
template <typename T>
inline void copy(T* dst, const T* src, int n) {
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}
template <typename T>
inline void constructWithArray(T* dst, int n, const T* src) {
    for (int i = 0; i < n; ++i)
        new (dst + i) T(src[i]);
}
}

// src: PC_PDB_2019 0x141ecc3f0
template <>
hkArrayBase<hkbAttributeModifier::Assignment>& hkArrayBase<hkbAttributeModifier::Assignment>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbAttributeModifier::Assignment>& a) {
    const int newSize = a.getSize();
    const int copiedSize = newSize > m_size ? m_size : newSize;
    reserve(alloc, newSize);
    hkArrayUtilT::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilT::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141ecc3f0

// @f4 0x141ecc500
namespace f4m_141ecc500 {
// src: PC_PDB_2019 0x141ecc500
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect

enum hkbNodeType {
    HKB_NODE_TYPE_TRANSITION_EFFECT = 0x30
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
    hkbTransitionEffect(hkbNodeType type) throw();
    char m_pad[168 - 8];
};

__declspec(align(16)) struct hkVector4f {
    hkVector4f() {}
    float x, y, z, w;
};

struct hkQuaternionf {
    hkQuaternionf() {}
    hkVector4f m_vec;
};

struct hkQsTransformf;
struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkBool {
    char m_bool;
    hkBool() {}
    hkBool(bool b) throw() : m_bool(b ? 1 : 0) {}
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    hkbBlendingTransitionEffect() throw();

    float m_duration;
    float m_toGeneratorStartTimeFraction;
    uint16_t m_flags;
    int8_t m_endMode;
    int8_t m_blendCurve;
    int16_t m_alignmentBone;

    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;

    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;

    float m_timeRemaining;
    float m_timeInTransition;
    int8_t m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
};

// src: PC_PDB_2019 0x141ecc500
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect() throw()
    : hkbTransitionEffect(static_cast<hkbNodeType>(0x30))
    , m_duration(0.0f)
    , m_toGeneratorStartTimeFraction(0.0f)
    , m_flags(0)
    , m_endMode(0)
    , m_blendCurve(0)
    , m_alignmentBone(-1)
    , m_characterPoseAtBeginningOfTransition()
    , m_timeRemaining(0.0f)
    , m_timeInTransition(0.0f)
    , m_toGeneratorSelfTranstitionMode(-1)
    , m_initializeCharacterPose(false)
    , m_alignThisFrame(false)
{
}
}   // namespace f4m_141ecc500

// @f4 0x141ecc580
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ecc580 {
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

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types of 0x141ecc580)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

    // src: PC_PDB_2019 0x141ecc580
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
};

// src: PC_PDB_2019 0x141ecc580
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte) :
    hkbTransitionEffect(bte), m_duration(bte.m_duration), m_toGeneratorStartTimeFraction(bte.m_toGeneratorStartTimeFraction),
    m_flags(bte.m_flags), m_endMode(bte.m_endMode), m_blendCurve(bte.m_blendCurve), m_alignmentBone(bte.m_alignmentBone),
    m_timeRemaining(0.0f), m_timeInTransition(0.0f), m_toGeneratorSelfTranstitionMode(static_cast<SelfTransitionMode>(-1)),
    m_initializeCharacterPose(false), m_alignThisFrame(false)
{
}
}   // namespace f4m_141ecc580
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecc630
namespace f4m_141ecc630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    char pad8[0xa0];
    float ma8; // +0xa8
    int32_t mac; // +0xac
    short mb0; // +0xb0
    uint8_t mb2; // +0xb2
    unsigned char mb3; // +0xb3
    int16_t mb4; // +0xb4
    uint8_t padb6[0x6a];
    void* m120; // +0x120
    int m128; // +0x128
    unsigned int m12c; // +0x12c
    void* m130; // +0x130
    uint8_t m138;
    uint8_t m138_hi; // +0x138
    unsigned char m13a; // +0x13a
};

extern uint8_t DAT_142e9db18[];
void FUN_1419bdb10(void*, unsigned int, uint16_t, int) throw();
void* FUN_141ecc630(Object* __restrict apArg1, float apArg2, short apArg3, int apArg4)
{
    FUN_1419bdb10(apArg1, 0x30, apArg3, apArg4);
    apArg1->ma8 = apArg2;
    apArg1->m0 = DAT_142e9db18;
    (&apArg1->mac)[0] = 0;
    apArg1->mb0 = apArg3;
    (&apArg1->mb2)[0] = apArg4;
    apArg1->mb3 = 0;
    (&apArg1->mb4)[0] = 0xffffu;
    apArg1->m120 = 0;
    apArg1->m128 = 0;
    apArg1->m12c = 0x80000000;
    (&apArg1->m130)[0] = 0;
    apArg1->m138 = 0xff; (&apArg1->m138_hi)[0] = 0x0;
    (&apArg1->m13a)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ecc630

// @f4 0x141ecc6e0
namespace f4m_141ecc6e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8a];
    unsigned char m8a; // +0x8a
    uint8_t pad8b[0x15];
    void* ma0; // +0xa0
    int ma8; // +0xa8
    uint8_t padac[0x84];
    float m130; // +0x130
    int m134; // +0x134
    unsigned char m138; // +0x138
    uint8_t pad139[0x1];
    uint8_t m13a;
    uint8_t m13a_hi; // +0x13a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x88];
    Object4* m88; // +0x88
};

struct Object4
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

unsigned char FUN_1419bde80(float, void*, void*);

void FUN_141ecc6e0(Object* apArg1, Object2* apArg2)
{
    apArg1->m13a = 0x1; apArg1->m13a_hi = 0x0;
    if (1.1920929e-07f > (&apArg1->m130)[0])
    {
        int value = apArg1->ma8;
        void* value2 = apArg1->ma0;
        apArg1->m134 = 0;
        (*(int*)&apArg1->m130) = value;
        apArg1->m138 = FUN_1419bde80(1.1920929e-07f, apArg2, value2);
    }
    apArg1->m8a = apArg2->m0->m88->m28;
}
}   // namespace f4m_141ecc6e0

// @f4 0x141ecc760
namespace f4m_141ecc760 {
void FUN_141ecd550(void*, void*, void*, void*);

void FUN_141ecc760(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141ecd550(apArg1, apArg2, apArg3, apArg1);
}
}   // namespace f4m_141ecc760

// @f4 0x141ecc770
namespace f4m_141ecc770 {
struct Object;

struct Object
{
    uint8_t pad0[0x128];
    int m128; // +0x128
    uint8_t pad12c[0x4];
    int m130; // +0x130
    uint8_t pad134[0x5];
    unsigned char m139; // +0x139
};


int FUN_141ecc770(Object* apArg1)
{
    apArg1->m130 = 0;
    apArg1->m128 = 0;
    apArg1->m139 = 0;
    return 0;
}
}   // namespace f4m_141ecc770

// @f4 0x141ecc790
namespace f4m_141ecc790 {
struct hkbNodeChildInfo {
    void* m_node;
    void* m_syncInfo;
    bool m_ignoreEvents;
    bool m_isSync;
    bool m_isEcho;
    hkUint8 m_flags;

    __forceinline hkbNodeChildInfo()
        : m_node(0)
        , m_syncInfo(0)
        , m_ignoreEvents(false)
        , m_isSync(false)
        , m_isEcho(false)
        , m_flags(0)
    {}
};

class hkbTransitionEffect {
protected:
    int getEventMode();
public:
    hkUint8 m_header[0x98];
    void* m_fromGenerator;
    void* m_toGenerator;
    hkUint8 m_mid[0x8];
    hkUint8 m_flags;
    hkUint8 m_tail[0x87];
    hkUint8 m_selfTransitionMode;

    void getChildren(int flags, hkArray<hkbNodeChildInfo>** outPtr);
};

struct hkChildArray : public hkArray<hkbNodeChildInfo> {
    __forceinline void setSizeExact(int n) {
        if (this->getCapacity() < n) {
            int cap2 = 2 * this->getCapacity();
            int newCap = (cap2 > n) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator().get(this), this, newCap, (int)sizeof(hkbNodeChildInfo));
        }
        int curSize = this->m_size;
        hkbNodeChildInfo* p = this->m_data + curSize;
        int count = n - curSize;
        for (int i = 0; i < count; ++i) {
            new (p + i) hkbNodeChildInfo();
        }
        this->m_size = n;
    }
};

void hkbTransitionEffect::getChildren(int flags, hkArray<hkbNodeChildInfo>** outPtr) {
    if ((flags & 1) == 0) {
        return;
    }

    static_cast<hkChildArray*>(*outPtr)->setSizeExact(1);
    (**outPtr)[0].m_node = m_toGenerator;
    (**outPtr)[0].m_isSync = (m_selfTransitionMode == 2);

    if (m_fromGenerator != m_toGenerator) {
        static_cast<hkChildArray*>(*outPtr)->setSizeExact(2);
        (**outPtr)[1].m_node = m_fromGenerator;
        (**outPtr)[1].m_isSync = false;
        if (m_flags & 2) {
            (**outPtr)[0].m_isEcho = true;
            (**outPtr)[1].m_isEcho = true;
        }
    }

    int eventMode = getEventMode();
    bool ignoreFrom = (eventMode == 2);
    bool ignoreTo = (eventMode == 3);
    if (ignoreFrom || ignoreTo) {
        if (m_fromGenerator != m_toGenerator) {
            (**outPtr)[0].m_ignoreEvents = ignoreTo;
            (**outPtr)[1].m_ignoreEvents = ignoreFrom;
        } else {
            (**outPtr)[0].m_ignoreEvents = false;
        }
    }
}
}   // namespace f4m_141ecc790

// @f4 0x141ecc990
namespace f4m_141ecc990 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ecc580(uint64_t, uint64_t);

void FUN_141ecc990(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x140));
  if (value1 == 0) {
    return;
  }
  FUN_141ecc580((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecc990

// @f4 0x141ecca50
namespace f4m_141ecca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
    void* ma0; // +0xa0
};


bool FUN_141ecca50(Object* apArg1)
{
    return (apArg1->m98 == apArg1->ma0);
}
}   // namespace f4m_141ecca50

// @f4 0x141ecca70
namespace f4m_141ecca70 {
void FUN_141eccaf0(void*, void*, void*);

void FUN_141ecca70(void* apArg1, void* apArg2)
{
    FUN_141eccaf0(apArg1, apArg2, apArg1);
}
}   // namespace f4m_141ecca70

// @f4 0x141eccad0
namespace f4m_141eccad0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float FUN_141eccad0(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141eccad0

// @f4 0x141eccae0
namespace f4m_141eccae0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float FUN_141eccae0(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141eccae0
