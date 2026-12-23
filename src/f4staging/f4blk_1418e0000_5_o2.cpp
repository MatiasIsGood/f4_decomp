// src/f4staging/f4blk_1418e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e5010
namespace f4m_1418e5010 {
extern DWORD DAT_145b02960;

void FUN_1418e4b40();

struct Reporter_1418e5010 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1418e5010 {
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    Reporter_1418e5010* reporter;    
};

void* FUN_1418e5010(void* object, uint32_t flags)
{
    FUN_1418e4b40();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1418e5010* data = (ThreadData_1418e5010*)TlsGetValue((*reinterpret_cast<uint32_t*>(&DAT_145b02960)));
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1418e5010

// @f4 0x1418e5060
namespace f4m_1418e5060 {
// src: PC_PDB_2019 0x1418e5060

struct hkMemoryAllocator_1418e5060 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418e5060 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418e5060(hkArrayBase_1418e5060* self, hkMemoryAllocator_1418e5060* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418e5060

// @f4 0x1418e50b0
namespace f4m_1418e50b0 {
// src: PC_PDB_2019 0x1418e50b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkStackTracer
{
	namespace CallTree
	{
		struct Node
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418e50b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkStackTracer::CallTree::Node>;
}   // namespace f4m_1418e50b0

// @f4 0x1418e5100
namespace f4m_1418e5100 {
// src: PC_PDB_2019 0x1418e5100
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;

namespace hkStackTracer
{
class CallTree
{
public:
    struct Node;
};
} // namespace hkStackTracer

typedef hkStackTracer::CallTree::Node CallTreeNode;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    CallTreeNode* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void FUN_1418e5180(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          CallTreeNode const* t, int count);

// Inserts a run of nodes at an index: the run is spliced in at the front.
void FUN_1418e5100(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, CallTreeNode const* t,
                   int count)
{
    FUN_1418e5180(pArray, alloc, i, 0, t, count);
}
}   // namespace f4m_1418e5100

// @f4 0x1418e5120
namespace f4m_1418e5120 {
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

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_1418e5120(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418e5120

// @f4 0x1418e5180
namespace f4m_1418e5180 {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1418e5180
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkStackTracer { namespace CallTree { 
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} } 

template void hkArrayBase<hkStackTracer::CallTree::Node>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkStackTracer::CallTree::Node const* p, int numtoinsert);
}   // namespace f4m_1418e5180

// @f4 0x1418e52a0
namespace f4m_1418e52a0 {
typedef uint64_t vfunc_t(...);

class hkStackTracerImpl;
class hkStackTracerImpl {
public:
    void ensureInitialized();
};

extern uint8_t * DAT_143833a50;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) vfunc_t * __stdcall GetProcAddress(uint8_t *, char *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall LoadLibraryA(char *);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(char *);

// src: PC_PDB_2019 0x1418e52a0
void hkStackTracerImpl::ensureInitialized()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t * v2;
    vfunc_t * v3;
    uint8_t * v4;

    if (self[0x2a] == (uint8_t)0x0) {
        EnterCriticalSection((uint8_t *)self);
        if (self[0x2a] == (uint8_t)0x0) {
            v2 = LoadLibraryA((char *)(DAT_143833a50));
            *(uint8_t * *)(self + 0x30) = v2;
            if (v2 == (uint8_t *)0x0) {
                OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load dbghelp.dll\r\n");
            }
            if (*(int64_t *)(self + 0x30) != 0) {
                v2 = LoadLibraryA("kernel32.dll");
                *(uint8_t * *)(self + 0x38) = v2;
                if (v2 == (uint8_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load kernel32.dll\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymInitialize");
                *(vfunc_t * *)(self + 0x40) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymRefreshModuleList");
                *(vfunc_t * *)(self + 0x48) = v3;
                if (v3 == (vfunc_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: Could not load symbol SymRefreshModuleList from dbghelp.dll, version too old, but will continue without it.\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetOptions");
                *(vfunc_t * *)(self + 0x50) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymSetOptions");
                *(vfunc_t * *)(self + 0x58) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFromAddr");
                *(vfunc_t * *)(self + 0x60) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"StackWalk64");
                *(vfunc_t * *)(self + 0x68) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFunctionTableAccess64");
                *(vfunc_t * *)(self + 0x70) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetModuleBase64");
                *(vfunc_t * *)(self + 0x78) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetLineFromAddr64");
                *(vfunc_t * *)(self + 0x80) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureContext");
                *(vfunc_t * *)(self + 0x88) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureStackBackTrace");
                *(vfunc_t * *)(self + 0x90) = v3;
                if (self[0x29] != (uint8_t)0x0) {
                    v1 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(self + 0x50)))());
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x58)))(v1 | 0x80000014);
                    v4 = GetCurrentProcess();
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x40)))(v4,0,1);
                }
                self[0x2a] = (uint8_t)0x1;
            }
        }

        LeaveCriticalSection((uint8_t *)self);
        return;
    }
    return;
}
}   // namespace f4m_1418e52a0

// @f4 0x1418e5900
namespace f4m_1418e5900 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Pops the next available task; returns its id with its multiplicity in the high half, or 0xffff when none is ready.
// src: PC_PDB_2019 0x1418e5900
hkUint32 hkTaskScheduler::getNextTask()
{
    if (m_numAvailableTasks)
    {
        const hkTaskGraph::TaskId taskId = m_availableTasks[m_nextTask];
        m_nextTask = (m_nextTask + 1) % m_availableTasks.getSize();
        m_numAvailableTasks--;
        return (m_taskInfos[taskId.value()].m_multiplicity << 16) | taskId.value();
    }
    return 0xffff;
}
}   // namespace f4m_1418e5900

// @f4 0x1418e5950
namespace f4m_1418e5950 {
struct EntryTable_1418e5950 {
    void** entries;
};

void FUN_1418e5950(EntryTable_1418e5950* table, uint16_t index, void* value)
{
    uint64_t scaled = (uint64_t)index * 3;
    table->entries[scaled] = value;
}
}   // namespace f4m_1418e5950

// @f4 0x1418e5ae0
namespace f4m_1418e5ae0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(int i) : m_value(TYPE(i)) {}

    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    void calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths);
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Resets every task's depth to unknown, then computes the depths down from each root task (one with no parents).
// src: PC_PDB_2019 0x1418e5ae0
void hkTaskScheduler::calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths)
{
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        TaskDepth& taskDepth = taskDepths[i];
        taskDepth.m_taskId = hkTaskGraph::TaskId(i);
        taskDepth.m_depth = -1;
    }
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        if (m_taskInfos[i].m_numUnfinishedParents == 0)
            calculateTaskDepthsRec(taskDepths[i], taskDepths);
    }
}
}   // namespace f4m_1418e5ae0

// @f4 0x1418e5b80
namespace f4m_1418e5b80 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Depth of a task = length of the longest chain of children below it (memoized; -1 = not computed yet).
// src: PC_PDB_2019 0x1418e5b80
int hkTaskScheduler::calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths)
{
    if (node.m_depth != -1)
        return node.m_depth;
    const TaskInfo& taskInfo = m_taskInfos[node.m_taskId.value()];
    const hkUint32 numChildren = taskInfo.m_numChildren;
    const int firstChild = taskInfo.m_firstChildIndex;
    node.m_depth = 0;
    for (int i = 0; i < int(numChildren); i++)
    {
        TaskDepth& child = taskDepths[m_children[firstChild + i].value()];
        calculateTaskDepthsRec(child, taskDepths);
        if (node.m_depth < child.m_depth + 1)
            node.m_depth = child.m_depth + 1;
    }
    return node.m_depth;
}
}   // namespace f4m_1418e5b80

// @f4 0x1418e5c40
namespace f4m_1418e5c40 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Numbers the tasks depth-first, descending only into children exactly one level below.
// src: PC_PDB_2019 0x1418e5c40
void hkTaskScheduler::setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                                hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable)
{
    const hkUint16 id = taskId.value();
    if (remapTable[id] == -1)
    {
        remapTable[id] = newId;
        newId++;
        const TaskInfo& taskInfo = m_taskInfos[id];
        const int firstChild = taskInfo.m_firstChildIndex;
        const TaskDepth& taskDepth = taskDepths[taskIdToDepthId[id]];
        const hkUint32 numChildren = taskInfo.m_numChildren;
        for (int i = 0; i < int(numChildren); i++)
        {
            const hkTaskGraph::TaskId childId = m_children[firstChild + i];
            if (taskDepths[taskIdToDepthId[childId.value()]].m_depth == taskDepth.m_depth - 1)
                setDepthFirstExecOrderRec(childId, newId, taskIdToDepthId, taskDepths, remapTable);
        }
    }
}
}   // namespace f4m_1418e5c40
