// src/f4staging/f4blk_1418f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418fd100
namespace f4m_1418fd100 {
void FUN_14175bb70(void*, const char*);

void FUN_1418fd100(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Prepare Narrow Phase 2");
}
}   // namespace f4m_1418fd100

// @f4 0x1418fd110
namespace f4m_1418fd110 {
struct Inner_1418fd110
{
    uint32_t unk00;       
    uint32_t unk04;       
    uint32_t unk08;       
    uint32_t unk0c;       
    uint32_t unk10;       
    uint8_t unk14;        
    uint32_t unk18;       
    uint32_t unk1c;       
    uint32_t unk20;       
    uint32_t unk24;       
    uint32_t unk28;       
    uint32_t unk2c;       
    uint32_t unk30;       
    uint32_t unk34;       
    uint32_t unk38;       
    uint32_t unk3c;       
    uint32_t unk40;       
    uint32_t unk44;       
    uint32_t unk48;       
    uint32_t unk4c;       
    uint32_t unk50;       
    uint32_t unk54;       
    uint32_t unk58;       
    uint32_t unk5c;       
    uint32_t unk60;       
};

struct Object_1418fd110
{
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t unk18;              
    Inner_1418fd110 inner;       
};

void FUN_1418fd110(Object_1418fd110* entries, int count)
{
    int64_t remaining = count;
    if (count <= 0)
        return;

    Object_1418fd110* entry = entries;
    do {
        if (entry) {
            entry->unk0c = 0;
            entry->inner.unk00 = 0;
            *(uint64_t*)&entry->inner.unk04 = 0;
            entry->inner.unk14 = 0;
            entry->inner.unk30 = 0;
            entry->inner.unk34 = 0;
            entry->inner.unk38 = 0;
            entry->inner.unk50 = 0;
            *(uint64_t*)&entry->inner.unk54 = 0;
        }
        ++entry;
    } while (--remaining != 0);
}
}   // namespace f4m_1418fd110

// @f4 0x1418fd150
namespace f4m_1418fd150 {
// src: PC_PDB_2019 0x1418fd150 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpCollisionCacheRange
{
    hknpCollisionCacheRange() : unk0C(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
};

struct hknpCsContactJacRange
{
    hknpCsContactJacRange() : unk0C(0), unk10(0), unk20(0), unk3C(0), unk40(0), unk44(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    uint8_t unk20;   // 20
    uint8_t pad21[0x1b];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    uint8_t pad48[0x8];
};

struct hkBlockStreamBase_LinkedRange
{
    hkBlockStreamBase_LinkedRange() : unk0C(0), unk10(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
};

namespace hknpNarrowPhaseTask {
class NewPairSubTask
{
public:
    NewPairSubTask();

    hknpCollisionCacheRange m_cacheRange;   // 00 hknpCollisionCacheRange
    hknpCsContactJacRange m_jacobianRange;   // 10 hknpCsContactJacRange
    hkBlockStreamBase_LinkedRange m_commandRange;   // 60 hkBlockStreamBase::LinkedRange
};
}


hknpNarrowPhaseTask::NewPairSubTask::NewPairSubTask()
    : m_cacheRange(), m_jacobianRange(), m_commandRange()
{
}
}   // namespace f4m_1418fd150

// @f4 0x1418fd180
namespace f4m_1418fd180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1418fd180(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418fd180

// @f4 0x1418fd190
namespace f4m_1418fd190 {
// src: PC_PDB_2019 0x1418fd190

// The thread's memory allocator: the free entry is the third virtual function of the interface.
class HkMemoryAllocator
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Free(void* pData, int numBytes);
};

// The thread-local memory state; the thread's allocator sits at offset 0x58.
struct HkThreadMemory
{
    uint8_t m_reserved[0x58];
    HkMemoryAllocator* m_allocator;
};

// The size of a heap block is kept in a 16-bit field at offset 0xa.
struct HkAllocatedBlock
{
    uint8_t m_prefix[0xa];
    uint16_t m_size;
};

extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418fd190
void hknpPrepare2ndRoundNarrowPhaseTask::operator delete(void* p, size_t nbytes)
{
    size_t size = nbytes;
    uint16_t storedSize = static_cast<HkAllocatedBlock*>(p)->m_size;
    if (storedSize != 0xffff)
        size = storedSize;

    HkThreadMemory* pThreadMemory = static_cast<HkThreadMemory*>(TlsGetValue(DAT_145b02960));
    pThreadMemory->m_allocator->Free(p, static_cast<int>(size));
}
}   // namespace f4m_1418fd190

// @f4 0x1418fd1e0
namespace f4m_1418fd1e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1418fd1e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418fd1e0

// @f4 0x1418fd240
namespace f4m_1418fd240 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418fd240
{
    uint32_t value;
};

struct HashTable_1418fd240
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418fd240* FUN_1418fd240(HashTable_1418fd240* table, HashSlot_1418fd240* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418fd240

// @f4 0x1418fd290
namespace f4m_1418fd290 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418fd290 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418fd290
template <>
hkResult hkArrayBase<Elem_1418fd290>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418fd290)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd290

// @f4 0x1418fd380
namespace f4m_1418fd380 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418fd380 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418fd380 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd380
template <>
hkResult hkArray<Elem_1418fd380, Alloc_1418fd380>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418fd380::get(), this, newCap, static_cast<int>(sizeof(Elem_1418fd380)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd380

// @f4 0x1418fd3e0
namespace f4m_1418fd3e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418fd3e0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418fd3e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd3e0
template <>
hkResult hkArray<Elem_1418fd3e0, Alloc_1418fd3e0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418fd3e0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418fd3e0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd3e0

// @f4 0x1418fd440
namespace f4m_1418fd440 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142dd4878[];

Object* FUN_1418fd440(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4878;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    return apArg1;
}
}   // namespace f4m_1418fd440

// @f4 0x1418fd470
namespace f4m_1418fd470 {
extern "C" uint32_t DAT_145b07bd4;
extern "C" uint32_t DAT_145b02f18;
extern "C" const char DAT_142dbb6f0[];
extern "C" const char DAT_142dbb680[];
extern "C" const char DAT_142dd4908[];
extern "C" const char DAT_142dd4920[];
extern "C" const char DAT_142dd4930[];
extern "C" const char DAT_142dd4938[];
extern "C" const char DAT_142dba830[];
extern "C" const char DAT_142c630d0[];

struct hkTask
{
    virtual ~hkTask() {}
    uint64_t refCount;
};

struct hknpWorld
{
    uint8_t pad00[0x128];
    void* constraint;
    uint8_t pad130[0x18];
    int32_t count;
};

struct hknpConstraint;

struct hknpSimulationThreadContext
{
    hknpWorld* world;
    uint8_t pad08[0x3d8];
};

struct hknpSimulationContext
{
    uint8_t pad00[0x10];
    hknpSimulationThreadContext threadContexts[1];
};

struct hknpConstraintAtomSolverSetup_ConstraintStates
{
    uint8_t pad00[8];
    int32_t countInt;
    uint8_t pad0c[4];
    int32_t groupCount;
};

struct hknpConstraintAtomSolverSetup_ConstraintGroups;

struct ProfileMarker
{
    const char* name;
    uint32_t stamp;
    uint32_t pad0c;
};

struct PairProfileMarker
{
    const char* first;
    uint32_t stamp;
    uint32_t pad0c;
    const char* second;
};

struct FloatProfileMarker
{
    const char* name;
    float value;
    uint32_t pad0c;
};

struct ProfileBuffer
{
    uint64_t pad00;
    uint8_t* current;
    uint64_t pad10;
    uint8_t* end;
};

void FUN_1418f6f30(hknpConstraintAtomSolverSetup_ConstraintStates* states,
                   hknpWorld* world, const hknpConstraint* constraint, int32_t count);
void FUN_1418f74b0(hknpConstraintAtomSolverSetup_ConstraintGroups* groups,
                   hknpWorld* world,
                   const hknpConstraintAtomSolverSetup_ConstraintStates& states,
                   int32_t first, int32_t second, const hknpConstraint* constraint);

static inline void PushStamp(ProfileBuffer* buffer, const char* name)
{
    uint8_t* cursor = buffer->current;
    if (cursor >= buffer->end)
        return;
    ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
    marker->name = name;
    uint64_t stamp = __rdtsc();
    marker->stamp = static_cast<uint32_t>(stamp);
    buffer->current = cursor + 0x10;
}

static inline void PushPair(ProfileBuffer* buffer, const char* first, const char* second)
{
    uint8_t* cursor = buffer->current;
    if (cursor >= buffer->end)
        return;
    PairProfileMarker* marker = reinterpret_cast<PairProfileMarker*>(cursor);
    marker->first = first;
    marker->second = second;
    uint64_t stamp = __rdtsc();
    marker->stamp = static_cast<uint32_t>(stamp);
    buffer->current = cursor + 0x18;
}

class hknpPrepareConstraintsTask : public hkTask
{
public:
    hknpSimulationContext& m_simulationContext;
    hknpConstraintAtomSolverSetup_ConstraintStates* m_constraintStates;
    hknpConstraintAtomSolverSetup_ConstraintGroups* m_activeConstraintGroups;

    virtual void process();
};

// src: PC_PDB_2019 0x1418fd470
void hknpPrepareConstraintsTask::process()
{
    int32_t threadIndex = static_cast<int32_t>(reinterpret_cast<uintptr_t>(TlsGetValue(DAT_145b07bd4)));
    ProfileBuffer* profile = static_cast<ProfileBuffer*>(TlsGetValue(DAT_145b02f18));

    if (threadIndex > 0)
    {
        PushStamp(profile, DAT_142dbb6f0);
        PushStamp(profile, DAT_142dbb680);
    }
    PushPair(profile, DAT_142dd4908, DAT_142dd4920);

    hknpWorld* world = m_simulationContext.threadContexts[threadIndex].world;
    const hknpConstraint* constraint = static_cast<const hknpConstraint*>(world->constraint);
    FUN_1418f6f30(m_constraintStates, world, constraint, world->count + 1);

    PushStamp(profile, DAT_142dd4930);

    int32_t groupCount = m_constraintStates->groupCount - 1;
    FUN_1418f74b0(m_activeConstraintGroups, world, *m_constraintStates, 0, groupCount, constraint);

    uint8_t* cursor = profile->current;
    uint8_t* limit = profile->end;
    if (cursor < limit)
    {
        FloatProfileMarker* marker = reinterpret_cast<FloatProfileMarker*>(cursor);
        marker->name = DAT_142dd4938;
        float fv = static_cast<float>(m_constraintStates->countInt);
        profile->current = cursor + 0x10;
        marker->value = fv;
    }

    cursor = profile->current;
    if (cursor < limit)
    {
        ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
        marker->name = DAT_142dba830;
        uint64_t stamp = __rdtsc();
        marker->stamp = static_cast<uint32_t>(stamp);
        profile->current = cursor + 0x10;
    }

    if (threadIndex > 0)
    {
        cursor = profile->current;
        if (cursor < limit)
        {
            ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
            marker->name = DAT_142c630d0;
            uint64_t stamp = __rdtsc();
            marker->stamp = static_cast<uint32_t>(stamp);
            profile->current = cursor + 0x10;
        }
        cursor = profile->current;
        if (cursor < profile->end)
        {
            ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
            marker->name = DAT_142c630d0;
            uint64_t stamp = __rdtsc();
            marker->stamp = static_cast<uint32_t>(stamp);
            profile->current = cursor + 0x10;
        }
    }
}
}   // namespace f4m_1418fd470

// @f4 0x1418fd680
namespace f4m_1418fd680 {
void FUN_14175bb70(void*, const char*);

void FUN_1418fd680(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Prepare Constraints");
}
}   // namespace f4m_1418fd680

// @f4 0x1418fd6a0
namespace f4m_1418fd6a0 {
// src: PC_PDB_2019 0x1418fd6a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; }
namespace hknpConstraintAtomSolverSetup { struct ConstraintStates; }
class hknpSolverData;

class hkTask
{
public:
    hkTask() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkTask();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

enum hknpBuildConstraintJacobiansTask_InputType {};

struct hknpSimulationContext
{
    hknpSimulationContext(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

struct hkPadSpu_hknpSolverData
{
    hkPadSpu_hknpSolverData(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

class hknpBuildConstraintJacobiansTask : public hkTask
{
public:
    enum InputType {};
    hknpBuildConstraintJacobiansTask(hknpBuildConstraintJacobiansTask::InputType, hknpSimulationContext&, hknpConstraintAtomSolverSetup::ConstraintStates const*, hknpConstraintAtomSolverSetup::ConstraintGroups const*, hknpSolverData**);

    hknpBuildConstraintJacobiansTask_InputType m_inputType;   // 10 hknpBuildConstraintJacobiansTask::InputType
    hknpSimulationContext m_simulationContext;   // 18 hknpSimulationContext&
    void* m_constraintStates;   // 20 const hknpConstraintAtomSolverSetup::ConstraintStates*
    void* m_constraintGroups;   // 28 const hknpConstraintAtomSolverSetup::ConstraintGroups*
    unsigned int m_currentGroupIndex;   // 30
    hkPadSpu_hknpSolverData m_solverData;   // 38 hkPadSpu<hknpSolverData * *>
};

hknpBuildConstraintJacobiansTask::hknpBuildConstraintJacobiansTask(hknpBuildConstraintJacobiansTask::InputType inputType, hknpSimulationContext& simulationContext, hknpConstraintAtomSolverSetup::ConstraintStates const* constraintStates, hknpConstraintAtomSolverSetup::ConstraintGroups const* constraintGroups, hknpSolverData** solverData)
    : m_inputType((hknpBuildConstraintJacobiansTask_InputType)(uint32_t)inputType), m_simulationContext((void*)&simulationContext), m_constraintStates((void*)constraintStates), m_constraintGroups((void*)constraintGroups), m_currentGroupIndex(0), m_solverData((void*)solverData)
{
}
}   // namespace f4m_1418fd6a0

// @f4 0x1418fd6e0
#pragma push_macro("HK_TIMER_INTERN")
namespace f4m_1418fd6e0 {
extern unsigned long DAT_145b07bd4;
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  struct AddValueCommand {
    const char *name;
    float value;
  };
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
  char *getEnd() const { return m_end; }
  void setEnd(char *p) { m_end = p; }
  bool memoryAvailable() const { return getEnd() < static_cast<char *>(m_capacityMinus16); }
  void timer(const char *name);
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpConstraint;
class hknpWorld : public hkReferencedObject {
public:
  char m_bodyAndMotionManagers[0x128 - sizeof(hkReferencedObject)];
  hknpConstraint *m_constraints;
  char m_worldConfig[0x498 - 0x130];
  unsigned char m_deactivationEnabled;
  char m_simulationData[0x690 - 0x499];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hkBool32 isDeactivationEnabled() const {
    ReadAccess read(m_threadSafetyCheck);
    return m_deactivationEnabled != 0;
  }
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char m_threadState[0x3e0 - 8];
};
class hknpSimulationContext {
public:
  void *m_taskGraph;
  int m_numCpuThreads, m_numSpuThreads;
  hknpSimulationThreadContext m_threadContexts[12];
};
namespace hknpConstraintAtomSolverSetup {
struct ConstraintStates;
struct ConstraintGroup {
  int m_firstStateIndex, m_lastStateIndex;
  unsigned m_cost;
};
struct ConstraintGroups {
  ConstraintGroup *m_data;
  int m_size, m_capacityAndFlags;
};
} // namespace hknpConstraintAtomSolverSetup
using hknpConstraintAtomSolverSetup::ConstraintGroup;
using hknpConstraintAtomSolverSetup::ConstraintGroups;
using hknpConstraintAtomSolverSetup::ConstraintStates;
class hknpCdPairStream {
public:
  char streamState[256];
};
class hknpCsAtomJacGrid {
public:
  char gridState[16];
};
class hknpSolverData {
public:
  struct ThreadData {
    hknpCdPairStream m_activePairStream;
    char m_contactStreams[512];
    char m_constraintJacobiansStream[256], m_constraintSolverTempsStream[256];
  };
  char m_solverGrids[48];
  hknpCsAtomJacGrid m_jacConstraintsGrid;
  char m_contactSolverTempsStream[256];
  hkArray<ThreadData> m_threadData;
};
extern void FUN_1418f7c40(const hknpSimulationThreadContext &, hknpWorld *,
                          hknpConstraint *, const void *, int, int,
                          hknpCsAtomJacGrid &, void *, void *,
                          hknpCdPairStream *);
class hkTask : public hkReferencedObject {
public:
  virtual void process() = 0;
};
class hknpBuildConstraintJacobiansTask : public hkTask {
public:
  enum InputType : int;
  hknpBuildConstraintJacobiansTask(InputType, hknpSimulationContext &,
                                   const ConstraintStates *,
                                   const ConstraintGroups *, hknpSolverData **);
  virtual void process();
  InputType m_inputType;
  hknpSimulationContext &m_simulationContext;
  const ConstraintStates *m_constraintStates;
  const ConstraintGroups *m_constraintGroups;
  unsigned m_currentGroupIndex;
  hkPadSpu<hknpSolverData **> m_solverData;
};
#define HK_TIMER_INTERN(STREAM, NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>((STREAM).getEnd()); h->name = NAME; h->ticks = static_cast<unsigned>(__rdtsc()); (STREAM).setEnd(reinterpret_cast<char *>(h + 1)); } }
inline void hkMonitorStream::timer(const char *name) { HK_TIMER_INTERN(*this, name); }
// src: PC_PDB_2019 0x1418fd6e0
void hknpBuildConstraintJacobiansTask::process() {
  if (m_constraintGroups->m_size == 0)
    return;
  int id =
      static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(DAT_145b07bd4)));
  hkMonitorStream *monitor =
      static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  if (id > 0) {
    monitor->timer("TtPhysics");
    monitor->timer("TtCollide");
  }
  HK_TIMER_INTERN(*monitor, "TtBuildConstraintJacobians");
  hknpSimulationThreadContext &tl = m_simulationContext.m_threadContexts[id];
  hknpSolverData::ThreadData &streams = (*m_solverData)->m_threadData[id];
  hknpWorld *world = tl.m_world;
  hknpConstraint *constraints = world->m_constraints;
  for (;;) {
    int index = _InterlockedExchangeAdd(
        reinterpret_cast<long *>(&m_currentGroupIndex), 1);
    if (index >= m_constraintGroups->m_size)
      break;
    HK_TIMER_INTERN(*monitor, "TtSubTask");
    const ConstraintGroup &group = m_constraintGroups->m_data[index];
    hkBool32 active = tl.m_world->isDeactivationEnabled();
    FUN_1418f7c40(tl, world, constraints, m_constraintStates,
                  group.m_firstStateIndex, group.m_lastStateIndex,
                  (*m_solverData)->m_jacConstraintsGrid,
                  streams.m_constraintJacobiansStream,
                  streams.m_constraintSolverTempsStream,
                  active ? &streams.m_activePairStream : 0);
    HK_TIMER_INTERN(*monitor, DAT_142c630d0);
    if (monitor->memoryAvailable()) {
      hkMonitorStream::AddValueCommand *__restrict record =
          reinterpret_cast<hkMonitorStream::AddValueCommand *>(monitor->getEnd());
      record->name = "MiNumConstraints";
      record->value = static_cast<float>(group.m_lastStateIndex - group.m_firstStateIndex + 1);
      monitor->setEnd(reinterpret_cast<char *>(record + 1));
    }
  }
  HK_TIMER_INTERN(*monitor, DAT_142c630d0);
  if (id > 0) {
    monitor->timer(DAT_142c630d0);
    monitor->timer(DAT_142c630d0);
  }
}
}   // namespace f4m_1418fd6e0
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x1418fda30
namespace f4m_1418fda30 {
struct Task_1418fda30
{
    uint64_t unk00;
    uint64_t unk08;
    int flag;                       
};

void FUN_14175bb70(void* task, const char* name);

void FUN_1418fda30(Task_1418fda30* self, void* task)
{
    const char* name = self->flag == 0 ? "Build Active Constraint Jacobians" : "Build Activated Constraint Jacobians";
    FUN_14175bb70(task, name);
}
}   // namespace f4m_1418fda30

// @f4 0x1418fda60
namespace f4m_1418fda60 {
// src: PC_PDB_2019 0x1418fda60

class hknpSolverData;

template <typename T>
class hkPadSpu
{
public:
    T m_value;

    hkPadSpu(T e);
};

template <typename T>
hkPadSpu<T>::hkPadSpu(T e) : m_value(e)
{
}

template hkPadSpu<hknpSolverData**>::hkPadSpu(hknpSolverData** e);
}   // namespace f4m_1418fda60

// @f4 0x1418fda70
namespace f4m_1418fda70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1418fda70(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418fda70

// @f4 0x1418fda80
namespace f4m_1418fda80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1418fda80(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418fda80

// @f4 0x1418fda90
namespace f4m_1418fda90 {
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

void FUN_1418fda90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418fda90

// @f4 0x1418fdae0
namespace f4m_1418fdae0 {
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

void FUN_1418fdae0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418fdae0

// @f4 0x1418fdb50
namespace f4m_1418fdb50 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);

// Per-thread slot index and the vtable of the base object.
extern uint32_t DAT_145b02960;
extern char DAT_142c4a7c0;

// Base object header: the vtable pointer and the packed block size (0xffff means 0x40).
struct hkBaseObjectLayout {
    void* vtable;
    unsigned char pad0008[2];
    uint16_t memSizeAndFlags;
};

typedef void (*BlockFreeFn)(void* allocator, void* block, unsigned int size);

void* FUN_1418fdb50(hkBaseObjectLayout* self, unsigned int flags)
{
    self->vtable = &DAT_142c4a7c0;
    if (flags & 1) {
        unsigned int size = 0x40;
        uint16_t blockSize = self->memSizeAndFlags;
        if (blockSize != 0xffff) {
            size = blockSize;
        }
        void** context = static_cast<void**>(TlsGetValue(DAT_145b02960));
        void** allocator = static_cast<void**>(context[11]);
        void** allocatorTable = static_cast<void**>(allocator[0]);
        reinterpret_cast<BlockFreeFn>(allocatorTable[2])(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_1418fdb50

// @f4 0x1418fdbb0
namespace f4m_1418fdbb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1418fdbb0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418fdbb0
