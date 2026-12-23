// src/f4staging/f4blk_1418f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418f9040
namespace f4m_1418f9040 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9040
{
    uint32_t value;
};

struct HashTable_1418f9040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9040* FUN_1418f9040(HashTable_1418f9040* table, HashSlot_1418f9040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9040

// @f4 0x1418f9090
namespace f4m_1418f9090 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418f9090 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f9090
template <>
void hkArrayBase<Elem_1418f9090>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418f9090)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9090

// @f4 0x1418f90f0
namespace f4m_1418f90f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418f90f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        unsigned short   m_islandIndex;
        unsigned short   m_linkIndex;
        hknpConstraintId m_constraintId;
    };
};

template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator& alloc, int n, hknpConstraintAtomSolverSetup::ConstraintState const& fill);
}   // namespace f4m_1418f90f0

// @f4 0x1418f91d0
namespace f4m_1418f91d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f91d0)

struct hkMemoryAllocator_1418f91d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418f91d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f91d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f91d0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f91d0<Elem_1418f91d0>;
}   // namespace f4m_1418f91d0

// @f4 0x1418f9380
namespace f4m_1418f9380 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9380
{
    uint32_t value;
};

struct HashTable_1418f9380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9380* FUN_1418f9380(HashTable_1418f9380* table, HashSlot_1418f9380* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1418f6390*)slot, (void*)&DAT_14382a4d0, (HashTable_1418f6390*)table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9380

// @f4 0x1418f93e0
namespace f4m_1418f93e0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* DAT_14382a4c8;
void FUN_1414d7140(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot* FUN_1418f93e0(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1418f6390*)slot, &DAT_14382a4c8, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f93e0

// @f4 0x1418f9490
namespace f4m_1418f9490 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418f9490 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418f9490 {
    uint8_t unk00[8];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418f9490
template <>
void hkArray<Elem_1418f9490, Alloc_1418f9490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418f9490::get(), this, newCap, static_cast<int>(sizeof(Elem_1418f9490)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9490

// @f4 0x1418f94f0
namespace f4m_1418f94f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator { hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    static void constructWithCopy(T* t, int n, const T& tcopy) { for (int i = 0; i < n; ++i) { t[i] = tcopy; } }
    __forceinline hkResult _reserve(hkMemoryAllocator& a, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    __forceinline void _setSize(hkMemoryAllocator& a, int n, const T& fill) {
        _reserve(a, n);
        const int numToAdd = n - m_size;
        constructWithCopy(m_data + m_size, numToAdd, fill);
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size, const T& fill);
};
template <typename T, T INVALID, typename D>
struct hkHandle { hkHandle& operator=(const hkHandle& o) { m_value = o.m_value; return *this; } T m_value; };
struct hknpConstraintIdDiscriminant;
class hknpConstraintAtomSolverSetup { public: struct ConstraintState { unsigned short m_islandIndex; unsigned short m_linkIndex; hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; }; };
typedef hknpConstraintAtomSolverSetup::ConstraintState CState;

// src: PC_PDB_2019 0x1418f94f0
template <>
void hkArray<CState, hkContainerTempAllocator>::setSize(int size, const CState& fill)
{
    hkArrayBase<CState>::_setSize(hkContainerTempAllocator().get(this), size, fill);
}
}   // namespace f4m_1418f94f0

// @f4 0x1418f9610
namespace f4m_1418f9610 {
class hknpWorld;
class hknpCollisionCache;
class hknpCollisionCacheStream;

// src: PC_PDB_2019 (hkBlockStream<T>)
template <class T>
class hkBlockStream {
public:
    uint8_t m_data[256];
};

// src: PC_PDB_2019 (hknpSimulation), 8 bytes
class hknpSimulation {
public:
    static void checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                              hkBlockStream<hknpCollisionCache>& cacheStream,
                                              hknpCollisionCacheStream& childCacheStream,
                                              bool allowUnusedData);
};

// src: PC_PDB_2019 0x1418f9610
void hknpSimulation::checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                                   hkBlockStream<hknpCollisionCache>& cacheStream,
                                                   hknpCollisionCacheStream& childCacheStream,
                                                   bool allowUnusedData)
{
}
}   // namespace f4m_1418f9610

// @f4 0x1418f9620
namespace f4m_1418f9620 {
void FUN_1418f9620()
{
}
}   // namespace f4m_1418f9620

// @f4 0x1418f9630
namespace f4m_1418f9630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char DAT_142dd4628[];

Object* FUN_1418f9630(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4628;
    apArg1->m18 = apArg3;
    return apArg1;
}
}   // namespace f4m_1418f9630

// @f4 0x1418f9a60
namespace f4m_1418f9a60 {
void FUN_14175bb70(void*, const char*);

void FUN_1418f9a60(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Prepare Narrow Phase 1");
}
}   // namespace f4m_1418f9a60

// @f4 0x1418f9a70
namespace f4m_1418f9a70 {
extern unsigned long DAT_145b07bd4, DAT_145b02f18;
extern "C" void* (__stdcall *DAT_142c175d0)(unsigned long);

class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};

struct hknpSolveTaskContext_1418f9a70
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext_1418f9a70();
};

hknpSolveTaskContext_1418f9a70::hknpSolveTaskContext_1418f9a70()
    : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(DAT_142c175d0(DAT_145b07bd4)))),
      m_monitorStream(*static_cast<hkMonitorStream*>(DAT_142c175d0(DAT_145b02f18)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtCollide");
    }
}
}   // namespace f4m_1418f9a70

// @f4 0x1418f9b90
namespace f4m_1418f9b90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418f9b90(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  return;
}
}   // namespace f4m_1418f9b90

// @f4 0x1418f9bc0
namespace f4m_1418f9bc0 {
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

void FUN_1418f9bc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418f9bc0

// @f4 0x1418f9c10
namespace f4m_1418f9c10 {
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

hkObj* target_1418f9c10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418f9c10

// @f4 0x1418f9c70
namespace f4m_1418f9c70 {
// src: PC_PDB_2019 0x1418f9c70 (Havok/Physics/.../hknpNarrowPhaseTask.cpp)
// hknpNarrowPhaseTask::ThreadOutput::init: marks the output initialized and opens its block streams on the
// thread's heap allocator; the cross-grid streams only for cross-grid input.

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    // src: Havok (hkBlockStreamBase::Stream, reduced to the call this function makes)
    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);

    private:
        char m_storage[0x100];
    };
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
};

struct hknpCollisionCache;
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

// src: Havok (hknpSimulationThreadContext, reduced)
class hknpSimulationThreadContext
{
public:
    char m_unk000[0x278];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;       // 278
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;   // 280
};

struct hknpNarrowPhaseTask
{
    enum InputType
    {
        INPUT_TYPE_REGULAR = 0,
        INPUT_TYPE_CROSS_GRID = 1
    };

    struct ThreadOutput
    {
        void init(const hknpSimulationThreadContext& threadContext, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;                  // 000
        hknpCollisionCacheStream m_childCacheStream;             // 100
        hknpCollisionCacheStream m_inactiveCacheStream;          // 200
        hknpCollisionCacheStream m_inactiveChildCacheStream;     // 300
        hknpCollisionCacheStream m_crossGridCacheStream;         // 400
        hknpCollisionCacheStream m_crossGridChildCacheStream;    // 500
        hkBlockStream<unsigned char> m_crossGridJacobianStream;  // 600
        bool m_isInitialized;                                    // 700
    };
};

void hknpNarrowPhaseTask::ThreadOutput::init(const hknpSimulationThreadContext& threadContext, InputType inputType)
{
    m_isInitialized = true;
    m_cacheStream.initBlockStream(threadContext.m_heapAllocator, true);
    m_childCacheStream.initBlockStream(threadContext.m_heapAllocator, true);
    m_inactiveCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
    m_inactiveChildCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
    if (inputType == INPUT_TYPE_CROSS_GRID)
    {
        m_crossGridCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
        m_crossGridChildCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
        m_crossGridJacobianStream.initBlockStream(threadContext.m_jacobianAllocator, inputType != 0);
    }
}
}   // namespace f4m_1418f9c70

// @f4 0x1418f9d40
namespace f4m_1418f9d40 {
extern void FUN_14175db30(uint64_t, uint64_t);

void FUN_1418f9d40(int64_t argument1,int64_t argument2,int argument3)
{
  FUN_14175db30((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
  FUN_14175db30((uint64_t)(argument1 + 0x200), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
  FUN_14175db30((uint64_t)(argument1 + 0x100), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
  FUN_14175db30((uint64_t)(argument1 + 0x300), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
  if (argument3 == 1) {
    FUN_14175db30((uint64_t)(argument1 + 0x400), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
    FUN_14175db30((uint64_t)(argument1 + 0x500), (uint64_t)(*(uint64_t *)(argument2 + 0x278)));
    FUN_14175db30((uint64_t)(argument1 + 0x600), (uint64_t)(*(uint64_t *)(argument2 + 0x280)));
  }
  return;
}
}   // namespace f4m_1418f9d40
