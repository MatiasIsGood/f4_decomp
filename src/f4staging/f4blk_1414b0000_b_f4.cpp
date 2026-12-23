// src/f4staging/f4blk_1414b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>

// @f4 0x1414bbf50
namespace f4m_1414bbf50 {
class hkMemoryAllocator
{
  public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &) = 0;
    virtual void bufFree(void *, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator &get(const void *);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator &hkContainerHeapAllocator::get(const void *)
{
    return *reinterpret_cast<hkMemoryAllocator *>(&DAT_14382a4d0);
}

class hkBool
{
  public:
    unsigned char m_bool;
    __forceinline hkBool()
    {
    }
    __forceinline hkBool(bool value) : m_bool(value)
    {
    }
    __forceinline hkBool(const hkBool &other) : m_bool(other.m_bool)
    {
    }
    __forceinline void operator=(bool value)
    {
        m_bool = value;
    }
    __forceinline void operator=(const hkBool &other)
    {
        m_bool = other.m_bool;
    }
    __forceinline operator bool() const
    {
        return m_bool != 0;
    }
};

namespace hkTrait
{
template <bool Value> struct TraitBool
{
};
} // namespace hkTrait
template <class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template <> struct hkIsPodType<unsigned int>
{
    typedef hkTrait::TraitBool<true> type;
};
template <class T> struct hkIsPodType<T *>
{
    typedef hkTrait::TraitBool<true> type;
};
struct hkArrayUtil
{
    template <class T> static __forceinline void destruct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void destruct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
};
class hkBaseObject
{
  public:
    __forceinline virtual ~hkBaseObject()
    {
    }
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
  public:
    __forceinline virtual ~hkReferencedObject()
    {
    }
    virtual const hkClass *getClassType() const;

  protected:
    virtual void deleteThisReferencedObject() const;

  public:
    union {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
    {
    }

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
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
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }
};

template <class T> class hkRefPtr
{
  public:
    T *m_ptr;
    __forceinline hkRefPtr() : m_ptr(0)
    {
    }
    __forceinline hkRefPtr(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T *operator->() const
    {
        return m_ptr;
    }
    __forceinline T *val() const
    {
        return m_ptr;
    }

    __forceinline hkRefPtr &operator=(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = pointer;
        return *this;
    }
};

template <class T> class hkArrayBase
{
  public:
    T *m_data;
    int m_size, m_capacityAndFlags;
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }
};
template <class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
  public:
    __forceinline ~hkArray()
    {
        clearAndDeallocate();
    }
    __forceinline void clearAndDeallocate()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};
typedef hkVector4f hkVector4;
struct __declspec(align(16)) hkSimdFloat32
{
    __m128 m_real;
};
struct hkAabb
{
    hkVector4f m_min, m_max;
};
template <class Enum, class Storage> struct hkEnum
{
    Storage m_storage;
};
template <class Storage, int Invalid, class Discriminant> struct hkHandle
{
    Storage m_value;
};
class hknpConstraintIdDiscriminant;
struct hknpBodyId
{
    unsigned int m_value;
};
struct hknpMotionId
{
    unsigned int m_value;
};
struct hknpContactSolverType
{
    enum Enum
    {
        CONTACT_SOLVER_NONE
    };
};
struct hknpWorldCinfo
{
    enum SimulationType
    {
        SIMULATION_NONE
    };
    enum LeavingBroadPhaseBehavior
    {
        LEAVING_NONE
    };
};
struct hknpShapeSignals
{
    enum MutationFlagsEnum
    {
        MUTATION_NONE
    };
};
class hknpWorld;
class hknpBodyManager;
class hknpMotionManager;
class hknpConstraintManager;
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkAabb16;
class hkStringPtr;
class hknpShape;
class hknpBodyCinfo;
class hknpMotionCinfo;
class hknpConstraintCinfo;
class hknpSolverData;
class hknpStepInput;
class hknpSimulationContext;
template <class T, class U> class hkMap
{
  public:
    struct Pair
    {
        T m_key;
        U m_value;
    };
    Pair *m_element;
    int m_numElems, m_hashMod;
};
template <class T> struct hkBitFieldStorage
{
    T m_words;
    int m_numBits;
};
template <class T> class hkBitFieldBase
{
  public:
    T m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
template <class T, unsigned N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator>
{
  public:
    // The inline storage includes the headroom used to align its element buffer.
    unsigned char m_storage[sizeof(T) * N + 16];
};

extern unsigned long DAT_145b02960;
class hkMemoryRouter
{
  public:
    static __forceinline hkMemoryRouter &getInstance()
    {
        return *static_cast<hkMemoryRouter *>(TlsGetValue(DAT_145b02960));
    }
    __forceinline hkMemoryAllocator &heap()
    {
        return **reinterpret_cast<hkMemoryAllocator **>(reinterpret_cast<char *>(this) + 0x58);
    }
};
static __forceinline void freeThreadBlock(void *block, int bytes)
{
    hkMemoryRouter::getInstance().heap().blockFree(block, bytes);
}
template <class T> static __forceinline void destroyThreadBlock(T *block, int bytes)
{
    if (block)
    {
        block->~T();
        freeThreadBlock(block, bytes);
    }
}
template <class T> static __forceinline void resetReference(T *&pointer)
{
    if (pointer)
    {
        pointer->removeReference();
        pointer = 0;
    }
}
template <class T> static __forceinline void resetReference(hkRefPtr<T> &pointer)
{
    pointer = static_cast<T *>(0);
}

class hknpWorld;
class __single_inheritance hknpWorldEx;
struct hknpMaterialId
{
    unsigned short m_value;
};
struct hknpBodyQualityId
{
    unsigned char m_value;
};
struct hknpEventType
{
    enum Enum
    {
        EVENT_NONE = 0
    };
};
typedef void (*hkWorldCallback)();
struct ElementHandle;
void SetIndexedTransformAndState(void *, void *, ElementHandle *);
void FUN_1414c5320();
struct hknpEventSignal;
struct hknpEventHandlerInput;
struct hknpEvent;
template <class A, class B> class hkSignal2
{
  public:
    void *m_slots;
    hkBool FUN_1414c7830(hknpWorldEx *, void (hknpWorldEx::*)(A, B));
};
struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput &, const hknpEvent &>
{
};
template <class A, class B, class C> class hkSignal3
{
  public:
    void *m_slots;
};
template <class Arg> class hkSignal1
{
  public:
    void *m_slots;
    template <class Object, class Method> hkBool unsubscribe(Object *, Method);
    hkBool FUN_1414c7860(hknpWorldEx *, void (hknpWorldEx::*)(Arg));
    void fire(Arg);
};

class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    __forceinline ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
};
class hknpThreadSafetyCheck
{
  public:
    class ReadAccess
    {
        hknpThreadSafetyCheck *m_check;

      public:
        __forceinline explicit ReadAccess(hknpThreadSafetyCheck &check) : m_check(&check)
        {
            m_check->acquireReadAccess();
        }
        __forceinline ~ReadAccess()
        {
            m_check->releaseReadAccess();
        }

      private:
        ReadAccess(const ReadAccess &);
        ReadAccess &operator=(const ReadAccess &);
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    bool m_enabled;
    void acquireReadAccess();
    void releaseReadAccess();
};
static_assert(sizeof(hknpThreadSafetyCheck) == 56, "thread safety layout");

class hkBlockStreamAllocator : public hkReferencedObject
{
};

class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamBase
{
  public:
    struct Block;
    class Stream
    {
      public:
        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPPU;
        bool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void clear(hkThreadLocalBlockStreamAllocator *__restrict);
    };
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "block stream layout");

class hkThreadLocalBlockStreamAllocator
{
  public:
    int m_threadId;
    hkBlockStreamAllocator *m_allocator;
    unsigned int m_numFreeBlocks;
    hkBlockStreamBase::Block *m_freeBlocks[8];
    __forceinline hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *allocator)
    {
        m_allocator = allocator;
        m_numFreeBlocks = 0;
        m_threadId = -1;
    }
    __forceinline ~hkThreadLocalBlockStreamAllocator()
    {
        clear();
    }
    void clear();
};
static_assert(sizeof(hkThreadLocalBlockStreamAllocator) == 88, "thread allocator storage");

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
class hkIntSpaceUtil
{
  public:
    // members
    hkVector4 bitOffsetLow;  // 0x00
    hkVector4 bitOffsetHigh; // 0x10
    hkVector4 bitScale;      // 0x20
    hkVector4 bitScaleInv;   // 0x30
    hkAabb aabb;             // 0x40
};
class hknpSolverInfo
{
  public:
    // members
    float tau;                                  // 0x000
    float frictionTau;                          // 0x004
    hkSimdFloat32 damping;                      // 0x010
    hkSimdFloat32 deltaTime;                    // 0x020
    hkSimdFloat32 invDeltaTime;                 // 0x030
    hkSimdFloat32 subStepDeltaTime;             // 0x040
    hkSimdFloat32 subStepInvDeltaTime;          // 0x050
    hkSimdFloat32 distanceToLinearTim;          // 0x060
    hkSimdFloat32 linearTimToDistance;          // 0x070
    hkSimdFloat32 collisionTolerance;           // 0x080
    hkSimdFloat32 unitScale;                    // 0x090
    hkSimdFloat32 collisionAccuracy;            // 0x0A0
    float maxApproachSpeedForHighQualitySolver; // 0x0B0
    int numSteps;                               // 0x0B4
    float invNumSteps;                          // 0x0B8
    int numMicroSteps;                          // 0x0BC
    float invNumMicroSteps;                     // 0x0C0
    float nominalGravityLength;                 // 0x0C4
    float expectedDeltaTime;                    // 0x0C8
    unsigned int stepSolveCount;                // 0x0CC
    hkVector4 globalAccelerationPerSubStep;     // 0x0D0
    hkVector4 globalAccelerationPerStep;        // 0x0E0
    hkVector4 integrateVelocityFactor;          // 0x0F0
    hkVector4 invIntegrateVelocityFactor;       // 0x100
    hkSimdFloat32 rhsFactor;                    // 0x110
    hkSimdFloat32 frictionRhsFactor;            // 0x120
    float dampDivTau;                           // 0x130
    float tauDivDamp;                           // 0x134
    float dampDivFrictionTau;                   // 0x138
    float frictionTauDivDamp;                   // 0x13C
};
class hknpBodyManager
{
  public:
    ~hknpBodyManager();
    enum class ScheduledBodyFlagsEnum : unsigned short; // To-Do

    class BodyIterator
    {
      public:
        // members
        hknpBodyManager *bodyManager; // 0x00
        int bodyIndex;                // 0x08
    };

    static_assert(sizeof(BodyIterator) == 0x10, "public layout");

    class PropertyBuffer
    {
      public:
        // members
        int bufferSize;       // 0x00
        int propertySize;     // 0x04
        hkBitField occupancy; // 0x08
        void *properties;     // 0x20
    };

    static_assert(sizeof(PropertyBuffer) == 0x28, "public layout");

    class ScheduledBodyChange
    {
      public:
        // members
        hknpBodyId bodyId;                                                 // 0x00
        hkEnum<ScheduledBodyFlagsEnum, unsigned short> scheduledBodyFlags; // 0x04
        unsigned int pendingAddIndex;                                      // 0x08
    };

    static_assert(sizeof(ScheduledBodyChange) == 0x0C, "public layout");

    // members
    hknpWorld *world;                                    // 0x00
    hknpMotionManager *motionManager;                    // 0x08
    hkArray<hknpBody> bodies;                            // 0x10
    bool bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId firstFreeBodyId;                          // 0x24
    hkArray<hkAabb16> previousAabbs;                     // 0x28
    hkArray<hkStringPtr> bodyNames;                      // 0x38
    hkMap<unsigned short, PropertyBuffer *> propertyMap; // 0x48
    unsigned int numAllocatedBodies;                     // 0x58
    unsigned int numMarkedBodies;                        // 0x5C
    unsigned int peakBodyIndex;                          // 0x60
    hkArray<hknpBodyId> activeBodyIds;                   // 0x68
    hkArray<unsigned char> bodyIdToCellIndexMap;         // 0x78
    hkArray<ScheduledBodyChange> scheduledBodyChanges;   // 0x88
    hkArray<unsigned int> scheduledBodyChangeIndices;    // 0x98
    hkArray<hknpBodyId> bodiesToAddAsActive;             // 0xA8
    hkArray<hknpBodyId> bodiesToAddAsInactive;           // 0xB8
};
class hknpMotionManager
{
  public:
    ~hknpMotionManager();
    class CellData
    {
      public:
        // members
        hkArray<hknpMotionId> solverIdToMotionId; // 0x10
    };

    static_assert(sizeof(CellData) == 0x10, "public layout");

    // members
    hknpBodyManager *_bodyManager;       // 0x00
    hkArray<hknpMotion> _motions;        // 0x08
    bool _motionBufferIsUserOwned;       // 0x18
    hknpMotionId _firstFreeMotionId;     // 0x1C
    hknpMotionId _firstMarkedMotionId;   // 0x20
    unsigned int _numAllocatedMotions;   // 0x24
    unsigned int _numMarkedMotions;      // 0x28
    unsigned int _peakMotionIndex;       // 0x2C
    hkArray<CellData> _activeMotionGrid; // 0x30
    bool _isLocked;                      // 0x40
};
class hknpConstraintManager
{
  public:
    ~hknpConstraintManager();
    // members
    hknpWorld *world;                                                                            // 0x00
    hknpConstraint *constraintBuffer;                                                            // 0x08
    unsigned int capacity;                                                                       // 0x10
    bool constraintBufferIsUserOwned;                                                            // 0x14
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstDestroyedConstraintId; // 0x18
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstFreeConstraintId;      // 0x1C
    unsigned int numAllocatedConstraints;                                                        // 0x20
    unsigned int numDestroyedConstraints;                                                        // 0x24
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> peakConstraintId;           // 0x28
};
class hknpCollisionCacheManager
{
  public:
    void clear(hkThreadLocalBlockStreamAllocator *);
    ~hknpCollisionCacheManager();
};
class hknpDeactivationManager
{
  public:
    ~hknpDeactivationManager();
};
class hknpShapeManager
{
  public:
    ~hknpShapeManager();
    class MutableShapeInfo
    {
      public:
        // members
        hknpShapeManager *shapeManager;                                       // 0x00
        hknpShape *shape;                                                     // 0x08
        hkArray<hknpBodyId> bodyIds;                                          // 0x10
        hkEnum<hknpShapeSignals::MutationFlagsEnum, unsigned char> mutations; // 0x20
    };

    static_assert(sizeof(MutableShapeInfo) == 0x28, "public layout");

    // members
    hkArray<MutableShapeInfo *> mutableShapeInfos;     // 0x00
    hkArray<MutableShapeInfo *> freeMutableShapeInfos; // 0x10
    bool isAnyShapeMutated;                            // 0x20
};
class HavokReferenceOwner_1416a4cc0
{
  public:
    void ClearReference();
};
class hknpModifierManager
{
  public:
    __forceinline ~hknpModifierManager()
    {
        reinterpret_cast<HavokReferenceOwner_1416a4cc0 *>(this)->ClearReference();
    }
};
class HavokReferenceTable_1417698d0
{
  public:
    ~HavokReferenceTable_1417698d0();
};
class hkPrimaryCommandDispatcher
{
  public:
    __forceinline ~hkPrimaryCommandDispatcher()
    {
        reinterpret_cast<HavokReferenceTable_1417698d0 *>(this)->~HavokReferenceTable_1417698d0();
    }
};
class hknpCollisionQueryDispatcherBase;
class hknpCollisionDispatcher;
class hknpSimulation : public hkBaseObject
{
  public:
    virtual ~hknpSimulation();
};
class hknpSpaceSplitter : public hkBaseObject
{
  public:
    virtual ~hknpSpaceSplitter();
};
class hknpBroadPhase : public hkBaseObject
{
  public:
    virtual ~hknpBroadPhase();
};
class hknpContactConstraintSolver : public hkBaseObject
{
  public:
    virtual ~hknpContactConstraintSolver();
};
class hknpConstraintAtomSolver : public hkBaseObject
{
  public:
    virtual ~hknpConstraintAtomSolver();
};
class hknpPostCollideTask : public hkBaseObject
{
  public:
    virtual ~hknpPostCollideTask();
};
class hknpPostSolveTask : public hkBaseObject
{
  public:
    virtual ~hknpPostSolveTask();
};
class hknpActionManager : public hkReferencedObject
{
};
class hknpNullShapeTagCodec : public hkReferencedObject
{
};
class hknpShapeTagCodec : public hkReferencedObject
{
};
class hknpInternalCommandProcessor : public hkReferencedObject
{
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
};
class hknpMaterialLibrary : public hkReferencedObject
{
  public:
    hkSignal1<hknpMaterialId> m_materialAdded;
    hkSignal1<hknpMaterialId> m_materialModified;
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
  public:
    hkSignal1<hknpBodyQualityId> m_qualityModified;
};
class hknpEventDispatcher : public hkReferencedObject
{
  public:
    hknpEventSignal &getSignal(hknpEventType::Enum);
};
class hknpWorldSignals
{
  public:
    ~hknpWorldSignals();
    class WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(WorldDestroyedSignal) == 0x08, "public layout");

    class WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4 &>
    {
      public:
    };

    static_assert(sizeof(WorldShiftedSignal) == 0x08, "public layout");

    class BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferFullSignal) == 0x08, "public layout");

    class BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferChangedSignal) == 0x08, "public layout");

    class BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyCreatedSignal) == 0x08, "public layout");

    class BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAddedSignal) == 0x08, "public layout");

    class BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyRemovedSignal) == 0x08, "public layout");

    class BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyDestroyedSignal) == 0x08, "public layout");

    class MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferFullSignal) == 0x08, "public layout");

    class MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferChangedSignal) == 0x08, "public layout");

    class MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionCreatedSignal) == 0x08, "public layout");

    class MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionDestroyedSignal) == 0x08, "public layout");

    class StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(StaticBodyMovedSignal) == 0x08, "public layout");

    class BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool>
    {
      public:
    };

    static_assert(sizeof(BodySwitchStaticDynamicSignal) == 0x08, "public layout");

    class BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAttachToCompoundSignal) == 0x08, "public layout");

    class BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(BodyDetachToCompoundSignal) == 0x08, "public layout");

    class BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &>
    {
      public:
    };

    static_assert(sizeof(BodyShapeSetSignal) == 0x08, "public layout");

    class BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyChangedSignal) == 0x08, "public layout");

    class ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferFullSignal) == 0x08, "public layout");

    class ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferChangedSignal) == 0x08, "public layout");

    class ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *,
                                                     hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintCreatedSignal) == 0x08, "public layout");

    class ConstraintDestroyedSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDestroyedSignal) == 0x08, "public layout");

    class ConstraintEnabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintEnabledSignal) == 0x08, "public layout");

    class ConstraintDisabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDisabledSignal) == 0x08, "public layout");

    class ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *>
    {
      public:
    };

    static_assert(sizeof(ImmediateConstraintAddedSignal) == 0x08, "public layout");

    class PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &>
    {
      public:
    };

    static_assert(sizeof(PreCollideSignal) == 0x08, "public layout");

    class PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PostCollideSignal) == 0x08, "public layout");

    class PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PreSolveSignal) == 0x08, "public layout");

    class PostSolveSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(PostSolveSignal) == 0x08, "public layout");

    // members
    WorldDestroyedSignal worldDestroyed;                     // 0x00
    WorldShiftedSignal worldShifted;                         // 0x08
    BodyBufferFullSignal bodyBufferFull;                     // 0x10
    BodyBufferChangedSignal bodyBufferChanged;               // 0x18
    BodyCreatedSignal bodyCreated;                           // 0x20
    BodyAddedSignal bodyAdded;                               // 0x28
    BodyRemovedSignal bodyRemoved;                           // 0x30
    BodyDestroyedSignal bodyDestroyed;                       // 0x38
    MotionBufferFullSignal motionBufferFull;                 // 0x40
    MotionBufferChangedSignal motionBufferChanged;           // 0x48
    MotionCreatedSignal motionCreated;                       // 0x50
    MotionDestroyedSignal motionDestroyed;                   // 0x58
    StaticBodyMovedSignal staticBodyMoved;                   // 0x60
    BodySwitchStaticDynamicSignal bodySwitchStaticDynamic;   // 0x68
    BodyAttachToCompoundSignal bodyAttached;                 // 0x70
    BodyDetachToCompoundSignal bodyDetached;                 // 0x78
    BodyShapeSetSignal bodyShapeChanged;                     // 0x80
    BodyChangedSignal bodyChanged;                           // 0x88
    ConstraintBufferFullSignal constraintBufferFull;         // 0x90
    ConstraintBufferChangedSignal constraintBufferChanged;   // 0x98
    ConstraintCreatedSignal constraintCreated;               // 0xA0
    ConstraintDestroyedSignal constraintDestroyed;           // 0xA8
    ConstraintEnabledSignal constraintEnabled;               // 0xB0
    ConstraintDisabledSignal constraintDisabled;             // 0xB8
    ImmediateConstraintAddedSignal immediateConstraintAdded; // 0xC0
    PreCollideSignal preCollide;                             // 0xC8
    PostCollideSignal postCollide;                           // 0xD0
    PreSolveSignal preSolve;                                 // 0xD8
    PostSolveSignal postSolve;                               // 0xE0
};

struct __declspec(align(16)) hknpSolverVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
struct __declspec(align(16)) hknpSolverSumVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
static_assert(sizeof(hknpSolverVelocity) == 32, "solver velocity storage");
template <> struct hkIsPodType<hknpSolverVelocity>
{
    typedef hkTrait::TraitBool<true> type;
};
template <> struct hkIsPodType<hknpSolverSumVelocity>
{
    typedef hkTrait::TraitBool<true> type;
};

class __declspec(align(16)) hknpWorld : public hkReferencedObject
{
  public:
    enum SimulationStage
    {
        STAGE_NONE
    };
    virtual ~hknpWorld();
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hknpEventDispatcher *getEventDispatcher() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_eventDispatcher.val();
    }
};
class hknpWorldEx
{
  public:
    void FUN_1414c5340(const hknpEventHandlerInput &, const hknpEvent &);
    void FUN_1414c5320(const hknpEventHandlerInput &, const hknpEvent &);
    void onMaterialModifiedSignal(hknpMaterialId);
    void onMaterialAddedSignal(hknpMaterialId);
    void onQualityModifiedSignal(hknpBodyQualityId);
};

// src: PC_PDB_2019 0x1414bbf50
hknpWorld::~hknpWorld()
{
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    getEventDispatcher()
        ->getSignal(static_cast<hknpEventType::Enum>(12))
        .FUN_1414c7830(reinterpret_cast<hknpWorldEx *>(this), &hknpWorldEx::FUN_1414c5340);
    getEventDispatcher()
        ->getSignal(static_cast<hknpEventType::Enum>(12))
        .FUN_1414c7830(reinterpret_cast<hknpWorldEx *>(this), &hknpWorldEx::FUN_1414c5320);
    m_materialLibrary->m_materialModified.unsubscribe(reinterpret_cast<hknpWorldEx *>(this),
                                                      &hknpWorldEx::onMaterialModifiedSignal);
    m_materialLibrary->m_materialAdded.unsubscribe(reinterpret_cast<hknpWorldEx *>(this),
                                                   &hknpWorldEx::onMaterialAddedSignal);
    m_qualityLibrary->m_qualityModified.FUN_1414c7860(reinterpret_cast<hknpWorldEx *>(this),
                                                      &hknpWorldEx::onQualityModifiedSignal);
    m_signals.worldDestroyed.fire(this);
    if (m_collisionQueryDispatcher)
        freeThreadBlock(m_collisionQueryDispatcher, 0x7e0);
    hknpActionManager *actionManager = m_actionManager;
    m_collisionQueryDispatcher = 0;
    if (actionManager)
    {
        actionManager->removeReference();
        m_actionManager = 0;
    }
    delete m_postCollideTask;
    m_postCollideTask = 0;
    delete m_postSolveTask;
    m_postSolveTask = 0;
    {
        hkThreadLocalBlockStreamAllocator tlAllocator(m_persistentStreamAllocator.val());
        if (m_collisionCacheManager)
        {
            m_collisionCacheManager->clear(&tlAllocator);
            destroyThreadBlock(m_collisionCacheManager, 0xc40);
        }
        m_lastFrameContactData.clear(&tlAllocator);
        resetReference(m_defaultModifierSet);
        delete m_simulation;
        m_simulation = 0;
        delete m_broadPhase;
        if (m_collisionDispatcher)
            freeThreadBlock(m_collisionDispatcher, 0xd0);
        delete m_spaceSplitter;
        destroyThreadBlock(m_modifierManager, 0x618);
        delete m_constraintAtomSolver;
        delete m_contactSolver;
        tlAllocator.clear();
    }
    m_solverVelocities.clearAndDeallocate();
    m_solverSumVelocities.clearAndDeallocate();
    resetReference(m_nullShapeTagCodec);
    destroyThreadBlock(m_deactivationManager, 0xc8);
    destroyThreadBlock(m_commandDispatcher, 0x38);
    resetReference(m_persistentStreamAllocator);
}

static_assert(sizeof(hknpWorld) == 1744, "world layout");
static_assert(offsetof(hknpWorld, m_bodyManager) == 16, "world field m_bodyManager");
static_assert(offsetof(hknpWorld, m_motionManager) == 216, "world field m_motionManager");
static_assert(offsetof(hknpWorld, m_constraintManager) == 288, "world field m_constraintManager");
static_assert(offsetof(hknpWorld, m_modifierManager) == 336, "world field m_modifierManager");
static_assert(offsetof(hknpWorld, m_persistentStreamAllocator) == 344, "world field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorld, m_stepLocalStreamAllocator) == 352, "world field m_stepLocalStreamAllocator");
static_assert(offsetof(hknpWorld, m_simulation) == 360, "world field m_simulation");
static_assert(offsetof(hknpWorld, m_spaceSplitter) == 368, "world field m_spaceSplitter");
static_assert(offsetof(hknpWorld, m_broadPhase) == 376, "world field m_broadPhase");
static_assert(offsetof(hknpWorld, m_intSpaceUtil) == 384, "world field m_intSpaceUtil");
static_assert(offsetof(hknpWorld, m_collisionTolerance) == 480, "world field m_collisionTolerance");
static_assert(offsetof(hknpWorld, m_collisionCacheManager) == 496, "world field m_collisionCacheManager");
static_assert(offsetof(hknpWorld, m_collisionDispatcher) == 504, "world field m_collisionDispatcher");
static_assert(offsetof(hknpWorld, m_collisionQueryDispatcher) == 512, "world field m_collisionQueryDispatcher");
static_assert(offsetof(hknpWorld, m_contactCachingEnabled) == 520, "world field m_contactCachingEnabled");
static_assert(offsetof(hknpWorld, m_lastFrameContactData) == 528, "world field m_lastFrameContactData");
static_assert(offsetof(hknpWorld, m_contactSolverType) == 784, "world field m_contactSolverType");
static_assert(offsetof(hknpWorld, m_contactSolver) == 792, "world field m_contactSolver");
static_assert(offsetof(hknpWorld, m_constraintAtomSolver) == 800, "world field m_constraintAtomSolver");
static_assert(offsetof(hknpWorld, m_solverInfo) == 816, "world field m_solverInfo");
static_assert(offsetof(hknpWorld, m_enableSolverDynamicScheduling) == 1136,
              "world field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorld, m_solverVelocities) == 1144, "world field m_solverVelocities");
static_assert(offsetof(hknpWorld, m_solverSumVelocities) == 1160, "world field m_solverSumVelocities");
static_assert(offsetof(hknpWorld, m_deactivationEnabled) == 1176, "world field m_deactivationEnabled");
static_assert(offsetof(hknpWorld, m_deactivationManager) == 1184, "world field m_deactivationManager");
static_assert(offsetof(hknpWorld, m_deleteCachesOnDeactivation) == 1192, "world field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorld, m_signals) == 1200, "world field m_signals");
static_assert(offsetof(hknpWorld, m_commandDispatcher) == 1432, "world field m_commandDispatcher");
static_assert(offsetof(hknpWorld, m_traceDispatcher) == 1440, "world field m_traceDispatcher");
static_assert(offsetof(hknpWorld, m_userData) == 1448, "world field m_userData");
static_assert(offsetof(hknpWorld, m_gravity) == 1456, "world field m_gravity");
static_assert(offsetof(hknpWorld, m_defaultModifierSet) == 1472, "world field m_defaultModifierSet");
static_assert(offsetof(hknpWorld, m_materialLibrary) == 1480, "world field m_materialLibrary");
static_assert(offsetof(hknpWorld, m_motionPropertiesLibrary) == 1488, "world field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorld, m_qualityLibrary) == 1496, "world field m_qualityLibrary");
static_assert(offsetof(hknpWorld, m_dirtyMaterials) == 1504, "world field m_dirtyMaterials");
static_assert(offsetof(hknpWorld, m_dirtyQualities) == 1528, "world field m_dirtyQualities");
static_assert(offsetof(hknpWorld, m_shapeManager) == 1552, "world field m_shapeManager");
static_assert(offsetof(hknpWorld, m_shapeTagCodec) == 1592, "world field m_shapeTagCodec");
static_assert(offsetof(hknpWorld, m_nullShapeTagCodec) == 1600, "world field m_nullShapeTagCodec");
static_assert(offsetof(hknpWorld, m_eventDispatcher) == 1608, "world field m_eventDispatcher");
static_assert(offsetof(hknpWorld, m_internalPhysicsCommandDispatcher) == 1616,
              "world field m_internalPhysicsCommandDispatcher");
static_assert(offsetof(hknpWorld, m_consistencyChecksEnabled) == 1624, "world field m_consistencyChecksEnabled");
static_assert(offsetof(hknpWorld, m_postCollideTask) == 1632, "world field m_postCollideTask");
static_assert(offsetof(hknpWorld, m_postSolveTask) == 1640, "world field m_postSolveTask");
static_assert(offsetof(hknpWorld, m_simulationStage) == 1648, "world field m_simulationStage");
static_assert(offsetof(hknpWorld, m_simulationContext) == 1656, "world field m_simulationContext");
static_assert(offsetof(hknpWorld, m_actionManager) == 1664, "world field m_actionManager");
static_assert(offsetof(hknpWorld, m_simulationType) == 1672, "world field m_simulationType");
static_assert(offsetof(hknpWorld, m_mergeEventsBeforeDispatch) == 1673, "world field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorld, m_leavingBroadPhaseBehavior) == 1674, "world field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 1680, "world field m_threadSafetyCheck");
}   // namespace f4m_1414bbf50
