// src/f4staging/f4blk_1418f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418fe7b0
namespace f4m_1418fe7b0 {
void FUN_1418fe7b0()
{
}
}   // namespace f4m_1418fe7b0

// @f4 0x1418fe7c0
namespace f4m_1418fe7c0 {
struct Obj_1418fe7c0
{
    int FUN_1418fe7c0();
};

int Obj_1418fe7c0::FUN_1418fe7c0()
{
    return 0x65;
}
}   // namespace f4m_1418fe7c0

// @f4 0x1418fe7d0
namespace f4m_1418fe7d0 {
void FUN_1418fe7d0()
{
}
}   // namespace f4m_1418fe7d0

// @f4 0x1418fe7e0
namespace f4m_1418fe7e0 {
void FUN_1418fe7e0()
{
}
}   // namespace f4m_1418fe7e0

// @f4 0x1418fe7f0
namespace f4m_1418fe7f0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hknpSolverStepInfo;

struct hknpSolverSchedulerTaskData
{
    unsigned long long m_value;
};

struct __declspec(align(16)) hknpSolverSchedulerTask : hkTask
{
    virtual ~hknpSolverSchedulerTask();

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x1418fe7f0
template <>
void hkArrayUtil::destruct<hknpSolverSchedulerTask>(
    hknpSolverSchedulerTask* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hknpSolverSchedulerTask();
}
}   // namespace f4m_1418fe7f0

// @f4 0x1418fe850
namespace f4m_1418fe850 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t DAT_145b02960;

class ChunkAllocator
{
public:
    virtual void unknown000();
    virtual int* unknown008(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    ChunkAllocator* unknown058;
};

int* FUN_1418fe850(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(DAT_145b02960);
    return storage->unknown058->unknown008(numberOfObjects * 4);
}
}   // namespace f4m_1418fe850

// @f4 0x1418fe880
namespace f4m_1418fe880 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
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
struct hknpSpaceSplitterData { uint8_t m_data[0x200]; };
template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl) {
    (void)cl;
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numberOfObjects * static_cast<int>(sizeof(T))));
}

// src: PC_PDB_2019 0x1418fe880
template hknpSpaceSplitterData* hkAllocateChunk<hknpSpaceSplitterData>(int numberOfObjects, int cl);
}   // namespace f4m_1418fe880

// @f4 0x1418fe8b0
namespace f4m_1418fe8b0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418fe8b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418fe8b0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1418fe8b0* self, int size);

void* FUN_1418fe8b0(int n, const char*) {
    StackAlloc_1418fe8b0* s = reinterpret_cast<StackAlloc_1418fe8b0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 2 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1418fe8b0

// @f4 0x1418fe900
namespace f4m_1418fe900 {
extern uint32_t DAT_145b02960;

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void FUN_1418fe900(int* address, int count, int alignment)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Allocator* allocator = data->allocator;
    allocator->unknown010(address, count * 4);
}
}   // namespace f4m_1418fe900

// @f4 0x1418fe940
namespace f4m_1418fe940 {
extern DWORD DAT_145b02960;

struct ThreadState_1418fe940
{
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
    void* table;   
};

struct Vtable_1418fe940
{
    void* unk00;
    void* unk08;
    void (*handler)(void* table, void* arg, uint32_t size);
};

void FUN_1418fe940(void* arg, uint32_t index)
{
    ThreadState_1418fe940* state = (ThreadState_1418fe940*)TlsGetValue(DAT_145b02960);
    uint32_t size = index << 9;
    Vtable_1418fe940* vtable = *(Vtable_1418fe940**)state->table;
    vtable->handler(state->table, arg, size);
}
}   // namespace f4m_1418fe940

// @f4 0x1418fe980
namespace f4m_1418fe980 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418fe980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418fe980 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418fe980* self, void* ptr, int size);

void FUN_1418fe980(void* ptr, int n) {
    int sz = (n * 2 + 0x7f) & ~0x7f;
    StackAlloc_1418fe980* s = reinterpret_cast<StackAlloc_1418fe980*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418fe980

// @f4 0x1418fea80
namespace f4m_1418fea80 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_1418fea80 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_1418fea80 {
    uint16_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint16_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_1418fea80(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418fea80
hkLocalArray_1418fea80::hkLocalArray_1418fea80(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint16_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_1418fea80* lifo = static_cast<hkLifoAllocator_1418fea80*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint16_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint16_t*>(cur);
        } else {
            mem = static_cast<uint16_t*>(FUN_141506f20(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418fea80

// @f4 0x1418feb40
namespace f4m_1418feb40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418feb40)

struct hkMemoryAllocator_1418feb40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418feb40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418feb40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418feb40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418feb40<Elem_1418feb40>;
}   // namespace f4m_1418feb40

// @f4 0x1418feba0
namespace f4m_1418feba0 {
// src: PC_PDB_2019 0x1418feba0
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

namespace hknpSolver
{
	struct SolverTask
	{
		virtual ~SolverTask();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418feba0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<hknpSolver::SolverTask, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_1418feba0

// @f4 0x1418fec60
namespace f4m_1418fec60 {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

namespace hkTaskGraph { struct TaskIdDiscriminant; }

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t DAT_145b02960;
extern hkMemoryAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x1418fec60
template <>
hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> >::~hkLocalArray()
{
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = DAT_14382a4d0;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418fec60

// @f4 0x1418fed20
namespace f4m_1418fed20 {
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
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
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
struct hknpIdxRange { int m_start; int m_numElements; };
template <class T>
class hknpGrid {
public:
    ~hknpGrid();
    hkArray<T, hkContainerHeapAllocator> m_entries;   // 00
};

// src: PC_PDB_2019 0x1418fed20
template <>
hknpGrid<hknpIdxRange>::~hknpGrid() {
}
}   // namespace f4m_1418fed20

// @f4 0x1418fed80
namespace f4m_1418fed80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418fed80(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  return;
}
}   // namespace f4m_1418fed80

// @f4 0x1418fedb0
namespace f4m_1418fedb0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418fedb0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xd0));
  }
  return;
}
}   // namespace f4m_1418fedb0

// @f4 0x1418fedf0
namespace f4m_1418fedf0 {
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

void FUN_1418fedf0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418fedf0

// @f4 0x1418feeb0
namespace f4m_1418feeb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418fe600(void* self);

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

hkObj* target_1418feeb0(hkObj* self, uint32_t flags) {
    FUN_1418fe600(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418feeb0

// @f4 0x1418fef10
namespace f4m_1418fef10 {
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

void FUN_1418fef10(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1418fef10

// @f4 0x1418fef70
namespace f4m_1418fef70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418fef70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkTask : public hkReferencedObject
{
};

class hknpSolverSchedulerTask : public hkTask
{
public:
    virtual ~hknpSolverSchedulerTask();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template void hkArrayBase<hknpSolverSchedulerTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1418fef70
