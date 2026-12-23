// src/f4staging/f4blk_1418f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hknpSolverInfo.h"
#include <intrin.h>

// @f4 0x1418f9660
namespace f4m_1418f9660 {
extern unsigned long DAT_145b07bd4;
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        timerAt(name, end, limit);
    }
    void timerAt(const char *name, char *cursor, char *cap)
    {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

struct BlockStream
{
    void *allocator;
    int count;
};
struct Block
{
    char header[32];
    unsigned char m_data[4064];
};
struct StreamWriter
{
    BlockStream *stream;
    Block *block;
    int offset, count;
};
extern void *FUN_14175e7b0(StreamWriter *);
struct RangeStart
{
    Block *block;
    unsigned short offset, index;
    int count;
    void begin(const StreamWriter &w)
    {
        unsigned short byteOffset = static_cast<unsigned short>(w.offset);
        unsigned short elementIndex = static_cast<unsigned short>(w.count);
        int total = -(w.stream->count + w.count);
        block = w.block;
        offset = byteOffset;
        index = elementIndex;
        count = total;
    }
};
struct __declspec(align(16)) Range : RangeStart
{
    Range *next;
};
extern void FUN_14175eab0(Range *, const StreamWriter *);
struct CommandWriter
{
    char state[16];
    StreamWriter writer;
};
class hknpCollisionCacheManager;
class hknpThreadSafetyCheck
{
};
struct Splitter
{
    char config[0x1c];
    int cells, links;
};
struct World
{
    char config[0x170];
    Splitter *splitter;
    char simulation[0x78];
    hknpCollisionCacheManager *manager;
    char state[0x498];
    hknpThreadSafetyCheck access;
};
class hkThreadLocalBlockStreamAllocator;
class hknpSimulationThreadContext
{
  public:
    World *world;
    char data[0x268];
    hkThreadLocalBlockStreamAllocator *temp;
    void *localHeap;
    hkThreadLocalBlockStreamAllocator *persistent;
    char commandState[0x118];
    hkPadSpu<CommandWriter *> commands;
    Range **ranges;
    Range range;
    int currentGridEntryDebug;
};
class hknpSimulationContext
{
  public:
    void *taskGraph;
    int cpuThreads, spuThreads;
    hknpSimulationThreadContext threads[12];
    hknpSimulationThreadContext &thread(int index)
    {
        return threads[index];
    }
};
class hknpSolverData
{
  public:
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *,
                   hkThreadLocalBlockStreamAllocator *, int, int, int);
};
class hknpNarrowPhaseTask;
extern void FUN_14176eeb0(hknpCollisionCacheManager *, const hknpSimulationThreadContext &);
extern void FUN_1414b2500(hknpThreadSafetyCheck *);
extern void FUN_1414b2640(hknpThreadSafetyCheck *);
extern void FUN_1418f9e00(hknpNarrowPhaseTask *, hknpSimulationContext &, hknpSolverData *, hknpCollisionCacheManager &,
                          bool);
struct Simulation
{
    char state[0x150];
    hknpSolverData *solver;
    void *taskGroup;
    hknpNarrowPhaseTask *narrow;
    void *secondGroup;
    hknpNarrowPhaseTask *second;
};
class hknpPrepareNarrowPhaseTask
{
  public:
    virtual void process();
    void *taskState;
    hknpSimulationContext *context;
    Simulation *simulation;
};

// src: PC_PDB_2019 0x1418f9660
void hknpPrepareNarrowPhaseTask::process()
{
    int id = static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(DAT_145b07bd4)));
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    if (id > 0)
    {
        monitor->timer("TtPhysics");
        monitor->timer("TtCollide");
    }
    char *cursor = monitor->end;
    char *cap = monitor->limit;
    monitor->timerAt("TtPrepareNarrowPhase", cursor, cap);
    hknpSimulationThreadContext &thread = context->thread(id);
    World *world = thread.world;
    monitor->timerAt("TtAllocateSolverData", monitor->end, cap);
    int numThreads = context->cpuThreads + context->spuThreads;
    int links = world->splitter->links;
    int cells = world->splitter->cells;
    void *memory = hkMemoryRouter::getInstance().heap().blockAlloc(0x160);
    simulation->solver =
        memory ? new (memory) hknpSolverData(thread, thread.persistent, thread.temp, numThreads, cells, links) : 0;
    monitor->timer(DAT_142c630d0);
    thread.range.begin(thread.commands->writer);
    monitor->timer("TtSortNewCaches");
    hknpCollisionCacheManager *manager = world->manager;
    FUN_14176eeb0(manager, thread);
    FUN_1414b2500(&world->access);
    FUN_1414b2640(&world->access);
    monitor->timer(DAT_142c630d0);
    Range &range = thread.range;
    FUN_14175eab0(&range, &thread.commands->writer);
    StreamWriter &writer = thread.commands->writer;
    if (range.count)
    {
        Range *head = *thread.ranges;
        if (!head->count)
            *head = range;
        else
        {
            Range *entry = static_cast<Range *>(writer.offset + 32 <= 4064 ? writer.block->m_data + writer.offset
                                                                           : FUN_14175e7b0(&writer));
            *entry = range;
            if (!head->count)
                *head = *entry;
            else
            {
                entry->next = head->next;
                head->next = entry;
            }
            writer.offset += 32;
            ++writer.count;
        }
    }
    thread.range.begin(thread.commands->writer);
    FUN_1418f9e00(simulation->narrow, *context, simulation->solver, *manager, false);
    FUN_1418f9e00(simulation->second, *context, simulation->solver, *manager, false);
    cursor = monitor->end;
    cap = monitor->limit;
    monitor->timerAt(DAT_142c630d0, cursor, cap);
    if (id > 0)
    {
        monitor->timerAt(DAT_142c630d0, monitor->end, cap);
        monitor->timer(DAT_142c630d0);
    }
}
}   // namespace f4m_1418f9660

// @f4 0x1418f9e00
namespace f4m_1418f9e00 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream thread-local slot
extern const char DAT_142dba830[];    // end-of-list timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

namespace hkAlgorithm
{
    template <typename T>
    struct less
    {
        __forceinline bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    inline void quickSort(T* pArr, int numElements, L cmpLess)
    {
        if (numElements > 1)
        {
            quickSortRecursive(pArr, 0, numElements - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int numElements)
    {
        quickSort(pArr, numElements, less<T>());
    }
}

struct hkBlockStreamBase
{
    struct Range
    {
        Range() { m_numElements = 0; }
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }

        void* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
        int m_numElements;
    };
};

template <typename T>
struct hknpGrid
{
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    __forceinline void operator=(const hknpGrid<T>* grid) { if (grid) { m_entries = grid->m_entries.begin(); } }

    const T* m_entries;
};

struct hknpCollisionCacheStream
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hkUint64> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

class hknpSpaceSplitter
{
public:
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    int m_type;
    int m_spaceSplitterFlags;
    int m_unused;
    int m_numCells;
    int m_numLinks;
};

class hkBlockStreamAllocator;
class hknpBody;
class hknpMotion;
class hknpBodyQuality;
class hknpMaterial;
class hknpSolverData;
struct hkIntSpaceUtil
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
};

struct hknpLastFrameContactData
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void* m_vtable;
    hkBlockStreamAllocator* m_blockStreamAllocator;
};

struct hknpBodyManager
{
    void* m_world;
    void* m_bodyIdToCellIndexMap;
    hkArray<hknpBody> m_bodies;
};

struct hknpMotionManager
{
    void* m_world;
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    hknpBodyManager m_bodyManager;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hknpMotionManager m_motionManager;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hknpSpaceSplitter* m_spaceSplitter;
    void* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    void* m_collisionCacheManager;
    void* m_collisionDispatcher;
    void* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hknpLastFrameContactData m_lastFrameContactData;
    hkUint64 unk310;
    hkUint64 unk318;
    hkUint64 unk320;
    hkUint64 unk328;
    hknpSolverInfo m_solverInfo;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    hkUint32 m_numQualities;
    const hknpMaterial* m_materials;
    hkUint32 m_numMaterials;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hkUint64 unk170;
    hkUint64 unk178;
    hkUint64 unk180;
    hkUint64 unk188;
    hkUint64 unk190;
    hkUint64 unk198;
    hkUint64 unk1a0;
    hkUint64 unk1a8;
    hkUint64 unk1b0;
    hkUint64 unk1b8;
    hkUint64 unk1c0;
    hkUint64 unk1c8;
    hkUint64 unk1d0;
    hkUint64 unk1d8;
    hkUint64 unk1e0;
    hkUint64 unk1e8;
    hkUint64 unk1f0;
    hkUint64 unk1f8;
    hkUint64 unk200;
    hkUint64 unk208;
    hkUint64 unk210;
    hkUint64 unk218;
    hkUint64 unk220;
    hkUint64 unk228;
    hkUint64 unk230;
    hkUint64 unk238;
    hkUint64 unk240;
    hkUint64 unk248;
    hkUint64 unk250;
    hkUint64 unk258;
    hkUint64 unk260;
    hkUint64 unk268;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

struct hknpNarrowPhaseData
{
    const void* m_lastFrameContactData;
    hknpSpaceSplitter* m_spaceSplitter;
    void* m_collisionDispatcher;
    const void* m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
    hknpBody* m_bodies;
    hknpMotion* m_motions;
    const void* m_intSpaceUtil;
    void* m_modifierManager;
    void* m_eventDispatcher;
    void* m_shapeTagCodec;
    void* m_collisionFilter;
    int m_cellIndexForNewCaches;
    int m_cellIndexForMergedCaches;
    const hknpBodyQuality* m_qualities;
    hkUint32 m_numQualities;
    const hknpMaterial* m_materials;
    hkUint32 m_numMaterials;
    hkBlockStreamAllocator* m_heapAllocator;
    hkBlockStreamAllocator* m_tempAllocator;
    hknpSimulationContext* m_simulationContext;
    void* m_userData;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask
    {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        hkUint8 m_linkIndex;
        hkUint8 m_cellIndex;
        hkUint16 unk16;
        hkUint64 unk18;

        __forceinline bool operator<(const ExistingPairsSubTask& other) const { return m_cost > other.m_cost; }
    };

    struct NewPairSubTask
    {
        hkUint64 unk00;
        hkUint64 unk08;
    };

    struct ThreadOutput
    {
        ThreadOutput();
        ~ThreadOutput();

        hkUint64 unk000;
        hkUint64 unk008;
        hkUint64 unk010;
        hkUint64 unk018;
        hkUint64 unk020;
        hkUint64 unk028;
        hkUint64 unk030;
        hkUint64 unk038;
        hkUint64 unk040;
        hkUint64 unk048;
        hkUint64 unk050;
        hkUint64 unk058;
        hkUint64 unk060;
        hkUint64 unk068;
        hkUint64 unk070;
        hkUint64 unk078;
        hkUint64 unk080;
        hkUint64 unk088;
        hkUint64 unk090;
        hkUint64 unk098;
        hkUint64 unk0a0;
        hkUint64 unk0a8;
        hkUint64 unk0b0;
        hkUint64 unk0b8;
        hkUint64 unk0c0;
        hkUint64 unk0c8;
        hkUint64 unk0d0;
        hkUint64 unk0d8;
        hkUint64 unk0e0;
        hkUint64 unk0e8;
        hkUint64 unk0f0;
        hkUint64 unk0f8;
        hkUint64 unk100;
        hkUint64 unk108;
        hkUint64 unk110;
        hkUint64 unk118;
        hkUint64 unk120;
        hkUint64 unk128;
        hkUint64 unk130;
        hkUint64 unk138;
        hkUint64 unk140;
        hkUint64 unk148;
        hkUint64 unk150;
        hkUint64 unk158;
        hkUint64 unk160;
        hkUint64 unk168;
        hkUint64 unk170;
        hkUint64 unk178;
        hkUint64 unk180;
        hkUint64 unk188;
        hkUint64 unk190;
        hkUint64 unk198;
        hkUint64 unk1a0;
        hkUint64 unk1a8;
        hkUint64 unk1b0;
        hkUint64 unk1b8;
        hkUint64 unk1c0;
        hkUint64 unk1c8;
        hkUint64 unk1d0;
        hkUint64 unk1d8;
        hkUint64 unk1e0;
        hkUint64 unk1e8;
        hkUint64 unk1f0;
        hkUint64 unk1f8;
        hkUint64 unk200;
        hkUint64 unk208;
        hkUint64 unk210;
        hkUint64 unk218;
        hkUint64 unk220;
        hkUint64 unk228;
        hkUint64 unk230;
        hkUint64 unk238;
        hkUint64 unk240;
        hkUint64 unk248;
        hkUint64 unk250;
        hkUint64 unk258;
        hkUint64 unk260;
        hkUint64 unk268;
        hkUint64 unk270;
        hkUint64 unk278;
        hkUint64 unk280;
        hkUint64 unk288;
        hkUint64 unk290;
        hkUint64 unk298;
        hkUint64 unk2a0;
        hkUint64 unk2a8;
        hkUint64 unk2b0;
        hkUint64 unk2b8;
        hkUint64 unk2c0;
        hkUint64 unk2c8;
        hkUint64 unk2d0;
        hkUint64 unk2d8;
        hkUint64 unk2e0;
        hkUint64 unk2e8;
        hkUint64 unk2f0;
        hkUint64 unk2f8;
        hkUint64 unk300;
        hkUint64 unk308;
        hkUint64 unk310;
        hkUint64 unk318;
        hkUint64 unk320;
        hkUint64 unk328;
        hkUint64 unk330;
        hkUint64 unk338;
        hkUint64 unk340;
        hkUint64 unk348;
        hkUint64 unk350;
        hkUint64 unk358;
        hkUint64 unk360;
        hkUint64 unk368;
        hkUint64 unk370;
        hkUint64 unk378;
        hkUint64 unk380;
        hkUint64 unk388;
        hkUint64 unk390;
        hkUint64 unk398;
        hkUint64 unk3a0;
        hkUint64 unk3a8;
        hkUint64 unk3b0;
        hkUint64 unk3b8;
        hkUint64 unk3c0;
        hkUint64 unk3c8;
        hkUint64 unk3d0;
        hkUint64 unk3d8;
        hkUint64 unk3e0;
        hkUint64 unk3e8;
        hkUint64 unk3f0;
        hkUint64 unk3f8;
        hkUint64 unk400;
        hkUint64 unk408;
        hkUint64 unk410;
        hkUint64 unk418;
        hkUint64 unk420;
        hkUint64 unk428;
        hkUint64 unk430;
        hkUint64 unk438;
        hkUint64 unk440;
        hkUint64 unk448;
        hkUint64 unk450;
        hkUint64 unk458;
        hkUint64 unk460;
        hkUint64 unk468;
        hkUint64 unk470;
        hkUint64 unk478;
        hkUint64 unk480;
        hkUint64 unk488;
        hkUint64 unk490;
        hkUint64 unk498;
        hkUint64 unk4a0;
        hkUint64 unk4a8;
        hkUint64 unk4b0;
        hkUint64 unk4b8;
        hkUint64 unk4c0;
        hkUint64 unk4c8;
        hkUint64 unk4d0;
        hkUint64 unk4d8;
        hkUint64 unk4e0;
        hkUint64 unk4e8;
        hkUint64 unk4f0;
        hkUint64 unk4f8;
        hkUint64 unk500;
        hkUint64 unk508;
        hkUint64 unk510;
        hkUint64 unk518;
        hkUint64 unk520;
        hkUint64 unk528;
        hkUint64 unk530;
        hkUint64 unk538;
        hkUint64 unk540;
        hkUint64 unk548;
        hkUint64 unk550;
        hkUint64 unk558;
        hkUint64 unk560;
        hkUint64 unk568;
        hkUint64 unk570;
        hkUint64 unk578;
        hkUint64 unk580;
        hkUint64 unk588;
        hkUint64 unk590;
        hkUint64 unk598;
        hkUint64 unk5a0;
        hkUint64 unk5a8;
        hkUint64 unk5b0;
        hkUint64 unk5b8;
        hkUint64 unk5c0;
        hkUint64 unk5c8;
        hkUint64 unk5d0;
        hkUint64 unk5d8;
        hkUint64 unk5e0;
        hkUint64 unk5e8;
        hkUint64 unk5f0;
        hkUint64 unk5f8;
        hkUint64 unk600;
        hkUint64 unk608;
        hkUint64 unk610;
        hkUint64 unk618;
        hkUint64 unk620;
        hkUint64 unk628;
        hkUint64 unk630;
        hkUint64 unk638;
        hkUint64 unk640;
        hkUint64 unk648;
        hkUint64 unk650;
        hkUint64 unk658;
        hkUint64 unk660;
        hkUint64 unk668;
        hkUint64 unk670;
        hkUint64 unk678;
        hkUint64 unk680;
        hkUint64 unk688;
        hkUint64 unk690;
        hkUint64 unk698;
        hkUint64 unk6a0;
        hkUint64 unk6a8;
        hkUint64 unk6b0;
        hkUint64 unk6b8;
        hkUint64 unk6c0;
        hkUint64 unk6c8;
        hkUint64 unk6d0;
        hkUint64 unk6d8;
        hkUint64 unk6e0;
        hkUint64 unk6e8;
        hkUint64 unk6f0;
        hkUint64 unk6f8;
        hkUint64 unk700;
        hkUint64 unk708;
    };

    void init(hknpSimulationContext& simulationContext, hknpSolverData* solverData, hknpCollisionCacheManager& cacheManager, bool processPpuCaches);

    hknpNarrowPhaseData m_sharedData;
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkPadSpu<hkUint32> m_currentSubTaskIndex;
    hkPadSpu<hkUint32*> m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
    hkPadSpu<hknpSolverData*> m_solverData;
    hkPadSpu<hknpCollisionCacheStream*> m_cacheStreamIn;
    hkPadSpu<hknpCollisionCacheStream*> m_childCacheStreamIn;
    hkUint8 m_firstThread;
    hkBool m_runOnPpu;
    hkBool m_waitForCacheDeactivation;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn2;
    hkPadSpu<hknpCollisionCacheStream*> m_cacheStreamIn2;
    hkPadSpu<hknpCollisionCacheStream*> m_childCacheStreamIn2;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridOut;
    hknpGridEntries<hkBlockStreamBase::Range> m_inactiveCacheGridOut;
};

// src: PC_PDB_2019 0x1418f9e00
// hkAlgorithm::quickSortRecursive<ExistingPairsSubTask, less<ExistingPairsSubTask> >
void FUN_1418fb370(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int d, int h, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess);
namespace hkAlgorithm {
template <>
inline void quickSortRecursive(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int d, int h, less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess)
{
    FUN_1418fb370(pArr, d, h, cmpLess);
}
}

void hknpNarrowPhaseTask::init(hknpSimulationContext& simulationContext, hknpSolverData* solverData, hknpCollisionCacheManager& cacheManager, bool processPpuCaches)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtInitNarrowPhaseTask";
        h->m_nameOfFirstSplit = "StInit";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    m_solverData = solverData;
    m_runOnPpu = processPpuCaches;
    m_currentSubTaskIndex = 0;
    m_currentSubTaskIndexPpu = &m_currentSubTaskIndex.ref();
    m_waitForCacheDeactivation = false;

    if (m_inputType == INPUT_EXISTING_PAIRS)
    {
        m_cacheStreamIn = &cacheManager.m_cacheStream;
        m_childCacheStreamIn = &cacheManager.m_childCacheStream;
        m_cacheStreamIn2 = &cacheManager.m_mergeCacheStream;
        m_childCacheStreamIn2 = &cacheManager.m_mergeChildCacheStream;
    }
    else
    {
        m_cacheStreamIn2 = 0;
        m_childCacheStreamIn2 = 0;
        m_cacheStreamIn = &cacheManager.m_newCacheStream;
        m_childCacheStreamIn = &cacheManager.m_newChildCacheStream;
    }

    {
        const hknpSimulationThreadContext* __restrict tlp = simulationContext.getThreadContext();
        const hknpSimulationThreadContext& tl = *tlp;
        hknpWorld* world = tl.m_world;
        m_sharedData.m_spaceSplitter = world->m_spaceSplitter;
        m_sharedData.m_heapAllocator = tl.m_heapAllocator->m_blockStreamAllocator;
        m_sharedData.m_tempAllocator = tl.m_tempAllocator->m_blockStreamAllocator;
        m_sharedData.m_simulationContext = &simulationContext;
        m_sharedData.m_solverInfo = &world->m_solverInfo;
        m_sharedData.m_collisionTolerance = world->m_collisionTolerance;
        m_sharedData.m_lastFrameContactData = world->m_contactCachingEnabled ? &world->m_lastFrameContactData : 0;
        m_sharedData.m_bodies = world->m_bodyManager.m_bodies.begin();
        m_sharedData.m_motions = world->m_motionManager.m_motions.begin();
        m_sharedData.m_qualities = tl.m_qualities;
        m_sharedData.m_numQualities = tl.m_numQualities;
        m_sharedData.m_materials = tl.m_materials;
        m_sharedData.m_numMaterials = tl.m_numMaterials;
        m_sharedData.m_intSpaceUtil = &world->m_intSpaceUtil;
        const hkUint32 cellIndex = (m_inputType == INPUT_EXISTING_PAIRS) ? hkUint32(-1) : 0;
        m_sharedData.m_cellIndexForNewCaches = cellIndex;
        m_sharedData.m_cellIndexForMergedCaches = cellIndex;
    }

    const int numThreads = simulationContext.m_numCpuThreads;
    m_firstThread = 0;
    m_threadOutputs.setSize(numThreads);

    if (m_inputType == INPUT_EXISTING_PAIRS)
    {
        if (timerStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
            h->m_commandAndMonitor = "StCreateSubTasks";
            h->setTime();
            timerStream.setEnd(reinterpret_cast<char*>(h + 1));
        }

        const hknpSimulationThreadContext& tl = *simulationContext.getThreadContext();
        const hknpSpaceSplitter* splitter = tl.m_world->m_spaceSplitter;
        hknpGrid<hkBlockStreamBase::Range>* mergeCacheGrid = &cacheManager.m_mergeCacheGrid;
        hknpGrid<hkBlockStreamBase::Range>* cacheGrid = &cacheManager.m_cacheGrid;
        hknpGrid<hkBlockStreamBase::Range>* inactiveCacheGrid = &cacheManager.m_inactiveCacheGrid;
        const int numLinks = splitter->m_numLinks;

        inactiveCacheGrid->m_entries.setSize(numLinks);
        for (int i = 0; i < inactiveCacheGrid->m_entries.getSize(); i++)
        {
            inactiveCacheGrid->m_entries[i].setEmpty();
        }
        // Q14: a one-pass block around the grid hand-over keeps the loop's reload order of the two input grids
        for (int pass = 0; pass < 1; pass++)
        {
        m_inactiveCacheGridOut = inactiveCacheGrid;
        m_cacheGridIn = cacheGrid;
        m_cacheGridOut = cacheGrid;
        m_cacheGridIn2 = mergeCacheGrid;

        }
        m_existingPairsSubTasks.reserve(numLinks);
        for (int cellA = 0; cellA < splitter->m_numCells; cellA++)
        {
            for (int cellB = cellA; cellB < splitter->m_numCells; cellB++)
            {
                const int linkIndex = cellA + ((hkInt16(cellB + 1) * hkInt16(cellB)) >> 1);
                const int numCaches = m_cacheGridIn.m_entries[linkIndex].m_numElements + m_cacheGridIn2.m_entries[linkIndex].m_numElements;
                if (numCaches > 0)
                {
                    ExistingPairsSubTask& subTask = *m_existingPairsSubTasks.expandByUnchecked(1);
                    hkUint8* pLink = &subTask.m_linkIndex;
                    *pLink = hkUint8(linkIndex);
                    subTask.m_cellIndex = (cellA == cellB) ? hkUint8(cellA) : hkUint8(0xff);
                    subTask.m_cost = numCaches * 10;
                }
            }
        }
        hkAlgorithm::quickSort(m_existingPairsSubTasks.begin(), m_existingPairsSubTasks.getSize());
    }

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = DAT_142dba830;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace f4m_1418f9e00
