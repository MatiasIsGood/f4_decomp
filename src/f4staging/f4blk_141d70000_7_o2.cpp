// src/f4staging/f4blk_141d70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141d77000
namespace f4m_141d77000 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* FUN_141d77000();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d77000()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_141d77000

// @f4 0x141d771a0
namespace f4m_141d771a0 {
extern "C" void* DAT_14382a4d0;

struct Cls_141d771a0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141d771a0* FUN_141d771a0(Cls_141d771a0* self)
{
    void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
    void* rax = reinterpret_cast<void*(__fastcall*)(void*, int)>(vtbl[1])(&DAT_14382a4d0, 0x80);
    self->unk0c = 0xF;
    self->data = rax;
    self->unk08 = 0;
    if (rax != nullptr) {
        int64_t rdx = 0;
        do {
            void* p = self->data;
            ++rdx;
            *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + rdx * 8 - 8) = -1;
        } while (rdx * 8 < 0x80);
        self->unk08 &= 0x80000000U;
    }
    return self;
}
}   // namespace f4m_141d771a0

// @f4 0x141d77310
namespace f4m_141d77310 {
extern char DAT_143852000[4];

void FUN_141b114f0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct TLCArray_141d77310 {
    TLCArray_141d77310() { FUN_141b114f0(&alloc); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray_141d77310 a0;
        TLCArray_141d77310 a1;
        TLCArray_141d77310 a2;
        TLCArray_141d77310 a3;
        TLCArray_141d77310 a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(DAT_143852000), unka0(0)
{
}
}   // namespace f4m_141d77310

// @f4 0x141d773b0
namespace f4m_141d773b0 {
extern "C" void FUN_141b10d00(BSTArrayBase* self);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b114f0(void* self);

extern uint8_t DAT_143851ff8[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        FUN_141b114f0(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(DAT_143851ff8)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        FUN_141b10d00(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bhkCharProxyManager();
    virtual ~bhkCharProxyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d773b0
bhkCharProxyManager::bhkCharProxyManager() {}
}   // namespace f4m_141d773b0

// @f4 0x141d77420
namespace f4m_141d77420 {
extern "C" void FUN_141b10d00(BSTArrayBase* self);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b114f0(void* self);

extern uint8_t DAT_143851ffc[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        FUN_141b114f0(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(DAT_143851ffc)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        FUN_141b10d00(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    bhkCharRigidBodyManager();
    virtual ~bhkCharRigidBodyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d77420
bhkCharRigidBodyManager::bhkCharRigidBodyManager() {}
}   // namespace f4m_141d77420

// @f4 0x141d77490
namespace f4m_141d77490 {
// src: PC_PDB_2019 (BSTAtomicValue)
template <typename T>
struct BSTAtomicValue {
    T operator=(T aValue) { Value = aValue; return Value; }
    T Value;
};

struct hkTask;

// src: PDB 1.10.155
struct hkTaskGraph {
    struct TaskInfo {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskId {
        unsigned short m_value;
    };

    struct Dependency {
        TaskId m_parentId;
        TaskId m_childId;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace {
// src: PC_PDB_2019 (bhkTaskSchedule; names from the 1.10.155 symbols)
struct bhkTaskSchedule {
    struct TaskDesc {
        hkTask* pTask;
        BSTAtomicValue<int volatile> RemainingRuns;
        BSTAtomicValue<long volatile> RemainingParents;
        unsigned int TotalRuns;
        unsigned short ChildLink;
    };

    struct TaskArrayPtr {
        TaskDesc* p;
        TaskArrayPtr(TaskDesc* aP) : p(aP) {}
        TaskDesc& operator[](unsigned int idx) { return p[idx]; }
        operator TaskDesc*() const { return p; }
    };

    struct ChildLink {
        unsigned short Task;
        unsigned short Next;
    };

    MemoryManager::AutoScrapBuffer MemoryRoot;
    TaskArrayPtr pTaskA;
    ChildLink* pLinksA;
    const unsigned int TotalTasks;
    BSTAtomicValue<unsigned int volatile> RemainingTasks;
    unsigned int TotalRuns;
    unsigned int ThreadCount;
    unsigned int InitialRunnable;

    bhkTaskSchedule(hkTaskGraph& arGraph);
};

// src: PC_PDB_2019 0x141d77490
bhkTaskSchedule::bhkTaskSchedule(hkTaskGraph& arGraph)
    : MemoryRoot(sizeof(TaskDesc) * arGraph.m_tasks.getSize() + sizeof(ChildLink) * arGraph.m_dependencies.getSize(), 8),
      pTaskA(static_cast<TaskDesc*>(MemoryRoot.pPtr)),
      pLinksA(reinterpret_cast<ChildLink*>(pTaskA + arGraph.m_tasks.getSize())),
      TotalTasks(arGraph.m_tasks.getSize())
{
    RemainingTasks = arGraph.m_tasks.getSize();
    TotalRuns = 0;
    ThreadCount = 0;
    InitialRunnable = 0;
    for (unsigned int i = 0; i < TotalTasks; ++i)
    {
        const int iruns = arGraph.m_tasks[i].m_multiplicity;
        pTaskA[i].pTask = arGraph.m_tasks[i].m_task;
        pTaskA[i].RemainingRuns = iruns;
        pTaskA[i].RemainingParents = 0;
        pTaskA[i].TotalRuns = iruns;
        pTaskA[i].ChildLink = 0xffff;
        TotalRuns += iruns;
    }
    InitialRunnable = TotalRuns;
    const unsigned int iDependencies = arGraph.m_dependencies.getSize();
    unsigned short usLink = 0;
    for (unsigned int i = 0; i < iDependencies; ++i)
    {
        const hkTaskGraph::Dependency& rdep = arGraph.m_dependencies[i];
        const unsigned short usThis = usLink++;
        ChildLink& rlink = pLinksA[usThis];
        TaskDesc& rparent = pTaskA[rdep.m_parentId.m_value];
        rlink.Task = rdep.m_childId.m_value;
        rlink.Next = rparent.ChildLink;
        rparent.ChildLink = usThis;
        if (_InterlockedIncrement(&pTaskA[rdep.m_childId.m_value].RemainingParents.Value) == 1)
            InitialRunnable -= pTaskA[rdep.m_childId.m_value].TotalRuns;
    }
}
}
}   // namespace f4m_141d77490

// @f4 0x141d77630
namespace f4m_141d77630 {
struct hkBool
{
    char b;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class hclWorld
{
public:
    struct Options
    {
        hkBool m_onTheFlyNotifications;
    };

    hclWorld(const Options& options) throw();
    virtual ~hclWorld();

    char pad08[0x98];
};

class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const Options& options) throw();
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;      // 0xa0
};

// src: PC_PDB_2019 0x141d77630
hclBSWorld::hclBSWorld(const Options& options) throw()
    : hclWorld(options)
{
}
}   // namespace f4m_141d77630

// @f4 0x141d77780
namespace f4m_141d77780 {
extern uint32_t DAT_1437187b8;

// src: PC_PDB_2019 0x1414ba770
struct hknpWorldCinfo;

// src: PC_PDB_2019 0x1414ba770
class hknpWorld {
public:
    hknpWorld(const hknpWorldCinfo& arInfo);  // src: PC_PDB_2019 0x1414ba770
    virtual void unk00();
    char unk008[0x6D0 - 0x8];
};

// BSReadWriteLock has the same two members as BSSpinLock: a thread id and a volatile count.
BSSpinLock* FUN_141b10910(BSSpinLock*);
void FUN_141d771a0(void*);

struct WorldLock_141d77780 {
    WorldLock_141d77780() { *FUN_141b10910(&lock); }
    BSSpinLock lock;
};

struct BodySet_141d77780 {
    BodySet_141d77780() {
        *reinterpret_cast<uint64_t*>(&capacity) = 0;
        good = 0;
        entries = 0;
        sentinel = &DAT_1437187b8;
    }
    uint32_t unk00[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const void* sentinel;
    uint64_t allocator;
    void* entries;
};

// src: RTTI hknpBSWorld
class hknpBSWorld : public hknpWorld {
public:
    hknpBSWorld(const hknpWorldCinfo& arInfo);

    void* m_userData;
    WorldLock_141d77780 WorldLock;
    BodySet_141d77780 ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    char ConstrainedBodyFromBody[0x10];
};

// src: PC_PDB_2019 0x141d77780
hknpBSWorld::hknpBSWorld(const hknpWorldCinfo& arInfo) : hknpWorld(arInfo) {
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    *(&ActivateBodyPostCollideLock);
    FUN_141d771a0(ConstrainedBodyFromBody);
    m_userData = 0;
}
}   // namespace f4m_141d77780

// @f4 0x141d77900
namespace f4m_141d77900 {
struct BhkCharProxyController;  // bhkCharProxyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d77900();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharProxyControllerPtrArray::FUN_141d77900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141d77900

// @f4 0x141d77940
namespace f4m_141d77940 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d77940();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharRigidBodyControllerPtrArray::FUN_141d77940()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141d77940

// @f4 0x141d77980
namespace f4m_141d77980 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d77980();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkIWorldStepListenerPtrArray::FUN_141d77980()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141d77980

// @f4 0x141d779c0
namespace f4m_141d779c0 {
void FUN_141d7aa00(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11790(void*);

void FUN_141d779c0(void* apArg1)
{
    FUN_141d7aa00(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11790(apArg1);
}
}   // namespace f4m_141d779c0

// @f4 0x141d779f0
namespace f4m_141d779f0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d779f0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d779f0

// @f4 0x141d77a30
namespace f4m_141d77a30 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77a30(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77a30

// @f4 0x141d77a70
namespace f4m_141d77a70 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77a70(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77a70

// @f4 0x141d77ab0
namespace f4m_141d77ab0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77ab0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77ab0

// @f4 0x141d77af0
namespace f4m_141d77af0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77af0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77af0

// @f4 0x141d77b30
namespace f4m_141d77b30 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77b30(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77b30

// @f4 0x141d77b70
namespace f4m_141d77b70 {
void FUN_141d7abd0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11790(void*);

void FUN_141d77b70(void* apArg1)
{
    FUN_141d7abd0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11790(apArg1);
}
}   // namespace f4m_141d77b70

// @f4 0x141d77ba0
namespace f4m_141d77ba0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77ba0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77ba0

// @f4 0x141d77be0
namespace f4m_141d77be0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77be0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77be0

// @f4 0x141d77c20
namespace f4m_141d77c20 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77c20(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77c20

// @f4 0x141d77c60
namespace f4m_141d77c60 {
struct ArrayElement60 { uint8_t bytes[0x60]; };
struct ArrayHeader { ArrayElement60* data; uint32_t capacity; uint32_t pad0; uint32_t size; uint32_t pad1; };
void FUN_141b10fc0(void* lock);
void FUN_141b11720(void* allocator);
void FUN_141b11790(void* lock);
void FUN_141d787c0(ArrayElement60* element);
// src: reasoned name
void FUN_141d77c60(ArrayHeader* array) {
    if (array->data != 0) {
        if (array->size != 0) {
            size_t count = array->size;
            ArrayElement60* element = array->data;
            do { FUN_141d787c0(element); ++element; --count; } while (count != 0);
        }
        FUN_141b11720(array);
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77c60

// @f4 0x141d77cd0
namespace f4m_141d77cd0 {
void FUN_141d78870(uint64_t);
void FUN_141b11720(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11790(uint64_t);

void FUN_141d77cd0(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141d78870((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b11720((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11790((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141d77cd0

// @f4 0x141d77d40
namespace f4m_141d77d40 {
extern void FUN_141d78900(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_141d77d40(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141d78900(data);
                data += 0xa8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_141d77d40

// @f4 0x141d77db0
namespace f4m_141d77db0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141d77db0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141d77db0

// @f4 0x141d77df0
namespace f4m_141d77df0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141d7b5e0(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_141d77df0(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_141d7b5e0(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_141d77df0

// @f4 0x141d77e30
namespace f4m_141d77e30 {
void FUN_141d7aed0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_141d77e30(void* apArg1)
{
    FUN_141d7aed0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_141d77e30

// @f4 0x141d77fe0
namespace f4m_141d77fe0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141d7bd70(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141d77fe0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141d7bd70(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141d77fe0
