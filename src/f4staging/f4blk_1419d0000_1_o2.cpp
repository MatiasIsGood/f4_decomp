// src/f4staging/f4blk_1419d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1419d1020
namespace f4m_1419d1020 {
struct Element_1419d1020
{
    uint64_t value;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
};

struct Container_1419d1020
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Element_1419d1020* elements;        
    uint64_t unk20;                     
    CRITICAL_SECTION* criticalSection;  
};

uint64_t FUN_1419d1020(Container_1419d1020* container, int index)
{
    EnterCriticalSection(container->criticalSection);
    uint64_t result = container->elements[index].value & ~1ULL;
    LeaveCriticalSection(container->criticalSection);
    return result;
}
}   // namespace f4m_1419d1020

// @f4 0x1419d1070
namespace f4m_1419d1070 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

int FUN_141654840(const char* a, const char* b);

struct ProcessIdPair_1419d1070
{
    uint64_t name;
    uint64_t field08;
    uint64_t field10;
};

class hkReferencedObject_1419d1070
{
public:
    uint64_t field00;
    uint64_t field08;
};

class hkProcessFactory
{
public:
    int getProcessId(char const* name);

    hkReferencedObject_1419d1070 base;
    int m_freeTag;
    int pad14;
    ProcessIdPair_1419d1070* m_name2creationFunctionData;
    int m_name2creationFunctionCount;
    int pad24;
    void* m_criticalSection;
};

// src: PC_PDB_2019 0x1419d1070
int hkProcessFactory::getProcessId(char const* name)
{
    EnterCriticalSection(m_criticalSection);
    int index = 0;
    if (m_name2creationFunctionCount > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint64_t storedName = *(uint64_t*)((uint8_t*)m_name2creationFunctionData + offset) & 0xfffffffffffffffeULL;
            int result;
            if (storedName != 0)
            {
                if (name == 0)
                {
                    result = -1;
                }
                else
                {
                    result = FUN_141654840((const char*)storedName, name);
                }
            }
            else
            {
                result = name == 0 ? 0 : -1;
            }
            if (result == 0)
            {
                LeaveCriticalSection(m_criticalSection);
                return index;
            }
            ++index;
            offset += 0x18;
        } while (index < m_name2creationFunctionCount);
    }
    LeaveCriticalSection(m_criticalSection);
    return -1;
}
}   // namespace f4m_1419d1070

// @f4 0x1419d1110
namespace f4m_1419d1110 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t FUN_1419d1070(uint64_t, uint64_t);
extern uint64_t FUN_1419d1190(uint64_t, uint32_t, uint64_t);

uint64_t FUN_1419d1110(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x28);
  EnterCriticalSection((void *)(value1));
  value2 = (int)FUN_1419d1070((uint64_t)(argument1), (uint64_t)(argument2));
  if (value2 < 0) {
    value3 = 0;
  }
  else {
    value3 = FUN_1419d1190((uint64_t)(argument1), (uint32_t)(value2), (uint64_t)(argument3));
  }
  LeaveCriticalSection((void *)(value1));
  return value3;
}
}   // namespace f4m_1419d1110

// @f4 0x1419d1190
namespace f4m_1419d1190 {
typedef uint64_t (*Callback1R)(uint64_t);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

uint64_t FUN_1419d1190(int64_t argument1,int argument2,uint64_t argument3)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x28);
  EnterCriticalSection((void *)(value1));
  value2 = ((Callback1R)(*(uint64_t *)(*(int64_t *)(argument1 + 0x18) + 8 + (int64_t)argument2 * 0x18)))((uint64_t)(argument3));
  LeaveCriticalSection((void *)(value1));
  return value2;
}
}   // namespace f4m_1419d1190

// @f4 0x1419d1200
namespace f4m_1419d1200 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1419d0d90(uint64_t);

void FUN_1419d1200(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  if (value1 == 0) {
    return;
  }
  FUN_1419d0d90((uint64_t)(value1));
  return;
}
}   // namespace f4m_1419d1200

// @f4 0x1419d1240
namespace f4m_1419d1240 {
struct Item24_1419d1240
{
    uint8_t unk00[0x18];
};

void FUN_1414b0100(Item24_1419d1240* item);

void FUN_1419d1240(Item24_1419d1240* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item24_1419d1240* current = items;
    do
    {
        if (current != 0)
            FUN_1414b0100(current);
        current = (Item24_1419d1240*)((uint8_t*)current + 0x18);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_1419d1240

// @f4 0x1419d1280
namespace f4m_1419d1280 {
void FUN_1414b01c0(void* entry);

struct Entry_1419d1280 {
    char unk00[0x18];
};

struct Table_1419d1280 {
    Entry_1419d1280 entries[1];
};

void FUN_1419d1280(Table_1419d1280* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_1419d1280

// @f4 0x1419d1310
namespace f4m_1419d1310 {
void FUN_1414b0100(void*);

void* FUN_1419d1310(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_1419d1310

// @f4 0x1419d1330
namespace f4m_1419d1330 {
// src: PC_PDB_2019 0x1419d1330
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkProcessFactory
{
	struct ProcessIdPair
	{
	public:
		hkStringPtr m_member;
		char m_tail[16];

		~ProcessIdPair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419d1330
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419d1330

// @f4 0x1419d13d0
namespace f4m_1419d13d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419d13d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419d13d0

// @f4 0x1419d1400
namespace f4m_1419d1400 {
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

void FUN_1419d1400(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419d1400

// @f4 0x1419d1440
namespace f4m_1419d1440 {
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

void FUN_1419d1440(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419d1440

// @f4 0x1419d14a0
namespace f4m_1419d14a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419d14a0(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_1419d14a0

// @f4 0x1419d14f0
namespace f4m_1419d14f0 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // __imp_TlsGetValue
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
template <class T> class hkSingleton { public: virtual ~hkSingleton(); };
class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory> {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    virtual ~hkProcessFactory();
    void* FUN_1419d14f0(unsigned flags);   // scalar deleting destructor
    uint64_t m_name2creationFunction[2];
    uint64_t m_unk28;
};

// src: PC_PDB_2019 0x1419d14f0
void* hkProcessFactory::FUN_1419d14f0(unsigned flags) {
    this->hkProcessFactory::~hkProcessFactory();
    if (flags & 1)
        hkProcessFactory::operator delete(this, sizeof(hkProcessFactory));
    return this;
}
}   // namespace f4m_1419d14f0

// @f4 0x1419d1550
namespace f4m_1419d1550 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkProcessFactory { public: struct ProcessIdPair { hkStringPtr m_name; int m_id; void* m_func; }; };
typedef hkProcessFactory::ProcessIdPair DynNodeCtx;
template <class T> __forceinline void hkArrayDestruct(T* p, int n) {
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

// src: PC_PDB_2019 0x1419d1550
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkArrayDestruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    m_data = 0;
}
}   // namespace f4m_1419d1550

// @f4 0x1419d1680
namespace f4m_1419d1680 {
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

HashSlot* FUN_1419d1680(HashTable* table, HashSlot* slot, void* key, int capacity)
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
}   // namespace f4m_1419d1680

// @f4 0x1419d16d0
namespace f4m_1419d16d0 {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlags;
};

class hkProcessFactory
{
public:
    struct ProcessIdPair
    {
        hkStringPtr m_processName;
        unsigned __int64 m_processId;
        unsigned __int64 m_flags;
    };
};

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1419d16d0
template<>
void hkArrayBase<hkProcessFactory::ProcessIdPair>::clear()
{
    hkProcessFactory::ProcessIdPair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_processName.~hkStringPtr();
    }
    m_size = 0;
}
}   // namespace f4m_1419d16d0

// @f4 0x1419d1720
namespace f4m_1419d1720 {
extern "C" void FUN_1414b01c0(void* a) throw();

struct Node {
    uint8_t data[0x18];
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;

struct Array {
    Node* data;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_1419d1720();
};

void Array::FUN_1419d1720()
{
    Node* arr = data;
    for (int i = size - 1; i >= 0; --i) {
        FUN_1414b01c0(&arr[i]);
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Node));
    }
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace f4m_1419d1720

// @f4 0x1419d1870
namespace f4m_1419d1870 {
extern const char DAT_142defca8[];

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCvxDetectorTimers {
    typedef hkMonitorStream::TimerCommand TimerCommand;
    TimerCommand m_cvx;
    TimerCommand m_checkContactCache;
    unsigned m_maxRotationExceeded;
    unsigned m_maxPositionExceeded;
    TimerCommand m_reuseContactCache;
    unsigned m_numCachesReused;
    unsigned m_pad;
    TimerCommand m_cvxReuse;
    TimerCommand m_gsk;
    unsigned m_rerunGsk;
    unsigned m_skipped;
    TimerCommand m_buildJac;

    void exportTimers(hkMonitorStream& stream);
};

// src: reasoned name, from the timer strings and the class layout
void hknpCvxCvxDetectorTimers::exportTimers(hkMonitorStream& stream)
{
    char* end = stream.m_end;
    char* cap = stream.m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* h = reinterpret_cast<hkMonitorStream::Command*>(end);
        h->m_commandAndMonitor = "YtCvxCvx";
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    stream.command("YtcheckContactCache", cap);
    if (m_maxRotationExceeded)
        stream.addValue("MimaxRotationExceeded", m_maxRotationExceeded, cap);
    if (m_maxPositionExceeded)
        stream.addValue("MimaxPositionExceeded", m_maxPositionExceeded, cap);
    stream.timerEnd(m_checkContactCache, cap);
    if ((unsigned)m_reuseContactCache.m_time1) {
        stream.command("YtreuseContactCache", cap);
        if (m_numCachesReused)
            stream.addValue("MicompositeNumCachesReused", m_numCachesReused, cap);
        stream.timerEnd(m_reuseContactCache, cap);
    }
    stream.command("YtCvxCvx", cap);
    stream.command("YtGsk", cap);
    if (m_rerunGsk)
        stream.addValue("MirerunGskBecauseOfNormal", m_rerunGsk, cap);
    if (m_skipped)
        stream.addValue("MiskippedSinceNoPredictedHit", m_skipped, cap);
    stream.timerEnd(m_gsk, cap);
    stream.timerEnd(m_cvxReuse, cap);
    if ((unsigned)m_buildJac.m_time1) {
        stream.command("YtbuildJac", cap);
        stream.timerEndTimes(m_buildJac, cap);
    }
    stream.timerEndTimes(m_cvx, cap);
}
}   // namespace f4m_1419d1870

// @f4 0x1419d1b40
namespace f4m_1419d1b40 {
// src: PC_PDB_2019 0x1419d1b40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142defca8[];
extern uint8_t DAT_142defd30[];
extern uint8_t DAT_142defd3c[];

void FUN_1419d1b40(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(a1 + 0x8);
    t1 = *(uint64_t*)(a1 + 0x18);
    if ((t0 < t1)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)8) - 0x8) = (uint64_t)DAT_142defd3c;
        *(uint64_t*)(a1 + 0x8) = (t0 + (uint64_t)8);
        v0 = (t0 + (uint64_t)8);
    } else {
        v0 = t0;
    }
    if ((*(uint32_t*)(self + 0x28) != 0)) {
        t2 = *(uint64_t*)(a1 + 0x8);
        if ((t2 < t1)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t2 + (uint64_t)8) - 0x8) = (uint64_t)DAT_142defd30;
            *(uint64_t*)(a1 + 0x8) = (t2 + (uint64_t)8);
            v1 = (t2 + (uint64_t)8);
        } else {
            v1 = t2;
        }
        t3 = *(uint64_t*)(a1 + 0x8);
        if ((t3 < t1)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(self + 0x28);
            ((uint64_t*)((uint8_t*)(uint8_t*)t3))[0] = (uint64_t)DAT_142defca8;
            *(uint64_t*)(a1 + 0x8) = (t3 + (uint64_t)0x18);
            v2 = (t3 + (uint64_t)0x18);
        } else {
            v2 = v1;
        }
        v3 = v2;
    } else {
        v3 = v0;
    }
    t4 = *(uint64_t*)(a1 + 0x8);
    if ((t4 < t1)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = *(uint64_t*)(self + 0x8);
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x10) = *(uint64_t*)(self + 0x10);
        ((uint64_t*)((uint8_t*)(uint8_t*)t4))[0] = (uint64_t)DAT_142defca8;
        *(uint64_t*)(a1 + 0x8) = (t4 + (uint64_t)0x18);
        v4 = (t4 + (uint64_t)0x18);
    } else {
        v4 = v3;
    }
}
}   // namespace f4m_1419d1b40

// @f4 0x1419d1be0
namespace f4m_1419d1be0 {
extern const char DAT_142defca8[];

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCompositeKeysTimers {
    typedef hkMonitorStream::TimerCommand TimerCommand;
    char m_pad0[0x20];
    TimerCommand m_getData;
    TimerCommand m_getLeafShapes;
    TimerCommand m_createNewCache;
    TimerCommand m_cvx;
    TimerCommand m_gsk;
    unsigned m_rerunGsk;
    unsigned m_skipped;
    TimerCommand m_vsPlane;
    TimerCommand m_pad2;
    TimerCommand m_weld;
    TimerCommand m_modifiers;

    void exportTimers(hkMonitorStream& stream);
};

// src: reasoned name, from the timer strings and the class layout
void hknpCvxCompositeKeysTimers::exportTimers(hkMonitorStream& stream)
{
    char* end = stream.m_end;
    char* cap = stream.m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* h = reinterpret_cast<hkMonitorStream::Command*>(end);
        h->m_commandAndMonitor = "YtgetData";
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
    stream.timerEndTimes(m_getData, cap);
    stream.command("YtgetLeafShapes", cap);
    stream.timerEndTimes(m_getLeafShapes, cap);
    stream.command("YtcreateNewCache", cap);
    stream.timerEndTimes(m_createNewCache, cap);
    stream.command("YtCvxCvx", cap);
    stream.command("YtGsk", cap);
    if (m_rerunGsk)
        stream.addValue("MirerunGskBecauseOfNormal", m_rerunGsk, cap);
    if (m_skipped)
        stream.addValue("MiskippedSinceNoPredictedHit", m_skipped, cap);
    stream.timerEnd(m_gsk, cap);
    stream.timerEnd(m_cvx, cap);
    if ((unsigned)m_vsPlane.m_time1) {
        stream.command("YtCvxVsPlane", cap);
        stream.timerEndTimes(m_vsPlane, cap);
    }
    if ((unsigned)m_weld.m_time1) {
        stream.command("YtweldingModifier", cap);
        stream.timerEndTimes(m_weld, cap);
    }
    if ((unsigned)m_modifiers.m_time1) {
        stream.command("YtprocessModifiers", cap);
        stream.timerEndTimes(m_modifiers, cap);
    }
}
}   // namespace f4m_1419d1be0

// @f4 0x1419d1eb0
namespace f4m_1419d1eb0 {
extern const char DAT_142defca8[];

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = DAT_142defca8;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCompositeKeysTimers {
    void exportTimers(hkMonitorStream*);
};

struct hknpCvxCompositeTimers {
    typedef hkMonitorStream::TimerCommand Timer;
    Timer composite;
    Timer queryAabb;
    Timer sort;
    unsigned numHits;
    Timer reuse;
    unsigned numReused;
    Timer checkCache;
    unsigned maxRotationExceeded;
    unsigned maxPositionExceeded;
    hknpCvxCompositeKeysTimers keys;
    void exportTimers(hkMonitorStream* stream);
};

// src: PC_PDB_2019 0x1419d1eb0
void hknpCvxCompositeTimers::exportTimers(hkMonitorStream* stream)
{
    if (!static_cast<unsigned>(composite.m_time1))
        return;
    char* end = stream->m_end;
    char* cap = stream->m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* command = reinterpret_cast<hkMonitorStream::Command*>(end);
        command->m_commandAndMonitor = "YtCvxVsComposite";
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }
    stream->command("YtQueryAabb", cap);
    if (numHits)
        stream->addValue("MinumHits", numHits, cap);
    if (static_cast<unsigned>(sort.m_time1)) {
        stream->command("Ytsort", cap);
        stream->timerEnd(sort, cap);
    }
    stream->timerEnd(queryAabb, cap);
    if (static_cast<unsigned>(reuse.m_time1)) {
        stream->command("YtreuseContactCache", cap);
        if (numReused)
            stream->addValue("MicompositeNumCachesReused", numReused, cap);
        stream->timerEnd(reuse, cap);
    }
    stream->command("YtcheckContactCache", cap);
    if (maxRotationExceeded)
        stream->addValue("MimaxRotationExceeded", maxRotationExceeded, cap);
    if (maxPositionExceeded)
        stream->addValue("MimaxPositionExceeded", maxPositionExceeded, cap);
    stream->timerEnd(checkCache, cap);
    keys.exportTimers(stream);
    stream->timerEndTimes(composite, stream->m_capacityMinus16);
}
}   // namespace f4m_1419d1eb0
