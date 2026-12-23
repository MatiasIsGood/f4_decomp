// src/f4staging/f4blk_1414d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1414d3120
namespace f4m_1414d3120 {
// src: PC_PDB_2019 0x1414d3120  hknpBodyManager::destroyBody (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpShape : public hkReferencedObject
{
};

extern hkBool DAT_14382a1de;   // shape reference counting enabled

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
    };

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_pad50[0x90 - 0x50];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
            DESTROY = 1 << 4,
        };
        void clear();

        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

    void destroyBody(hknpBodyId bodyId);

    __forceinline ScheduledBodyChange& getOrCreateScheduledBodyChange(hknpBodyId bodyId)
    {
        int& changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
        if (changeIndex != 0x7fffffff)
        {
            return m_scheduledBodyChanges[changeIndex];
        }
        changeIndex = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }


    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_pad20[0x5c - 0x20];
    hkUint32 m_numMarkedBodies;
    hkUint8 m_pad60[0x88 - 0x60];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
};

void hknpBodyManager::destroyBody(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    body.m_flags.clear(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED | hknpBody::IS_ACTIVE);
    if (body.m_shape && DAT_14382a1de)
    {
        body.m_shape->removeReference();
    }

    ScheduledBodyChange& change = getOrCreateScheduledBodyChange(bodyId);
    change.m_scheduledBodyFlags.orWith(ScheduledBodyChange::DESTROY);
    m_numMarkedBodies++;
}
}   // namespace f4m_1414d3120

// @f4 0x1414d3240
namespace f4m_1414d3240 {
struct ConstraintId_1414d3240
{
    unsigned int m_value;
};

struct Constraint_1414d3240
{
    ConstraintId_1414d3240 id;
    ConstraintId_1414d3240 next;
    char pad08[0x30];
};

void FUN_1414cf4a0(Constraint_1414d3240*, unsigned int);

struct ConstraintManager_1414d3240
{
    void* m_world;
    Constraint_1414d3240* m_constraintBuffer;
    unsigned int m_capacity;
    char m_constraintBufferIsUserOwned;
    ConstraintId_1414d3240 m_firstDestroyedConstraintId;
    ConstraintId_1414d3240 m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    ConstraintId_1414d3240 m_peakConstraintId;
};

// src: PC_PDB_2019 0x1414d3240
void FUN_1414d3240(ConstraintManager_1414d3240* manager, ConstraintId_1414d3240 id)
{
    Constraint_1414d3240* constraint = &manager->m_constraintBuffer[id.m_value];
    FUN_1414cf4a0(constraint, 0);
    constraint->id.m_value = 0x7fffffff;
    constraint->next = manager->m_firstDestroyedConstraintId;
    (&manager->m_firstDestroyedConstraintId)[0] = id;
    ++manager->m_numDestroyedConstraints;
    --manager->m_numAllocatedConstraints;
}
}   // namespace f4m_1414d3240

// @f4 0x1414d3290
namespace f4m_1414d3290 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason { enum Enum { eInvalid = -1 }; };

class hknpShapeKeyArrayCacheCdDetector {
public:
    virtual void FUN_1414d3290(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* __restrict cdBodyA,
        hknpCdBodyBase* __restrict cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d3290
void hknpShapeKeyArrayCacheCdDetector::FUN_1414d3290(
    hknpSimulationThreadContext const&,
    hknpModifierSharedData const&,
    hknpCollisionCache*,
    hknpCollisionCacheStream*,
    hknpCollisionCacheStream*,
    hknpCdBodyBase* __restrict,
    hknpCdBodyBase* __restrict,
    hknpCollisionCacheDestructReason::Enum) {}
}   // namespace f4m_1414d3290

// @f4 0x1414d32a0
namespace f4m_1414d32a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason
{
    enum Enum { kUnknown = 0 };
};

class hknpShapeKeyArrayCacheCdDetector
{
public:
    virtual void destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCollisionCache* cacheToDestruct,
                                         hknpCollisionCacheStream* childCdCacheStream,
                                         hknpCollisionCacheStream* childCdCacheStreamPpu,
                                         hknpCdBodyBase* __restrict cdBodyA,
                                         hknpCdBodyBase* __restrict cdBodyB,
                                         hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d32a0
void hknpShapeKeyArrayCacheCdDetector::destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                                               hknpModifierSharedData const& sharedData,
                                                               hknpCollisionCache* cacheToDestruct,
                                                               hknpCollisionCacheStream* childCdCacheStream,
                                                               hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                               hknpCdBodyBase* __restrict cdBodyA,
                                                               hknpCdBodyBase* __restrict cdBodyB,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace f4m_1414d32a0

// @f4 0x1414d32b0
namespace f4m_1414d32b0 {
class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint8 m_header[0x20];         // +0x00
        hkUint8 m_data[0xfe0];          // +0x20
    };
    struct Stream
    {
        void* m_allocator;          // +0x00
        int m_numTotalElements;     // +0x08
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:

        __forceinline void* reserve(int numBytes)
        {
            const int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= 0xfe0)
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        Stream* m_blockStream;          // +0x00
        Block* m_currentBlock;          // +0x08
        int m_currentByteLocation;      // +0x10
        int m_currentBlockNumElems;     // +0x14
    };

    struct Range
    {
        void setEndPoint(const Writer* __restrict it);
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict it)
        {
            const hkUint16 byteLocation = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = it->m_currentBlock;
            m_startByteLocation = byteLocation;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // +0x00
        hkUint16 m_startByteLocation;       // +0x08
        hkUint16 m_startBlockNumElements;   // +0x0a
        int m_numElements;                  // +0x0c
    };

    struct __declspec(align(16)) LinkedRange : public Range
    {
        __forceinline void appendPersistentRange(Writer* __restrict writer, const LinkedRange& range)
        {
            LinkedRange* __restrict r = (LinkedRange*)writer->reserve(sizeof(LinkedRange));
            *r = range;
            if (isEmpty()) {
                *this = *r;
            } else {
                r->m_next = m_next;
                m_next = r;
            }
            writer->advance(sizeof(LinkedRange));
        }
        LinkedRange* m_next;                // +0x10
    };
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;     // +0x10
};

class hknpCommandGrid
{
public:
    __forceinline void addRange(hkBlockStreamBase::Writer& writer, int index, const hkBlockStreamBase::LinkedRange& range)
    {
        hkBlockStreamBase::LinkedRange& entry = m_entries[index];
        if (entry.isEmpty())
            entry = range;
        else
            entry.appendPersistentRange(&writer, range);
    }
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext
{
public:
    void endCommands(int gridEntryIndex) const;

    char m_pad[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;                    // +0x3a0
    hknpCommandGrid* m_commandGrid;                                 // +0x3a8
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange; // +0x3b0
};

// src: PC_PDB_2019 0x1414d32b0
void hknpSimulationThreadContext::endCommands(int gridEntryIndex) const
{
    hkBlockStreamBase::LinkedRange* range = &m_currentGridEntryRange;
    range->setEndPoint(&m_commandWriter->m_writer);
    hkBlockStreamBase::Writer* writer = &m_commandWriter->m_writer;
    if (!range->isEmpty())
        m_commandGrid->addRange(*writer, gridEntryIndex, *range);
    range->setStartPoint(&m_commandWriter->m_writer);
}
}   // namespace f4m_1414d32b0

// @f4 0x1414d33e0
namespace f4m_1414d33e0 {
// hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy
// src: PDB 1.10.155 0x1414d33e0

struct hknpBodyIdPair
{
    uint32_t bodyId;
    uint32_t pad;
};

class hkMemoryAllocator;

// Returned by value through a hidden pointer, as the original's call site shows.
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult&) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArray
{
    hknpBodyIdPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpBodyIdPair* FUN_1414d33e0(hkArray* array, int n)
{
    int oldSize = array->m_size;
    int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & 0x3FFFFFFF) < newSize)
    {
        int grown = (array->m_capacityAndFlags & 0x3FFFFFFF) * 2;
        if (newSize < grown)
            newSize = grown;
        hkArrayUtil::_reserve(DAT_14382a4d0, array, newSize, sizeof(hknpBodyIdPair));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace f4m_1414d33e0

// @f4 0x1414d3450
namespace f4m_1414d3450 {
class Object_1414d2b60;

struct PairEntry_1414d3450
{
    void* unk00;
    uint64_t unk08;
};

struct PairEntryArray_1414d3450
{
    PairEntry_1414d3450* data;
    int32_t size;
    uint32_t flags;
};

extern Object_1414d2b60 DAT_14382a4d0;

void FUN_1414d7200(void* lock, PairEntryArray_1414d3450* array, uint32_t count);

PairEntry_1414d3450* FUN_1414d3450(PairEntryArray_1414d3450* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x10);

    PairEntry_1414d3450* entry = array->data + array->size;
    if (entry != 0)
        entry->unk00 = 0;

    return array->data + array->size++;
}
}   // namespace f4m_1414d3450

// @f4 0x1414d34b0
namespace f4m_1414d34b0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

class hkMatrix3f
{
public:
    void setZero()
    {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }

    void setIdentity()
    {
        m_col0.m_quad = DAT_143828620.m_quad;
        m_col1.m_quad = DAT_143828630.m_quad;
        m_col2.m_quad = DAT_143828640.m_quad;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }

    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d34b0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkMassElement& hkArray<hkMassElement, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1414d34b0

// @f4 0x1414d3550
namespace f4m_1414d3550 {
// FUN_1414d3550: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void FUN_1414d3550(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::FUN_1414d3550(void* argument)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(argument);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace f4m_1414d3550

// @f4 0x1414d3620
namespace f4m_1414d3620 {
struct ListNode_1414d3620;

struct ListNodeVtbl_1414d3620 {
    void* (*unk00)(ListNode_1414d3620* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3620* self, void* a, void* b);
};

struct ListNode_1414d3620 {
    ListNodeVtbl_1414d3620* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d3620(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3620* node = (ListNode_1414d3620*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3620*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3620

// @f4 0x1414d36f0
namespace f4m_1414d36f0 {
struct ListNode_1414d36f0;

struct ListNodeVtbl_1414d36f0 {
    void* (*unk00)(ListNode_1414d36f0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d36f0* self, void* a, void* b);
};

struct ListNode_1414d36f0 {
    ListNodeVtbl_1414d36f0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d36f0(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d36f0* node = (ListNode_1414d36f0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d36f0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d36f0

// @f4 0x1414d37c0
namespace f4m_1414d37c0 {
struct ListNode_1414d37c0;

struct ListNodeVtbl_1414d37c0 {
    void* (*unk00)(ListNode_1414d37c0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d37c0* self, void* a, void* b);
};

struct ListNode_1414d37c0 {
    ListNodeVtbl_1414d37c0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d37c0(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d37c0* node = (ListNode_1414d37c0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d37c0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d37c0

// @f4 0x1414d3890
namespace f4m_1414d3890 {
struct ListNode_1414d3890;

struct ListNodeVtbl_1414d3890 {
    void* (*unk00)(ListNode_1414d3890* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3890* self, void* a, void* b);
};

struct ListNode_1414d3890 {
    ListNodeVtbl_1414d3890* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d3890(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3890* node = (ListNode_1414d3890*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3890*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3890

// @f4 0x1414d3960
namespace f4m_1414d3960 {
struct ListNode_1414d3960;

struct ListNodeVtbl_1414d3960 {
    void* (*unk00)(ListNode_1414d3960* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3960* self, void* a, void* b);
};

struct ListNode_1414d3960 {
    ListNodeVtbl_1414d3960* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_1414d3960(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3960* node = (ListNode_1414d3960*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3960*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3960

// @f4 0x1414d3a30
namespace f4m_1414d3a30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire_1414d3a30(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414d3a30
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire_1414d3a30(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d3a30

// @f4 0x1414d3b10
namespace f4m_1414d3b10 {
class hknpWorld;

struct hknpMotionId
{
    unsigned int value;
};

// src: reasoned (Havok signal slot layout)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    unsigned int hasNoSubscription() const { return (unsigned int)((uint64_t)m_next & (uint64_t)3); }
    hkSlot* getNext() const { return (hkSlot*)((uint64_t)m_next & ~(uint64_t)3); }

    hkSlot* m_next;
};

template <typename P0, typename P1>
struct hkSignal2Slot : hkSlot
{
    virtual void call(P0 p0, P1 p1) = 0;
};

template <typename P0, typename P1>
struct hkSignal2
{
    hkSlot* m_slots;
};

// hkSignal2<hknpWorld*, hknpMotionId>::fire  // src: PC_PDB_2019 0x1414d3b10
void FUN_1414d3b10(hkSignal2<hknpWorld*, hknpMotionId>* self, hknpWorld* p0, hknpMotionId p1)
{
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)2);
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots | (uint64_t)1);

    hkSlot** prev = &self->m_slots;
    hkSlot* slot = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
    if (slot)
    {
        do
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
            }
            else
            {
                static_cast<hkSignal2Slot<hknpWorld*, hknpMotionId>*>(slot)->call(p0, p1);
                // The callback may have unsubscribed the slot, so check it again.
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        } while (slot);
    }
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
}
}   // namespace f4m_1414d3b10

// @f4 0x1414d3bf0
namespace f4m_1414d3bf0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3bf0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3bf0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3bf0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d3bf0

// @f4 0x1414d3cd0
namespace f4m_1414d3cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3cd0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3cd0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3cd0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d3cd0

// @f4 0x1414d3db0
namespace f4m_1414d3db0 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3db0
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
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
}   // namespace f4m_1414d3db0

// @f4 0x1414d3e80
namespace f4m_1414d3e80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d3e80(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d3e80(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3e80
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d3e80(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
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
            slot->fire_1414d3e80(p0, p1, p2);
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
}   // namespace f4m_1414d3e80
