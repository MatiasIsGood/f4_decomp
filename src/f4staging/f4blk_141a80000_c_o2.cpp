// src/f4staging/f4blk_141a80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a8c050
namespace f4m_141a8c050 {
struct Listener_141a8c050
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c050
{
    char unk000[0x100];
    Listener_141a8c050** listeners;  
    uint32_t listenerCount;          
};

void FUN_141a8c050(Owner_141a8c050* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener_141a8c050* listener = owner->listeners[index];
        listener->unk20(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c050

// @f4 0x141a8c0c0
namespace f4m_141a8c0c0 {
struct Listener_141a8c0c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c0c0
{
    char unk000[0x100];
    Listener_141a8c0c0** listeners;
    uint32_t listenerCount;
};

void FUN_141a8c0c0(Owner_141a8c0c0* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener_141a8c0c0* listener = owner->listeners[index];
        listener->unk38(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c0c0

// @f4 0x141a8c130
namespace f4m_141a8c130 {
struct Listener_141a8c130 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c130 {
    char unk00[0x100];
    Listener_141a8c130** listeners;
    uint32_t listenerCount;
};

void FUN_141a8c130(Owner_141a8c130* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index) {
        Listener_141a8c130* listener = owner->listeners[index];
        listener->unk40(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c130

// @f4 0x141a8c1a0
namespace f4m_141a8c1a0 {
class Child_141a8c1a0;

struct Parent_141a8c1a0
{
    uint8_t field00[0x100];
    Child_141a8c1a0** children;
    uint32_t childCount;
};

class Child_141a8c1a0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(Parent_141a8c1a0* parent);
};

void FUN_141a8c1a0(Parent_141a8c1a0* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    if (index < 0)
        return;

    do
    {
        Child_141a8c1a0* child = parent->children[index];
        child->unk48(parent);
        --index;
    } while (index >= 0);
}
}   // namespace f4m_141a8c1a0

// @f4 0x141a8c1f0
namespace f4m_141a8c1f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpBodyId
{
    uint32_t value;
};

namespace hknpTriggerEvent
{
    enum Status
    {
    };
}

struct TriggerEntry;

struct hknpCharacterProxyInternals
{
    uint8_t unknown000[0x100];
    TriggerEntry** entries;
    int triggerCount;
};

struct TriggerEntry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058(const hknpCharacterProxyInternals* object, hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status);
};

void FUN_141a8c1f0(const hknpCharacterProxyInternals* object, hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status)
{
    int count = object->triggerCount;
    if (count != 0)
    {
        for (int i = count - 1; i >= 0; --i)
        {
            object->entries[i]->unknown058(object, bodyId, index, status);
        }
    }
}
}   // namespace f4m_141a8c1f0

// @f4 0x141a8c2a0
namespace f4m_141a8c2a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpCharacterProxyListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a8c2a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpCharacterProxyListener*>::_pushBack(hkMemoryAllocator& alloc, hknpCharacterProxyListener* const& t);
}   // namespace f4m_141a8c2a0

// @f4 0x141a8c340
namespace f4m_141a8c340 {
// FUN_141a8c340: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141a8c340(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141a8c340(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141a8c340(const uint64_t& t);
}   // namespace f4m_141a8c340

// @f4 0x141a8c880
namespace f4m_141a8c880 {
// Layout fits the Havok surface constraint (plane, velocity, frictions, priority); names reasoned.
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

// Names reasoned from the function name.
struct hkSupportPlane
{
    void* pUnknown00;       // meaning unknown
    hkSurfaceConstraintInfo* m_constraint;
    void* pUnknown10;       // meaning unknown
};

struct hkSimplexSolverInfo
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
};

// src: PC_PDB_2019 0x141a8c880
void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info)
{
    for (int i = 0; i < info.m_numSupportPlanes - 1; i++)
    {
        for (int j = i + 1; j < info.m_numSupportPlanes; j++)
        {
            hkSupportPlane& a = info.m_supportPlanes[i];
            hkSupportPlane& b = info.m_supportPlanes[j];
            if (a.m_constraint->m_priority < b.m_constraint->m_priority)
                continue;
            if (a.m_constraint->m_priority == b.m_constraint->m_priority
                && a.m_constraint->m_velocity.lengthSquared3().isLess(b.m_constraint->m_velocity.lengthSquared3()))
                continue;
            hkSupportPlane t = a;
            a = b;
            b = t;
        }
    }
}
}   // namespace f4m_141a8c880

// @f4 0x141a8c970
namespace f4m_141a8c970 {
extern const float DAT_142d41390;

// src: PC_PDB_2019 0x141a8c970
int hkSimplexSolverSolveTest1d(const __m128* sci, const __m128* velocityIn)
{
    float eps = DAT_142d41390;
    __m128 e = _mm_shuffle_ps(_mm_load_ss(&eps), _mm_load_ss(&eps), 0);
    __m128 v = _mm_load_ps((const float*)velocityIn);
    v = _mm_mul_ps(_mm_sub_ps(v, sci[1]), sci[0]);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0)), _mm_shuffle_ps(v, v, 0xaa));
    int c = _mm_ucomilt_ss(sum, e);
    int result = 0;
    return result + c;
}
}   // namespace f4m_141a8c970
