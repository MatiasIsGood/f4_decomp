// src/f4staging/f4blk_1419e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1419ee4f0
namespace f4m_1419ee4f0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

class hkThread;
class hkSemaphore;
extern "C" void FUN_1418e72d0(hkSemaphore* semaphore);

// Havok 2014.1 hkgpJobQueue.h
struct hkgpJobQueue
{
private:
    struct IJob
    {
        virtual ~IJob() {}
        virtual void run() const = 0;

        int m_id;
        int m_multiplicity;
        hkInplaceArray<int,8> m_dependencies;
    };

public:
    void waitForCompletion();

    hkInplaceArray<class hkThread*,8> m_threads;
    class hkCriticalSection* m_jobsLock;
    class hkSemaphore* m_newJobEvent;
    class hkSemaphore* m_endJobEvent;
    class hkSemaphore* m_endThreadEvent;
    hkArray<IJob*> m_jobs;
    hkArray<IJob*> m_jobsToDelete;
    hkArray<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419ee4f0
void hkgpJobQueue::waitForCompletion()
{
    if (m_threads.getSize() > 1)
    {
        for (;;)
        {
            m_jobsLock->enter();
            const bool busy = m_numPendings != 0 || m_jobs.getSize() != 0;
            m_jobsLock->leave();
            if (!busy)
            {
                break;
            }
            FUN_1418e72d0(m_endJobEvent);
        }
    }
    while (m_jobsToDelete.getSize())
    {
        delete m_jobsToDelete.back();
        m_jobsToDelete.popBack();
    }
}
}   // namespace f4m_1419ee4f0

// @f4 0x1419ee700
namespace f4m_1419ee700 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
}
class hkSemaphore {
public:
  void release(int);
};
extern void FUN_1418e72d0(hkSemaphore *);
class hkThread;
class hkgpJobQueue {
  struct IJob {
    virtual ~IJob();
    virtual void run() = 0;
    int m_id, m_multiplicity;
    hkInplaceArray<int, 8> m_dependencies;
    bool ready(const hkArray<int> &pending) const {
      for (int i = 0; i < m_dependencies.getSize(); ++i)
        if (pending.indexOf(m_dependencies[i]) != -1)
          return false;
      return true;
    }
  };
  hkInplaceArray<hkThread *, 8> m_threads;
  hkCriticalSection *m_jobsLock;
  hkSemaphore *m_newJobEvent, *m_endJobEvent, *m_endThreadEvent;
  hkArray<IJob *> m_jobs, m_jobsToDelete;
  hkArray<int> m_pendingJobIds;
  int m_numPendings;
  void threadMain();
};
// src: PC_PDB_2019 0x1419ee700
void hkgpJobQueue::threadMain() {
  bool quit;
  do {
    FUN_1418e72d0(m_newJobEvent);
    IJob *job = 0;
    int remaining = 0;
    EnterCriticalSection(m_jobsLock);
    if (m_jobs.getSize()) {
      for (int i = m_jobs.getSize() - 1; i >= 0; --i) {
        IJob *candidate = m_jobs[i];
        if (candidate != reinterpret_cast<IJob *>(1) &&
            !candidate->ready(m_pendingJobIds))
          continue;
        job = candidate;
        if (job == reinterpret_cast<IJob *>(1) ||
            !(remaining = --job->m_multiplicity))
          m_jobs.removeAt(i);
        if (job)
          ++m_numPendings;
        break;
      }
      if (m_jobs.getSize())
        m_newJobEvent->release(1);
    }
    LeaveCriticalSection(m_jobsLock);
    if (!job)
      continue;
    quit = job == reinterpret_cast<IJob *>(1);
    if (!quit)
      job->run();
    EnterCriticalSection(m_jobsLock);
    --m_numPendings;
    if (!quit) {
      if (!remaining)
        m_jobsToDelete.pushBack(job);
      if (job->m_id != -1)
        m_pendingJobIds.removeAt(m_pendingJobIds.indexOf(job->m_id));
    }
    if (m_jobs.getSize())
      m_newJobEvent->release(1);
    LeaveCriticalSection(m_jobsLock);
    m_endJobEvent->release(1);
    if (quit)
      break;
  } while (true);
  m_endJobEvent->release(1);
  m_endThreadEvent->release(1);
}
}   // namespace f4m_1419ee700

// @f4 0x1419ee980
namespace f4m_1419ee980 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, const char*, int);
    virtual void* vf4(void*, int);
};

void* FUN_1414ae8e0(void*);
void* FUN_14174c980(void*);
void* FUN_141893a50(void*, void*);
void* FUN_141893aa0(void*);
void* FUN_1419ee700(void*);
Object* FUN_141a7eae0();

int FUN_1419ee980(void* apArg1)
{
    unsigned char tmp[128];
    int tmp2;
    FUN_1414ae8e0(tmp);
    Object* result2 = (Object*)FUN_141a7eae0();
    result2->vf3(tmp, "hkgpJobsQueue", 3);
    FUN_141893a50(&tmp2, tmp);
    FUN_1419ee700(apArg1);
    FUN_141893aa0(&tmp2);
    Object* result7 = (Object*)FUN_141a7eae0();
    result7->vf4(tmp, 3);
    FUN_14174c980(tmp);
    return 0;
}
}   // namespace f4m_1419ee980

// @f4 0x1419eeb40
namespace f4m_1419eeb40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeb40)

struct hkMemoryAllocator_1419eeb40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419eeb40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeb40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeb40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeb40<Elem_1419eeb40>;
}   // namespace f4m_1419eeb40

// @f4 0x1419eeba0
namespace f4m_1419eeba0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeba0)

struct hkMemoryAllocator_1419eeba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419eeba0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeba0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeba0<Elem_1419eeba0>;
}   // namespace f4m_1419eeba0

// @f4 0x1419eec20
namespace f4m_1419eec20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eec20)

struct hkMemoryAllocator_1419eec20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419eec20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eec20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eec20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eec20<Elem_1419eec20>;
}   // namespace f4m_1419eec20

// @f4 0x1419eec90
namespace f4m_1419eec90 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1419eec90()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1419eec90

// @f4 0x1419eecc0
namespace f4m_1419eecc0 {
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

void FUN_1419eecc0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419eecc0

// @f4 0x1419eed20
namespace f4m_1419eed20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14174e1c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419eed20(void* self, uint32_t flags) {
    FUN_14174e1c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_1419eed20

// @f4 0x1419eed70
namespace f4m_1419eed70 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419eed70(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419eed70

// @f4 0x1419eedd0
namespace f4m_1419eedd0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419eedd0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419eedd0

// @f4 0x1419eee30
namespace f4m_1419eee30 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpJobQueue { struct IJob; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419eee30
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpJobQueue::IJob*>::_pushBack(hkMemoryAllocator& alloc, hkgpJobQueue::IJob* const& t);
}   // namespace f4m_1419eee30

// @f4 0x1419eee80
namespace f4m_1419eee80 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

struct HashSlot_1419eee80
{
    uint32_t value;
};

struct HashTable_1419eee80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);

HashSlot_1419eee80* FUN_1419eee80(HashTable_1419eee80* table, HashSlot_1419eee80* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419e2670*)slot, key, (HashTable_1419e2670*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419eee80

// @f4 0x1419eeed0
namespace f4m_1419eeed0 {
class hkMemoryAllocator { public: virtual void v0(); };
class hkThread;

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n, T const& fill);
};

// src: PC_PDB_2019 0x1419eeed0
template <>
void hkArrayBase<hkThread*>::_setSize(hkMemoryAllocator& alloc, int n, hkThread* const& fill)
{
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, 8);
    }
    int count = n - m_size;
    hkThread** p = m_data + m_size;
    for (int i = 0; i < count; i++)
        p[i] = fill;
    m_size = n;
}
}   // namespace f4m_1419eeed0

// @f4 0x1419eef90
namespace f4m_1419eef90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eef90)

struct hkMemoryAllocator_1419eef90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419eef90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eef90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eef90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eef90<Elem_1419eef90>;
}   // namespace f4m_1419eef90

// @f4 0x1419eeff0
namespace f4m_1419eeff0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeff0)

struct hkMemoryAllocator_1419eeff0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419eeff0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeff0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeff0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeff0<Elem_1419eeff0>;
}   // namespace f4m_1419eeff0
