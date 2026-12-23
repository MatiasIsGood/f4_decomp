// src/f4staging/f4blk_141770000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141773040
namespace f4m_141773040 {
// src: PDB 1.10.155 (class, members, the constructor and its parameter names, the nested enumeration and its enumerators, the size, 0x6)
class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3,
        TYPE_DESTRUCTION_API = 4,
        TYPE_DESTRUCTION_INTERNAL = 5,
        TYPE_DESTRUCTION_EVENTS = 6,
        TYPE_MAX = 7
    };

    hkCommand(PrimaryType type, unsigned short subType, int sizeInBytes);

    unsigned short m_sizePaddedTo16;                                // 0x0
    unsigned char m_filterBits;                                    // 0x2
    hkEnum<enum PrimaryType, unsigned char> m_primaryType;         // 0x3
    unsigned short m_secondaryType;                                // 0x4
};

// src: PDB 1.10.155 (struct, the size, 0x1)
struct hknpBodyIdBaseDiscriminant
{
};

// src: PDB 1.10.155 (struct, the size, 0x1)
struct hknpConstraintIdDiscriminant
{
};

// src: PDB 1.10.155 (struct, base, the constructors and its parameter names, the nested enumeration and its enumerators,
// the size, 0x4)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS = 1
    };

    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& b);
    hknpBodyId(Preset p);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag flag);
    hknpBodyId();
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter names, the member, the nested enumeration and its
// enumerators, the size, 0xc)
class hknpInternalCommand : public hkCommand
{
public:
    enum SecondaryType
    {
        CMD_CELL_INDEX_MODIFIED = 0,
        CMD_ATOM_SOLVER_FORCE_CLIPPED = 1,
        CMD_VALIDATE_TRIGGER_EVENT = 2,
        CMD_MOTION_WELD_TOI = 3,
        CMD_ADD_CONSTRAINT_RANGE = 4,
        CMD_EMPTY = 5
    };

    hknpInternalCommand(hknpBodyId bodyId, unsigned short subType, int sizeInBytes);

    hknpBodyId m_bodyId; // 0x8
};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x10)
struct hknpCellIndexModifiedCommand : hknpInternalCommand
{
    hknpCellIndexModifiedCommand(hknpBodyId id, unsigned char oldIndex, unsigned char newIndex);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    unsigned char m_oldCellIndex; // 0xc
    unsigned char m_newCellIndex; // 0xd
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x18)
struct hknpAtomSolverForceClippedCommand : hknpInternalCommand
{
    hknpAtomSolverForceClippedCommand(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId,
                                      int atomIndex, const hkSimdFloat32& impulseFactor);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    float m_impulseFactor; // 0xc
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; // 0x10
    int m_atomIndex;                                                                // 0x14
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the size, 0xc)
struct hknpEmptyInternalCommand : hknpInternalCommand
{
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

// src: PDB 1.10.155 (struct, the nested enumeration and its enumerators)
struct hknpEventType
{
    enum Enum
    {
        TRIGGER = 0,
        MANIFOLD_STATUS = 1,
        MANIFOLD_PROCESSED = 2,
        CONTACT_IMPULSE = 3,
        CONTACT_IMPULSE_CLIPPED = 4,
        BINARY_BODY_DEBUG_EVENT = 5,
        USER_BINARY_0 = 6,
        USER_BINARY_1 = 7,
        USER_BINARY_2 = 8,
        USER_BINARY_3 = 9,
        END_OF_BINARY_BODY_EVENT = 10,
        BODY_ACTIVATION = 11,
        BODY_EXITED_BROAD_PHASE = 12,
        LINEAR_INTEGRATION_CLIPPED = 13,
        BODY_BREACHED_EXPANDED_AABB = 14,
        UNARY_BODY_DEBUG_EVENT = 15,
        USER_UNARY_0 = 0x10,
        USER_UNARY_1 = 0x11,
        USER_UNARY_2 = 0x12,
        USER_UNARY_3 = 0x13,
        END_OF_UNARY_BODY_EVENTS = 0x14,
        CONSTRAINT_FORCE = 0x15,
        CONSTRAINT_FORCE_EXCEEDED = 0x16,
        RESERVED_0 = 0x17,
        RESERVED_1 = 0x18,
        RESERVED_2 = 0x19,
        RESERVED_3 = 0x1a
    };
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x6)
struct hknpEvent : hkCommand
{
    hknpEvent(hknpEventType::Enum subType, int sizeInBytes);
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the member, the size, 0x10)
struct hknpBinaryBodyEvent : hknpEvent
{
    hknpBinaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);

    hknpBodyId m_bodyIds[2]; // 0x8
};

class hknpContactJacobian;

// src: PDB 1.10.155 (struct, the nested enumeration and its enumerators)
namespace hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1,
        NUM_TYPES = 2
    };
}

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the members, the size, 0x20)
struct hknpContactSolverEvent : hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);

    const hknpContactJacobian* m_contactJacobian;                                  // 0x10
    unsigned char m_manifoldIndex;                                                 // 0x18
    hkEnum<enum hknpContactSolverType::Enum, unsigned char> m_contactSolverType;   // 0x19
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpValidateTriggerEventCommand : hknpContactSolverEvent
{
    hknpValidateTriggerEventCommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter names, the size, 0x20)
struct hknpMotionWeldTOICommand : hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PDB 1.10.155 (namespace, struct, class, members, the constructors and their parameter names, the size, 0x10)
namespace hkBlockStreamBase
{
    struct Block;

    // src: PDB 1.10.155 (class, members, the constructor, the size, 0x10)
    class Range
    {
    public:
        Range();

        Block* m_startBlock;              // 0x0
        unsigned short m_startByteLocation; // 0x8
        unsigned short m_startBlockNumElements; // 0xa
        int m_numElements;                // 0xc
    };

    // src: PDB 1.10.155 (class, base, the constructor, the size, 0x20, the gap named by its offset)
    class LinkedRange : public Range
    {
    public:
        LinkedRange();

        unsigned char unknown010[0x10]; // 0x10
    };
}

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x30, the gap named by its offset)
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    hknpCsJacRange(unsigned char solverId);

    unsigned char unknown020[0x10]; // 0x20
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the size, 0x40, the gap named by its offset)
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hknpCsJacAndTempsRange(unsigned char solverId);

    unsigned char unknown030[0x10]; // 0x30
};

class hknpCsContactJacGrid;

// src: PDB 1.10.155 (class, base, the constructor, the size, 0x50, the gap named by its offset)
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    unsigned char unknown040[0x10]; // 0x40
};

// src: PDB 1.10.155 (struct, base, the constructor and its parameter name, the members, the size, 0x70)
struct hknpAddContactConstraintRangeCommand : hknpInternalCommand
{
    hknpAddContactConstraintRangeCommand(hknpBodyId idA);

    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpCsContactJacRange m_range; // 0x10
    hknpCsContactJacGrid* m_grid;  // 0x60
    int m_linkIndex;               // 0x68
    unsigned int m_sortKey;        // 0x6c
};

// src: PDB 1.10.155 (class, base, the destructor, virtual slots 4 to 5, the size, 0x10)
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual ~hkSecondaryCommandDispatcher();
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const;
};

// src: PDB 1.10.155 (class, base, the constructor and its parameter name, the overrides declared, the members, the size, 0x28)
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    hknpInternalCommandProcessor(hknpWorld* world);

    virtual void exec(const hkCommand& command);
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    hknpWorld* m_world;                                     // 0x10
    hknpSolverData* m_solverData;                           // 0x18
    hknpSimulationThreadContext* m_simulationThreadContext; // 0x20
};

// The four printCommand bodies below are written force-inlined: the game inlines them into print, and plain inline
// DIFFERs (measured); the SDK header declaring them is not shipped.
// @f4-second-body 0x1417732e0
__forceinline void hknpCellIndexModifiedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "CellIndexModifiedCommand Id=" << m_bodyId.value() << " OldCellIndex=" << int(m_oldCellIndex)
        << " NewCellIndex=" << int(m_newCellIndex);
}

// @f4-second-body 0x1417732b0
__forceinline void hknpAtomSolverForceClippedCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpAtomSolverForceClippedCommand factor=" << m_impulseFactor;
}

// @f4-second-body 0x141773370
__forceinline void hknpValidateTriggerEventCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpValidateTriggerEventCommand id[0]=" << m_bodyIds[0].value() << " id[1]=" << m_bodyIds[1].value();
}

// @f4-second-body 0x141773360
__forceinline void hknpEmptyInternalCommand::printCommand(hknpWorld* world, hkOstream& stream) const
{
}

// src: PC_PDB_2019 0x141773040
void hknpInternalCommandProcessor::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_secondaryType)
    {
    case hknpInternalCommand::CMD_CELL_INDEX_MODIFIED:
        static_cast<const hknpCellIndexModifiedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ATOM_SOLVER_FORCE_CLIPPED:
        static_cast<const hknpAtomSolverForceClippedCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_VALIDATE_TRIGGER_EVENT:
        static_cast<const hknpValidateTriggerEventCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_MOTION_WELD_TOI:
        static_cast<const hknpMotionWeldTOICommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_ADD_CONSTRAINT_RANGE:
        static_cast<const hknpAddContactConstraintRangeCommand&>(command).printCommand(m_world, stream);
        break;
    case hknpInternalCommand::CMD_EMPTY:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 6:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 7:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    case 8:
        static_cast<const hknpEmptyInternalCommand&>(command).printCommand(m_world, stream);
        break;
    }
}
}   // namespace f4m_141773040

// @f4 0x1417732b0
namespace f4m_1417732b0 {
void* FUN_14174d030(void* stream, const char* text);
void FUN_14174d1a0(void* stream, float value);

struct Object_1417732b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float factor;   
};

void FUN_1417732b0(Object_1417732b0* self, void* unused, void* stream)
{
    void* result = FUN_14174d030(stream, "hknpAtomSolverForceClippedCommand factor=");
    FUN_14174d1a0(result, self->factor);
}
}   // namespace f4m_1417732b0

// @f4 0x1417732e0
namespace f4m_1417732e0 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d100(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_1417732e0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t value1;
  uint8_t value2;
  uint32_t value3;
  uint64_t value4;

  value3 = *(uint32_t *)(argument1 + 8);
  value1 = *(uint8_t *)(argument1 + 0xd);
  value2 = *(uint8_t *)(argument1 + 0xc);
  value4 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("CellIndexModifiedCommand Id="));
  value4 = FUN_14174d150((uint64_t)(value4), (uint64_t)(value3));
  value4 = FUN_14174d030((uint64_t)(value4), (uint64_t)(" OldCellIndex="));
  value4 = FUN_14174d100((uint64_t)(value4), (uint64_t)(value2));
  value4 = FUN_14174d030((uint64_t)(value4), (uint64_t)(" NewCellIndex="));
  FUN_14174d100((uint64_t)(value4), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417732e0

// @f4 0x141773370
namespace f4m_141773370 {
extern char DAT_142dc5060[];
extern char DAT_142dc5088[];

struct TriggerEvent_141773370
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t id0;       
    uint32_t id1;       
};

void* FUN_14174d030(void* stream, const char* text);
void* FUN_14174d150(void* stream, uint32_t value);

void FUN_141773370(const TriggerEvent_141773370* event, void* unused, void* stream)
{
    uint32_t id1 = event->id1;
    uint32_t id0 = event->id0;
    void* result = FUN_14174d030(stream, DAT_142dc5060);
    result = FUN_14174d150(result, id0);
    result = FUN_14174d030(result, DAT_142dc5088);
    FUN_14174d150(result, id1);
}
}   // namespace f4m_141773370

// @f4 0x141773500
namespace f4m_141773500 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hknpWorld;
struct hknpSolverData;
class hknpSimulationThreadContext;
struct hkContainerHeapAllocator;
class hkSlot;
struct hknpEventHandlerInput;
struct hknpEvent;

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    bool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }

    STORAGE m_storage;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId
{
    explicit hknpBodyId(hkUint32 value) : m_serialAndIndex(value) {}

    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum
    {
        NUM_TYPES = 0
    };
};

template<typename P1, typename P2>
struct hkSignal2
{
    hkSlot* m_slots;
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hkSecondaryCommandDispatcher
{
public:
    virtual ~hkSecondaryCommandDispatcher();

    uint32_t m_memSizeAndRefCount;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    enum { INVALID_ENTRY = 0xffff };

    struct Entry
    {
        hkUint16                               m_nextEntry;
        hkEnum<hknpEventType::Enum, hkUint16>  m_eventType;
        hknpEventSignal                        m_signal;
    };

    hknpEventSignal& getSignal(hknpEventType::Enum eventType);

protected:
    Entry* allocateEntry(hknpBodyId bodyId);

    hknpWorld*                                  m_world;
    hknpSolverData*                             m_solverData;
    void*                                       m_commandWriter;
    hknpSimulationThreadContext*                m_simulationThreadContext;
    hkUint16                                    m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator>    m_entryPool;
    hkArray<hkUint16, hkContainerHeapAllocator> m_bodyToEntryMap;
};

// The global signals hang off body 0's entry chain.
// src: PC_PDB_2019 0x141773500
hknpEventSignal& hknpEventDispatcher::getSignal(hknpEventType::Enum eventType)
{
    for (hkUint16 i = m_bodyToEntryMap[0]; i != INVALID_ENTRY; i = m_entryPool[i].m_nextEntry)
    {
        if (m_entryPool[i].m_eventType == eventType)
        {
            return m_entryPool[i].m_signal;
        }
    }
    Entry* entry = allocateEntry(hknpBodyId(0));
    entry->m_eventType = eventType;
    return entry->m_signal;
}
}   // namespace f4m_141773500

// @f4 0x1417736b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417736b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?unsubscribeAllSignals@hknpEventDispatcher@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/Events/hknpEventDispatcher.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkBlockStream;
template<class T0, class T1> struct hkSignal2;
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hkcdVertex;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	void reset();
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal2<hknpEventHandlerInput const &,hknpEvent const &> : public hkSignal
{
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
	enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	struct Entry
	{
		unsigned short m_nextEntry;
		hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
		hknpEventSignal m_signal;
	};
	void unsubscribeAllSignals(hknpBodyId id);
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyIdBaseDiscriminant
{
};
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpEventHandlerInput
{
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned int m_bodiesAreReversed;
};
struct hknpEvent : public hkCommand
{
};
// src: PC_PDB_2019 0x1417736b0
void hknpEventDispatcher::unsubscribeAllSignals(hknpBodyId id)
{
    if ((unsigned int)id.value() < (unsigned int)m_bodyToEntryMap.getSize())
    {
        unsigned short entryIdx = m_bodyToEntryMap[(int)id.value()];
        if (entryIdx != 0xffff)
        {
            Entry* first = &m_entryPool[(int)entryIdx];
            int firstIdx = (int)(first - m_entryPool.begin());
            first->m_signal.reset();
            m_bodyToEntryMap[(int)id.value()] = 0xffff;
            Entry* last;
            do
            {
                last = &m_entryPool[(int)entryIdx];
                last->m_signal.reset();
                entryIdx = last->m_nextEntry;
            } while (entryIdx != 0xffff);
            last->m_nextEntry = m_firstFreeElement;
            m_firstFreeElement = (unsigned short)firstIdx;
        }
    }
}
}   // namespace f4m_1417736b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141773770
namespace f4m_141773770 {
class hknpWorld;
class hkOstream;

class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint16_t m_primaryType;
    uint16_t m_subType;
    uint16_t m_filterBits;
};

class hknpEvent : public hkCommand
{
};

class hknpTriggerEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739e80
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldStatusEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739aa0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldProcessedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739d60
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc100
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc2b0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBinaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee90
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyActivationEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eed50
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpLinearIntegrationClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc400
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyBreachedExpandedAabbEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eedf0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpUnaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee20
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

void FUN_1418eedc0(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_1416dc3c0(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_1416dc3e0(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_141739a00(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_141739a20(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_141739a40(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void FUN_141739a60(const hkCommand& event, hknpWorld* world, hkOstream& stream);

class hknpEventDispatcher
{
public:
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    uint32_t m_memSizeAndRefCount;
    uint32_t unk0C;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141773770
void hknpEventDispatcher::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_subType)
    {
    case 0:
        static_cast<const hknpTriggerEvent&>(command).printCommand(m_world, stream);
        break;
    case 1:
        static_cast<const hknpManifoldStatusEvent&>(command).printCommand(m_world, stream);
        break;
    case 2:
        static_cast<const hknpManifoldProcessedEvent&>(command).printCommand(m_world, stream);
        break;
    case 3:
        static_cast<const hknpContactImpulseEvent&>(command).printCommand(m_world, stream);
        break;
    case 4:
        static_cast<const hknpContactImpulseClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 5:
        static_cast<const hknpBinaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 11:
        static_cast<const hknpBodyActivationEvent&>(command).printCommand(m_world, stream);
        break;
    case 12:
        FUN_1418eedc0(command, m_world, stream);
        break;
    case 13:
        static_cast<const hknpLinearIntegrationClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 14:
        static_cast<const hknpBodyBreachedExpandedAabbEvent&>(command).printCommand(m_world, stream);
        break;
    case 15:
        static_cast<const hknpUnaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 21:
        FUN_1416dc3c0(command, m_world, stream);
        break;
    case 22:
        FUN_1416dc3e0(command, m_world, stream);
        break;
    case 23:
        FUN_141739a00(command, m_world, stream);
        break;
    case 24:
        FUN_141739a20(command, m_world, stream);
        break;
    case 25:
        FUN_141739a40(command, m_world, stream);
        break;
    case 26:
        FUN_141739a60(command, m_world, stream);
        break;
    case 32:
        // this event type has nothing to print
        return;
    }
}
}   // namespace f4m_141773770

// @f4 0x1417738f0
namespace f4m_1417738f0 {
// src: PC_PDB_2019 0x1417738f0

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    unsigned int value() const { return m_serialAndIndex; }
};

struct hknpEventSignal {
    hknpEventSignal() : m_data(0) {}
    hkUint64 m_data;
};

class hkSecondaryCommandDispatcher {
public:
    hkUint64 unk00;
    hkUint64 unk08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        hknpEventSignal m_signal;
    };

    Entry* allocateEntry(hknpBodyId id);

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;
};

hknpEventDispatcher::Entry* hknpEventDispatcher::allocateEntry(hknpBodyId id) {
    unsigned short freeIdx = m_firstFreeElement;
    Entry* entry;
    if (freeIdx != 0xFFFF) {
        entry = &m_entryPool[freeIdx];
        m_firstFreeElement = entry->m_nextEntry;
    } else {
        freeIdx = static_cast<unsigned short>(m_entryPool.getSize());
        entry = m_entryPool.expandBy(1);
    }
    entry->m_nextEntry = m_bodyToEntryMap[id.value()];
    m_bodyToEntryMap[id.value()] = freeIdx;
    return entry;
}
}   // namespace f4m_1417738f0

// @f4 0x1417739d0
namespace f4m_1417739d0 {
struct hknpBodyId
{
    uint32_t m_value;
    uint32_t value() const { return m_value; }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T& operator[](int i) { return m_data[i]; }
    T* begin() { return m_data; }
};

class hkSecondaryCommandDispatcher
{
public:
    virtual void Slot0();
    uint64_t pad08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t pad04;
        uint64_t m_signal;
    };

    void freeEntry(hknpBodyId id, Entry& entry);

    void* m_world;                      // 0x10
    void* m_solverData;                 // 0x18
    void* m_commandWriter;              // 0x20
    void* m_simulationThreadContext;    // 0x28
    uint16_t m_firstFreeElement;        // 0x30
    hkArray<Entry> m_entryPool;         // 0x38
    hkArray<uint16_t> m_bodyToEntryMap; // 0x48
};

// src: PC_PDB_2019 0x1417739d0
void hknpEventDispatcher::freeEntry(hknpBodyId id, Entry& entry)
{
    int entryIndex = (int)(&entry - m_entryPool.begin());
    uint16_t prev = 0xffff;
    uint16_t* head = &m_bodyToEntryMap[id.value()];
    uint16_t cur = *head;
    while (cur != 0xffff)
    {
        if (cur == entryIndex)
            break;
        prev = cur;
        cur = m_entryPool[cur].m_nextEntry;
    }
    if (prev == 0xffff)
        *head = entry.m_nextEntry;
    else
        m_entryPool[prev].m_nextEntry = entry.m_nextEntry;
    entry.m_nextEntry = m_firstFreeElement;
    m_firstFreeElement = (uint16_t)entryIndex;
}
}   // namespace f4m_1417739d0

// @f4 0x141773aa0
namespace f4m_141773aa0 {
void FUN_1416a5580(void* entry);

struct Object_141773aa0 {
    char unk00[0x10];
};

struct Table_141773aa0 {
    uint64_t unk00;
    Object_141773aa0 entries[1];
};

void FUN_141773aa0(Table_141773aa0* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1416a5580(&table->entries[index]);
    }
}
}   // namespace f4m_141773aa0

// @f4 0x141773b60
namespace f4m_141773b60 {
// src: PC_PDB_2019 0x141773b60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_member;

		~Entry() { m_member.destroy(); }
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141773b60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141773b60

// @f4 0x141773c20
namespace f4m_141773c20 {
class hkSignal
{
public:
    ~hkSignal() { destroy(); }
    void destroy();

private:
    struct Slot;
    Slot* m_slots;
};

extern const void* const DAT_142c4a7c0[];
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class CommandStreamWriter;

class hknpEventDispatcher
{
public:
    void FUN_141773c20();

private:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t m_bodyId;
        hkSignal m_signal;
    };

    const void* const* m_dispatchOperations;
    uint64_t m_commandTypeMask;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    CommandStreamWriter* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    uint16_t m_firstFreeElement;
    hkArrayBase<Entry> m_entryPool;
    hkArrayBase<uint16_t> m_bodyToEntryMap;
};

// src: PC_PDB_2019 0x141773c20
void hknpEventDispatcher::FUN_141773c20()
{
    m_bodyToEntryMap._clearAndDeallocate(DAT_14382a4d0);
    m_entryPool._clearAndDeallocate(DAT_14382a4d0);
    m_dispatchOperations = DAT_142c4a7c0;
}
}   // namespace f4m_141773c20

// @f4 0x141773d00
namespace f4m_141773d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141773d00(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141773d00

// @f4 0x141773d40
namespace f4m_141773d40 {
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

void FUN_141773d40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141773d40

// @f4 0x141773db0
namespace f4m_141773db0 {
extern uint32_t DAT_145b02960;

void FUN_1416a5580(void* arg);

struct Object_141773db0
{
    void* vtable;
};

struct Vtable_141773db0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

struct ThreadState_141773db0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object_141773db0* allocator;
};

void* FUN_141773db0(void* object, uint32_t flags)
{
    FUN_1416a5580((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        Object_141773db0* allocator = ((ThreadState_141773db0*)tls)->allocator;
        Vtable_141773db0* vtable = (Vtable_141773db0*)allocator->vtable;
        vtable->deallocate(allocator, object, 0x10);
    }

    return object;
}
}   // namespace f4m_141773db0

// @f4 0x141773e00
namespace f4m_141773e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141773c20(void* self);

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

hkObj* target_141773e00(hkObj* self, uint32_t flags) {
    FUN_141773c20(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141773e00

// @f4 0x141773e60
namespace f4m_141773e60 {
// src: PC_PDB_2019 0x141773e60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_signal;
	
		~Entry() { m_signal.destroy(); }
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141773e60
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hknpEventDispatcher::Entry>;
}   // namespace f4m_141773e60

// @f4 0x141773ef0
namespace f4m_141773ef0 {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hknpEventDispatcher::Entry* _expandBy(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141773ef0
template <>
hknpEventDispatcher::Entry* hkArrayBase<hknpEventDispatcher::Entry>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141773ef0

// @f4 0x141773f80
namespace f4m_141773f80 {
struct ListNode_141773f80;

struct ListNodeVtbl_141773f80 {
    void* (*unk00)(ListNode_141773f80* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141773f80* self, void* a, void* b);
};

struct ListNode_141773f80 {
    ListNodeVtbl_141773f80* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_141773f80(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141773f80* node = (ListNode_141773f80*)(*head & ~(uint64_t)3);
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
        node = (ListNode_141773f80*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141773f80
