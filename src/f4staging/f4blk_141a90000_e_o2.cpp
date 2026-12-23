// src/f4staging/f4blk_141a90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a9e000
namespace f4m_141a9e000 {
struct Object_141a9e000
{
    char pad00[0x28];
    int unk28;
};

void FUN_141a9e170(Object_141a9e000* self, uint8_t flag);

void FUN_141a9e000(Object_141a9e000* self)
{
    if (self->unk28 != 0)
        FUN_141a9e170(self, 1);
}
}   // namespace f4m_141a9e000

// @f4 0x141a9e020
namespace f4m_141a9e020 {
struct Object_141a9e000;

class Allocator_141a9e020 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141a9e020 DAT_14382a4d8;
extern const void* const DAT_142e055a8[];
extern const void* const DAT_142c4a7c0[];
void FUN_141a9e000(Object_141a9e000*);

struct CommandWriter_141a9e020 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_141a9e020(CommandWriter_141a9e020* writer)
{
    writer->vtable = DAT_142e055a8;
    FUN_141a9e000(reinterpret_cast<Object_141a9e000*>(writer));

    int32_t count = writer->count;
    writer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_141a9e020* allocator = &DAT_14382a4d8;
        allocator->unk20(writer->data, bytes);
    }
    writer->data = 0;
    writer->count = static_cast<int32_t>(0x80000000u);
    writer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141a9e020

// @f4 0x141a9e090
namespace f4m_141a9e090 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_141a9e090(Object* apArg1, void* apArg2)
{
    apArg1->m20->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141a9e090

// @f4 0x141a9e0c0
namespace f4m_141a9e0c0 {
// src: PC_PDB_2019 0x141a9e0c0
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}
    char m_bool;
};

template <class T> static inline T min2_141a9e0c0(T a, T b) { return a < b ? a : b; }

class hkStreamWriter
{
public:
    virtual ~hkStreamWriter();
    virtual int write(const void* buf, int nbytes) = 0;
    void* m_memSizeAndRefCount;
};

class hkVdbCommandWriter : public hkStreamWriter
{
public:
    virtual int write(const void* buf, int nbytes);
    char* m_buffer;        // +0x10
    int m_bufferSize;      // +0x18
    int m_bufferCapacity;  // +0x1c
    void* m_owner;         // +0x20
    int m_writePos;        // +0x28
protected:
    void writeCommand(hkBool endOfCommand);
};

int hkVdbCommandWriter::write(const void* buf, int nbytes)
{
    int written = 0;
    while (written != nbytes)
    {
        int n = min2_141a9e0c0(m_bufferSize - m_writePos, nbytes - written);
        if (n)
        {
            for (int i = 0; i < n; i++)
                m_buffer[m_writePos + i] = ((const char*)buf + written)[i];
            written += n;
            m_writePos += n;
        }
        else
        {
            writeCommand(false);
        }
    }
    return written;
}
}   // namespace f4m_141a9e0c0

// @f4 0x141a9e270
namespace f4m_141a9e270 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141a9e270(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a9e270

// @f4 0x141a9e2d0
namespace f4m_141a9e2d0 {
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

void FUN_141a9e2d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a9e2d0

// @f4 0x141a9e320
namespace f4m_141a9e320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a9e020(void* self);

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

hkObj* target_141a9e320(hkObj* self, uint32_t flags) {
    FUN_141a9e020(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a9e320

// @f4 0x141a9e390
namespace f4m_141a9e390 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141a9e390(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a9e390

// @f4 0x141a9e400
namespace f4m_141a9e400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141a9e400(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141a9e400

// @f4 0x141a9e420
namespace f4m_141a9e420 {
// src: PC_PDB_2019 0x141a9e420  hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag f)
struct FUN_141a9e420
{
    FUN_141a9e420();
};

FUN_141a9e420::FUN_141a9e420()
{
}
}   // namespace f4m_141a9e420

// @f4 0x141a9e430
namespace f4m_141a9e430 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b0100(void*);

void* FUN_141a9e430(Object* apArg1)
{
    FUN_1414b0100(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a9e430

// @f4 0x141a9e460
namespace f4m_141a9e460 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01b0(void*);

void* FUN_141a9e460(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a9e460

// @f4 0x141a9e490
namespace f4m_141a9e490 {
extern void FUN_1414b0120(uint64_t, uint64_t);

int64_t FUN_141a9e490(int64_t argument1)
{
  FUN_1414b0120((uint64_t)(argument1), (uint64_t)("Unknown Heading"));
  *(uint64_t *)(argument1 + 0xc) = 1;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint32_t *)(argument1 + 0x14) = 0x3f800000;
  *(uint64_t *)(argument1 + 0x18) = 0x3f800000;
  return argument1;
}
}   // namespace f4m_141a9e490

// @f4 0x141a9e4e0
namespace f4m_141a9e4e0 {
extern uint64_t FUN_141654880(uint64_t, uint64_t);

uint32_t FUN_141a9e4e0(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value1 = (int)FUN_141654880((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x10)) &
                            0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 8 + (int64_t)value2 * 0x10);
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return *(uint32_t *)(argument1 + 0x20);
}
}   // namespace f4m_141a9e4e0

// @f4 0x141a9e600
namespace f4m_141a9e600 {
extern "C" unsigned int DAT_142def810;
extern "C" unsigned int DAT_142def814;
extern "C" unsigned int DAT_142def818;
extern "C" unsigned int DAT_142def820;
extern "C" unsigned int DAT_142def83c;
extern "C" unsigned int DAT_142def868;
extern "C" unsigned int DAT_142def87c;
extern "C" unsigned int DAT_142def884;
extern "C" unsigned int DAT_142def888;
extern "C" unsigned int DAT_142def890;
extern "C" unsigned int DAT_142def8c0;
extern "C" unsigned int DAT_142def904;
extern "C" unsigned int DAT_142def90c;
extern "C" unsigned int DAT_142def910;
extern "C" unsigned int DAT_142def914;
extern "C" unsigned int DAT_142def918;
extern "C" unsigned int DAT_142def920;
extern "C" unsigned int DAT_142def924;
extern "C" unsigned int DAT_142def928;
extern "C" unsigned int DAT_142def92c;
extern "C" unsigned int DAT_142def950;
extern "C" unsigned int DAT_142def95c;
extern "C" unsigned int DAT_142def960;
extern "C" unsigned int DAT_142def96c;
extern "C" unsigned int DAT_142def970;
extern "C" unsigned int DAT_142def974;
extern "C" unsigned int DAT_142def978;
extern "C" unsigned int DAT_142def97c;
extern "C" unsigned int DAT_142def9a4;
extern "C" unsigned int DAT_142def9ac;
extern "C" unsigned int DAT_142def9b0;
extern "C" unsigned int DAT_142defa04;
extern "C" unsigned int DAT_142defa10;
extern "C" unsigned int DAT_142defa40;

struct hkMonitorStreamColorTable {
    void addColor(const char* name, unsigned int color);
    void setupDefaultColorTable();
};

// src: PC_PDB_2019 0x141a9e600
void hkMonitorStreamColorTable::setupDefaultColorTable() {
    addColor("Physics 2012", DAT_142defa40);
    addColor("NarrowPhase", DAT_142def890);
    addColor("Broadphase", DAT_142def87c);
    addColor("3AxisSweep", DAT_142def884);
    addColor("WaitForExport", DAT_142def888);
    addColor("SplitIsle", DAT_142defa10);
    addColor("PostCollide", DAT_142def950);
    addColor("Maintenance", DAT_142def960);
    addColor("InterIsland", DAT_142def960);
    addColor("PendingOps", DAT_142def960);
    addColor("ConstraintCallbacks", DAT_142def960);
    addColor("SingleObj", DAT_142def9ac);
    addColor("TOIs", DAT_142def97c);
    addColor("PostSimCB", DAT_142def978);
    addColor("Integrate", DAT_142def918);
    addColor("Actions", DAT_142def904);
    addColor("SetupJobs", DAT_142def910);
    addColor("BuildJacTask", DAT_142def90c);
    addColor("BuildAccumulators", DAT_142def95c);
    addColor("BuildJacobians", DAT_142def920);
    addColor("Solver", DAT_142def92c);
    addColor("Solve", DAT_142def92c);
    addColor("IntegrateMotions", DAT_142def928);
    addColor("SolverExport", DAT_142def924);
    addColor("GetNextJob", DAT_142def814);
    addColor("GetNextTask", DAT_142def814);
    addColor("FinishJob", DAT_142def814);
    addColor("FinishTask", DAT_142def814);
    addColor("FinishJobAndGetNext", DAT_142def814);
    addColor("FinishTaskAndGetNext", DAT_142def814);
    addColor("WaitForSignal", DAT_142def810);
    addColor("WaitForTasks", DAT_142def810);
    addColor("LockQueue", DAT_142def818);
    addColor("CriticalLock", DAT_142def820);
    addColor("hkSpuMoppRaycastQuery", DAT_142def868);
    addColor("VehicleManager", DAT_142def974);
    addColor("Vehicle", DAT_142def978);
    addColor("VehicleJob", DAT_142def96c);
    addColor("ApplyVehicleForces", DAT_142def970);
    addColor("Physics", 0xffffb300);
    addColor("PreCollide", DAT_142def950);
    addColor("DispatchCommands", DAT_142def97c);
    addColor("PostCollideEvent", DAT_142def978);
    addColor("BroadPhase", DAT_142def87c);
    addColor("NarrowPhase", DAT_142def890);
    addColor("2ndRoundNarrowPhase", DAT_142def890);
    addColor("PrepareConstraints", DAT_142def910);
    addColor("BuildConstraintJacobians", DAT_142def910);
    addColor("PreSolve", DAT_142def95c);
    addColor("Solve", DAT_142def92c);
    addColor("SolveConstraints", DAT_142def928);
    addColor("SubIntegrate", DAT_142def910);
    addColor("UpdateBodies", DAT_142def924);
    addColor("PostSolve", DAT_142def95c);
    addColor("PostSimulateEvent", DAT_142def978);
    addColor("WaitForMainThread", DAT_142def814);
    addColor("WaitForWorkerThreads", DAT_142def814);
    addColor("WaitForOtherTasks", DAT_142def814);
    addColor("ReleaseSemaphore", DAT_142def868);
    addColor("ReleaseSemaphore_1", DAT_142def868);
    addColor("ReleaseSemaphore_2", DAT_142def868);
    addColor("ReleaseSemaphore_3", DAT_142def868);
    addColor("ReleaseSemaphore_4", DAT_142def868);
    addColor("ReleaseSemaphore_5+", DAT_142def868);
    addColor("hkaQuantizedSampleAndCombineJob", DAT_142def83c);
    addColor("SampleAndBlend", DAT_142def868);
    addColor("hkaCpuSampleAnimationJob", DAT_142def960);
    addColor("hkaCpuSampleAndCombineJob", DAT_142def92c);
    addColor("SpuAnim", DAT_142def8c0);
    addColor("Cloth", DAT_142def868);
    addColor("Simulate", DAT_142def928);
    addColor("Accumulate Actions", DAT_142def904);
    addColor("Collide", DAT_142def914);
    addColor("Collide And Solve", DAT_142def914);
    addColor("Input Conversion", DAT_142defa04);
    addColor("Output Conversion", DAT_142defa04);
    addColor("Mesh Mesh Deform", DAT_142def8c0);
    addColor("Mesh Bone Deform", DAT_142def8c0);
    addColor("Skin", DAT_142def87c);
    addColor("Gather All Vertices", DAT_142def960);
    addColor("Gather Some Vertices", DAT_142def960);
    addColor("Copy Vertices", DAT_142def960);
    addColor("Recalculate Some Normals", DAT_142def9a4);
    addColor("Recalculate All Normals", DAT_142def9a4);
    addColor("Update Some Vertex Frames (N)", DAT_142def9a4);
    addColor("Update Some Vertex Frames (T)", DAT_142def9b0);
    addColor("Update Some Vertex Frames (TB)", DAT_142def9b0);
    addColor("Update All Vertex Frames (N)", DAT_142def9a4);
    addColor("Update All Vertex Frames (T)", DAT_142def9b0);
    addColor("Update All Vertex Frames (TB)", DAT_142def9b0);
}
}   // namespace f4m_141a9e600

// @f4 0x141a9edd0
namespace f4m_141a9edd0 {
// src: PC_PDB_2019 0x141a9edd0
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d8; // hkContainerDebugAllocator::s_alloc
extern float DAT_1438406c0;             // last frame time (microseconds)

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n, hkMemoryAllocator& alloc)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer
{
public:
    hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus);
    void resetNumThreads(int numThreads, int numSpus);
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos; // +0x00
    hkArray<char> m_data;                                     // +0x10
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;                     // +0x28
};

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus)
{
    DAT_1438406c0 = 16666.6f;
    m_data.reserve(memorySize, DAT_14382a4d8);
    m_nodeIdForFrameOverview = "Physics 2012";
    resetNumThreads(numThreads, numSpus);
}
}   // namespace f4m_141a9edd0

// @f4 0x141a9ee80
namespace f4m_141a9ee80 {
extern unsigned char DAT_14382a4d0[];
void FUN_1414b0210(__int64, __int64);
void FUN_1414d7200(__int64, __int64, int);
void FUN_1416550a0(__int64, __int64, int);
void FUN_141a9e490(__int64);

__int64 FUN_141a9ee80(__int64 obj, __int64 obj2, __int64 value, __int64 value2, __int64 obj3)
{
    unsigned int value3 = (unsigned int)*(int*)((char*)obj + 0x1c) & 1073741823;
    unsigned int value4 = (unsigned int)value2 - (unsigned int)value;
    if ((int)(value3 - *(int*)((char*)obj + 0x18)) < (int)value4) {
        *(unsigned char*)obj2 = 0;
        return obj2;
    }
    __int64 ptr = ((__int64)*(int*)((char*)obj3 + 0x1c) << 4) + *(__int64*)obj;
    if (*(int*)((char*)ptr + 8) == (int)((unsigned int)*(int*)((char*)ptr + 0xc) & 1073741823)) {
        FUN_1414d7200((__int64)DAT_14382a4d0, ptr, 40);
    }
    __int64 value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = *(__int64*)ptr + ((value5 + (value5 << 2)) << 3);
    if (value6 != 0) {
        FUN_141a9e490(value6);
    }
    __int64 value7 = *(int*)((char*)ptr + 8);
    __int64 ptr2 = *(__int64*)ptr + ((value7 + (value7 << 2)) << 3);
    unsigned int value8 = (unsigned int)value7 + 1;
    __int64 value9 = ptr2;
    *(int*)((char*)ptr + 8) = value8;
    FUN_1414b0210(value9, obj3);
    unsigned int value10 = *(int*)((char*)obj3 + 8);
    unsigned int value11 = value4;
    *(int*)((char*)ptr2 + 8) = value10;
    *(int*)((char*)ptr2 + 0xc) = (unsigned int)*(int*)((char*)obj3 + 0xc);
    *(int*)((char*)ptr2 + 0x10) = (unsigned int)*(int*)((char*)obj3 + 0x10);
    *(int*)((char*)ptr2 + 0x14) = (unsigned int)*(int*)((char*)obj3 + 0x14);
    *(int*)((char*)ptr2 + 0x18) = (unsigned int)*(int*)((char*)obj3 + 0x18);
    *(int*)((char*)ptr2 + 0x1c) = (unsigned int)*(int*)((char*)obj3 + 0x1c);
    *(int*)((char*)ptr2 + 0x20) = (unsigned int)*(int*)((char*)obj3 + 0x20);
    *(int*)((char*)ptr2 + 0x24) = (unsigned int)*(int*)((char*)obj3 + 0x24);
    unsigned int value12 = *(int*)((char*)obj + 0x18);
    *(int*)((char*)ptr2 + 0x20) = value12;
    *(int*)((char*)ptr2 + 0x24) = value12 + value4;
    __int64 value13 = *(int*)((char*)obj + 0x18);
    unsigned int value14 = (unsigned int)value13 + value4;
    __int64 value15 = value13 + *(__int64*)((char*)obj + 0x10);
    *(int*)((char*)obj + 0x18) = value14;
    FUN_1416550a0(value15, value, value11);
    *(unsigned char*)obj2 = 1;
    return obj2;
}
}   // namespace f4m_141a9ee80

// @f4 0x141a9efd0
namespace f4m_141a9efd0 {
// Changing the number of monitored threads: resize the per-thread frame info lists, store the thread and SPU counts
// and reset the analyzer.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
public:
    void resetNumThreads(int numThreads, int numSpus);
    void reset();

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9efd0
void hkMonitorStreamAnalyzer::resetNumThreads(int numThreads, int numSpus)
{
    m_frameInfos.setSize(numThreads + numSpus);
    m_numSpus = numSpus;
    m_numThreads = numThreads;
    reset();
}
}   // namespace f4m_141a9efd0
