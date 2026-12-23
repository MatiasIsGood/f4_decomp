// src/f4staging/f4blk_1418b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <limits.h>

// @f4 0x1418b33e0
namespace f4m_1418b33e0 {
struct hkContainerHeapAllocator
{
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    uint64_t unk00[3];
};

struct hkReferencedObject
{
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteReferencedObject();

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldVal;
            long newVal;
            do
            {
                oldVal = m_refAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refAndFlags, newVal, oldVal) != oldVal);

            if (static_cast<uint16_t>(newVal) == 0)
            {
                deleteReferencedObject();
            }
        }
    }
};

struct TriggerEntry
{
    uint64_t unk00;
    uint64_t unk08;
    hkReferencedObject* payload;

    void Clear()
    {
        if (payload)
        {
            payload->removeReference();
        }
        payload = 0;
    }
};

template <class T>
void destructArray(T* data, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
    {
        data[i].Clear();
    }
}

class hkbAnimationBindingWithTriggers
{
public:
    uint64_t unk00;
    uint64_t unk08;
    void* m_binding;
    TriggerEntry* m_triggersData;
    int32_t m_triggersSize;
    int32_t m_triggersCapacityAndFlags;

    void clearTriggers()
    {
        destructArray(m_triggersData, m_triggersSize);
        m_triggersSize = 0;
    }
};

class hkbAnimationBindingSet
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbAnimationBindingWithTriggers** m_bindingsData;
    int32_t m_bindingsSize;
    int32_t m_bindingsCapacityAndFlags;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingWithTriggers* binding,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingSet* animationBindingSet,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b33e0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbAnimationBindingSet* animationBindingSet,
    hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap)
{
    int32_t numBindings = animationBindingSet->m_bindingsSize;
    for (int32_t i = 0; i < numBindings; ++i)
    {
        hkbAnimationBindingWithTriggers* binding = animationBindingSet->m_bindingsData[i];
        binding->clearTriggers();
        if (binding->m_binding != 0)
        {
            convertAnnotationsToTriggers(binding, annotationToEventIdMap);
        }
    }
}
}   // namespace f4m_1418b33e0

// @f4 0x1418b34e0
namespace f4m_1418b34e0 {
struct PhysicsWorld;
struct PhysicsBody
{
    uint8_t bodyState[0xc0];
    PhysicsWorld* world;
};
struct CollisionObject
{
    uint8_t objectState[0x43];
    uint8_t type;
};
struct OverlapEntry
{
    CollisionObject* object;
    uintptr_t contact;
};

struct PhysicsAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern PhysicsAllocator DAT_14382a4c8;

struct OverlapArray
{
    OverlapEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    OverlapArray() : entries(0), count(0), capacityAndFlags(INT_MIN) {}

    void ClearAndFree()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            PhysicsAllocator* allocator = &DAT_14382a4c8;
            allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(OverlapEntry)));
        }
    }
};

void FUN_1418821c0(PhysicsWorld* world, PhysicsBody* body, int32_t queryType, OverlapArray* overlaps);
void FUN_1418ac940(CollisionObject* object);

void FUN_1418b34e0(PhysicsBody* body)
{
    OverlapArray overlaps;
    FUN_1418821c0(body->world, body, 4, &overlaps);
    ptrdiff_t remaining = overlaps.count;
    if (remaining > 0)
    {
        size_t index = 0;
        do
        {
            CollisionObject* object = overlaps.entries[index].object;
            if (object->type == 4)
                FUN_1418ac940(object);
            ++index;
        } while (--remaining != 0);
    }
    overlaps.ClearAndFree();
}
}   // namespace f4m_1418b34e0
