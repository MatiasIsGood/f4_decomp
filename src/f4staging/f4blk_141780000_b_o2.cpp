// src/f4staging/f4blk_141780000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x14178b0a0
namespace f4m_14178b0a0 {
class hknpBody;
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142dc5fc8[];
extern void* (*DAT_142c175d0)(unsigned long);

struct hknpHybridTree { unsigned char pad[0x28]; int m_numLeaves; };

class hknpBroadPhase {
public:
    enum UpdateMode { UPDATE_DEFAULT, UPDATE_ALL };
    virtual ~hknpBroadPhase();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
};

class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    virtual void update(hknpBody* bodies, UpdateMode mode);
    void updateDirtyBodies(hknpBody* bodies);
    void updateVolatileTree(hknpBody* bodies, int treeIndex);
    void updateNonVolatileTree(hknpBody* bodies, int treeIndex, bool updateAll);

    void* m_broadPhaseConfig;
    hknpHybridTree* m_trees[8];
    char m_isTreeVolatile[8];
    char m_isTreeDirty[8];
    int m_numLayers;
    int pad64;
    void* m_collideTreePairs[2];
    unsigned char m_dirtyBodies[24];
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    void* m_taskContext;
};

// src: PC_PDB_2019 0x14178b0a0
void hknpHybridBroadPhase::update(hknpBody* bodies, hknpBroadPhase::UpdateMode mode)
{
    hkMonitorStream* mStream = (hkMonitorStream*)DAT_142c175d0(DAT_145b02f18);
    MonitorTimer(mStream, DAT_142dc5fc8);
    if (m_minDirtyBodiesBit <= m_maxDirtyBodiesBit)
        updateDirtyBodies(bodies);
    bool updateAll = (mode == UPDATE_ALL);
    for (int i = 0; i < m_numLayers; ++i) {
        hknpHybridTree* h = m_trees[i];
        if (h->m_numLeaves > 0) {
            if (m_isTreeVolatile[i])
                updateVolatileTree(bodies, i);
            else if (m_isTreeDirty[i] || updateAll)
                updateNonVolatileTree(bodies, i, updateAll);
        }
        m_isTreeDirty[i] = 0;
    }
    mStream = (hkMonitorStream*)DAT_142c175d0(DAT_145b02f18);
    MonitorTimer(mStream, DAT_142c630d0);
}
}   // namespace f4m_14178b0a0

// @f4 0x14178b520
namespace f4m_14178b520 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int DAT_145b02960;
void* FUN_14191aa90(void*);
void FUN_14191acb0(void*, void*, void*, void*, void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*, void*, void*);

void* FUN_14178b520(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    if (apArg1->m98 == 0)
    {
        Object2* result = (Object2*)(TlsGetValue(DAT_145b02960, apArg2, apArg3, apArg4));
        void* result2 = result->m58->vf1(0x100);
        void* value4 = result2;
        if (result2 != 0)
        {
            void* result3 = FUN_14191aa90(result2);
            value4 = result3;
        }
        apArg1->m98 = value4;
    }
    FUN_14191acb0(apArg1->m98, apArg2, apArg3, apArg4, apArg5, apArg6);
    return apArg2;
}
}   // namespace f4m_14178b520

// @f4 0x14178b5c0
namespace f4m_14178b5c0 {
// src: PC_PDB_2019 0x14178b5c0

struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hknpHybridAabbTree {
    char* m_nodes;
    char m_pad0[0x20 - 8];
    int m_rootIdx;
};

class hknpHybridBroadPhase {
public:
    virtual void getExtents(hkAabb16& extents) const;

    char m_pad0[0x8];
    hknpHybridAabbTree* m_trees[8];
    char m_pad1[0x60 - 0x50];
    int m_numLayers;
};

void hknpHybridBroadPhase::getExtents(hkAabb16& extents) const
{
    extents.m_min[0] = extents.m_min[1] = extents.m_min[2] = 0xFFFF;
    extents.m_key = 0;
    extents.m_max[0] = extents.m_max[1] = extents.m_max[2] = 0;
    extents.m_key1 = 0;

    for (unsigned char i = 0; i < m_numLayers; ++i)
    {
        hknpHybridAabbTree const* pTree = m_trees[i];
        int const iNode = pTree->m_rootIdx;
        if (iNode == 0x7FFFFFFF)
            continue;

        hkAabb16 const* pNode = (hkAabb16 const*)(pTree->m_nodes + ((size_t)iNode << 5));
        if (!pNode)
            continue;

        extents.m_max[0] = (extents.m_max[0] > pNode->m_max[0]) ? extents.m_max[0] : pNode->m_max[0];
        extents.m_max[1] = (extents.m_max[1] > pNode->m_max[1]) ? extents.m_max[1] : pNode->m_max[1];
        extents.m_max[2] = (extents.m_max[2] > pNode->m_max[2]) ? extents.m_max[2] : pNode->m_max[2];
        extents.m_min[0] = (extents.m_min[0] < pNode->m_min[0]) ? extents.m_min[0] : pNode->m_min[0];
        extents.m_min[1] = (extents.m_min[1] < pNode->m_min[1]) ? extents.m_min[1] : pNode->m_min[1];
        unsigned short minZ = pNode->m_min[2];
        extents.m_min[2] = (extents.m_min[2] < minZ) ? extents.m_min[2] : minZ;
    }
}
}   // namespace f4m_14178b5c0

// @f4 0x14178b6a0
namespace f4m_14178b6a0 {
// src: PC_PDB_2019 0x14178b6a0
// hknpHybridBroadPhase::findAllPairs: the monitor stream gets a timer marker,
// then every pair of collide-trees is handed to the tree-pair collision query,
// then the timer marker is closed.

extern unsigned int DAT_145b02f18;    // monitor stream thread-local slot
extern const char DAT_142c630d0[];    // timer-end marker token

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// One entry of the monitor stream: a marker name and the timer reading taken
// when the marker was pushed.
struct hkMonitorStreamTimer
{
    const char* m_name;     // +0x00
    unsigned int m_time;    // +0x08
    unsigned int m_unused;  // +0x0c
};

// The thread's monitor stream. Markers are appended until the cursor reaches
// the stream's limit.
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void pushTimerBegin(const char* name)
    {
        hkMonitorStreamTimer* timer = m_current;
        if (timer < m_limit)
        {
            timer->m_name = name;
            timer->m_time = (unsigned int)__rdtsc();
            m_current = timer + 1;
        }
    }

    void pushTimerEnd()
    {
        hkMonitorStreamTimer* timer = m_current;
        if (timer < m_limit)
        {
            timer->m_name = DAT_142c630d0;
            timer->m_time = (unsigned int)__rdtsc();
            m_current = timer + 1;
        }
    }

    hkMonitorStreamTimer* m_start;      // +0x00
    hkMonitorStreamTimer* m_current;    // +0x08
    hkMonitorStreamTimer* m_end;        // +0x10
    hkMonitorStreamTimer* m_limit;      // +0x18
};

class hknpWorld;
class hknpCollisionFilter;
struct hkAabb16;
struct hknpBodyIdPair;

template <class T>
class hkBlockStream
{
public:
    class Writer { };
};

// The simulation context; only the world pointer is needed here.
class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;     // +0x00 (hkPadSpu<hknpWorld*>)
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;          // +0x00
    int m_size;         // +0x08
    int m_capacity;     // +0x0c
};

template <class T0, class T1, class T2>
class hknpHybridAabbTree
{
public:
    static void queryTreeCollision(
        hknpSimulationThreadContext const& context,
        hknpCollisionFilter const* filter,
        hknpHybridAabbTree const* treeA,
        hknpHybridAabbTree const* treeB,
        typename hkBlockStream<hknpBodyIdPair>::Writer* writer,
        hkAabb16 const* aabb);
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridAabbTree;

class hknpHybridBroadPhase
{
public:
    virtual void findAllPairs(hknpSimulationThreadContext const& context,
                              hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);

    void* m_broadPhaseConfig;               // +0x08
    HybridAabbTree* m_trees[8];             // +0x10
    bool m_isTreeVolatile[8];               // +0x50
    bool m_isTreeDirty[8];                  // +0x58
    int m_numLayers;                        // +0x60
    hkArray<int> m_collideTreePairs;        // +0x68
};

void hknpHybridBroadPhase::findAllPairs(hknpSimulationThreadContext const& context,
                                        hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter)
{
    hkMonitorStream::getInstance().pushTimerBegin("TtFindAllPairs");

    const hknpCollisionFilter* collisionFilter =
        *reinterpret_cast<const hknpCollisionFilter* const*>(
            reinterpret_cast<const char*>(
                *reinterpret_cast<void* const*>(
                    reinterpret_cast<const char*>(context.m_world) + 0x150))
            + 0x5e8);

    const int size = m_collideTreePairs.getSize();
    for (int i = 0; i < size; i += 2)
    {
        HybridAabbTree* treeA = m_trees[m_collideTreePairs[i]];
        HybridAabbTree* treeB = m_trees[m_collideTreePairs[i + 1]];
        HybridAabbTree::queryTreeCollision(context, collisionFilter,
                                           treeA, treeB, newPairsWriter, 0);
    }

    hkMonitorStream::getInstance().pushTimerEnd();
}
}   // namespace f4m_14178b6a0
