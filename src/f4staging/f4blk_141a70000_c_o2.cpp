// src/f4staging/f4blk_141a70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x141a7c2b0
namespace f4m_141a7c2b0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}
extern unsigned long DAT_145b02f18;
extern "C" char DAT_142c630d0[];

struct ProfileEvent {
    const void* m_name;      // +0x00
    unsigned int m_ticks;    // +0x08
};

struct ProfileLog {
    unsigned __int64 m_unk00;
    ProfileEvent* m_current; // +0x08
    unsigned __int64 m_unk10;
    ProfileEvent* m_end;     // +0x18
};

struct hknpIdxRange {
    unsigned int m_start;
    unsigned int m_length;
};

template <class T>
class hknpGrid {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hknpCdPairStream {
public:
    unsigned char m_pad00[8];
    int m_count;             // +0x08
    unsigned char m_pad0c[0x500 - 12];
};

template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hknpSolverData {
public:
    unsigned char m_pad00[320];
    hkArray<hknpCdPairStream> m_threadData; // +0x140
};

class hkUnionFind {
public:
    int collapseTree();
};

class hknpDeactivationStepInfo {
public:
    hkUnionFind* m_unionFind; // +0x00
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(hknpCdPairStream const& stream, hknpGrid<hknpIdxRange> const& grid);
    void addActiveBodyPairsEnd();
};

// src: PC_PDB_2019 0x141a7c2b0
void hknpAddActiveBodyPairsProcess(hknpSolverData const* solverData, hknpDeactivationStepInfo* deactivationStepInfo, hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(DAT_145b02f18);
    if (log->m_current < log->m_end) {
        ProfileEvent* event = log->m_current;
        event->m_name = "TtAddActiveBodyPairs";
        event->m_ticks = (unsigned int)__rdtsc();
        log->m_current = event + 1;
    }

    deactivationStepInfo->addActiveBodyPairsBegin();

    for (int i = 0; i < solverData->m_threadData.m_size; ++i) {
        hknpCdPairStream const& stream = solverData->m_threadData.m_data[i];
        if (stream.m_count != 0) {
            deactivationStepInfo->addActiveBodyPairs(stream, *cellIdxToGlobalSolverId);
        }
    }

    deactivationStepInfo->addActiveBodyPairsEnd();
    deactivationStepInfo->m_unionFind->collapseTree();

    if (log->m_current < log->m_end) {
        ProfileEvent* event = log->m_current;
        event->m_name = DAT_142c630d0;
        event->m_ticks = (unsigned int)__rdtsc();
        log->m_current = event + 1;
    }
}
}   // namespace f4m_141a7c2b0

// @f4 0x141a7c3c0
namespace f4m_141a7c3c0 {
// src: PC_PDB_2019 0x141a7c3c0

class hknpCollisionCacheStream;
class hknpDeactivationManager;

// The world object the thread context points at; only the two members this
// path reads are named.
struct hknpWorld
{
    unsigned char m_unknown0000[0x1f0];
    void* m_collisionCacheManager;                       // 0x1f0
    unsigned char m_unknown1f8[0x2a8];
    hknpDeactivationManager* m_deactivationManager;      // 0x4a0
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;                                  // 0x00
};

// The per-thread event stream the timers append to. One event is a name and a
// low-resolution timestamp, sixteen bytes in all.
struct hkMonitorStreamEvent
{
    const char* m_name;                                  // 0x00
    unsigned int m_time;                                 // 0x08
    unsigned int m_reserved;                             // 0x0c
};

struct hkMonitorStream
{
    char* m_start;                                       // 0x00
    char* m_end;                                         // 0x08
    char* m_unknown10;                                   // 0x10
    char* m_capacity;                                    // 0x18
};

class hknpDeactivationManager
{
public:
    void garbageCollectInactiveCaches(hknpSimulationThreadContext const& tl,
                                      hknpCollisionCacheStream* streamA,
                                      hknpCollisionCacheStream* streamB,
                                      bool full);
};

extern unsigned long DAT_145b02f18;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void hknpGarbageCollectInactiveCachesProcess(hknpSimulationThreadContext const& tl, unsigned char cellIdx)
{
    (void)cellIdx;

    hkMonitorStream* monitorStream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));

    hkMonitorStreamEvent* beginEvent = reinterpret_cast<hkMonitorStreamEvent*>(monitorStream->m_end);
    if (monitorStream->m_end < monitorStream->m_capacity)
    {
        beginEvent->m_name = "TtGarbageCollectInactive";
        beginEvent->m_time = (unsigned int)__rdtsc();
        monitorStream->m_end = reinterpret_cast<char*>(beginEvent + 1);
    }

    hknpWorld* world = tl.m_world;
    void* cacheMgr = world->m_collisionCacheManager;
    world->m_deactivationManager->garbageCollectInactiveCaches(
        tl,
        reinterpret_cast<hknpCollisionCacheStream*>(static_cast<char*>(cacheMgr) + 0x600),
        reinterpret_cast<hknpCollisionCacheStream*>(static_cast<char*>(cacheMgr) + 0x700),
        false);

    hkMonitorStreamEvent* endEvent = reinterpret_cast<hkMonitorStreamEvent*>(monitorStream->m_end);
    if (monitorStream->m_end < monitorStream->m_capacity)
    {
        endEvent->m_name = "Et";
        endEvent->m_time = (unsigned int)__rdtsc();
        monitorStream->m_end = reinterpret_cast<char*>(endEvent + 1);
    }
}
}   // namespace f4m_141a7c3c0

// @f4 0x141a7c620
namespace f4m_141a7c620 {
class hkMemoryAllocator;

template<typename T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node;

        CallTree(hkMemoryAllocator* a) : m_allocator(a), m_rootNode(-1), m_firstFreeNode(-1) {}

        hkArrayBase<Node>  m_nodes;
        hkMemoryAllocator* m_allocator;
        int                m_rootNode;
        int                m_firstFreeNode;
    };
};

class hkMemorySnapshot
{
public:
    struct Allocation;
    struct Provider;

    hkMemorySnapshot(hkMemoryAllocator* a);

    hkMemoryAllocator*        m_mem;
    hkArrayBase<Allocation>   m_allocations;
    hkArrayBase<Provider>     m_providers;
    int                       m_routerWiring[5];
    hkStackTracer::CallTree   m_callTree;
};

// src: PC_PDB_2019 0x141a7c620
hkMemorySnapshot::hkMemorySnapshot(hkMemoryAllocator* a)
    : m_mem(a)
    , m_callTree(a)
{
}
}   // namespace f4m_141a7c620

// @f4 0x141a7c670
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a7c670 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Havok's string helpers.  src: modding community (Buffout 4 PDB)
namespace hkString {
    // src: PC_PDB_2019 (bound name)
    void strNcpy(char* dst, const char* src, int n);
}

// Havok's dynamic array without an allocator of its own.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T* begin() const { return m_data; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* data, int size);
    // Adds one default-constructed element.  src: reasoned
    HK_FORCE_INLINE T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Records the call stacks of allocations.  src: PC_PDB_2019 (class name)
class hkStackTracer {
public:
    // A tree of the recorded call stacks.  src: PC_PDB_2019 (class name)
    class CallTree {
    public:
        // src: PC_PDB_2019 (bound name)
        CallTree(const CallTree& rhs);
        // The nodes, the allocator and the free list (0x20 bytes).  src: reasoned
        uint64_t pad00[4];
    };
};

// A copy of the state of the memory system at one moment.  src: PC_PDB_2019 (class name, field names and types of 0x141a7c670)
class hkMemorySnapshot {
public:
    // One recorded allocation.  src: PC_PDB_2019 (class name)
    struct Allocation;
    // One allocator that gives memory, with the allocators it takes memory from.  src: reasoned
    struct Provider {
        char m_name[32];
        hkArrayBase<int> m_parentIndices;
    };

    hkMemorySnapshot(const hkMemorySnapshot& rhs);

    hkMemoryAllocator* m_mem;
    hkArrayBase<Allocation> m_allocations;
    hkArrayBase<Provider> m_providers;
    // Which provider each router allocator uses.  src: PC_PDB_2019 (field name and size)
    int m_routerWiring[5];
    hkStackTracer::CallTree m_callTree;
};

// src: PC_PDB_2019 0x141a7c670
hkMemorySnapshot::hkMemorySnapshot(const hkMemorySnapshot& rhs)
    : m_mem(rhs.m_mem), m_callTree(rhs.m_callTree)
{
    m_allocations._append(*m_mem, rhs.m_allocations.begin(), rhs.m_allocations.getSize());
    const hkArrayBase<Provider>& providers = rhs.m_providers;
    for (int i = 0; i < providers.getSize(); i++) {
        Provider& p = m_providers._expandOne(*m_mem);
        hkString::strNcpy(p.m_name, providers[i].m_name, sizeof(p.m_name));
        p.m_parentIndices._append(*m_mem, providers[i].m_parentIndices.begin(),
                                  providers[i].m_parentIndices.getSize());
    }
}
}   // namespace f4m_141a7c670
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a7c7c0
namespace f4m_141a7c7c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};


void FUN_141a7c7c0(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    apArg1->m50 = apArg2;
}
}   // namespace f4m_141a7c7c0

// @f4 0x141a7c7d0
namespace f4m_141a7c7d0 {
void FUN_1418e48f0(void* destination, void* source);
void FUN_1416550a0(void* destination, void* source, uint32_t size);

struct SubObject_141a7c7d0 {
    uint64_t unk00;                            
};

struct State_141a7c7d0 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint32_t unk10;                            
    uint32_t unk14;                            
    uint64_t unk18;                            
    uint32_t unk20;                            
    uint32_t unk24;                            
    uint8_t unk28[0x14];                       
    SubObject_141a7c7d0 unk40;                 
};

void FUN_141a7c7d0(State_141a7c7d0* dest, State_141a7c7d0* source)
{
    dest->unk00 = source->unk00;
    uint64_t saved08 = source->unk08;
    uint32_t saved14 = source->unk14;
    uint32_t saved10 = source->unk10;
    source->unk00 = 0;
    dest->unk08 = saved08;
    dest->unk14 = saved14;
    dest->unk10 = saved10;
    source->unk08 = 0;
    source->unk10 = 0;
    source->unk14 = 0x80000000;

    uint32_t saved24 = (&source->unk24)[0];
    uint32_t saved20 = source->unk20;
    uint64_t saved18 = (&source->unk18)[0];
    dest->unk18 = saved18;
    dest->unk20 = saved20;
    dest->unk24 = saved24;

    SubObject_141a7c7d0* srcSub = &source->unk40;
    SubObject_141a7c7d0* dstSub = &dest->unk40;
    source->unk18 = 0;
    source->unk20 = 0;
    source->unk24 = 0x80000000;
    FUN_1418e48f0(dstSub, srcSub);

    uint8_t* srcArray = source->unk28;
    uint8_t* dstArray = dest->unk28;
    FUN_1416550a0(dstArray, srcArray, 0x14);
}
}   // namespace f4m_141a7c7d0

// @f4 0x141a7c870
namespace f4m_141a7c870 {
struct VolAt___int64 { volatile __int64 v; }; struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64, int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(__int64, int);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(__int64, int);
};


void FUN_141a7c870(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    unsigned int v1012;

    __int64 v1014;
    unsigned int v1015;
    __int64 v1002;
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1033;
    ;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    unsigned int v1059;
    unsigned int v1060;
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (unsigned int)(*(int*)((char*)(v1007) + 20));
    *(int*)((char*)(v1007) + 16) = (int)((unsigned int)(v1009));
    if ((int)(v1010) >= (int)0) {
        v1011 = (__int64)(((VolAt___int64*)((char*)(v1008)))->v);
        v1012 = (unsigned int)(v1010 & (unsigned int)1073741823);

        v1014 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        v1015 = (unsigned int)(((unsigned int)(v1012 * (unsigned int)3)) << (unsigned char)3);
        v1002 = (__int64)(*(__int64(**)(__int64, __int64, int))((char*)(v1011) + 32))(v1008, (__int64)(v1014), (int)((int)(v1015)));
    }
    *(__int64*)((char*)(v1007) + 8) = (__int64)(v1009);
    *(int*)((char*)(v1007) + 20) = (int)((int)((-2147483647 - 1)));
    v1028 = (unsigned int)((unsigned int)(v1009));
    if ((int)*(int*)((char*)(v1007) + 32) > (int)((unsigned int)(v1009))) {
        v1029 = (__int64)(v1009);
        do {
            v1030 = (__int64)(*(__int64*)((char*)(v1007) + 24));
            v1031 = (__int64)(*(__int64*)((char*)(v1007)));
            v1032 = (__int64)(v1030 + v1029);
            v1033 = (unsigned int)(*(int*)((char*)(v1032) + 44));
            *(int*)((char*)(v1032) + 40) = (int)((unsigned int)(v1009));
            if ((int)(v1033) >= (int)0) {
                __assume(v1031 != 0);
                v1035 = (__int64)(*(__int64*)((char*)(v1032) + 32));
                v1036 = (unsigned int)(v1033 & (unsigned int)1073741823);
                v1037 = (unsigned int)(v1036 * 4);
                ((vc1*)(v1031))->s4((__int64)(v1035), (int)((int)(v1037)));
            }
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            *(__int64*)((char*)(v1032) + 32) = (__int64)(v1009);
            *(int*)((char*)(v1032) + 44) = (int)((int)((-2147483647 - 1)));
            v1029 = (__int64)(v1029 + (__int64)48);
        } while ((int)(v1028) < (int)*(int*)((char*)(v1007) + 32));
    }
    v1053 = (unsigned int)(*(int*)((char*)(v1007) + 36));
    v1054 = (__int64)(*(__int64*)((char*)(v1007)));
    *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1009));
    if ((int)(v1053) >= (int)0) {
        v1057 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        v1058 = (unsigned int)(v1053 & (unsigned int)1073741823);
        v1056 = (__int64)(((VolAt___int64*)((char*)(v1054)))->v);
        v1059 = (unsigned int)(v1058 * (unsigned int)3);
        v1060 = (unsigned int)(v1059 << (unsigned char)4);
        (*(void(**)(__int64, __int64, int))((char*)(v1056) + 32))(v1054, (__int64)(v1057), (int)((int)(v1060)));
    }
    ((int*)((char*)(v1007) + 36))[0] = (int)((int)((-2147483647 - 1)));
    *(__int64*)((char*)(v1007) + 24) = (__int64)(v1009);
    return;
}
}   // namespace f4m_141a7c870

// @f4 0x141a7c970
namespace f4m_141a7c970 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1418e44f0(void*);
void FUN_141a7c870(void*);

void FUN_141a7c970(Object* apArg1)
{
    FUN_141a7c870(apArg1);
    FUN_1418e44f0(&apArg1->m40);
}
}   // namespace f4m_141a7c970

// @f4 0x141a7c9a0
namespace f4m_141a7c9a0 {
// Havok 2014.1 hkMemorySnapshot.h, reduced: the call tree member is left out
class hkMemorySnapshot
{
public:
	typedef int ProviderId;

	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_traceId;
		int m_status;
	};

	struct Provider
	{
		char m_name[32];
		hkArrayBase<int> m_parentIndices;
	};

	ProviderId addProvider(const char* name, ProviderId parent = -1);

	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	hkArrayBase<Provider> m_providers;
	ProviderId m_routerWiring[5];
};

// src: PC_PDB_2019 0x141a7c9a0
hkMemorySnapshot::ProviderId hkMemorySnapshot::addProvider(const char* name, ProviderId parent)
{
	ProviderId id = m_providers.getSize();
	Provider& p = m_providers._expandOne(*m_mem);
	hkString::strNcpy(p.m_name, name, sizeof(p.m_name) - 1);
	p.m_name[sizeof(p.m_name) - 1] = 0;
	if (parent != -1)
	{
		p.m_parentIndices._pushBack(*m_mem, parent);
	}
	return id;
}
}   // namespace f4m_141a7c9a0

// @f4 0x141a7ca90
namespace f4m_141a7ca90 {
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_141a7ca90(uint64_t *argument1,int argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)argument2 * 0x30 + argument1[3];
  if (*(uint32_t *)(value1 + 0x28) == (*(uint32_t *)(value1 + 0x2c) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(*argument1), (uint64_t)(value1 + 0x20), (uint64_t)(4));
  }
  *(uint32_t *)(*(int64_t *)(value1 + 0x20) + (int64_t)*(int *)(value1 + 0x28) * 4) = argument3;
  *(int *)(value1 + 0x28) = *(int *)(value1 + 0x28) + 1;
  return;
}
}   // namespace f4m_141a7ca90

// @f4 0x141a7caf0
namespace f4m_141a7caf0 {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& expandOne(hkMemoryAllocator& mem)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(mem, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <class E, class S>
struct hkEnum
{
    S m_storage;
};

class hkMemorySnapshot
{
public:
    enum StatusBits
    {
        STATUS_USED = 1
    };

    struct Allocation
    {
        const void* m_start;        // 0x00
        int m_size;                 // 0x08
        int m_traceId;              // 0x0c
        int m_parentId;             // 0x10
        signed char m_status;       // 0x14
    };
    struct Provider { char data[0x18]; };

    int addItem(int id, hkEnum<StatusBits, signed char> status, const void* address, int size);

    hkMemoryAllocator* m_mem;                       // 0x00
    hkArrayBase<Allocation> m_allocations;          // 0x08
    hkArrayBase<Provider> m_providers;              // 0x18
};

// src: PC_PDB_2019 0x141a7caf0
int hkMemorySnapshot::addItem(int id, hkEnum<StatusBits, signed char> status, const void* address, int size)
{
    int index = m_allocations.m_size;
    Allocation& a = m_allocations.expandOne(*m_mem);
    a.m_start = address;
    a.m_size = size;
    a.m_traceId = id;
    a.m_parentId = -1;
    a.m_status = status.m_storage;
    return index;
}
}   // namespace f4m_141a7caf0

// @f4 0x141a7cbb0
namespace f4m_141a7cbb0 {
// src: PC_PDB_2019 0x141a7cbb0
class hkMemoryAllocator;
struct hkStackTracer { class CallTree { public: char pad[0x20]; int insertCallStack(const unsigned long long* addresses, int numAddresses); }; };
class hkMemorySnapshot {
public:
    struct Allocation { unsigned long long start; unsigned long long size; int callStackId; int pad; };
    struct Provider { char pad[0x20]; };
    hkMemoryAllocator* m_mem;
    Allocation* m_allocData; int m_allocSize; int m_allocCap;
    Provider* m_provData; int m_provSize; int m_provCap;
    int m_routerWiring[6];
    hkStackTracer::CallTree m_callTree;
    void setCallStack(int id, const unsigned long long* addresses, int numAddresses);
};
void hkMemorySnapshot::setCallStack(int id, const unsigned long long* addresses, int numAddresses) {
    Allocation* a = &m_allocData[id];
    a->callStackId = m_callTree.insertCallStack(addresses, numAddresses);
}
}   // namespace f4m_141a7cbb0

// @f4 0x141a7cbf0
namespace f4m_141a7cbf0 {
struct Container_141a7cbf0
{
    uint64_t unk00;   
    void* items;      
    int32_t count;    
};

extern uint8_t DAT_141a7d020;

void FUN_141a7d150(void* items, int index, int count, void* callback);

void FUN_141a7cbf0(Container_141a7cbf0* container)
{
    int count = container->count;
    if (count <= 1)
        return;

    FUN_141a7d150(container->items, 0, count - 1, &DAT_141a7d020);
}
}   // namespace f4m_141a7cbf0

// @f4 0x141a7cc20
namespace f4m_141a7cc20 {
class hkMemorySnapshot {
public:
    struct Allocation {
        const void* m_start;
        int m_size, m_sourceId, m_traceId;
        hkUint8 m_status;
        bool operator==(const Allocation& rhs) const {
            return m_start == rhs.m_start && m_size == rhs.m_size && m_sourceId == rhs.m_sourceId && m_status == rhs.m_status;
        }
    };
    void* m_allocator;
    hkArray<Allocation> m_allocations;
    static void allocationDiff(const hkMemorySnapshot&, const hkMemorySnapshot&, hkArray<Allocation>&, hkArray<Allocation>&);
};

// src: PC_PDB_2019 0x141a7cc20
void hkMemorySnapshot::allocationDiff(const hkMemorySnapshot& before, const hkMemorySnapshot& after,
                                      hkArray<Allocation>& removed, hkArray<Allocation>& added) {
    removed.clear();
    added.clear();
    const Allocation* a = before.m_allocations.begin();
    const Allocation* b = after.m_allocations.begin();
    const Allocation* aEnd = before.m_allocations.end();
    const Allocation* bEnd = after.m_allocations.end();
    while (a < aEnd && b < bEnd) {
        if (*a == *b) {
            ++a;
            ++b;
        } else if (a->m_start == b->m_start) {
            removed.pushBack(*a);
            added.pushBack(*b);
            ++a;
            ++b;
        } else if (a->m_start < b->m_start) {
            removed.pushBack(*a);
            ++a;
        } else {
            added.pushBack(*b);
            ++b;
        }
    }
    while (a < aEnd) removed.pushBack(*a++);
    while (b < bEnd) added.pushBack(*b++);
}
}   // namespace f4m_141a7cc20

// @f4 0x141a7cf00
namespace f4m_141a7cf00 {
// hkMemorySnapshot::dumpAllocation
// src: PC_PDB_2019 0x141a7cf00

extern const char DAT_142c55330[];

class hkStackTracer {
public:
    class CallTree {
    public:
        void dumpTrace(int id, hkOstream& stream) const;
    };
};

class hkMemorySnapshot {
public:
    enum StatusBits { STATUS_OVERHEAD, STATUS_USED, STATUS_UNUSED };

    struct Allocation {
        const void* m_start;   // 00
        int m_size;            // 08
        int m_sourceId;        // 0c
        int m_traceId;         // 10
        hkUint8 m_status;      // 14
    };

    void dumpAllocation(const Allocation& a, hkOstream& stream) const;

    char m_pad00[0x40];                // 00
    hkStackTracer::CallTree m_callTree;  // 40
};

void hkMemorySnapshot::dumpAllocation(const Allocation& a, hkOstream& stream) const
{
    stream << "Alloc: ";
    stream << a.m_start << " Size: " << a.m_size << DAT_142c55330;
    stream << a.m_start << " Provider: " << a.m_sourceId << DAT_142c55330;
    const char* status;
    if (a.m_status == STATUS_OVERHEAD) {
        status = "overhead";
    } else if (a.m_status == STATUS_USED) {
        status = "used";
    } else {
        status = "unused";
    }
    stream << a.m_start << " Status: " << status << DAT_142c55330;
    m_callTree.dumpTrace(a.m_traceId, stream);
}
}   // namespace f4m_141a7cf00
