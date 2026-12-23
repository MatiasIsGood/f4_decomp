// src/f4staging/f4blk_1414b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414b8000
namespace f4m_1414b8000 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, bool p2);

    union
    {
        uintptr_t m_next;   // 0x08 (low bits: flags)
        uint8_t m_nextFlags;
    };
    bool IsFlagged() const { return (m_nextFlags & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b8000
template <>
void hkSignal3<hknpWorld*, hknpBodyId, bool>::_fire(hknpWorld* p0, hknpBodyId p1, bool p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b8000

// @f4 0x1414b80e0
namespace f4m_1414b80e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 DAT_143828570;

void FUN_1414b80e0(const hknpMotion* object, hkVector4f& result)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, DAT_143828570);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    result.value = sum;
}
}   // namespace f4m_1414b80e0

// @f4 0x1414b8160
namespace f4m_1414b8160 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpIslandIdDiscriminant
{
};

// src: PC_PDB_2019 0x1414b8160
template <>
void hkArrayBase<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1414b8160

// @f4 0x1414b81b0
namespace f4m_1414b81b0 {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_1414b81b0
{
    uint32_t value;
};

struct HashTable_1414b81b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

HashSlot_1414b81b0* FUN_1414b81b0(HashTable_1414b81b0* table, HashSlot_1414b81b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414b1e40*)slot, key, (HashTable_1414b1e40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414b81b0

// @f4 0x1414b8200
namespace f4m_1414b8200 {
struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK
struct Rot3f {
    Vec4f column0;
    Vec4f column1;
    Vec4f column2;

    float operator()(int row, int col) const
    {
        return (&column0.x)[col * 4 + row];
    }
};

__declspec(align(16)) struct Quat4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK (hkMath::sqrt)
static float hkSqrt(const float r)
{
    const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
    return _mm_cvtss_f32(s);
}

// Sets the quaternion from an orthonormal rotation matrix.
// src: Havok 2014.1.0 SDK (hkQuaternion_setFromRotationFpu)
void FUN_14169aa80(Quat4f* quaternion, const Rot3f* r)
{
    const float trace = (*r)(0, 0) + (*r)(1, 1) + (*r)(2, 2);
    const float half = 0.5f;

    __declspec(align(16)) float v[4];
    if (trace > 0.0f) {
        float s = hkSqrt(trace + 1.0f);
        float t = half / s;
        v[0] = ((*r)(2, 1) - (*r)(1, 2)) * t;
        v[1] = ((*r)(0, 2) - (*r)(2, 0)) * t;
        v[2] = ((*r)(1, 0) - (*r)(0, 1)) * t;
        v[3] = half * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;

        if ((*r)(1, 1) > (*r)(0, 0))
            i = 1;
        if ((*r)(2, 2) > (*r)(i, i))
            i = 2;

        int j = next[i];
        int k = next[j];

        float s = hkSqrt((*r)(i, i) - ((*r)(j, j) + (*r)(k, k)) + 1.0f);
        float t = half / s;

        v[i] = half * s;
        v[3] = ((*r)(k, j) - (*r)(j, k)) * t;
        v[j] = ((*r)(j, i) + (*r)(i, j)) * t;
        v[k] = ((*r)(k, i) + (*r)(i, k)) * t;
    }

    _mm_store_ps(&quaternion->x, _mm_load_ps(v));
}
}   // namespace f4m_1414b8200

// @f4 0x1414b8390
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b8390 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    void _setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b8390
void hknpMotion::_setAngularVelocity(hkVector4f const& angVelocity){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocity);
}
}   // namespace f4m_1414b8390
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b8490
namespace f4m_1414b8490 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414b8490 (void hkArrayBase<struct hknpBodyIdPair>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

struct hknpBodyIdPair
{
    uint8_t unknown000[0x8];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpBodyIdPair>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414b8490

// @f4 0x1414b84f0
namespace f4m_1414b84f0 {
struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    unsigned char m_data[128];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_c8[0xc8];
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager) - sizeof(hknpMotionManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotionUnchecked(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414b84f0
hknpMotion& hknpWorld::accessMotionUnchecked(hknpMotionId motionId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace f4m_1414b84f0

// @f4 0x1414b8740
namespace f4m_1414b8740 {
struct Object;

struct Object
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
};

void FUN_1414b2500(void*);
void FUN_1414b2640(void*);

int FUN_1414b8740(Object* apArg1)
{
    FUN_1414b2500(&apArg1->m690);
    FUN_1414b2640(&apArg1->m690);
    return 0;
}
}   // namespace f4m_1414b8740

// @f4 0x1414b8780
namespace f4m_1414b8780 {
// addr: 0x1414b8780
// src: reasoned name

class Provider1414b8780
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void Prepare(void* arg);
};

struct Object1414b8780
{
    char pad[0x48];
    Provider1414b8780* provider;
};

extern "C" __m128 DAT_143828570;

void FUN_1414b8780(Object1414b8780* object, const __m128* source, __m128* target)
{
    object->provider->Prepare(object);
    __m128 delta = _mm_mul_ps(*source, DAT_143828570);
    __m128 upper = _mm_add_ps(target[1], delta);
    __m128 lower = _mm_sub_ps(target[0], delta);
    target[1] = upper;
    target[0] = lower;
}
}   // namespace f4m_1414b8780

// @f4 0x1414b88f0
namespace f4m_1414b88f0 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* FUN_1414b88f0(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1414b88f0

// @f4 0x1414b8940
namespace f4m_1414b8940 {
struct Arg2_1414b8940 { uint32_t v; };

struct SignalSlot_1414b8940 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8940() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8940 arg1) = 0;
};

struct Signal_1414b8940 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8940 arg1);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8940
void Signal_1414b8940::Fire(void* arg0, Arg2_1414b8940 arg1) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8940* cur = reinterpret_cast<SignalSlot_1414b8940*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8940* next = reinterpret_cast<SignalSlot_1414b8940*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8940

// @f4 0x1414b8a20
namespace f4m_1414b8a20 {
struct Arg2_1414b8a20 { uint32_t v; };

struct SignalSlot_1414b8a20 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8a20() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8a20 arg1, void* arg2) = 0;
};

struct Signal_1414b8a20 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8a20 arg1, void* arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8a20
void Signal_1414b8a20::Fire(void* arg0, Arg2_1414b8a20 arg1, void* arg2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8a20* cur = reinterpret_cast<SignalSlot_1414b8a20*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8a20* next = reinterpret_cast<SignalSlot_1414b8a20*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1, arg2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8a20

// @f4 0x1414b8b00
namespace f4m_1414b8b00 {
struct Arg2_1414b8b00 { uint32_t v; };

struct SignalSlot_1414b8b00 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8b00() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8b00 arg1, bool arg2) = 0;
};

struct Signal_1414b8b00 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8b00 arg1, bool arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8b00
void Signal_1414b8b00::Fire(void* arg0, Arg2_1414b8b00 arg1, bool arg2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8b00* cur = reinterpret_cast<SignalSlot_1414b8b00*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8b00* next = reinterpret_cast<SignalSlot_1414b8b00*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1, arg2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8b00

// @f4 0x1414b8c10
namespace f4m_1414b8c10 {
class hkSimdFloat32 {
public:
    hkSimdFloat32() {}
    float getReal() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf {
public:
    hkSimdFloat32 getAngleSr() const;
    float getAngle() const;
    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x1414b8c10
float hkQuaternionf::getAngle() const {
    return getAngleSr().getReal();
}
}   // namespace f4m_1414b8c10

// @f4 0x1414b8cb0
namespace f4m_1414b8cb0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    hknpBodyQualityLibrary const* getBodyQualityLibrary() const;

    unsigned char m_pad_0000[0x5D8];                         // +0x000
    hknpBodyQualityLibrary* m_qualityLibrary;                                                     // +0x5D8
    unsigned char m_pad_x[0x690 - 0x5E0];                    // +0x5E0
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1414b8cb0
hknpBodyQualityLibrary const* hknpWorld::getBodyQualityLibrary() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_qualityLibrary;
}
}   // namespace f4m_1414b8cb0

// @f4 0x1414b8d90
namespace f4m_1414b8d90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* FUN_1414d7700(void*, int, void*);
void FUN_14174e780(void*, void*);

void* FUN_1414b8d90(Object* apArg1, Object3* apArg2, void* apArg3)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = FUN_1414d7700(apArg1->m20, 0xf100, apArg3);
        if (result != 0)
        {
            FUN_14174e780(&result->m10, apArg3);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1414b8d90

// @f4 0x1414b8df0
namespace f4m_1414b8df0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* FUN_1414d7700(void*, int, void*);
void FUN_14174e640(void*, void*);

void* FUN_1414b8df0(Object* apArg1, Object3* apArg2, void* apArg3)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = FUN_1414d7700(apArg1->m20, 0xf100, apArg3);
        if (result != 0)
        {
            FUN_14174e640(&result->m10, apArg3);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1414b8df0

// @f4 0x1414b8e70
namespace f4m_1414b8e70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };

class hknpBody
{
public:
    char pad[0x90];
};

class hknpWorld
{
public:
    const hknpBody& getSimulatedBody(hknpBodyId bodyId) const;

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414b8e70
const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
    return m_bodies[bodyId.m_serialAndIndex];
}
}   // namespace f4m_1414b8e70

// @f4 0x1414b8ef0
namespace f4m_1414b8ef0 {
int FUN_141655100(void* source, void* dest, uint32_t size);

bool FUN_1414b8ef0(char* self)
{
    uint64_t value = 0;
    int result = FUN_141655100(self + 0x20, &value, 8);
    return result == 0;
}
}   // namespace f4m_1414b8ef0

// @f4 0x1414b8f60
#pragma push_macro("hkQuaternion_setFromRotationFpu")
namespace f4m_1414b8f60 {
// Keep the shared header's inline copy of this helper out of the way so the
// out-of-line definition below is the one that carries the real name.
#define hkQuaternion_setFromRotationFpu hkQuaternion_setFromRotationFpu_hdr
#undef hkQuaternion_setFromRotationFpu

// src: PC_PDB_2019 0x1414b8f60

void hkQuaternion_setFromRotationFpu(const hkRotationf& r, hkVector4f& vec)
{
    const hkFloat32 trace = r(0,0) + r(1,1) + r(2,2);
    const hkFloat32 half = hkFloat32(0.5f);
    __declspec(align(16)) hkFloat32 v[4];
    if( trace > hkFloat32(0) )
    {
        hkFloat32 s = hkMath::sqrt( trace + hkFloat32(1) );
        hkFloat32 t = half / s;
        v[0] = (r(2,1)-r(1,2)) * t;
        v[1] = (r(0,2)-r(2,0)) * t;
        v[2] = (r(1,0)-r(0,1)) * t;
        v[3] = half * s;
    }
    else
    {
        const int next[] = {1,2,0};
        int i=0;
        if(r(1,1) > r(0,0)) i=1;
        if(r(2,2) > r(i,i)) i=2;
        int j = next[i];
        int k = next[j];
        hkFloat32 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkFloat32(1));
        hkFloat32 t = half / s;
        v[i] = half * s;
        v[3] = (r(k,j)-r(j,k)) * t;
        v[j] = (r(j,i)+r(i,j)) * t;
        v[k] = (r(k,i)+r(i,k)) * t;
    }
    vec.load<4>(v);
}
}   // namespace f4m_1414b8f60
#pragma pop_macro("hkQuaternion_setFromRotationFpu")
