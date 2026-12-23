// src/f4staging/f4blk_141ac0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141ac1490
namespace f4m_141ac1490 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1490)

struct hkMemoryAllocator_141ac1490 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ac1490 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac1490 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac1490*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac1490<Elem_141ac1490>;
}   // namespace f4m_141ac1490

// @f4 0x141ac1500
namespace f4m_141ac1500 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkTrackerLayoutBlock
{
public:
	~hkTrackerLayoutBlock();

	uint8_t unk00[0x20];
	hkArray<const void*> m_children;  // 20
};

// src: PC_PDB_2019 0x141ac1500
hkTrackerLayoutBlock::~hkTrackerLayoutBlock()
{
}
}   // namespace f4m_141ac1500

// @f4 0x141ac1570
namespace f4m_141ac1570 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141ac1570(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141ac1570

// @f4 0x141ac15a0
namespace f4m_141ac15a0 {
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

void FUN_141ac15a0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ac15a0

// @f4 0x141ac15d0
namespace f4m_141ac15d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141ac15d0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141ac15d0

// @f4 0x141ac1630
namespace f4m_141ac1630 {
class Allocator_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

class Destructor_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct ThreadState_141ac1630 {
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
    Destructor_141ac1630* destructor;
};

extern uint32_t DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct ValueBuffer_141ac1630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

ValueBuffer_141ac1630* FUN_141ac1630(ValueBuffer_141ac1630* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_141ac1630* allocator = reinterpret_cast<Allocator_141ac1630*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadState_141ac1630* state = static_cast<ThreadState_141ac1630*>(tls);
        Destructor_141ac1630* destructor = state->destructor;
        destructor->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace f4m_141ac1630

// @f4 0x141ac16c0
namespace f4m_141ac16c0 {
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

void FUN_141ac16c0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141ac16c0

// @f4 0x141ac1720
namespace f4m_141ac1720 {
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
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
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
struct hkTrackerLayoutBlock;

// src: PC_PDB_2019 0x141ac1720
template <>
void hkArrayBase<const hkTrackerLayoutBlock*>::_pushBack(hkMemoryAllocator& alloc, const hkTrackerLayoutBlock* const& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(const hkTrackerLayoutBlock*));
    hkArrayUtilC::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141ac1720

// @f4 0x141ac1780
namespace f4m_141ac1780 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1780)

struct hkMemoryAllocator_141ac1780 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ac1780 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac1780 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac1780*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac1780<Elem_141ac1780>;
}   // namespace f4m_141ac1780

// @f4 0x141ac1830
namespace f4m_141ac1830 {
// FUN_141ac1830: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141ac1830(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141ac1830(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141ac1830(const uint64_t& t);
}   // namespace f4m_141ac1830

// @f4 0x141ac18e0
namespace f4m_141ac18e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac18e0() {
}
}   // namespace f4m_141ac18e0

// @f4 0x141ac18f0
namespace f4m_141ac18f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac18f0() {
}
}   // namespace f4m_141ac18f0

// @f4 0x141ac1900
namespace f4m_141ac1900 {
class Allocator_141ac1900 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

struct HalfBuffer_141ac1900 {
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* data;
    uint32_t field18;
    int32_t count;
};

void FUN_141ac1900(HalfBuffer_141ac1900* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141ac1900* allocator = reinterpret_cast<Allocator_141ac1900*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ac1900

// @f4 0x141ac19a0
namespace f4m_141ac19a0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkMeshBoneIndexMapping {
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMeshSectionCinfo {
    void* m_vertexBuffer;
    void* m_material;
    hkMeshBoneIndexMapping m_boneMatrixMap;
    ~hkMeshSectionCinfo();
};

// src: PC_PDB_2019 0x141ac19a0
hkMeshSectionCinfo::~hkMeshSectionCinfo()
{
    m_boneMatrixMap.m_size = 0;
    if ((m_boneMatrixMap.m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(m_boneMatrixMap.m_data, (m_boneMatrixMap.m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
    }
    m_boneMatrixMap.m_data = 0;
    m_boneMatrixMap.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141ac19a0

// @f4 0x141ac1a20
namespace f4m_141ac1a20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141ac1a20(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_141ac1a20

// @f4 0x141ac1a60
namespace f4m_141ac1a60 {
class Allocator_141ac1a60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct TlsHolder_141ac1a60 {
    uint8_t unk00[0x58];
    void* unk58;
};

class TlsObject_141ac1a60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct Object_141ac1a60 {
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

Object_141ac1a60* FUN_141ac1a60(Object_141ac1a60* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141ac1a60* allocator = reinterpret_cast<Allocator_141ac1a60*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsHolder_141ac1a60* holder = static_cast<TlsHolder_141ac1a60*>(TlsGetValue((*reinterpret_cast<DWORD*>(&DAT_145b02960))));
        TlsObject_141ac1a60* object = static_cast<TlsObject_141ac1a60*>(holder->unk58);
        object->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace f4m_141ac1a60

// @f4 0x141ac1b10
namespace f4m_141ac1b10 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac1b10() {
}
}   // namespace f4m_141ac1b10

// @f4 0x141ac1b20
namespace f4m_141ac1b20 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac1b20() {
}
}   // namespace f4m_141ac1b20

// @f4 0x141ac1b30
namespace f4m_141ac1b30 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac1b30() {
}
}   // namespace f4m_141ac1b30

// @f4 0x141ac1b40
namespace f4m_141ac1b40 {
// src: PC_PDB_2019 0x141ac1b40  hkFlags<hkVertexFormat::HintFlags,unsigned char>::hkFlags<hkVertexFormat::HintFlags,unsigned char>()
struct FUN_141ac1b40
{
    FUN_141ac1b40();
};

FUN_141ac1b40::FUN_141ac1b40()
{
}
}   // namespace f4m_141ac1b40

// @f4 0x141ac1b50
namespace f4m_141ac1b50 {
// src: PC_PDB_2019 0x141ac1b50  hkEnum<hkVertexFormat::ComponentUsage,unsigned char>::hkEnum<hkVertexFormat::ComponentUsage,unsigned char>()
struct FUN_141ac1b50
{
    FUN_141ac1b50();
};

FUN_141ac1b50::FUN_141ac1b50()
{
}
}   // namespace f4m_141ac1b50

// @f4 0x141ac1b60
namespace f4m_141ac1b60 {
// src: PC_PDB_2019 0x141ac1b60  hkVertexFormat::hkVertexFormat(hkFinishLoadedObjectFlag flag)
struct FUN_141ac1b60
{
    FUN_141ac1b60();
};

FUN_141ac1b60::FUN_141ac1b60()
{
}
}   // namespace f4m_141ac1b60

// @f4 0x141ac1b70
namespace f4m_141ac1b70 {
// src: PC_PDB_2019 0x141ac1b70  hkVertexFormat::Element::Element()
struct FUN_141ac1b70
{
    FUN_141ac1b70();
};

FUN_141ac1b70::FUN_141ac1b70()
{
}
}   // namespace f4m_141ac1b70

// @f4 0x141ac1b80
namespace f4m_141ac1b80 {
// src: PC_PDB_2019 0x141ac1b80  
struct FUN_141ac1b80
{
    FUN_141ac1b80();
};

FUN_141ac1b80::FUN_141ac1b80()
{
}
}   // namespace f4m_141ac1b80

// @f4 0x141ac1b90
namespace f4m_141ac1b90 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac1b90() {
}
}   // namespace f4m_141ac1b90

// @f4 0x141ac1ba0
namespace f4m_141ac1ba0 {
// src: PC_PDB_2019 0x141ac1ba0  static void* hkVertexFormat::operator new(unsigned __int64, void* p)
void* FUN_141ac1ba0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ac1ba0

// @f4 0x141ac1bb0
namespace f4m_141ac1bb0 {
extern uint32_t DAT_145b02960;

struct TaskContext_141ac1bb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* task, uint32_t size);
    void* unk08Data;
    void* field10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* taskQueue;
};

void FUN_141ac1bb0(void* task)
{
    if (task)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        TaskContext_141ac1bb0* context = *(TaskContext_141ac1bb0**)((uint8_t*)tls + 0x58);
        context->unk10(task, 0x104);
    }
}
}   // namespace f4m_141ac1bb0

// @f4 0x141ac1bf0
namespace f4m_141ac1bf0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t FUN_141ac1bf0(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x104));
  }
  return argument1;
}
}   // namespace f4m_141ac1bf0
