// src/f4staging/f4blk_141910000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"

// @f4 0x14191b540
namespace f4m_14191b540 {
struct Object2;
struct Object;
struct Object3;
struct Object4;

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x8];
    void* m20;
};

extern int DAT_145b02f18;
extern int DAT_145b07bd4;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb680[];
extern unsigned char DAT_142dc5270[];
extern void* DAT_142c175d0[];
void* FUN_1416e4b50(void*);
void* FUN_14178e380(void*, void*);

void FUN_14191b540(Object3* apArg1)
{
    Object* result = ((Object * (*)(int))DAT_142c175d0[0])(DAT_145b07bd4);
    Object* result2 = ((Object * (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
    if ((int)result > 0)
    {
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value3 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142dbb6f0;
            value3->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value3->m10;
        }
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value4 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142dbb680;
            value4->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value4->m10;
        }
    }
    if ((void*)result2->m8 < (void*)result2->m18)
    {
        Object2* value5 = result2->m8;
        result2->m8->m0 = (const char*)DAT_142dc5270;
        value5->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value5->m10;
    }
    FUN_1416e4b50(apArg1->m10->m20);
    FUN_14178e380(apArg1->m10->m8, apArg1->m10->m10);
    Object2* cur = result2->m8;
    void* end = result2->m18;
    if ((void*)cur < end)
    {
        Object2* value8 = cur;
        result2->m8->m0 = (const char*)DAT_142c630d0;
        value8->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value8->m10;
    }
    if ((int)result > 0)
    {
        if ((void*)result2->m8 < end)
        {
            Object2* value11 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142c630d0;
            value11->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value11->m10;
        }
        if ((void*)result2->m8 < (void*)result2->m18)
        {
            Object2* value12 = result2->m8;
            result2->m8->m0 = (const char*)DAT_142c630d0;
            value12->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value12->m10;
        }
    }
}
}   // namespace f4m_14191b540

// @f4 0x14191b6a0
namespace f4m_14191b6a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

extern int DAT_145b02f18;
extern int DAT_145b07bd4;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb680[];
extern unsigned char DAT_142dc5270[];
extern void* (*DAT_142c175d0)(int);
void FUN_14178e6c0(void*, void*, int64_t);
void FUN_14178e780(void*, void*, int64_t, int);

void FUN_14191b6a0(void* apArg1)
{
    void* tls1 = DAT_142c175d0(DAT_145b07bd4);
    Object* result2 = (Object*)DAT_142c175d0(DAT_145b02f18);
    int hasThread = (int)(intptr_t)tls1;
    Object2* cur;
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142dbb6f0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142dbb680;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
    cur = result2->m8;
    if (cur < (Object2*)result2->m18)
    {
        cur->m0 = DAT_142dc5270;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    void* tree = *(void**)((uint8_t*)apArg1 + 0x10);
    int32_t index = *(int*)((uint8_t*)apArg1 + 0x18);
    uint8_t* table = *(uint8_t**)((uint8_t*)tree + 8);
    void* body = *(void**)(table + index * 8 + 0x10);
    if (*(int*)((uint8_t*)body + 0x28) > 0)
    {
        if (*(uint8_t*)(table + index + 0x50) != 0)
        {
            FUN_14178e6c0(table, *(void**)((uint8_t*)tree + 0x10), index);
        }
        else
        {
            if (*(uint8_t*)(table + index + 0x58) != 0)
            {
                FUN_14178e780(table, *(void**)((uint8_t*)tree + 0x10), index, 0);
            }
        }
    }
    cur = result2->m8;
    void* limit = result2->m18;
    if (cur < (Object2*)limit)
    {
        cur->m0 = DAT_142c630d0;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < (Object2*)limit)
        {
            cur->m0 = DAT_142c630d0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < (Object2*)result2->m18)
        {
            cur->m0 = DAT_142c630d0;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
}
}   // namespace f4m_14191b6a0

// @f4 0x14191b820
namespace f4m_14191b820 {
extern const char DAT_142c630d0[];  // src: STRING "Et"

struct hkMonitorStream  // src: PDB 1.10.155
{
    struct TimerCommand  // src: reasoned from the timer record
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;  // 0x00
        unsigned int m_time0;             // 0x08
        unsigned int m_time1;             // 0x0c
    };

    char* getEnd() { return m_end; }
    char* getCapacityMinus16() { return m_capacityMinus16; }
    bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;            // 0x00
    char* m_end;              // 0x08
    char* m_capacity;         // 0x10
    char* m_capacityMinus16;  // 0x18
};

// The thread number and the monitor stream of the calling thread.
extern hkThreadLocalData<int> DAT_145b07bd4;                  // hkThreadNumber            // src: PDB 1.10.155
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;     // hkMonitorStream instance  // src: PDB 1.10.155

class hkThreadLocalBlockStreamAllocator;  // src: PDB 1.10.155
struct hkAabb16;                           // src: PDB 1.10.155
class hknpCollisionFilter;                // src: PDB 1.10.155

struct hknpBodyIdPair  // src: PDB 1.10.155
{
    unsigned int m_bodyA;  // 0x00
    unsigned int m_bodyB;  // 0x04
};

struct hkBlockStreamBase  // src: PDB 1.10.155
{
    class Stream
    {
    public:
        void* m_allocator;  // 0x00

        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);
    };

    struct Writer
    {
        Writer() { m_blockStream = 0; }

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, hkBlockStreamBase::Stream* blockStreamPpu);
        void finalize();

        hkBlockStreamBase::Stream* m_blockStream;         // 0x00
        void* m_currentBlock;                             // 0x08
        int m_currentByteLocation;                        // 0x10
        int m_currentBlockNumElems;                       // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;  // 0x18
        hkBool m_finalized;                               // 0x20
        int m_accessSize;                                 // 0x24
    };
};

// src: PC_PDB_2019 0x141919fa0
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

struct hknpModifierManager  // src: PDB 1.10.155
{
    std::aligned_storage<0x5e8, 8>::type m_modifierDispatchState;
    const hknpCollisionFilter* m_collisionFilter;
};

struct hknpWorld  // src: PDB 1.10.155
{
    std::aligned_storage<0x150, 16>::type m_worldState;
    hknpModifierManager* m_modifierManager;
};

class hknpSimulationThreadContext  // src: PDB 1.10.155
{
public:
    hknpWorld* m_world;
    std::aligned_storage<0x268, 8>::type m_simulationState;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    std::aligned_storage<0x168, 8>::type m_threadState;
};

struct hknpSimulationContext  // src: PDB 1.10.155
{
    void* m_taskGraph;                                 // 0x000
    int m_numCpuThreads;                               // 0x008
    int m_numSpuThreads;                               // 0x00c
    hknpSimulationThreadContext m_threadContexts[12];  // 0x010
};

struct hknpHybridBroadPhaseTaskContext  // src: PDB 1.10.155
{
    hknpSimulationContext* m_simulationContext;  // 0x00
    struct hknpHybridBroadPhase* m_broadPhase;   // 0x08
    void* m_bodies;                              // 0x10
    const hkAabb16* m_previousAabbs;             // 0x18
};

// src: PC_PDB_2019 0x141919fa0
template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    std::aligned_storage<0x20, 8>::type m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;

    static void queryTreeCollision(const hknpSimulationThreadContext& threadContext,
        const hknpCollisionFilter* filter,
        const hknpHybridAabbTree* treeA,
        const hknpHybridAabbTree* treeB,
        hkBlockStream<hknpBodyIdPair>::Writer* pairWriter,
        const hkAabb16* previousAabbs);
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeUI;

class hknpBroadPhaseConfig;  // src: RTTI

struct hknpHybridBroadPhase  // src: PDB 1.10.155
{
    virtual ~hknpHybridBroadPhase();

    const hknpBroadPhaseConfig* m_config;
    hknpHybridAabbTreeUI* m_trees[8];      // 0x10
    hkBool m_isTreeVolatile[8];            // 0x50
    hkBool m_isTreeDirty[8];               // 0x58
    int m_numLayers;                       // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;  // 0x68
};

class hkTask : public hkReferencedObject  // src: RTTI
{
public:
    virtual void process() = 0;
};

class hknpHBPTreeVsTreeTask : public hkTask  // src: RTTI
{
public:
    virtual void process();  // src: PC_PDB_2019 0x14191b820

private:
    const hknpHybridBroadPhaseTaskContext* m_context;  // 0x10
    const int m_treePairIndex;                               // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};

void hknpHBPTreeVsTreeTask::process()  // src: PC_PDB_2019 0x14191b820
{
    const int threadNum = DAT_145b07bd4.getData();
    hkMonitorStream& mStream = *DAT_145b02f18.getData();

    if (threadNum > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtPhysics";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtCollide";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "TtBroadPhase";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpHybridBroadPhaseTaskContext* context = m_context;
    hknpHybridBroadPhase* bp = context->m_broadPhase;
    const hknpHybridAabbTreeUI* treeA = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex]];
    const hknpHybridAabbTreeUI* treeB = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex + 1]];
    hknpSimulationThreadContext* threadContext = &context->m_simulationContext->m_threadContexts[threadNum];

    m_bodyPairsStream.initBlockStream(threadContext->m_tempAllocator, false);

    if (treeA->m_numObjects > 0 && treeB->m_numObjects > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtTreeVsTree";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }

        hkBlockStream<hknpBodyIdPair>::Writer pairWriter;
        pairWriter.setToEndOfStream(threadContext->m_tempAllocator, &m_bodyPairsStream);
        hknpHybridAabbTreeUI::queryTreeCollision(*threadContext,
            threadContext->m_world->m_modifierManager->m_collisionFilter,
            treeA, treeB, &pairWriter, m_context->m_previousAabbs);
        pairWriter.finalize();

        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    char* const end = mStream.getEnd();
    const char* const capacityMinus16 = mStream.getCapacityMinus16();
    if (end < capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
    if (threadNum > 0)
    {
        if (mStream.getEnd() < capacityMinus16)
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_14191b820

// @f4 0x14191ba70
namespace f4m_14191ba70 {
extern unsigned long DAT_145b07bd4;
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) { timerAt(name, end, limit); }
  void timerAt(const char *name, char *cursor, char *cap) {
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      command->ticks = static_cast<unsigned>(__rdtsc());
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkThreadLocalBlockStreamAllocator;
struct Stream;
extern void FUN_14175dba0(Stream *, hkThreadLocalBlockStreamAllocator *,
                          Stream *);
extern void FUN_14175db30(Stream *, hkThreadLocalBlockStreamAllocator *);
class hknpBodyManager;
extern void FUN_1416e4c60(hknpBodyManager *);
struct Stream {
  char state[64];
};
struct PairTask {
  char taskHeader[32];
  Stream pairs;
};
struct Thread {
  char simulation[0x270];
  hkThreadLocalBlockStreamAllocator *allocator;
  char commands[0x168];
};
struct BroadPhase {
  char trees[0x70];
  int numPairIndices;
};
struct Setup {
  struct SimulationContext {
    char taskGraph[16];
    Thread workers[12];
  };
  SimulationContext *contexts;
  BroadPhase *phase;
  char taskData[0x10];
  hknpBodyManager *manager;
  char updateTasks[0x48];
  PairTask *pairTasks[17];
  Stream *output;
};
struct MergeTask {
  char taskData[16];
  Setup *setup;
};
void FUN_14191ba70(MergeTask *task) {
  int id =
      static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(DAT_145b07bd4)));
  Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
  if (id > 0) {
    monitor->timer("TtPhysics");
    monitor->timer("TtCollide");
  }
  monitor->timer("TtBroadPhase");
  Thread &thread = task->setup->contexts->workers[id];
  int count = task->setup->phase->numPairIndices / 2;
  for (int i = 0; i < count; ++i) {
    PairTask *pair = task->setup->pairTasks[i];
    FUN_14175dba0(task->setup->output, thread.allocator, &pair->pairs);
    FUN_14175db30(&pair->pairs, thread.allocator);
  }
  monitor->timer("TtUpdatePreviousAabbs");
  FUN_1416e4c60(task->setup->manager);
  char *cursor = monitor->end;
  char *cap = monitor->limit;
  monitor->timerAt(DAT_142c630d0, cursor, cap);
  monitor->timerAt(DAT_142c630d0, monitor->end, cap);
  if (id > 0) {
    monitor->timerAt(DAT_142c630d0, monitor->end, cap);
    monitor->timer(DAT_142c630d0);
  }
}
}   // namespace f4m_14191ba70

// @f4 0x14191bd00
namespace f4m_14191bd00 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_14191bd60(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd00
void FUN_14191bd00(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_14191bd60(apData, 0, count - 1, less);
}
}   // namespace f4m_14191bd00

// @f4 0x14191bd40
namespace f4m_14191bd40 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_14191bea0(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd40
void FUN_14191bd40(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_14191bea0(apData, 0, count - 1, less);
}
}   // namespace f4m_14191bd40

// @f4 0x14191bd60
namespace f4m_14191bd60 {
// src: PC_PDB_2019 0x14191bd60
namespace {
struct TreePairState {
    int first;
    int second;
    int third;
    int key;
};
}
namespace hkAlgorithm {
template <typename T> class less {};
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <> void quickSortRecursive<TreePairState, less<TreePairState> >(TreePairState* pArr, int d, int h, less<TreePairState> cmpLess)
{
    int i, j;
    __declspec(align(16)) TreePairState str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].key > str.key) { j++; }
        while (str.key > pArr[i].key) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) TreePairState zal;
                TreePairState& pi = pArr[i];
                TreePairState& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}
}   // namespace f4m_14191bd60

// @f4 0x14191bea0
namespace f4m_14191bea0 {
// src: PC_PDB_2019 0x14191bea0
// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> >
// (Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhaseTasks.cpp): Havok's in-place quicksort.

namespace
{
    // src: PC_PDB_2019 (TreeState, reduced: an id and the priority it is sorted by, highest first)
    struct TreeState
    {
        bool operator<(const TreeState& arOther) const { return m_priority > arOther.m_priority; }

        int m_id;           // 00
        int m_priority;     // 04
    };
}

namespace hkAlgorithm
{
    // src: Havok (hkAlgorithm::less)
    template <typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    // src: Havok (hkAlgorithm::swap)
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> > (Havok's algorithm), defined under its
// placeholder name: the instance's anonymous-namespace element type cannot be named from here.
void FUN_14191bea0(TreeState* pArr, int d, int h, hkAlgorithm::less<TreeState> cmpLess)
{
    int i, j;
    TreeState str;

loop:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], str))
            j++;
        while (cmpLess(str, pArr[i]))
            i--;

        if (i >= j)
        {
            if (i != j)
                hkAlgorithm::swap(pArr[i], pArr[j]);
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
        FUN_14191bea0(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto loop;
    }
}
}   // namespace f4m_14191bea0
