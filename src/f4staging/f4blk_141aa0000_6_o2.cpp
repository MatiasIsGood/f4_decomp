// src/f4staging/f4blk_141aa0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aa61b0
namespace f4m_141aa61b0 {
// src: PC_PDB_2019 0x141aa61b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>;
}   // namespace f4m_141aa61b0

// @f4 0x141aa61d0
namespace f4m_141aa61d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_1414b0180(void*, void*);

void* FUN_141aa61d0(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_141aa61d0

// @f4 0x141aa6200
namespace f4m_141aa6200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_1414b0120(void*, void*, int);

void* FUN_141aa6200(Object* apArg1, void* apArg2, int apArg3)
{
    FUN_1414b0120(apArg1, apArg2, apArg3);
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_141aa6200

// @f4 0x141aa62f0
namespace f4m_141aa62f0 {
// src: PC_PDB_2019 0x141aa62f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkMonitorStreamAnalyzer {
struct Node
{
public:
    enum NodeType {};
    Node(hkMonitorStreamAnalyzer::Node*, char const*, hkMonitorStreamAnalyzer::Node::NodeType);
    ~Node();

    uint8_t data[0x98];
};
}


struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMonitorStreamAnalyzerPrintByTypeInfo
{
public:
    hkMonitorStreamAnalyzerPrintByTypeInfo();

    hkMonitorStreamAnalyzer::Node m_this;   // 00
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57 m_parents;   // 98 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8 m_children;   // A8 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
};

hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo()
    : m_this(0, 0, (hkMonitorStreamAnalyzer::Node::NodeType)0), m_parents(), m_children()
{
}
}   // namespace f4m_141aa62f0

// @f4 0x141aa6360
namespace f4m_141aa6360 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6360)

struct hkMemoryAllocator_141aa6360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa6360 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6360*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6360<Elem_141aa6360>;
}   // namespace f4m_141aa6360

// @f4 0x141aa63c0
namespace f4m_141aa63c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa63c0)

struct hkMemoryAllocator_141aa63c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa63c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa63c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa63c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa63c0<Elem_141aa63c0>;
}   // namespace f4m_141aa63c0

// @f4 0x141aa6420
namespace f4m_141aa6420 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6420)

struct hkMemoryAllocator_141aa6420 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141aa6420 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6420 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6420*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6420<Elem_141aa6420>;
}   // namespace f4m_141aa6420

// @f4 0x141aa6480
namespace f4m_141aa6480 {
// src: PC_PDB_2019 0x141aa6480
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d8;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut_141aa6480
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141aa6480();
};

// src: PC_PDB_2019 0x141aa6480
template <typename T, typename A>
hkArrayOut_141aa6480<T, A>::~hkArrayOut_141aa6480()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141aa6480<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut_141aa6480();
}   // namespace f4m_141aa6480

// @f4 0x141aa6510
namespace f4m_141aa6510 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6510)

struct hkMemoryAllocator_141aa6510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa6510 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa6510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6510*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6510<Elem_141aa6510>;
}   // namespace f4m_141aa6510

// @f4 0x141aa6570
namespace f4m_141aa6570 {
namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        ~Node();
    };
}

namespace
{
    struct hkMonitorStreamAnalyzer_TimerCollector
    {
        hkMonitorStreamAnalyzer::Node m_node;
        int64_t m_data08;
        int64_t m_data10;
        int64_t m_data18;
        int64_t m_data20;
        int64_t m_data28;
        int64_t m_data30;
        int64_t m_data38;
        int64_t m_data40;
        int64_t m_data48;
        int64_t m_data50;
        int64_t m_data58;
        int64_t m_data60;
        int64_t m_data68;
        int64_t m_data70;
        int64_t m_data78;
        int64_t m_data80;
        int64_t m_data88;
        int64_t m_data90;
        int64_t m_data98;
        int64_t m_dataA0;
        int64_t m_dataA8;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get(const void*)
    {
        return DAT_14382a4c8;
    }
};

template <typename T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141aa6570
template <>
hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::~hkArray()
{
    int n = this->m_size;
    hkMonitorStreamAnalyzer_TimerCollector* p = this->m_data;
    while (--n >= 0)
    {
        p[n].m_node.~Node();
    }
    this->m_size = 0;
    if ((this->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& a = hkContainerTempAllocator::get(this);
        a.bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer_TimerCollector));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141aa6570

// @f4 0x141aa6600
namespace f4m_141aa6600 {
// src: PC_PDB_2019 0x141aa6600
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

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

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa6600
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

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141aa6600

// @f4 0x141aa6680
namespace f4m_141aa6680 {
// src: PC_PDB_2019 0x141aa6680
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

struct FrameInfo
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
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
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6680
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
template hkArrayOut<hkArrayIn<FrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_141aa6680

// @f4 0x141aa6800
namespace f4m_141aa6800 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6800)

struct hkMemoryAllocator_141aa6800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa6800 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6800*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6800<Elem_141aa6800>;
}   // namespace f4m_141aa6800

// @f4 0x141aa6860
namespace f4m_141aa6860 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6860)

struct hkMemoryAllocator_141aa6860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa6860 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6860*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6860<Elem_141aa6860>;
}   // namespace f4m_141aa6860

// @f4 0x141aa68c0
namespace f4m_141aa68c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa68c0)

struct hkMemoryAllocator_141aa68c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa68c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa68c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa68c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa68c0<Elem_141aa68c0>;
}   // namespace f4m_141aa68c0

// @f4 0x141aa69e0
namespace f4m_141aa69e0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141aa69e0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141aa69e0

// @f4 0x141aa6a30
namespace f4m_141aa6a30 {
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

void FUN_141aa6a30(ByteBuffer_1416dd8e0* buffer)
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
}   // namespace f4m_141aa6a30

// @f4 0x141aa6bd0
namespace f4m_141aa6bd0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141aa6bd0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  return;
}
}   // namespace f4m_141aa6bd0

// @f4 0x141aa6c10
namespace f4m_141aa6c10 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141aa6c10(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(0xb8));
  return;
}
}   // namespace f4m_141aa6c10

// @f4 0x141aa6c40
namespace f4m_141aa6c40 {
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

void FUN_141aa6c40(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa6c40

// @f4 0x141aa6c80
namespace f4m_141aa6c80 {
// addr: 0x141aa6c80
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_141aa6c80
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_141aa6c80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141aa6c80(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_141aa6c80* threadData = (ThreadData_141aa6c80*)tls;
        Allocator_141aa6c80* allocator = (Allocator_141aa6c80*)threadData->unk58;
        allocator->unk10(object, 0x98);
    }
}
}   // namespace f4m_141aa6c80

// @f4 0x141aa6cc0
namespace f4m_141aa6cc0 {
extern uint32_t DAT_145b02960;

struct Manager_141aa6cc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext_141aa6cc0
{
    uint8_t unk00[0x60];
    Manager_141aa6cc0* manager;
};

void FUN_141aa6cc0(void* object)
{
    if (object != 0)
    {
        ThreadContext_141aa6cc0* context = (ThreadContext_141aa6cc0*)TlsGetValue(DAT_145b02960);
        Manager_141aa6cc0* manager = context->manager;
        manager->unk10(object, 0xb8);
    }
}
}   // namespace f4m_141aa6cc0

// @f4 0x141aa6d00
namespace f4m_141aa6d00 {
extern uint32_t DAT_145b02960;

struct ThreadData_141aa6d00
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141aa6d00
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141aa6d00(void* object)
{
    if (object != 0)
    {
        ThreadData_141aa6d00* threadData = (ThreadData_141aa6d00*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141aa6d00*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141aa6d00

// @f4 0x141aa6d40
namespace f4m_141aa6d40 {
struct hkMemoryAllocator_141aa6d40 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141aa6d40 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141aa6d40& operator=(const hkArray_141aa6d40& a);
};

// src: PC_PDB_2019 0x141aa6d40
hkArray_141aa6d40& hkArray_141aa6d40::operator=(const hkArray_141aa6d40& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141aa6d40*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141aa6d40*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141aa6d40

// @f4 0x141aa6e00
namespace f4m_141aa6e00 {
// A node of the monitor stream analyzer's timer tree: per-timer values and counts, the children, start time,
// parent, name, flags and type. Assignment copies every member, the fixed arrays element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        enum NodeFlags
        {
            NODE_FLAGS_NONE = 0
        };

        enum
        {
            NUM_VALUES = 12
        };

        Node& operator=(const Node& other);

        hkReal m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// src: PC_PDB_2019 0x141aa6e00
hkMonitorStreamAnalyzer::Node& hkMonitorStreamAnalyzer::Node::operator=(const Node& other)
{
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_value[i] = other.m_value[i];
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_count[i] = other.m_count[i];
    m_children = other.m_children;
    m_absoluteStartTime = other.m_absoluteStartTime;
    m_parent = other.m_parent;
    m_name = other.m_name;
    m_userFlags = other.m_userFlags;
    m_totalCallCountForChildren = other.m_totalCallCountForChildren;
    m_type = other.m_type;
    m_flags = other.m_flags;
    return *this;
}
}   // namespace f4m_141aa6e00

// @f4 0x141aa6f80
namespace f4m_141aa6f80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

void FUN_1414b0210(void*, void*);

void* FUN_141aa6f80(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0210(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    return apArg1;
}
}   // namespace f4m_141aa6f80
